//! Civ5TurboNet Engine Proxy DLL (`msimg32.dll`, 32-bit x86).
//!
//! Loaded automatically by `CivilizationV_DX11.exe` and `CivilizationV.exe`.
//! (`version.dll` is pre-loaded from SysWOW64 on Windows 10/11 via WINHTTP -> WINTRUST ->
//! `api-ms-win-core-version-l1-1-0.dll` before Civ 5's own `VERSION.dll` import is reached,
//! whereas `msimg32.dll` is imported directly by Civ 5 without prior system pre-loading.)
//! Provides:
//!   - Transparent forwarding of all 5 Windows `msimg32.dll` exports
//!   - Extensible `HookModule` plugin registry (`crash_guard`, `engine_perf`, `lan_tunnel`, ...)
//!   - C ABI Telemetry Bridge (`TurboNet_*`) consumed optionally by our optimized `CvGameCore_Expansion2.dll`

mod iat_hook;
mod logger;
mod mem_patch;
mod modules;
mod msimg32_forward;
mod state;
mod win32;

pub use msimg32_forward::*;

use crate::modules::{ModuleContext, ModuleRegistry};
use crate::win32::{
    current_exe_dir, DisableThreadLibraryCalls, GetModuleHandleW, BOOL, DLL_PROCESS_ATTACH,
    DLL_PROCESS_DETACH, DWORD, HINSTANCE, LPVOID, TRUE,
};
use civ5_protocol::{TurboNetConfig, TurnTimingRecord};
use std::ffi::CStr;
use std::path::PathBuf;
use std::sync::OnceLock;

static REGISTRY: OnceLock<ModuleRegistry> = OnceLock::new();

fn bootstrap() {
    let game_dir = current_exe_dir();
    let cfg_path = game_dir.join("civ5-turbonet.toml");
    let (cfg, parse_err) = TurboNetConfig::load_or_default(&cfg_path);

    if !cfg.general.enabled {
        return;
    }

    let log_dir = {
        let p = PathBuf::from(&cfg.general.log_dir);
        if p.is_absolute() {
            p
        } else {
            game_dir.join(p)
        }
    };

    logger::init_logger(&log_dir, &cfg.general.log_level, cfg.general.structured_jsonl);
    state::init_state(cfg.clone());

    logger::info(
        "CORE",
        &format!(
            "Civ5TurboNet proxy v{} loaded (pid={}, game_dir={})",
            env!("CARGO_PKG_VERSION"),
            std::process::id(),
            game_dir.display()
        ),
    );
    if let Some(err) = parse_err {
        logger::warn("CORE", &err);
    }

    let main_module = unsafe { GetModuleHandleW(std::ptr::null()) };
    let ctx = ModuleContext {
        main_module,
        game_dir,
        log_dir,
        config: cfg,
    };

    let registry = ModuleRegistry::build_default();
    registry.init_all(&ctx);
    let _ = REGISTRY.set(registry);
    logger::flush_logs();
}

#[no_mangle]
pub unsafe extern "system" fn DllMain(
    hinst: HINSTANCE,
    fdw_reason: DWORD,
    _lpv_reserved: LPVOID,
) -> BOOL {
    match fdw_reason {
        DLL_PROCESS_ATTACH => {
            DisableThreadLibraryCalls(hinst);
            // Catch any unexpected panic across FFI boundary so Civ 5 never crashes during bootstrap
            let _ = std::panic::catch_unwind(bootstrap);
        }
        DLL_PROCESS_DETACH => {
            if let Some(reg) = REGISTRY.get() {
                reg.shutdown_all();
            }
            logger::info("CORE", "Civ5TurboNet proxy shutting down cleanly");
            logger::flush_logs();
        }
        _ => {}
    }
    TRUE
}

// ============================================================================
// C ABI Bridge Exports for `CvGameCore_Expansion2.dll`
// ============================================================================

#[no_mangle]
pub extern "C" fn TurboNet_GetApiVersion() -> u32 {
    1
}

#[no_mangle]
pub unsafe extern "C" fn TurboNet_NotifyTurnStart(
    turn: i32,
    player_id: i32,
    is_human: i32,
    player_name: *const i8,
    num_alive: i32,
    num_units: i32,
    num_cities: i32,
) {
    let name = if !player_name.is_null() {
        CStr::from_ptr(player_name).to_string_lossy().into_owned()
    } else {
        format!("Player_{player_id}")
    };
    state::update_turn_start(
        turn,
        player_id,
        name.clone(),
        num_alive,
        num_units,
        num_cities,
    );
    logger::log_event(
        logger::LogLevel::Debug,
        "GAME",
        &format!(
            "Turn {turn} start: player={player_id} ({name}, human={}) alive={num_alive} units={num_units} cities={num_cities}",
            is_human != 0
        ),
        Some(serde_json::json!({
            "event": "turn_start",
            "turn": turn,
            "player_id": player_id,
            "is_human": is_human != 0,
            "player_name": name,
            "num_alive": num_alive,
            "num_units": num_units,
            "num_cities": num_cities
        })),
    );
}

#[no_mangle]
pub extern "C" fn TurboNet_NotifyTurnEnd(
    turn: i32,
    player_id: i32,
    is_human: i32,
    total_us: u64,
) {
    state::update_turn_end();
    let cfg = state::active_config();
    let subsystems = state::drain_subsystems();
    let total_ms = total_us / 1000;
    let is_slow = total_ms >= cfg.performance.slow_turn_warn_ms;

    let record = TurnTimingRecord {
        game_turn: turn,
        player_id,
        is_human: is_human != 0,
        total_us,
        subsystems,
    };

    let level = if is_slow {
        logger::LogLevel::Warn
    } else {
        logger::LogLevel::Info
    };

    if cfg.performance.profile_ai_turns || is_slow {
        let top_sub = record
            .subsystems
            .first()
            .map(|s| format!(" top={}({:.1}ms/{} calls)", s.name, s.duration_us as f64 / 1000.0, s.calls))
            .unwrap_or_default();
        logger::log_event(
            level,
            "PERF",
            &format!(
                "Turn {turn} player {player_id} finished in {:.2}ms{top_sub}",
                total_us as f64 / 1000.0
            ),
            serde_json::to_value(&record).ok(),
        );
    }
}

#[no_mangle]
pub unsafe extern "C" fn TurboNet_RecordSubsystemTiming(
    subsystem: *const i8,
    duration_us: u64,
    calls: u32,
) {
    if subsystem.is_null() {
        return;
    }
    let name = CStr::from_ptr(subsystem).to_string_lossy();
    state::record_subsystem(&name, duration_us, calls);
}

#[no_mangle]
pub extern "C" fn TurboNet_NotifySyncState(
    turn: i32,
    player_id: i32,
    soren_seed: u32,
    map_seed: u32,
    sync_checksum: u64,
) {
    state::update_sync_state(turn, player_id, soren_seed, map_seed, sync_checksum);
    logger::log_event(
        logger::LogLevel::Info,
        "SYNC",
        &format!(
            "Turn {turn} player {player_id} sync: soren=0x{soren_seed:08X} map=0x{map_seed:08X} checksum=0x{sync_checksum:016X}"
        ),
        Some(serde_json::json!({
            "event": "sync_state",
            "turn": turn,
            "player_id": player_id,
            "soren_seed": soren_seed,
            "map_seed": map_seed,
            "sync_checksum": sync_checksum
        })),
    );
}

#[no_mangle]
pub unsafe extern "C" fn TurboNet_LogEvent(subsystem: *const i8, message: *const i8) {
    if subsystem.is_null() || message.is_null() {
        return;
    }
    let sub = CStr::from_ptr(subsystem).to_string_lossy();
    let msg = CStr::from_ptr(message).to_string_lossy();
    logger::info(&sub, &msg);
}

#[no_mangle]
pub extern "C" fn TurboNet_HeartbeatTick() {
    state::touch_progress();
}
