use serde::{Deserialize, Serialize};
use std::path::Path;

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct TurboNetConfig {
    pub general: GeneralConfig,
    pub crash_guard: CrashGuardConfig,
    pub performance: PerformanceConfig,
    pub multiplayer: MultiplayerConfig,
    pub camera: CameraConfig,
    pub ultrawide: UltrawideConfig,
    pub engine_limits: EngineLimitsConfig,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct GeneralConfig {
    pub enabled: bool,
    pub log_dir: String,
    pub log_level: String,
    pub structured_jsonl: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct CrashGuardConfig {
    pub enabled: bool,
    pub write_minidump: bool,
    pub rich_minidump: bool,
    pub write_crash_report: bool,
    pub stall_watchdog_ms: u64,
    pub write_recovery_manifest: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct PerformanceConfig {
    pub enabled: bool,
    pub high_res_timer: bool,
    pub enable_lfh: bool,
    pub memory_warn_mb: u32,
    pub profile_ai_turns: bool,
    pub slow_turn_warn_ms: u64,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct MultiplayerConfig {
    pub enabled: bool,
    pub mode: String,
    pub relay_addr: String,
    pub room_code: String,
    pub room_password: String,
    pub player_name: String,
    pub fix_udp_connreset: bool,
    pub critical_packet_redundancy: u8,
    pub critical_packet_max_bytes: usize,
    pub heartbeat_interval_ms: u64,
    pub reconnect_grace_ms: u64,
    pub net_stats_interval_sec: u64,
    pub lan_discovery_port_start: u16,
    pub lan_discovery_port_end: u16,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct CameraConfig {
    pub enabled: bool,
    /// Multiplier for maximum camera zoom-out altitude (1.0 = vanilla 20.5, 3.0 = 3x altitude)
    pub max_zoom_multiplier: f32,
    /// Minimum zoom-in level (vanilla default = 11.0; lower allows closer zoom-in)
    pub min_zoom_level: f32,
    /// Multiplier for far clip plane distance (vanilla = 4000.0; 4.0 = 16000.0)
    pub far_clip_multiplier: f32,
    /// Disable distance horizon fog washout so zoomed-out continents render crisply
    pub disable_horizon_fog: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct UltrawideConfig {
    pub enabled: bool,
    /// Fix Civ 5's Vert- camera cropping on >16:9 displays by computing exact Hor+ diagonal FOV
    pub hor_plus_fov: bool,
    /// Optional vertical FOV multiplier (1.0 = preserve exact 16:9 vertical view)
    pub fov_scale: f32,
    /// Remove 16:9 black pillarbox bars on Diplomacy leaderhead screens for 21:9 / 32:9 displays
    pub ultrawide_leaderheads: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct EngineLimitsConfig {
    pub enabled: bool,
    /// Patch CivilizationV_DX11.exe's 200x200 inline HexGrid strides (200 -> 256x156) for 2x Giant Earth
    pub unlock_large_maps: bool,
    /// Patch CivilizationV_DX11.exe's 22-major-civ loops (0x16 -> 0x2b = 43) to match GameCore DLL
    pub unlock_43_major_civs: bool,
}

impl Default for TurboNetConfig {
    fn default() -> Self {
        Self {
            general: GeneralConfig::default(),
            crash_guard: CrashGuardConfig::default(),
            performance: PerformanceConfig::default(),
            multiplayer: MultiplayerConfig::default(),
            camera: CameraConfig::default(),
            ultrawide: UltrawideConfig::default(),
            engine_limits: EngineLimitsConfig::default(),
        }
    }
}

impl Default for CameraConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            max_zoom_multiplier: 3.0,
            min_zoom_level: 11.0,
            far_clip_multiplier: 4.0,
            disable_horizon_fog: true,
        }
    }
}

impl Default for UltrawideConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            hor_plus_fov: true,
            fov_scale: 1.0,
            ultrawide_leaderheads: true,
        }
    }
}

impl Default for EngineLimitsConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            unlock_large_maps: true,
            unlock_43_major_civs: true,
        }
    }
}

impl Default for GeneralConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            log_dir: "Civ5TurboNetLogs".to_string(),
            log_level: "info".to_string(),
            structured_jsonl: true,
        }
    }
}

impl Default for CrashGuardConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            write_minidump: true,
            rich_minidump: true,
            write_crash_report: true,
            stall_watchdog_ms: 5000,
            write_recovery_manifest: true,
        }
    }
}

impl Default for PerformanceConfig {
    fn default() -> Self {
        Self {
            enabled: true,
            high_res_timer: true,
            enable_lfh: true,
            memory_warn_mb: 3100,
            profile_ai_turns: true,
            slow_turn_warn_ms: 750,
        }
    }
}

impl Default for MultiplayerConfig {
    fn default() -> Self {
        Self {
            enabled: false,
            mode: "relay".to_string(),
            relay_addr: "127.0.0.1:27055".to_string(),
            room_code: "CIV5-DEFAULT".to_string(),
            room_password: String::new(),
            player_name: "Player".to_string(),
            fix_udp_connreset: true,
            critical_packet_redundancy: 2,
            critical_packet_max_bytes: 256,
            heartbeat_interval_ms: 1000,
            reconnect_grace_ms: 15000,
            net_stats_interval_sec: 10,
            lan_discovery_port_start: 62900,
            lan_discovery_port_end: 62999,
        }
    }
}

impl TurboNetConfig {
    pub fn load_or_default(path: &Path) -> (Self, Option<String>) {
        match std::fs::read_to_string(path) {
            Ok(raw) => match toml::from_str::<TurboNetConfig>(&raw) {
                Ok(cfg) => (cfg, None),
                Err(e) => (
                    Self::default(),
                    Some(format!("Failed to parse {}: {}", path.display(), e)),
                ),
            },
            Err(_) => (Self::default(), None),
        }
    }

    pub fn save(&self, path: &Path) -> Result<(), String> {
        let serialized =
            toml::to_string_pretty(self).map_err(|e| format!("TOML serialize error: {e}"))?;
        std::fs::write(path, serialized)
            .map_err(|e| format!("Failed writing {}: {e}", path.display()))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parses_example_toml() {
        let raw = include_str!("../../../civ5-turbonet.example.toml");
        let cfg: TurboNetConfig = toml::from_str(raw).expect("example toml must parse cleanly");
        assert!(cfg.general.enabled);
        assert!(cfg.crash_guard.write_minidump);
        assert_eq!(cfg.multiplayer.lan_discovery_port_start, 62900);
        assert_eq!(cfg.multiplayer.lan_discovery_port_end, 62999);
        assert!(cfg.camera.enabled);
        assert!((cfg.camera.max_zoom_multiplier - 3.0).abs() < 1e-4);
        assert!(cfg.ultrawide.enabled);
        assert!(cfg.ultrawide.hor_plus_fov);
        assert!(cfg.ultrawide.ultrawide_leaderheads);
        assert!(cfg.engine_limits.unlock_large_maps);
        assert!(cfg.engine_limits.unlock_43_major_civs);
    }
}
