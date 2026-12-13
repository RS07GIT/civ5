//! Safe, byte-signature-verified x86 runtime patching helpers for `CivilizationV_DX11.exe`.
//!
//! Every patch checks:
//!   1. Host process PE image is `CivilizationV_DX11.exe` v1.0.3.279 (by checking expected code signatures).
//!   2. Exact original bytes at the target RVA match before calling `VirtualProtect` + `FlushInstructionCache`.
//! This guarantees zero accidental corruption on other Civ 5 builds or test harnesses.

use crate::logger;
use crate::win32::{
    FlushInstructionCache, GetCurrentProcess, VirtualProtect, DWORD, HMODULE, LPCVOID, LPVOID,
    PAGE_EXECUTE_READWRITE,
};
use std::ptr;
use std::sync::OnceLock;

pub const CIV5_DX11_IMAGE_BASE: usize = 0x0040_0000;
static IS_CIV5_DX11_CACHE: OnceLock<bool> = OnceLock::new();

/// Relocate a Ghidra/preferred virtual address (`ImageBase = 0x00400000`) to the actual
/// ASLR-loaded runtime address inside `main_module`.
#[inline]
pub fn relocate_va(main_module: HMODULE, va: usize) -> u32 {
    ((main_module as usize).wrapping_add(va.wrapping_sub(CIV5_DX11_IMAGE_BASE))) as u32
}

/// Returns true only if `main_module` is the verified `CivilizationV_DX11.exe` v1.0.3.279 image.
/// Result is cached on first call (before any patches alter `.text` signatures).
pub unsafe fn is_civ5_dx11_v103279(main_module: HMODULE) -> bool {
    *IS_CIV5_DX11_CACHE.get_or_init(|| {
        let base = main_module as usize;
        if base == 0 {
            return false;
        }
        // Check DOS "MZ" header & PE SizeOfImage >= 0x0070_0000
        let mz = ptr::read_unaligned(base as *const u16);
        if mz != 0x5A4D {
            return false;
        }
        let e_lfanew = ptr::read_unaligned((base + 0x3C) as *const u32) as usize;
        if e_lfanew > 0x1000 {
            return false;
        }
        let pe_sig = ptr::read_unaligned((base + e_lfanew) as *const u32);
        if pe_sig != 0x0000_4550 {
            return false;
        }
        let size_of_image = ptr::read_unaligned((base + e_lfanew + 0x50) as *const u32) as usize;
        if size_of_image < 0x0070_0000 {
            return false;
        }

        // Verify two unique ASLR-relocated code signatures in .text (0x4d63f0 FarClip & 0x55bfeb MaxZoom)
        let sig1_addr = relocate_va(main_module, 0x004d_63f0) as *const u8;
        let p1 = relocate_va(main_module, 0x0095_0038).to_le_bytes();
        let sig1_expected: [u8; 7] = [0xd9, 0x05, p1[0], p1[1], p1[2], p1[3], 0xc3];
        let sig1_actual = std::slice::from_raw_parts(sig1_addr, sig1_expected.len());

        let sig2_addr = relocate_va(main_module, 0x0055_bfeb) as *const u8;
        let p2 = relocate_va(main_module, 0x0095_97f4).to_le_bytes();
        let sig2_expected: [u8; 8] = [0xf3, 0x0f, 0x10, 0x0d, p2[0], p2[1], p2[2], p2[3]];
        let sig2_actual = std::slice::from_raw_parts(sig2_addr, sig2_expected.len());

        let ok = sig1_actual == sig1_expected && sig2_actual == sig2_expected;
        if ok {
            logger::info(
                "CORE",
                &format!(
                    "Verified CivilizationV_DX11.exe v1.0.3.279 @ 0x{base:08x} (ASLR delta=0x{:08x})",
                    base.wrapping_sub(CIV5_DX11_IMAGE_BASE)
                ),
            );
        }
        ok
    })
}

/// Patch exact bytes at `va` (relative to `CIV5_DX11_IMAGE_BASE`) after verifying `expected` bytes.
pub unsafe fn patch_bytes_verified(
    main_module: HMODULE,
    va: usize,
    expected: &[u8],
    replacement: &[u8],
    subsystem: &str,
    label: &str,
) -> Result<(), String> {
    if expected.len() != replacement.len() {
        return Err(format!("{label}: expected/replacement length mismatch"));
    }
    let addr = (main_module as usize) + (va - CIV5_DX11_IMAGE_BASE);
    let actual = std::slice::from_raw_parts(addr as *const u8, expected.len());
    if actual != expected {
        return Err(format!(
            "{label} @ 0x{va:08x}: byte signature mismatch (got {:02x?}, expected {:02x?})",
            actual, expected
        ));
    }

    let mut old_prot: DWORD = 0;
    if VirtualProtect(
        addr as LPVOID,
        replacement.len(),
        PAGE_EXECUTE_READWRITE,
        &mut old_prot,
    ) == 0
    {
        return Err(format!("{label} @ 0x{va:08x}: VirtualProtect failed"));
    }

    ptr::copy_nonoverlapping(replacement.as_ptr(), addr as *mut u8, replacement.len());

    let mut tmp: DWORD = 0;
    let _ = VirtualProtect(addr as LPVOID, replacement.len(), old_prot, &mut tmp);
    let _ = FlushInstructionCache(GetCurrentProcess(), addr as LPCVOID, replacement.len());

    logger::info(
        subsystem,
        &format!("Patched {label} @ 0x{va:08x} ({} bytes)", replacement.len()),
    );
    Ok(())
}

/// Patch an instruction of the form `<prefix><u32_imm>` (such as `MOVSS XMM1, [ptr]` or `IMUL reg, reg, imm32`)
/// verifying both prefix and original 32-bit immediate before writing `new_u32`.
pub unsafe fn patch_u32_verified(
    main_module: HMODULE,
    instr_va: usize,
    prefix: &[u8],
    expected_u32: u32,
    new_u32: u32,
    subsystem: &str,
    label: &str,
) -> Result<(), String> {
    let mut expected = Vec::with_capacity(prefix.len() + 4);
    expected.extend_from_slice(prefix);
    expected.extend_from_slice(&expected_u32.to_le_bytes());

    let mut replacement = Vec::with_capacity(prefix.len() + 4);
    replacement.extend_from_slice(prefix);
    replacement.extend_from_slice(&new_u32.to_le_bytes());

    patch_bytes_verified(main_module, instr_va, &expected, &replacement, subsystem, label)
}

/// Install a 5-byte relative `JMP target_fn` (`E9 rel32`) + optional `0x90` NOP padding over a verified prologue.
pub unsafe fn install_jmp_rel32_verified(
    main_module: HMODULE,
    va: usize,
    expected: &[u8],
    target_fn: usize,
    subsystem: &str,
    label: &str,
) -> Result<(), String> {
    if expected.len() < 5 {
        return Err(format!("{label}: need at least 5 bytes for JMP rel32"));
    }
    let addr = (main_module as usize) + (va - CIV5_DX11_IMAGE_BASE);
    let rel = (target_fn as isize) - ((addr + 5) as isize);
    let rel32 = rel as i32;

    let mut repl = vec![0x90u8; expected.len()];
    repl[0] = 0xE9;
    repl[1..5].copy_from_slice(&rel32.to_le_bytes());

    patch_bytes_verified(main_module, va, expected, &repl, subsystem, label)
}
