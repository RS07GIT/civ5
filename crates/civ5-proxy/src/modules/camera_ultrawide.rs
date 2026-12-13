//! Extended Camera Zoom-Out & Ultrawide Monitor Support module for `CivilizationV_DX11.exe`.
//!
//! Verified reverse-engineered addresses (`CivilizationV_DX11.exe` v1.0.3.279, ImageBase 0x00400000):
//!   - `0x0055bfeb` (`CvWorldCamera::Reset`): `MOVSS XMM1, [0x009597f4]` -> `MaxZoom` (vanilla 20.5f)
//!   - `0x0055bfd9` (`CvWorldCamera::Reset`): `MOVSS XMM1, [0x0093e220]` -> `MinZoom` (vanilla 11.0f)
//!   - `0x004d63f0` (`GetFarClipPlane`):      `FLD [0x00950038]; RET`   -> Far Clip (vanilla 4000.0f)
//!   - `0x004d6400` (`GetDiagFov`):           `FLD [0x0095003c]; RET`   -> Diag FOV (vanilla 60.0f)
//!   - `0x00589500` (`LeaderheadViewport`):   `COMISS XMM3, XMM4; JBE +0x64` -> 16:9 pillarbox check
//!   - `0x004c69fa`, `0x0079e0bd`, `0x007aa322`, `0x007abd6d`: distance fog density branch (`JZ +10`)
//!   - `0x005adc43` / `0x005adc56`: `FluidFOW` CommandStream constant buffer (1 MB -> 20 MB) & draw calls (8192 -> 32768)
//!   - `0x005b3aae` / `0x005b3abe`: `FOW` secondary CommandStream constant buffer (512 KB -> 4 MB) & draw calls (8192 -> 65536)
//!   - `0x005abda0` (`FUN_005aba10`, `"FOW Mask"`):       `CMP [ESP+0x14], 0x800` -> flush-on-full (removes 2,048 hex cap)
//!   - `0x005ac221` (`FUN_005abfa0`, `"FOW CULL Layer"`): `CMP [ESP+0x14], 0x800` -> flush-on-full (removes 2,048 hex cap)
//!   - `0x005ab444` (`FUN_005ab150`, `"FOW Base Layer"`): `CMP [ESP+0x18], 0x800` -> flush-on-full (removes 2,048 tile cap)
//!   - `0x005b2dc9` / `0x005b2dfc` / `0x005b001d` / `0x005b1064` / `0x005b2a5c`: `FluidFOW` Particles cap (`0x2800` -> `0x3ff0`)

use crate::logger;
use crate::mem_patch::{
    install_jmp_rel32_verified, is_civ5_dx11_v103279, patch_bytes_verified, patch_u32_verified,
    relocate_va, CIV5_DX11_IMAGE_BASE,
};
use crate::modules::{HookModule, ModuleContext};
use civ5_protocol::TurboNetConfig;
use std::sync::atomic::{AtomicBool, AtomicU32, Ordering};

const VANILLA_MAX_ZOOM: f32 = 20.5;
const VANILLA_MIN_ZOOM: f32 = 11.0;
const VANILLA_FAR_CLIP: f32 = 4000.0;
const VANILLA_DIAG_FOV: f32 = 60.0;
/// Exact vertical FOV produced by Civ 5 on 16:9 (`60.0 / sqrt((16/9)^2 + 1.0)`).
const REF_16_9_VERT_FOV: f32 = 29.415022;
const ASPECT_16_9: f32 = 16.0 / 9.0;

/// Flush threshold for FluidFOW's 2,048-entry stack matrix buffers (`0x7f8 = 2,040 = 85 * 24`).
/// Using an exact multiple of 24 (`0x18` instances/draw call) ensures every intermediate flush
/// emits 100% full shader batches with zero padding waste and zero extra stack allocation.
const FOW_BATCH_INSTANCES: usize = 24;
const FOW_MATRIX_BYTES: usize = 64;
const FOW_MASK_CHUNK_BYTES: u16 = 0x600; // 24 * 64
const FOW_BASE_CHUNK_BYTES: u16 = 0xC50; // 24 * 64 (WVP) + 24 * 64 (World) + 64 (ViewProj) + 16 (UV scroll)

/// Reserve kept in FluidFOW's CommandStream before intermediate flushes so the original
/// function's tail flush loop (<= 85 batches = 268 KB) and remaining passes never overflow.
const CMD_STREAM_CONST_RESERVE: u32 = 0x0008_0000; // 512 KB
const CMD_STREAM_DRAW_RESERVE: u32 = 384;

/// Expanded FluidFOW 3D particle cap (max 16-aligned quad count fitting in 16-bit indices:
/// 16,368 * 4 = 65,472 <= 65,535 vertices; 16,368 * 6 = 98,208 u16 indices).
const FOW_PARTICLE_CAP_VANILLA: u32 = 0x0000_2800; // 10,240
const FOW_PARTICLE_CAP_EXPANDED: u32 = 0x0000_3ff0; // 16,368
const FOW_PARTICLE_VB_VANILLA: u32 = 0x0000_a000; // 40,960 verts
const FOW_PARTICLE_VB_EXPANDED: u32 = FOW_PARTICLE_CAP_EXPANDED * 4; // 65,472 verts (0xffc0)
const FOW_PARTICLE_IB_VANILLA: u32 = 0x0000_f000; // 61,440 indices
const FOW_PARTICLE_IB_EXPANDED: u32 = FOW_PARTICLE_CAP_EXPANDED * 6; // 98,208 indices (0x17fa0)

// Runtime float constants pointed to by patched MOVSS/FLD instructions (stable static addresses).
static mut CUSTOM_MAX_ZOOM: f32 = VANILLA_MAX_ZOOM;
static mut CUSTOM_MIN_ZOOM: f32 = VANILLA_MIN_ZOOM;
static mut CUSTOM_FAR_CLIP: f32 = VANILLA_FAR_CLIP;

// Runtime configuration for the dynamic Hor+ FOV hook at 0x004d6400 & FOW flush hooks.
static MAIN_MODULE_BASE: AtomicU32 = AtomicU32::new(CIV5_DX11_IMAGE_BASE as u32);
static HOR_PLUS_ENABLED: AtomicBool = AtomicBool::new(true);
static FOV_SCALE_BITS: AtomicU32 = AtomicU32::new(0x3F80_0000); // 1.0f
static LOGGED_FOV_ONCE: AtomicBool = AtomicBool::new(false);
static LOGGED_FOW_FLUSH_ONCE: AtomicBool = AtomicBool::new(false);
static LOGGED_FOW_GUARD_ONCE: AtomicBool = AtomicBool::new(false);

/// Checks whether a `CommandStream` (`FUN_008341d0`) has enough free draw-call slots and
/// constant-buffer bytes to flush `batches` draw calls of `chunk_bytes` each while keeping
/// safety headroom for the function's own tail flush and subsequent FOW passes.
unsafe fn cmd_stream_has_room(cmd_stream: *mut u8, batches: u32, chunk_bytes: u32) -> bool {
    if cmd_stream.is_null() {
        return false;
    }
    let max_draws = *(cmd_stream.add(0x08) as *const u32);
    let cur_draws = *(cmd_stream.add(0x0c) as *const u32);
    let const_cap = *(cmd_stream.add(0x34) as *const u32);
    let const_used = *(cmd_stream.add(0x40) as *const u32);
    let draw_buf = *(cmd_stream.add(0x14) as *const *mut u8);
    let const_buf = *(cmd_stream.add(0x24) as *const *mut u8);
    if draw_buf.is_null() || const_buf.is_null() {
        return false;
    }
    let need_draws = match cur_draws.checked_add(batches) {
        Some(v) => v,
        None => return false,
    };
    let need_bytes = match batches
        .checked_mul(chunk_bytes)
        .and_then(|b| const_used.checked_add(b))
    {
        Some(v) => v,
        None => return false,
    };
    need_draws.saturating_add(CMD_STREAM_DRAW_RESERVE) <= max_draws
        && need_bytes.saturating_add(CMD_STREAM_CONST_RESERVE) <= const_cap
}

/// Exact mirror of `FUN_00835e40` (`CommandStream::AllocConst`).
#[inline]
unsafe fn cmd_stream_alloc_const(cmd_stream: *mut u8, size: u16) -> *mut u8 {
    let used = *(cmd_stream.add(0x40) as *const u32);
    let base = *(cmd_stream.add(0x24) as *const *mut u8);
    let ptr = base.add(used as usize);
    *(cmd_stream.add(0x30) as *mut *mut u8) = ptr;
    *(cmd_stream.add(0x40) as *mut u32) = used + (size as u32);
    *(cmd_stream.add(0x4c) as *mut u16) = size;
    ptr
}

/// Exact mirror of `FUN_00832e00` (`CommandStream::Submit`).
#[inline]
unsafe fn cmd_stream_submit(cmd_stream: *mut u8, mesh: u32, shader: u32, tech: u16) {
    let cur = *(cmd_stream.add(0x0c) as *const u32);
    let buf = *(cmd_stream.add(0x14) as *const *mut u8);
    let entry = buf.add((cur as usize) * 0x20);
    *(entry.add(0x00) as *mut u32) = mesh;
    *(entry.add(0x04) as *mut u32) = 0xffff_ffff;
    *(entry.add(0x08) as *mut u16) = tech;
    *(entry.add(0x0c) as *mut u32) = 0;
    *(entry.add(0x10) as *mut u32) = shader;
    *(entry.add(0x14) as *mut *mut u8) = *(cmd_stream.add(0x30) as *const *mut u8);
    *(entry.add(0x18) as *mut u16) = *(cmd_stream.add(0x4c) as *const u16);
    *(cmd_stream.add(0x0c) as *mut u32) = cur + 1;
}

/// Flushes `FUN_005aba10` (`"FOW Mask"`) whenever its 2,048-hex stack buffer reaches 2,040 (`0x7f8`)
/// matrices so zoomed-out viewports never drop unexplored hexes from the FOW Mask render target.
/// Returns `0` on successful flush (count reset to `0`) or `1` if CommandStream reserve was hit.
#[no_mangle]
pub unsafe extern "C" fn turbonet_flush_fow_mask(caller_esp: *mut u8) -> u32 {
    let count_ptr = caller_esp.add(0x14) as *mut i32;
    let count = *count_ptr;
    if count < FOW_BATCH_INSTANCES as i32 {
        return 0;
    }
    let pass = *(caller_esp.add(0x18) as *const u32);
    let write_ptr_slot = caller_esp.add(0x1c) as *mut *mut u8;
    let this = *(caller_esp.add(0x24) as *const *mut u8);
    if this.is_null() {
        return 1;
    }
    let cmd_stream = *(this.add(0x04) as *const *mut u8);
    let shader_obj = *(this.add(0x924) as *const *mut u8);
    if shader_obj.is_null() {
        return 1;
    }
    let shader = *(shader_obj.add(0x04) as *const u32);
    let (mesh, tech) = match pass {
        0 => (*(this.add(0x948) as *const u32), 2u16),
        1 => (*(this.add(0x948) as *const u32), 1u16),
        2 => (*(this.add(0x950) as *const u32), 0u16),
        _ => return 1,
    };

    let batches = (count as usize) / FOW_BATCH_INSTANCES;
    if !cmd_stream_has_room(cmd_stream, batches as u32, FOW_MASK_CHUNK_BYTES as u32) {
        if !LOGGED_FOW_GUARD_ONCE.swap(true, Ordering::Relaxed) {
            logger::warn(
                "CAMERA",
                "FluidFOW CommandStream reserve reached during FOW Mask flush — capping frame safely",
            );
        }
        return 1;
    }

    let buf_base = caller_esp.add(0x24c);
    let chunk = FOW_MASK_CHUNK_BYTES as usize;
    for b in 0..batches {
        let dst = cmd_stream_alloc_const(cmd_stream, FOW_MASK_CHUNK_BYTES);
        std::ptr::copy_nonoverlapping(buf_base.add(b * chunk), dst, chunk);
        cmd_stream_submit(cmd_stream, mesh, shader, tech);
    }

    let flushed = batches * FOW_BATCH_INSTANCES;
    let rem = (count as usize) - flushed;
    if rem > 0 {
        std::ptr::copy(
            buf_base.add(flushed * FOW_MATRIX_BYTES),
            buf_base,
            rem * FOW_MATRIX_BYTES,
        );
    }
    *count_ptr = rem as i32;
    *write_ptr_slot = buf_base.add(rem * FOW_MATRIX_BYTES);

    if !LOGGED_FOW_FLUSH_ONCE.swap(true, Ordering::Relaxed) {
        logger::info(
            "CAMERA",
            "FluidFOW dynamic flush active: exceeded vanilla 2,048-tile cap seamlessly without cloud cutoff",
        );
    }
    0
}

/// Flushes `FUN_005abfa0` (`"FOW CULL Layer"`) whenever its 2,048-hex stack buffer reaches 2,040
/// (`0x7f8`) matrices so depth occlusion covers all unexplored hexes at extended zoom-out.
#[no_mangle]
pub unsafe extern "C" fn turbonet_flush_fow_cull(caller_esp: *mut u8) -> u32 {
    let write_ptr_slot = caller_esp.add(0x10) as *mut *mut u8;
    let count_ptr = caller_esp.add(0x14) as *mut i32;
    let count = *count_ptr;
    if count < FOW_BATCH_INSTANCES as i32 {
        return 0;
    }
    let this = *(caller_esp.add(0x18) as *const *mut u8);
    if this.is_null() {
        return 1;
    }
    let cmd_stream = *(this.add(0x04) as *const *mut u8);
    let shader_obj = *(this.add(0x924) as *const *mut u8);
    if shader_obj.is_null() {
        return 1;
    }
    let shader = *(shader_obj.add(0x04) as *const u32);
    let mesh = *(this.add(0x95c) as *const u32);

    let batches = (count as usize) / FOW_BATCH_INSTANCES;
    if !cmd_stream_has_room(cmd_stream, batches as u32, FOW_MASK_CHUNK_BYTES as u32) {
        if !LOGGED_FOW_GUARD_ONCE.swap(true, Ordering::Relaxed) {
            logger::warn(
                "CAMERA",
                "FluidFOW CommandStream reserve reached during FOW CULL flush — capping frame safely",
            );
        }
        return 1;
    }

    let buf_base = caller_esp.add(0x1b0);
    let chunk = FOW_MASK_CHUNK_BYTES as usize;
    for b in 0..batches {
        let dst = cmd_stream_alloc_const(cmd_stream, FOW_MASK_CHUNK_BYTES);
        std::ptr::copy_nonoverlapping(buf_base.add(b * chunk), dst, chunk);
        cmd_stream_submit(cmd_stream, mesh, shader, 3);
    }

    let flushed = batches * FOW_BATCH_INSTANCES;
    let rem = (count as usize) - flushed;
    if rem > 0 {
        std::ptr::copy(
            buf_base.add(flushed * FOW_MATRIX_BYTES),
            buf_base,
            rem * FOW_MATRIX_BYTES,
        );
    }
    *count_ptr = rem as i32;
    *write_ptr_slot = buf_base.add(rem * FOW_MATRIX_BYTES);
    0
}

/// Core implementation of `FUN_005ab150` (`"FOW Base Layer"`) flush-on-full, parameterized by
/// global addresses so unit tests can exercise it without touching process globals.
unsafe fn flush_fow_base_impl(
    caller_esp: *mut u8,
    caller_ebp: *const u8,
    view_proj_table: *const u8,
    uv_scroll_vec: *const f32,
) -> u32 {
    let count_ptr = caller_esp.add(0x18) as *mut i32;
    let count = *count_ptr;
    if count < FOW_BATCH_INSTANCES as i32 {
        return 0;
    }
    let vp_offset = *(caller_esp.add(0x1c) as *const usize);
    let this = *(caller_esp.add(0x34) as *const *mut u8);
    if this.is_null() {
        return 1;
    }
    let cmd_stream = *(this.add(0x04) as *const *mut u8);
    let shader_obj = *(this.add(0x928) as *const *mut u8);
    if shader_obj.is_null() {
        return 1;
    }
    let shader = *(shader_obj.add(0x04) as *const u32);
    let mesh = *(caller_ebp.add(0x08) as *const u32);
    let scroll_speed = *(caller_ebp.add(0x14) as *const f32);

    let batches = (count as usize) / FOW_BATCH_INSTANCES;
    if !cmd_stream_has_room(cmd_stream, batches as u32, FOW_BASE_CHUNK_BYTES as u32) {
        if !LOGGED_FOW_GUARD_ONCE.swap(true, Ordering::Relaxed) {
            logger::warn(
                "CAMERA",
                "FluidFOW CommandStream reserve reached during FOW Base Layer flush — capping frame safely",
            );
        }
        return 1;
    }

    let world_buf = caller_esp.add(0x1b0);
    let wvp_buf = caller_esp.add(0x201b0);
    let view_proj_ptr = view_proj_table.add(vp_offset);
    let f0 = *uv_scroll_vec.add(0);
    let f1 = *uv_scroll_vec.add(1);
    let f2 = *uv_scroll_vec.add(2) * scroll_speed;
    let f3 = *uv_scroll_vec.add(3) * scroll_speed;

    let chunk = FOW_MASK_CHUNK_BYTES as usize; // 24 * 64 = 0x600 bytes per matrix array
    for b in 0..batches {
        let dst = cmd_stream_alloc_const(cmd_stream, FOW_BASE_CHUNK_BYTES);
        // Layout verified from FUN_005ab150 (0x5ab571..0x5ab665):
        //   +0x000..0x600: 24 WVP matrices ([ESP + 0x201b0])
        //   +0x600..0xc00: 24 World matrices ([ESP + 0x1b0])
        //   +0xc00..0xc40: viewport ViewProj matrix (DAT_00c26c40 + vp_offset)
        //   +0xc40..0xc50: UV scroll constants (DAT_00c271f0..00c271fc * scroll_speed)
        std::ptr::copy_nonoverlapping(wvp_buf.add(b * chunk), dst, chunk);
        std::ptr::copy_nonoverlapping(world_buf.add(b * chunk), dst.add(0x600), chunk);
        std::ptr::copy_nonoverlapping(view_proj_ptr, dst.add(0xc00), FOW_MATRIX_BYTES);
        *(dst.add(0xc40) as *mut f32) = f0;
        *(dst.add(0xc44) as *mut f32) = f1;
        *(dst.add(0xc48) as *mut f32) = f2;
        *(dst.add(0xc4c) as *mut f32) = f3;
        cmd_stream_submit(cmd_stream, mesh, shader, 0);
    }

    let flushed = batches * FOW_BATCH_INSTANCES;
    let rem = (count as usize) - flushed;
    if rem > 0 {
        std::ptr::copy(
            world_buf.add(flushed * FOW_MATRIX_BYTES),
            world_buf,
            rem * FOW_MATRIX_BYTES,
        );
        std::ptr::copy(
            wvp_buf.add(flushed * FOW_MATRIX_BYTES),
            wvp_buf,
            rem * FOW_MATRIX_BYTES,
        );
    }
    *count_ptr = rem as i32;
    0
}

/// Flushes `FUN_005ab150` (`"FOW Base Layer"`) whenever its 2,048-tile stack buffers reach 2,040
/// (`0x7f8`) matrix pairs so all 3 cloud sheet layers cover the entire zoomed-out viewport.
#[no_mangle]
pub unsafe extern "C" fn turbonet_flush_fow_base(
    caller_esp: *mut u8,
    caller_ebp: *const u8,
) -> u32 {
    let base = MAIN_MODULE_BASE.load(Ordering::Relaxed) as usize;
    let view_proj_table = (base + (0x00c2_6c40 - CIV5_DX11_IMAGE_BASE)) as *const u8;
    let uv_scroll_vec = (base + (0x00c2_71f0 - CIV5_DX11_IMAGE_BASE)) as *const f32;
    flush_fow_base_impl(caller_esp, caller_ebp, view_proj_table, uv_scroll_vec)
}

#[cfg(target_arch = "x86")]
std::arch::global_asm!(
    // Hook for FUN_005aba10 ("FOW Mask") @ 0x005abda0:
    // Replaces `CMP dword ptr [ESP + 0x14], 0x800` (8 bytes); leaves `JGE 0x005abe45` intact.
    ".globl _turbonet_fow_mask_5abda0_thunk",
    "_turbonet_fow_mask_5abda0_thunk:",
    "cmp dword ptr [esp + 0x18], 0x7f8",
    "jl 1f",
    "push eax",
    "push ecx",
    "push edx",
    "lea eax, [esp + 0x10]",
    "push eax",
    "call _turbonet_flush_fow_mask",
    "add esp, 4",
    "pop edx",
    "pop ecx",
    "pop eax",
    "cmp dword ptr [esp + 0x18], 0x7f8",
    "1:",
    "ret",
    // Hook for FUN_005abfa0 ("FOW CULL Layer") @ 0x005ac221:
    // Replaces `CMP dword ptr [ESP + 0x14], 0x800` (8 bytes); leaves `JGE 0x005ac295` intact.
    ".globl _turbonet_fow_cull_5ac221_thunk",
    "_turbonet_fow_cull_5ac221_thunk:",
    "cmp dword ptr [esp + 0x18], 0x7f8",
    "jl 1f",
    "push eax",
    "push ecx",
    "push edx",
    "lea eax, [esp + 0x10]",
    "push eax",
    "call _turbonet_flush_fow_cull",
    "add esp, 4",
    "pop edx",
    "pop ecx",
    "pop eax",
    "cmp dword ptr [esp + 0x18], 0x7f8",
    "1:",
    "ret",
    // Hook for FUN_005ab150 ("FOW Base Layer") @ 0x005ab444:
    // Replaces `CMP dword ptr [ESP + 0x18], 0x800` (8 bytes); leaves `JGE 0x005ab4f3` intact.
    // On flush success, also resets EBX = [ESP + 0x18] << 6 (= 0 for exact 0x7f8 flush).
    ".globl _turbonet_fow_base_5ab444_thunk",
    "_turbonet_fow_base_5ab444_thunk:",
    "cmp dword ptr [esp + 0x1c], 0x7f8",
    "jl 1f",
    "push eax",
    "push ecx",
    "push edx",
    "lea eax, [esp + 0x10]",
    "push ebp",
    "push eax",
    "call _turbonet_flush_fow_base",
    "add esp, 8",
    "test eax, eax",
    "jnz 2f",
    "mov ebx, dword ptr [esp + 0x28]",
    "shl ebx, 6",
    "2:",
    "pop edx",
    "pop ecx",
    "pop eax",
    "cmp dword ptr [esp + 0x1c], 0x7f8",
    "1:",
    "ret",
);

#[cfg(target_arch = "x86")]
extern "C" {
    fn turbonet_fow_mask_5abda0_thunk();
    fn turbonet_fow_cull_5ac221_thunk();
    fn turbonet_fow_base_5ab444_thunk();
}

/// Replacement for `FUN_004d6400` (`float __cdecl GetDiagFov()`).
/// On 32-bit x86 Windows, `extern "C" fn() -> f32` returns in x87 `ST(0)`, matching `FLD [ptr]; RET`.
#[no_mangle]
pub unsafe extern "C" fn turbonet_get_diag_fov() -> f32 {
    let base = MAIN_MODULE_BASE.load(Ordering::Relaxed) as usize;
    let width_ptr = (base + (0x02ea_142c - CIV5_DX11_IMAGE_BASE)) as *const i32;
    let height_ptr = (base + (0x02ea_1428 - CIV5_DX11_IMAGE_BASE)) as *const i32;

    let w = std::ptr::read_volatile(width_ptr);
    let h = std::ptr::read_volatile(height_ptr);
    let fov_scale = f32::from_bits(FOV_SCALE_BITS.load(Ordering::Relaxed)).clamp(0.5, 1.8);
    let hor_plus = HOR_PLUS_ENABLED.load(Ordering::Relaxed);

    let diag_fov = if w > 0 && h > 0 {
        let aspect = (w as f32) / (h as f32);
        if hor_plus && aspect > ASPECT_16_9 + 0.01 {
            // Exact Hor+ formula: preserves full 16:9 vertical FOV (29.415 deg) instead of
            // Civ 5's vanilla Vert- crop (26.5 deg clamp) on 21:9 / 32:9 monitors!
            let target_vert = REF_16_9_VERT_FOV * fov_scale;
            let computed = target_vert * (aspect * aspect + 1.0).sqrt();
            if !LOGGED_FOV_ONCE.swap(true, Ordering::Relaxed) {
                logger::info(
                    "ULTRAWIDE",
                    &format!(
                        "Active Hor+ FOV for {}x{} (aspect {:.3}): diagFov={:.2} deg (vertFov={:.2} deg vs vanilla 26.50 deg crop)",
                        w, h, aspect, computed, target_vert
                    ),
                );
            }
            computed
        } else {
            VANILLA_DIAG_FOV * fov_scale
        }
    } else {
        VANILLA_DIAG_FOV * fov_scale
    };

    diag_fov
}

pub struct CameraUltrawideModule;

impl HookModule for CameraUltrawideModule {
    fn name(&self) -> &'static str {
        "camera_ultrawide"
    }

    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool {
        cfg.camera.enabled || cfg.ultrawide.enabled
    }

    fn init(&self, ctx: &ModuleContext) -> Result<(), String> {
        unsafe {
            if !is_civ5_dx11_v103279(ctx.main_module) {
                logger::info(
                    "CAMERA",
                    "Host process is not CivilizationV_DX11.exe v1.0.3.279 — skipping camera/ultrawide EXE patches",
                );
                return Ok(());
            }

            MAIN_MODULE_BASE.store(ctx.main_module as u32, Ordering::Relaxed);

            // -----------------------------------------------------------------
            // 1. Extended Camera Zoom-Out + Far Clip + Distance Fog
            // -----------------------------------------------------------------
            if ctx.config.camera.enabled {
                let zoom_mult = ctx.config.camera.max_zoom_multiplier.clamp(1.0, 8.0);
                // Height formula: z = 50 * exp(0.15 * zoom) => delta_zoom = ln(mult) / 0.15
                let new_max_zoom = VANILLA_MAX_ZOOM + zoom_mult.ln() / 0.15;
                CUSTOM_MAX_ZOOM = new_max_zoom;

                let max_zoom_ptr = std::ptr::addr_of!(CUSTOM_MAX_ZOOM) as u32;
                patch_u32_verified(
                    ctx.main_module,
                    0x0055_bfeb,
                    &[0xf3, 0x0f, 0x10, 0x0d],
                    relocate_va(ctx.main_module, 0x0095_97f4),
                    max_zoom_ptr,
                    "CAMERA",
                    &format!("MaxZoom ({VANILLA_MAX_ZOOM:.1} -> {new_max_zoom:.2}, {zoom_mult:.2}x altitude)"),
                )?;

                let min_zoom = ctx.config.camera.min_zoom_level.clamp(2.0, 20.0);
                if (min_zoom - VANILLA_MIN_ZOOM).abs() > 0.01 {
                    CUSTOM_MIN_ZOOM = min_zoom;
                    let min_zoom_ptr = std::ptr::addr_of!(CUSTOM_MIN_ZOOM) as u32;
                    patch_u32_verified(
                        ctx.main_module,
                        0x0055_bfd9,
                        &[0xf3, 0x0f, 0x10, 0x0d],
                        relocate_va(ctx.main_module, 0x0093_e220),
                        min_zoom_ptr,
                        "CAMERA",
                        &format!("MinZoom ({VANILLA_MIN_ZOOM:.1} -> {min_zoom:.2})"),
                    )?;
                }

                // Scale far clip plane so zoomed-out continents never clip at the horizon
                let far_mult = ctx
                    .config
                    .camera
                    .far_clip_multiplier
                    .max(zoom_mult * 1.5)
                    .clamp(1.0, 16.0);
                let new_far_clip = VANILLA_FAR_CLIP * far_mult;
                CUSTOM_FAR_CLIP = new_far_clip;
                let far_clip_ptr = std::ptr::addr_of!(CUSTOM_FAR_CLIP) as u32;
                patch_u32_verified(
                    ctx.main_module,
                    0x004d_63f0,
                    &[0xd9, 0x05],
                    relocate_va(ctx.main_module, 0x0095_0038),
                    far_clip_ptr,
                    "CAMERA",
                    &format!("FarClipPlane ({VANILLA_FAR_CLIP:.0} -> {new_far_clip:.0})"),
                )?;

                if ctx.config.camera.disable_horizon_fog {
                    // Replace `JZ +10` (`74 0a`) with `JMP +10` (`eb 0a`) at all 4 fog constant upload sites
                    // so atmospheric fog density defaults to 0.0f without washing out zoomed-out views.
                    let fog_end = relocate_va(ctx.main_module, 0x00c1_6480).to_le_bytes();
                    let expected = [
                        0x74, 0x0a, 0xf3, 0x0f, 0x10, 0x05, fog_end[0], fog_end[1], fog_end[2],
                        fog_end[3],
                    ];
                    let repl = [
                        0xeb, 0x0a, 0xf3, 0x0f, 0x10, 0x05, fog_end[0], fog_end[1], fog_end[2],
                        fog_end[3],
                    ];
                    for &(va, tag) in &[
                        (0x004c_69fa, "HorizonFog#1"),
                        (0x0079_e0bd, "HorizonFog#2"),
                        (0x007a_a322, "HorizonFog#3"),
                        (0x007a_bd6d, "HorizonFog#4"),
                    ] {
                        patch_bytes_verified(ctx.main_module, va, &expected, &repl, "CAMERA", tag)?;
                    }
                }
            }

            // -----------------------------------------------------------------
            // 1b. Fix Zoomed-Out FOW Cloud Cutoff & Expand FOW CommandStreams
            // -----------------------------------------------------------------
            // Vanilla FluidFOW hard-caps three render passes at 2,048 (`0x800`) instances due
            // to fixed stack-allocated matrix arrays:
            //   - `FUN_005aba10` (`FOW Mask`,       `0x005abda0`) -> 2,048 hexes across all viewports
            //   - `FUN_005abfa0` (`FOW CULL Layer`, `0x005ac221`) -> 2,048 interior unexplored hexes
            //   - `FUN_005ab150` (`FOW Base Layer`, `0x005ab444`) -> 2,048 64x64 cloud tiles (x3 layers)
            // At extended zoom-out (3.0x+ altitude) or ultrawide aspect ratios, 4,000-25,000+
            // hexes are visible; hitting `0x800` leaves the rest of the screen unpainted in
            // `FOW Mask` and `FOW Base Layer`, making clouds disappear and revealing the map
            // outline. Flushing the existing stack buffers in exact 24-instance batches whenever
            // they hit 2,040 (`0x7f8 = 85 * 24`) removes the 2,048 cap with zero extra stack use.
            // We also expand FluidFOW's CommandStream pool (1 MB -> 20 MB, 8192 -> 32768 draws),
            // secondary Minimum-FOW CommandStream (512 KB -> 4 MB, 8192 -> 65536 draws), and
            // raise the 3D FOW Particle quad cap (10,240 -> 16,368, max aligned u16-indexed count).
            if (ctx.config.camera.enabled && ctx.config.camera.max_zoom_multiplier > 1.05)
                || ctx.config.ultrawide.enabled
            {
                patch_u32_verified(
                    ctx.main_module,
                    0x005a_dc43,
                    &[0x68],
                    0x0010_0000,
                    0x0140_0000,
                    "CAMERA",
                    "FluidFOW CommandStream constant buffer (1 MB -> 20 MB)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005a_dc56,
                    &[0x68],
                    0x0000_2000,
                    0x0000_8000,
                    "CAMERA",
                    "FluidFOW CommandStream draw calls (8192 -> 32768)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_3aae,
                    &[0x68],
                    0x0008_0000,
                    0x0040_0000,
                    "CAMERA",
                    "FOW secondary CommandStream constant buffer (512 KB -> 4 MB)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_3abe,
                    &[0x68],
                    0x0000_2000,
                    0x0001_0000,
                    "CAMERA",
                    "FOW secondary CommandStream draw calls (8192 -> 65536)",
                )?;

                #[cfg(target_arch = "x86")]
                {
                    let fow_flush_patches: &[(usize, [u8; 8], usize, &str)] = &[
                        (
                            0x005a_bda0,
                            [0x81, 0x7c, 0x24, 0x14, 0x00, 0x08, 0x00, 0x00],
                            turbonet_fow_mask_5abda0_thunk as *const () as usize,
                            "FUN_005aba10 FOW Mask flush-on-full (removes 2,048 hex cap)",
                        ),
                        (
                            0x005a_c221,
                            [0x81, 0x7c, 0x24, 0x14, 0x00, 0x08, 0x00, 0x00],
                            turbonet_fow_cull_5ac221_thunk as *const () as usize,
                            "FUN_005abfa0 FOW CULL Layer flush-on-full (removes 2,048 hex cap)",
                        ),
                        (
                            0x005a_b444,
                            [0x81, 0x7c, 0x24, 0x18, 0x00, 0x08, 0x00, 0x00],
                            turbonet_fow_base_5ab444_thunk as *const () as usize,
                            "FUN_005ab150 FOW Base Layer flush-on-full (removes 2,048 tile cap)",
                        ),
                    ];
                    for &(va, expected, thunk_addr, label) in fow_flush_patches {
                        let site_addr = relocate_va(ctx.main_module, va) as usize;
                        let rel32 = ((thunk_addr as isize) - ((site_addr + 5) as isize)) as i32;
                        let rb = rel32.to_le_bytes();
                        let repl: [u8; 8] = [0xe8, rb[0], rb[1], rb[2], rb[3], 0x90, 0x90, 0x90];
                        patch_bytes_verified(ctx.main_module, va, &expected, &repl, "CAMERA", label)?;
                    }
                }

                // Expand FluidFOW 3D cloud particle buffer & draw caps (10,240 -> 16,368 quads)
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_2dc9,
                    &[0x68],
                    FOW_PARTICLE_VB_VANILLA,
                    FOW_PARTICLE_VB_EXPANDED,
                    "CAMERA",
                    "FluidFOW Particle VB (40,960 -> 65,472 verts)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_2dfc,
                    &[0x68],
                    FOW_PARTICLE_IB_VANILLA,
                    FOW_PARTICLE_IB_EXPANDED,
                    "CAMERA",
                    "FluidFOW Particle IB (61,440 -> 98,208 u16 indices)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_001d,
                    &[0x81, 0xff],
                    FOW_PARTICLE_CAP_VANILLA,
                    FOW_PARTICLE_CAP_EXPANDED,
                    "CAMERA",
                    "FluidFOW Particle cell count cap (10,240 -> 16,368)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_1064,
                    &[0x81, 0xfa],
                    FOW_PARTICLE_CAP_VANILLA,
                    FOW_PARTICLE_CAP_EXPANDED,
                    "CAMERA",
                    "FluidFOW Particle VB builder cap (10,240 -> 16,368)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_2a5c,
                    &[0xb8],
                    FOW_PARTICLE_CAP_VANILLA,
                    FOW_PARTICLE_CAP_EXPANDED,
                    "CAMERA",
                    "FluidFOW Particle draw cap (10,240 -> 16,368)",
                )?;
            }

            // -----------------------------------------------------------------
            // 2. Ultrawide Hor+ FOV & Edge-to-Edge Leaderheads
            // -----------------------------------------------------------------
            if ctx.config.ultrawide.enabled {
                HOR_PLUS_ENABLED.store(ctx.config.ultrawide.hor_plus_fov, Ordering::Relaxed);
                FOV_SCALE_BITS.store(ctx.config.ultrawide.fov_scale.to_bits(), Ordering::Relaxed);

                if ctx.config.ultrawide.hor_plus_fov
                    || (ctx.config.ultrawide.fov_scale - 1.0).abs() > 0.005
                {
                    let fov_ptr = relocate_va(ctx.main_module, 0x0095_003c).to_le_bytes();
                    let expected_fov = [0xd9, 0x05, fov_ptr[0], fov_ptr[1], fov_ptr[2], fov_ptr[3], 0xc3];
                    install_jmp_rel32_verified(
                        ctx.main_module,
                        0x004d_6400,
                        &expected_fov,
                        turbonet_get_diag_fov as *const () as usize,
                        "ULTRAWIDE",
                        "Hor+ DiagFOV hook (0x004d6400)",
                    )?;
                }

                if ctx.config.ultrawide.ultrawide_leaderheads {
                    // Replace `COMISS XMM3, XMM4; JBE +0x64` (`0f 2f dc 76 64`)
                    // with    `MOVAPS XMM4, XMM3; JMP +0x64` (`0f 28 e3 eb 64`)
                    // so leaderheads render full screen aspect with zero black pillarbox bars.
                    patch_bytes_verified(
                        ctx.main_module,
                        0x0058_9500,
                        &[0x0f, 0x2f, 0xdc, 0x76, 0x64],
                        &[0x0f, 0x28, 0xe3, 0xeb, 0x64],
                        "ULTRAWIDE",
                        "Leaderhead full-aspect viewport (0x00589500)",
                    )?;
                }
            }
        }
        Ok(())
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn fow_flush_constants_are_aligned_and_safe() {
        // 0x7f8 = 2,040 = 85 * 24: exact multiple of 24-instance batch size and < 0x800 stack capacity.
        const FLUSH_THRESHOLD: usize = 0x7f8;
        assert_eq!(FLUSH_THRESHOLD % FOW_BATCH_INSTANCES, 0);
        assert!(FLUSH_THRESHOLD < 0x800);

        // Tail flush at worst case (2,040 tiles = 85 batches of 0xC50 = 267,920 bytes)
        // must fit comfortably inside the CommandStream safety reserve.
        let max_tail_batches = (FLUSH_THRESHOLD / FOW_BATCH_INSTANCES) as u32;
        let max_tail_bytes = max_tail_batches * (FOW_BASE_CHUNK_BYTES as u32);
        assert!(max_tail_bytes < CMD_STREAM_CONST_RESERVE);
        assert!(max_tail_batches < CMD_STREAM_DRAW_RESERVE);

        // Expanded particle vertex count must fit in unsigned 16-bit indices (< 65,535).
        assert_eq!(FOW_PARTICLE_VB_EXPANDED, 0x0000_ffc0);
        assert_eq!(FOW_PARTICLE_IB_EXPANDED, 0x0001_7fa0);
        assert!(FOW_PARTICLE_VB_EXPANDED < 0xffff);
    }

    #[cfg(target_pointer_width = "32")]
    mod x86_flush_tests {
        use super::*;

        struct MockCmdStream {
            raw: Vec<u8>,
            draw_buf: Vec<u8>,
            const_buf: Vec<u8>,
        }

        impl MockCmdStream {
            fn new(max_draws: u32, const_cap: u32) -> Self {
                let mut raw = vec![0u8; 0x100];
                let mut draw_buf = vec![0u8; (max_draws as usize) * 0x20];
                let mut const_buf = vec![0u8; const_cap as usize];
                unsafe {
                    *(raw.as_mut_ptr().add(0x08) as *mut u32) = max_draws;
                    *(raw.as_mut_ptr().add(0x0c) as *mut u32) = 0;
                    *(raw.as_mut_ptr().add(0x14) as *mut *mut u8) = draw_buf.as_mut_ptr();
                    *(raw.as_mut_ptr().add(0x24) as *mut *mut u8) = const_buf.as_mut_ptr();
                    *(raw.as_mut_ptr().add(0x34) as *mut u32) = const_cap;
                    *(raw.as_mut_ptr().add(0x40) as *mut u32) = 0;
                }
                Self {
                    raw,
                    draw_buf,
                    const_buf,
                }
            }

            fn ptr(&mut self) -> *mut u8 {
                self.raw.as_mut_ptr()
            }

            fn cur_draws(&self) -> u32 {
                unsafe { *(self.raw.as_ptr().add(0x0c) as *const u32) }
            }

            fn const_used(&self) -> u32 {
                unsafe { *(self.raw.as_ptr().add(0x40) as *const u32) }
            }
        }

        #[test]
        fn flush_fow_mask_emits_85_full_batches_and_resets_cursor() {
            let mut cs = MockCmdStream::new(1024, 0x20_0000);
            let mut shader_obj = [0u32; 4];
            shader_obj[1] = 0xDEAD_BEEF;

            let mut fluid_fow = vec![0u8; 0x1000];
            unsafe {
                *(fluid_fow.as_mut_ptr().add(0x04) as *mut *mut u8) = cs.ptr();
                *(fluid_fow.as_mut_ptr().add(0x924) as *mut *mut u32) = shader_obj.as_mut_ptr();
                *(fluid_fow.as_mut_ptr().add(0x948) as *mut u32) = 0x1111_1111;
                *(fluid_fow.as_mut_ptr().add(0x950) as *mut u32) = 0x2222_2222;
            }

            let mut stack = vec![0u8; 0x20300];
            unsafe {
                let sp = stack.as_mut_ptr();
                *(sp.add(0x14) as *mut i32) = 0x7f8; // 2,040 matrices
                *(sp.add(0x18) as *mut u32) = 2; // pass 2 (unexplored)
                *(sp.add(0x1c) as *mut *mut u8) = sp.add(0x24c + 0x7f8 * 0x40);
                *(sp.add(0x24) as *mut *mut u8) = fluid_fow.as_mut_ptr();
                // Stamp first & last matrix
                *(sp.add(0x24c) as *mut u32) = 0xCAFE_0001;
                *(sp.add(0x24c + 0x7f7 * 0x40) as *mut u32) = 0xCAFE_07F8;

                let rc = turbonet_flush_fow_mask(sp);
                assert_eq!(rc, 0);
                assert_eq!(*(sp.add(0x14) as *const i32), 0);
                assert_eq!(*(sp.add(0x1c) as *const *mut u8), sp.add(0x24c));
                assert_eq!(cs.cur_draws(), 85);
                assert_eq!(cs.const_used(), 85 * (FOW_MASK_CHUNK_BYTES as u32));
                assert_eq!(*(cs.const_buf.as_ptr() as *const u32), 0xCAFE_0001);
                assert_eq!(
                    *(cs.const_buf.as_ptr().add(0x7f7 * 0x40) as *const u32),
                    0xCAFE_07F8
                );
                // Verify draw call #0 uses mesh 0x2222_2222, shader 0xDEAD_BEEF, tech 0
                assert_eq!(*(cs.draw_buf.as_ptr() as *const u32), 0x2222_2222);
                assert_eq!(*(cs.draw_buf.as_ptr().add(0x08) as *const u16), 0);
                assert_eq!(*(cs.draw_buf.as_ptr().add(0x10) as *const u32), 0xDEAD_BEEF);
            }
        }

        #[test]
        fn flush_fow_cull_emits_85_batches_with_tech_3() {
            let mut cs = MockCmdStream::new(1024, 0x20_0000);
            let mut shader_obj = [0u32; 4];
            shader_obj[1] = 0xABCD_1234;

            let mut fluid_fow = vec![0u8; 0x1000];
            unsafe {
                *(fluid_fow.as_mut_ptr().add(0x04) as *mut *mut u8) = cs.ptr();
                *(fluid_fow.as_mut_ptr().add(0x924) as *mut *mut u32) = shader_obj.as_mut_ptr();
                *(fluid_fow.as_mut_ptr().add(0x95c) as *mut u32) = 0x3333_3333;
            }

            let mut stack = vec![0u8; 0x20200];
            unsafe {
                let sp = stack.as_mut_ptr();
                *(sp.add(0x10) as *mut *mut u8) = sp.add(0x1b0 + 0x7f8 * 0x40);
                *(sp.add(0x14) as *mut i32) = 0x7f8;
                *(sp.add(0x18) as *mut *mut u8) = fluid_fow.as_mut_ptr();

                let rc = turbonet_flush_fow_cull(sp);
                assert_eq!(rc, 0);
                assert_eq!(*(sp.add(0x14) as *const i32), 0);
                assert_eq!(*(sp.add(0x10) as *const *mut u8), sp.add(0x1b0));
                assert_eq!(cs.cur_draws(), 85);
                assert_eq!(*(cs.draw_buf.as_ptr() as *const u32), 0x3333_3333);
                assert_eq!(*(cs.draw_buf.as_ptr().add(0x08) as *const u16), 3);
            }
        }

        #[test]
        fn flush_fow_base_writes_exact_0xc50_layout_and_respects_reserve() {
            let mut cs = MockCmdStream::new(1024, 0x20_0000);
            let mut shader_obj = [0u32; 4];
            shader_obj[1] = 0x5555_6666;

            let mut fluid_fow = vec![0u8; 0x1000];
            unsafe {
                *(fluid_fow.as_mut_ptr().add(0x04) as *mut *mut u8) = cs.ptr();
                *(fluid_fow.as_mut_ptr().add(0x928) as *mut *mut u32) = shader_obj.as_mut_ptr();
            }

            let mut stack = vec![0u8; 0x40200];
            let mut ebp_frame = [0u8; 0x20];
            let mut vp_table = vec![0u8; 0x100];
            let uv_scroll = [0.002f32, 0.002f32, -4.0f32, 1.5f32];

            unsafe {
                let sp = stack.as_mut_ptr();
                let bp = ebp_frame.as_mut_ptr();
                *(sp.add(0x18) as *mut i32) = 0x7f8;
                *(sp.add(0x1c) as *mut usize) = 0x40; // viewport #1
                *(sp.add(0x34) as *mut *mut u8) = fluid_fow.as_mut_ptr();
                *(bp.add(0x08) as *mut u32) = 0x7777_8888; // layer mesh
                *(bp.add(0x14) as *mut f32) = 2.0f32; // scroll_speed

                *(sp.add(0x1b0) as *mut u32) = 0x1111_AAAA; // world[0] -> cb + 0x600
                *(sp.add(0x201b0) as *mut u32) = 0x2222_BBBB; // wvp[0]   -> cb + 0x000
                *(vp_table.as_mut_ptr().add(0x40) as *mut u32) = 0x3333_CCCC; // vp[1] -> cb + 0xc00

                let rc = flush_fow_base_impl(sp, bp, vp_table.as_ptr(), uv_scroll.as_ptr());
                assert_eq!(rc, 0);
                assert_eq!(*(sp.add(0x18) as *const i32), 0);
                assert_eq!(cs.cur_draws(), 85);
                assert_eq!(cs.const_used(), 85 * (FOW_BASE_CHUNK_BYTES as u32));

                let cb0 = cs.const_buf.as_ptr();
                assert_eq!(*(cb0 as *const u32), 0x2222_BBBB);
                assert_eq!(*(cb0.add(0x600) as *const u32), 0x1111_AAAA);
                assert_eq!(*(cb0.add(0xc00) as *const u32), 0x3333_CCCC);
                assert!((*(cb0.add(0xc40) as *const f32) - 0.002).abs() < 1e-6);
                assert!((*(cb0.add(0xc48) as *const f32) - (-8.0)).abs() < 1e-6);
                assert!((*(cb0.add(0xc4c) as *const f32) - 3.0).abs() < 1e-6);

                // Now test safety reserve guard: a tiny CommandStream must refuse intermediate flush
                // and preserve count == 0x7f8 so the original tail loop flushes cleanly without overflow.
                let mut tiny_cs = MockCmdStream::new(512, 0x0009_0000);
                *(fluid_fow.as_mut_ptr().add(0x04) as *mut *mut u8) = tiny_cs.ptr();
                *(sp.add(0x18) as *mut i32) = 0x7f8;
                let rc2 = flush_fow_base_impl(sp, bp, vp_table.as_ptr(), uv_scroll.as_ptr());
                assert_eq!(rc2, 1);
                assert_eq!(*(sp.add(0x18) as *const i32), 0x7f8);
                assert_eq!(tiny_cs.cur_draws(), 0);
            }
        }
    }
}
