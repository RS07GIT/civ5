//! Extended Camera Zoom-Out & Ultrawide Monitor Support module for `CivilizationV_DX11.exe`.
//!
//! Verified reverse-engineered addresses (`CivilizationV_DX11.exe` v1.0.3.279, ImageBase 0x00400000):
//!   - `0x0055bfeb` (`CvWorldCamera::Reset`): `MOVSS XMM1, [0x009597f4]` -> `MaxZoom` (vanilla 20.5f)
//!   - `0x0055bfd9` (`CvWorldCamera::Reset`): `MOVSS XMM1, [0x0093e220]` -> `MinZoom` (vanilla 11.0f)
//!   - `0x004d63f0` (`GetFarClipPlane`):      `FLD [0x00950038]; RET`   -> Far Clip (vanilla 4000.0f)
//!   - `0x004d6400` (`GetDiagFov`):           `FLD [0x0095003c]; RET`   -> Diag FOV (vanilla 60.0f)
//!   - `0x00589500` (`LeaderheadViewport`):   `COMISS XMM3, XMM4; JBE +0x64` -> 16:9 pillarbox check
//!   - `0x004c69fa`, `0x0079e0bd`, `0x007aa322`, `0x007abd6d`: distance fog density branch (`JZ +10`)
//!   - `0x005adc43` / `0x005adc56`: `FluidFOW` CommandStream constant buffer (1 MB -> 5 MB) & draw calls (8192 -> 16384)
//!   - `0x005b3aae` / `0x005b3abe`: `FOW` secondary CommandStream constant buffer (512 KB -> 2 MB) & draw calls (8192 -> 16384)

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

// Runtime float constants pointed to by patched MOVSS/FLD instructions (stable static addresses).
static mut CUSTOM_MAX_ZOOM: f32 = VANILLA_MAX_ZOOM;
static mut CUSTOM_MIN_ZOOM: f32 = VANILLA_MIN_ZOOM;
static mut CUSTOM_FAR_CLIP: f32 = VANILLA_FAR_CLIP;

// Runtime configuration for the dynamic Hor+ FOV hook at 0x004d6400.
static MAIN_MODULE_BASE: AtomicU32 = AtomicU32::new(CIV5_DX11_IMAGE_BASE as u32);
static HOR_PLUS_ENABLED: AtomicBool = AtomicBool::new(true);
static FOV_SCALE_BITS: AtomicU32 = AtomicU32::new(0x3F80_0000); // 1.0f
static LOGGED_FOV_ONCE: AtomicBool = AtomicBool::new(false);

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
            // 1b. Expand FOW CommandStream Constant Buffer & Draw Call Pools
            // -----------------------------------------------------------------
            // At extended zoom-out (up to 3.0x altitude) and/or ultrawide aspect ratios,
            // `FUN_005ab150` (`FOW Base Layer`, called 3x per frame across multiple horizontal
            // map-wrap viewports) writes `0xC50`-byte shader constant chunks via `FUN_00835e40`
            // (unchecked bump allocator) and overflows FluidFOW's vanilla 1 MB pool (`0x100000`).
            if (ctx.config.camera.enabled && ctx.config.camera.max_zoom_multiplier > 1.05)
                || ctx.config.ultrawide.enabled
            {
                patch_u32_verified(
                    ctx.main_module,
                    0x005a_dc43,
                    &[0x68],
                    0x0010_0000,
                    0x0050_0000,
                    "CAMERA",
                    "FluidFOW CommandStream constant buffer (1 MB -> 5 MB)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005a_dc56,
                    &[0x68],
                    0x0000_2000,
                    0x0000_4000,
                    "CAMERA",
                    "FluidFOW CommandStream draw calls (8192 -> 16384)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_3aae,
                    &[0x68],
                    0x0008_0000,
                    0x0020_0000,
                    "CAMERA",
                    "FOW secondary CommandStream constant buffer (512 KB -> 2 MB)",
                )?;
                patch_u32_verified(
                    ctx.main_module,
                    0x005b_3abe,
                    &[0x68],
                    0x0000_2000,
                    0x0000_4000,
                    "CAMERA",
                    "FOW secondary CommandStream draw calls (8192 -> 16384)",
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
