//! Engine Limit Unlock patches for `CivilizationV_DX11.exe` v1.0.3.279.
//!
//! 1. **Large Map HexGrid Stride Unlock (`200x200 -> 256x156`)**:
//!    Both `CultureBorders` (`0x004ead60`, 40,000-byte inline buffer) and the spatial grid
//!    (`0x0060c050`, 40,000 × 0x34-byte inline buffer) hold 40,000 elements. Repurposing
//!    their stride from 200 (`0xc8`) to 256 (`0x100`) and clear Y-bound to 156 (`0x9c`,
//!    `256 * 156 = 39,936 <= 40,000`) unlocks maps up to **255 × 156** (including our
//!    `254 × 132 = 33,528`-tile 2x Giant Earth) with zero struct reallocation!
//!
//! 2. **43 Major Civs EXE Loop Unlock (`0x16 -> 0x2b`)**:
//!    Patches the 3 verified `CMP reg, 22` (`0x16`) Major Civ loops (`0x004ada5c`,
//!    `0x004ada70`, `0x0066e261`) to `43` (`0x2b`), matching our upgraded GameCore DLL
//!    (`MAX_MAJOR_CIVS = 43`, `MAX_MINOR_CIVS = 20`, `BARBARIAN_PLAYER = 63`, `MAX_PLAYERS = 64`).
//!    (Exceeding 64 total players is hard-blocked by closed-source inline `[64]` structs in
//!    `CivilizationV_DX11.exe` such as `DAT_02c70cd0[64]`, `FUN_0078e6f0` nodes, and
//!    `FUN_0079a5f0` 64-slot save/load loops.)

use crate::logger;
use crate::mem_patch::{
    is_civ5_dx11_v103279, patch_bytes_verified, patch_u32_verified, relocate_va,
};
use crate::modules::{HookModule, ModuleContext};
use civ5_protocol::TurboNetConfig;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Mutex;

const OLD_STRIDE: u32 = 200; // 0xc8
const NEW_STRIDE: u32 = 256; // 0x100
const NEW_MAX_HEIGHT: u32 = 156; // 0x9c (256 * 156 = 39,936 <= 40,000)

static TERRAIN_SCRATCH_BUF: Mutex<Vec<u8>> = Mutex::new(Vec::new());

/// Heap backing for `FUN_00526bb0`'s large `alloca(W * H * 48)` buffer at `0x00527317`.
/// On maps >20,000 plots (e.g., 254x132 -> 1.66 MB), vanilla's `_alloca_probe_16` overflows
/// the 1 MB main-thread stack (`EXCEPTION_STACK_OVERFLOW`). Redirecting this single buffer
/// to a 16-byte-aligned reusable heap allocation eliminates the stack overflow cleanly.
#[no_mangle]
pub extern "C" fn turbonet_alloc_terrain_scratch(requested_bytes: u32) -> *mut u8 {
    let need = (requested_bytes as usize).saturating_add(64);
    let mut guard = TERRAIN_SCRATCH_BUF
        .lock()
        .unwrap_or_else(|e| e.into_inner());
    if guard.len() < need {
        guard.resize(need, 0);
    } else {
        guard[..requested_bytes as usize].fill(0);
    }
    let raw = guard.as_mut_ptr() as usize;
    let aligned = (raw + 15) & !15;
    logger::info(
        "LIMITS",
        &format!(
            "Terrain scratch heap buffer fulfilled {} bytes (aligned @ 0x{:08x}) — avoided 1MB stack overflow",
            requested_bytes, aligned
        ),
    );
    aligned as *mut u8
}

#[no_mangle]
pub static TURBONET_5AEEF6_RESUME: AtomicUsize = AtomicUsize::new(0);

/// Scales FluidFOW `SpawnFrequency` (`[ESP+0x28]` in `FUN_005acaf0` at `0x005ad44a`)
/// so that giant maps (e.g. 254x132, world bounds ~15240x6864) spawn <= 180,000 cloud
/// particles uniformly across 100% of the globe instead of overflowing `FUN_005b2d00`'s
/// fixed `0x30000` (196,608) particle buffer at `0x005aef09`.
#[no_mangle]
pub unsafe extern "C" fn turbonet_adjust_fluidfow_step(caller_esp: *mut u8) -> i32 {
    let x_min = *(caller_esp.add(0x6c) as *const i32);
    let x_max = *(caller_esp.add(0x3c) as *const i32);
    let y_min = *(caller_esp.add(0x70) as *const i32);
    let y_max = *(caller_esp.add(0x40) as *const i32);
    let step_ptr = caller_esp.add(0x28) as *mut i32;
    let orig_step = (*step_ptr).max(1);

    let w = (x_max - x_min).max(1) as i64;
    let h = (y_max - y_min).max(1) as i64;
    let mut step = orig_step as i64;
    const MAX_SAFE_PARTICLES: i64 = 180_000;
    while ((w + step - 1) / step) * ((h + step - 1) / step) > MAX_SAFE_PARTICLES {
        step += 1;
    }

    if step != orig_step as i64 {
        *step_ptr = step as i32;
        let est = ((w + step - 1) / step) * ((h + step - 1) / step);
        logger::info(
            "LIMITS",
            &format!(
                "FluidFOW SpawnFrequency auto-scaled {} -> {} for world bounds {}x{} (est. {} <= 196608 particles)",
                orig_step, step, w, h, est
            ),
        );
    }
    step as i32
}

#[cfg(target_arch = "x86")]
std::arch::global_asm!(
    ".globl _turbonet_alloc_527317_thunk",
    "_turbonet_alloc_527317_thunk:",
    "push ecx",
    "push edx",
    "push eax",
    "call _turbonet_alloc_terrain_scratch",
    "add esp, 4",
    "pop edx",
    "pop ecx",
    "ret",
    ".globl _turbonet_fluidfow_step_5ad44a_thunk",
    "_turbonet_fluidfow_step_5ad44a_thunk:",
    "lea eax, [esp + 4]",
    "push ecx",
    "push edx",
    "push eax",
    "call _turbonet_adjust_fluidfow_step",
    "add esp, 4",
    "pop edx",
    "pop ecx",
    "ret",
    ".globl _turbonet_fluidfow_guard_5aeef0",
    "_turbonet_fluidfow_guard_5aeef0:",
    "mov eax, dword ptr [ecx + 0x440]",
    "cmp eax, 0x2fff8",
    "jae 1f",
    "jmp dword ptr [_TURBONET_5AEEF6_RESUME]",
    "1:",
    "ret 0x14",
    ".globl _turbonet_dispatch_493bc9_thunk",
    "_turbonet_dispatch_493bc9_thunk:",
    "mov eax, dword ptr [ebx + eax*8]",
    "test eax, eax",
    "jz 1f",
    "push ecx",
    "lea edx, [esi + 0x10]",
    "push edx",
    "call eax",
    "add esp, 8",
    "1:",
    "mov edx, dword ptr [esi]",
    "test edx, edx",
    "jz 2f",
    "add esi, edx",
    "ret",
    "2:",
    "mov esi, edi",
    "ret",
    // Fixes vanilla Firaxis `W * W` typo in CvWorldView (`0x00C4FED0`, 0x8000-plot inline array):
    // computes `min(W * H, 0x8000)` so wide maps (W > 181, e.g. 252x130) never overflow into
    // `.bss` and zero out EventSystem pointers (`0x01893980..`, e.g. `MultiplayerGameLaunched`).
    ".globl _turbonet_worldview_count_edx_ecx_thunk",
    "_turbonet_worldview_count_edx_ecx_thunk:",
    "mov edx, dword ptr [ecx + 0x44]",
    "imul edx, dword ptr [ecx + 0x48]",
    "cmp edx, 0x8000",
    "jbe 1f",
    "mov edx, 0x8000",
    "1:",
    "ret",
    ".globl _turbonet_worldview_count_ecx_esi_thunk",
    "_turbonet_worldview_count_ecx_esi_thunk:",
    "mov ecx, dword ptr [esi + 0x44]",
    "imul ecx, dword ptr [esi + 0x48]",
    "cmp ecx, 0x8000",
    "jbe 1f",
    "mov ecx, 0x8000",
    "1:",
    "ret",
);

#[cfg(target_arch = "x86")]
extern "C" {
    fn turbonet_alloc_527317_thunk();
    fn turbonet_fluidfow_step_5ad44a_thunk();
    fn turbonet_fluidfow_guard_5aeef0();
    fn turbonet_dispatch_493bc9_thunk();
    fn turbonet_worldview_count_edx_ecx_thunk();
    fn turbonet_worldview_count_ecx_esi_thunk();
}

pub struct EngineLimitsModule;

impl HookModule for EngineLimitsModule {
    fn name(&self) -> &'static str {
        "engine_limits"
    }

    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool {
        cfg.engine_limits.enabled
            && (cfg.engine_limits.unlock_large_maps || cfg.engine_limits.unlock_43_major_civs)
    }

    fn init(&self, ctx: &ModuleContext) -> Result<(), String> {
        unsafe {
            if !is_civ5_dx11_v103279(ctx.main_module) {
                logger::info(
                    "LIMITS",
                    "Host process is not CivilizationV_DX11.exe v1.0.3.279 — skipping engine limit EXE patches",
                );
                return Ok(());
            }

            if ctx.config.engine_limits.unlock_large_maps {
                // CultureBorders (`0x4e8b40..0x4edea2`) — 8 verified stride/clear sites
                let u32_patches: &[(usize, &[u8], u32, &str)] = &[
                    (0x004e_92d6, &[0x69, 0xc0], NEW_STRIDE, "CultureBorders IMUL#1"),
                    (0x004e_9615, &[0xb8], NEW_STRIDE, "CultureBorders Clear temp W"),
                    (0x004e_965d, &[0x69, 0xf6], NEW_STRIDE, "CultureBorders Clear IMUL"),
                    (0x004e_9666, &[0x81, 0xff], NEW_MAX_HEIGHT, "CultureBorders Clear Y-bound (156)"),
                    (0x004e_9676, &[0x81, 0xfd], NEW_STRIDE, "CultureBorders Clear X-bound (256)"),
                    (0x004e_c451, &[0x69, 0xed], NEW_STRIDE, "CultureBorders IMUL#2"),
                    (0x004e_c58e, &[0x69, 0xc9], NEW_STRIDE, "CultureBorders IMUL#3"),
                    (0x004e_dea0, &[0x69, 0xc0], NEW_STRIDE, "CultureBorders IMUL#4"),
                    // Spatial grid (`0x60bc70..0x60ca00` + `0x4c1930`, 40,000 x 0x34 structs)
                    (0x004c_1976, &[0x69, 0xc0], NEW_STRIDE, "SpatialGrid60C050 IMUL#3"),
                    (0x0060_bd3d, &[0x69, 0xc9], NEW_STRIDE, "SpatialGrid60C050 IMUL#1"),
                    (0x0060_c9a3, &[0x69, 0xc9], NEW_STRIDE, "SpatialGrid60C050 IMUL#2"),
                    // Route/Road grid (`0x5b4de0..0x5b8050`, 40,000 x u32 bitmask grid)
                    (0x005b_4e1d, &[0x69, 0xc0], NEW_STRIDE, "RouteGrid IMUL#1"),
                    (0x005b_6119, &[0x69, 0xc0], NEW_STRIDE, "RouteGrid IMUL#2"),
                    (0x005b_62ff, &[0x69, 0xc0], NEW_STRIDE, "RouteGrid IMUL#3"),
                    (0x005b_63eb, &[0x69, 0xc0], NEW_STRIDE, "RouteGrid IMUL#4"),
                    (0x005b_7e86, &[0x69, 0xc9], NEW_STRIDE, "RouteGrid IMUL#5"),
                    // River grid (`0x62c030..0x634b00`, 40,000 x u32 river edge grid)
                    (0x0062_c065, &[0x69, 0xc0], NEW_STRIDE, "RiverGrid IMUL#1"),
                    (0x0062_c62e, &[0x69, 0xc0], NEW_STRIDE, "RiverGrid IMUL#2"),
                    (0x0062_c801, &[0x69, 0xc0], NEW_STRIDE, "RiverGrid IMUL#3"),
                    (0x0062_dc4d, &[0x69, 0xc0], NEW_STRIDE, "RiverGrid IMUL#4"),
                    (0x0063_4ad5, &[0x69, 0xc0], NEW_STRIDE, "RiverGrid IMUL#5"),
                ];

                for &(va, prefix, new_val, label) in u32_patches {
                    patch_u32_verified(
                        ctx.main_module,
                        va,
                        prefix,
                        OLD_STRIDE,
                        new_val,
                        "LIMITS",
                        label,
                    )?;
                }

                // Patch all 4 inline HexGrid constructors from `(W=200, H=200)` to `(W=256, H=156)`
                // (`256 * 156 = 39,936 <= 40,000`) so initialization loops zero/sentinel every cell
                // across `x = 0..255` (not just `x = 0..155`) without overflowing the 40,000-cell array.
                // `XOR EAX, EAX; MOV AH, 1; LEA ECX, [EAX - 100]` sets `EAX = 256 (W)`, `ECX = 156 (H)`.
                for &(va, label) in &[
                    (0x004e_ad65, "CultureBorders ctor W=256 H=156"),
                    (0x005b_4da3, "RouteGrid ctor W=256 H=156"),
                    (0x0063_2931, "RiverGrid ctor W=256 H=156"),
                ] {
                    patch_bytes_verified(
                        ctx.main_module,
                        va,
                        &[0xb8, 0xc8, 0x00, 0x00, 0x00, 0x8b, 0xc8],
                        &[0x31, 0xc0, 0xb4, 0x01, 0x8d, 0x48, 0x9c],
                        "LIMITS",
                        label,
                    )?;
                }
                patch_bytes_verified(
                    ctx.main_module,
                    0x0060_c057,
                    &[0xb8, 0xc8, 0x00, 0x00, 0x00, 0x8b, 0xd9, 0x8b, 0xc8],
                    &[0x8b, 0xd9, 0x31, 0xc0, 0xb4, 0x01, 0x8d, 0x48, 0x9c],
                    "LIMITS",
                    "SpatialGrid60C050 ctor W=256 H=156",
                )?;

                // Redirect FUN_00526bb0's W*H*48 `_alloca_probe_16` at 0x00527317 to our heap buffer
                // so 254x132 (1.66 MB) doesn't overflow CivilizationV_DX11.exe's 1 MB main-thread stack.
                #[cfg(target_arch = "x86")]
                {
                    let site_addr = relocate_va(ctx.main_module, 0x0052_7317) as usize;
                    let thunk_addr = turbonet_alloc_527317_thunk as *const () as usize;
                    let rel32 = ((thunk_addr as isize) - ((site_addr + 5) as isize)) as i32;
                    let rel_b = rel32.to_le_bytes();
                    let expected_13: [u8; 13] = [
                        0xe8, 0x94, 0x2c, 0x36, 0x00, // CALL 0x00889fb0 (_alloca_probe_16)
                        0x8b, 0xc7,                   // MOV EAX, EDI
                        0x6b, 0xc0, 0x2c,             // IMUL EAX, EAX, 0x2c
                        0x89, 0x65, 0xec,             // MOV [EBP-0x14], ESP
                    ];
                    let repl_13: [u8; 13] = [
                        0xe8, rel_b[0], rel_b[1], rel_b[2], rel_b[3], // CALL turbonet_alloc_527317_thunk
                        0x89, 0x45, 0xec,                             // MOV [EBP-0x14], EAX
                        0x6b, 0xc7, 0x2c,                             // IMUL EAX, EDI, 0x2c
                        0x90, 0x90,                                   // NOP; NOP
                    ];
                    patch_bytes_verified(
                        ctx.main_module,
                        0x0052_7317,
                        &expected_13,
                        &repl_13,
                        "LIMITS",
                        "FUN_00526bb0 terrain scratch heap redirect (anti-stack-overflow)",
                    )?;

                    // Auto-scale FluidFOW SpawnFrequency at 0x005ad44a so giant maps cover 100% of
                    // the globe within the fixed 0x30000 (196,608) per-thread particle capacity.
                    let step_site = relocate_va(ctx.main_module, 0x005a_d44a) as usize;
                    let step_thunk = turbonet_fluidfow_step_5ad44a_thunk as *const () as usize;
                    let step_rel = ((step_thunk as isize) - ((step_site + 5) as isize)) as i32;
                    let sb = step_rel.to_le_bytes();
                    patch_bytes_verified(
                        ctx.main_module,
                        0x005a_d44a,
                        &[0x8b, 0x44, 0x24, 0x28, 0x8b, 0xff],
                        &[0xe8, sb[0], sb[1], sb[2], sb[3], 0x90],
                        "LIMITS",
                        "FUN_005acaf0 FluidFOW SpawnFrequency auto-scale",
                    )?;

                    // Belt-and-suspenders hard bounds guard on FUN_005aeef0 (0x005aeef0) so
                    // particle count [ECX+0x440] can never exceed 0x2fff8 (< 0x30000 cap).
                    let resume_va = relocate_va(ctx.main_module, 0x005a_eef6) as usize;
                    TURBONET_5AEEF6_RESUME.store(resume_va, Ordering::Release);
                    let guard_site = relocate_va(ctx.main_module, 0x005a_eef0) as usize;
                    let guard_thunk = turbonet_fluidfow_guard_5aeef0 as *const () as usize;
                    let guard_rel = ((guard_thunk as isize) - ((guard_site + 5) as isize)) as i32;
                    let gb = guard_rel.to_le_bytes();
                    patch_bytes_verified(
                        ctx.main_module,
                        0x005a_eef0,
                        &[0x8b, 0x81, 0x40, 0x04, 0x00, 0x00],
                        &[0xe9, gb[0], gb[1], gb[2], gb[3], 0x90],
                        "LIMITS",
                        "FUN_005aeef0 FluidFOW particle buffer bounds guard",
                    )?;

                    // Null-callback guard on EventSystem queue dispatcher FUN_00493ba0 (0x00493bc9):
                    // prevents CALL 0x00000000 if an unregistered event ID (e.g. 0) or concurrent
                    // Turn-0 burst slot is drained before a handler is bound.
                    let disp_site = relocate_va(ctx.main_module, 0x0049_3bc9) as usize;
                    let disp_thunk = turbonet_dispatch_493bc9_thunk as *const () as usize;
                    let disp_rel = ((disp_thunk as isize) - ((disp_site + 5) as isize)) as i32;
                    let db = disp_rel.to_le_bytes();
                    let expected_17: [u8; 17] = [
                        0x8d, 0x04, 0xc3, // LEA EAX, [EBX + EAX*8]
                        0x8b, 0x00,       // MOV EAX, [EAX]
                        0x51,             // PUSH ECX
                        0x8d, 0x56, 0x10, // LEA EDX, [ESI + 0x10]
                        0x52,             // PUSH EDX
                        0xff, 0xd0,       // CALL EAX
                        0x03, 0x36,       // ADD ESI, [ESI]
                        0x83, 0xc4, 0x08, // ADD ESP, 8
                    ];
                    let repl_17: [u8; 17] = [
                        0xe8, db[0], db[1], db[2], db[3],
                        0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                        0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                    ];
                    patch_bytes_verified(
                        ctx.main_module,
                        0x0049_3bc9,
                        &expected_17,
                        &repl_17,
                        "LIMITS",
                        "FUN_00493ba0 SerialEvent null-callback guard",
                    )?;

                    // Fix all 3 vanilla Firaxis `W * W` buffer-overflow typos in CvWorldView
                    // (`0x00C4FED0`, fixed 0x8000-tile x 0x188-byte inline array ending right
                    // before EventSystem `0x01893980`). On maps with W > 181 (e.g. 252x130),
                    // `W * W = 63,504 > 32,768` wrote 0 every 0x188 bytes across ~11.5 MB of
                    // `.bss`, wiping EventSystem pointers including `MultiplayerGameLaunched`.
                    let wv1_site = relocate_va(ctx.main_module, 0x005c_c4d0) as usize;
                    let wv1_thunk = turbonet_worldview_count_edx_ecx_thunk as *const () as usize;
                    let wv1_rel = ((wv1_thunk as isize) - ((wv1_site + 5) as isize)) as i32;
                    let w1 = wv1_rel.to_le_bytes();
                    patch_bytes_verified(
                        ctx.main_module,
                        0x005c_c4d0,
                        &[0x8b, 0x51, 0x44, 0x0f, 0xaf, 0xd2],
                        &[0xe8, w1[0], w1[1], w1[2], w1[3], 0x90],
                        "LIMITS",
                        "CvWorldView clear-all#1 W*W -> min(W*H, 0x8000) overflow fix",
                    )?;

                    for &(va, label) in &[
                        (
                            0x005c_c741usize,
                            "FUN_005cc730 CvWorldView set-all-fog W*W -> min(W*H, 0x8000) overflow fix",
                        ),
                        (
                            0x005d_2f83usize,
                            "CvWorldView clear-all#2 W*W -> min(W*H, 0x8000) overflow fix",
                        ),
                    ] {
                        let site = relocate_va(ctx.main_module, va) as usize;
                        let thunk = turbonet_worldview_count_ecx_esi_thunk as *const () as usize;
                        let rel = ((thunk as isize) - ((site + 5) as isize)) as i32;
                        let rb = rel.to_le_bytes();
                        patch_bytes_verified(
                            ctx.main_module,
                            va,
                            &[0x8b, 0x4e, 0x44, 0x0f, 0xaf, 0xc9],
                            &[0xe8, rb[0], rb[1], rb[2], rb[3], 0x90],
                            "LIMITS",
                            label,
                        )?;
                    }
                }

                logger::info(
                    "LIMITS",
                    "Large Map HexGrid unlock active: inline grids repurposed from 200x200 to 256x156 (up to 39,936 plots) + heap scratch + FluidFOW scaling",
                );
            }

            if ctx.config.engine_limits.unlock_43_major_civs {
                // Raise 22-major-civ loop limits (0x16) to 43 (0x2b)
                patch_bytes_verified(
                    ctx.main_module,
                    0x004a_da5c,
                    &[0x83, 0xff, 0x16, 0x7d, 0x14],
                    &[0x83, 0xff, 0x2b, 0x7d, 0x14],
                    "LIMITS",
                    "PreGame slot loop#1 (22 -> 43 Major Civs)",
                )?;
                patch_bytes_verified(
                    ctx.main_module,
                    0x004a_da70,
                    &[0x83, 0xff, 0x16, 0x7c, 0xec],
                    &[0x83, 0xff, 0x2b, 0x7c, 0xec],
                    "LIMITS",
                    "PreGame slot loop#2 (22 -> 43 Major Civs)",
                )?;
                patch_bytes_verified(
                    ctx.main_module,
                    0x0066_e261,
                    &[0x83, 0xfd, 0x16, 0x0f, 0x82, 0xb6],
                    &[0x83, 0xfd, 0x2b, 0x0f, 0x82, 0xb6],
                    "LIMITS",
                    "Live UI MajorCiv loop (22 -> 43 Major Civs)",
                )?;
                logger::info(
                    "LIMITS",
                    "43 Major Civs EXE unlock active (43 Major + 20 City-States + 1 Barbarian = 64 total players)",
                );
            }
        }
        Ok(())
    }
}
