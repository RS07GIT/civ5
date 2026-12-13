//! Thread-safe runtime game state & telemetry snapshot shared across all proxy modules
//! and updated via C ABI bridge exports from `CvGameCore_Expansion2.dll`.

use crate::logger::unix_ms_now;
use civ5_protocol::{GameStateSnapshot, SubsystemTiming, TurboNetConfig};
use std::collections::HashMap;
use std::sync::atomic::{AtomicU64, Ordering};
use std::sync::{Mutex, OnceLock};

static GAME_STATE: OnceLock<Mutex<GameStateSnapshot>> = OnceLock::new();
static LAST_PROGRESS_MS: AtomicU64 = AtomicU64::new(0);
static ACTIVE_CONFIG: OnceLock<TurboNetConfig> = OnceLock::new();
static TURN_SUBSYSTEMS: OnceLock<Mutex<HashMap<String, (u64, u32)>>> = OnceLock::new();

pub fn init_state(cfg: TurboNetConfig) {
    let _ = ACTIVE_CONFIG.set(cfg);
    let _ = GAME_STATE.set(Mutex::new(GameStateSnapshot {
        phase: "Startup".to_string(),
        last_updated_unix_ms: unix_ms_now(),
        ..Default::default()
    }));
    let _ = TURN_SUBSYSTEMS.set(Mutex::new(HashMap::new()));
    LAST_PROGRESS_MS.store(unix_ms_now(), Ordering::Relaxed);
}

pub fn active_config() -> TurboNetConfig {
    ACTIVE_CONFIG.get().cloned().unwrap_or_default()
}

pub fn touch_progress() {
    LAST_PROGRESS_MS.store(unix_ms_now(), Ordering::Relaxed);
}

pub fn ms_since_last_progress() -> u64 {
    let last = LAST_PROGRESS_MS.load(Ordering::Relaxed);
    if last == 0 {
        return 0;
    }
    unix_ms_now().saturating_sub(last)
}

pub fn update_turn_start(
    turn: i32,
    player_id: i32,
    player_name: String,
    num_alive: i32,
    num_units: i32,
    num_cities: i32,
) {
    touch_progress();
    if let Some(m) = TURN_SUBSYSTEMS.get() {
        if let Ok(mut map) = m.lock() {
            map.clear();
        }
    }
    if let Some(m) = GAME_STATE.get() {
        if let Ok(mut s) = m.lock() {
            s.game_turn = turn;
            s.active_player = player_id;
            s.active_player_name = player_name;
            s.phase = "PlayerTurn".to_string();
            s.num_players_alive = num_alive;
            s.num_units = num_units;
            s.num_cities = num_cities;
            s.last_updated_unix_ms = unix_ms_now();
        }
    }
}

pub fn update_turn_end() {
    touch_progress();
    if let Some(m) = GAME_STATE.get() {
        if let Ok(mut s) = m.lock() {
            s.phase = "Idle".to_string();
            s.last_updated_unix_ms = unix_ms_now();
        }
    }
}

pub fn record_subsystem(name: &str, duration_us: u64, calls: u32) {
    touch_progress();
    if let Some(m) = TURN_SUBSYSTEMS.get() {
        if let Ok(mut map) = m.lock() {
            let entry = map.entry(name.to_string()).or_insert((0, 0));
            entry.0 = entry.0.saturating_add(duration_us);
            entry.1 = entry.1.saturating_add(calls);
        }
    }
}

pub fn drain_subsystems() -> Vec<SubsystemTiming> {
    if let Some(m) = TURN_SUBSYSTEMS.get() {
        if let Ok(mut map) = m.lock() {
            let mut out: Vec<SubsystemTiming> = map
                .drain()
                .map(|(name, (duration_us, calls))| SubsystemTiming {
                    name,
                    duration_us,
                    calls,
                })
                .collect();
            out.sort_by(|a, b| b.duration_us.cmp(&a.duration_us));
            return out;
        }
    }
    Vec::new()
}

pub fn update_sync_state(
    turn: i32,
    player_id: i32,
    soren_seed: u32,
    map_seed: u32,
    sync_checksum: u64,
) {
    touch_progress();
    if let Some(m) = GAME_STATE.get() {
        if let Ok(mut s) = m.lock() {
            s.game_turn = turn;
            s.active_player = player_id;
            s.rand_seed_soren = soren_seed;
            s.rand_seed_map = map_seed;
            s.sync_checksum = sync_checksum;
            s.last_updated_unix_ms = unix_ms_now();
        }
    }
}

pub fn update_net_event(event: String) {
    if let Some(m) = GAME_STATE.get() {
        if let Ok(mut s) = m.try_lock() {
            s.last_net_event = event;
            s.last_updated_unix_ms = unix_ms_now();
        }
    }
}

pub fn snapshot_game_state() -> GameStateSnapshot {
    if let Some(m) = GAME_STATE.get() {
        if let Ok(s) = m.try_lock() {
            return s.clone();
        }
    }
    GameStateSnapshot::default()
}
