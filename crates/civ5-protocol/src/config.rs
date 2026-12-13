use serde::{Deserialize, Serialize};
use std::path::Path;

/// Live AWS API Gateway WebSocket + ARM64 Rust Lambda endpoint (`eu-west-1`).
/// Zero port forwarding, zero relay exe, direct STUN/UDP P2P with automatic WS relay fallback.
pub const DEFAULT_SERVERLESS_URL: &str =
    "wss://s2wxcyxkv5.execute-api.eu-west-1.amazonaws.com/prod";

/// Default shared Civ 5 room name so two friends work out of the box with zero configuration.
pub const DEFAULT_SERVERLESS_ROOM: &str = "civ5-turbonet-room";

/// Public RFC 5389 STUN servers for direct P2P UDP hole punching.
pub const DEFAULT_STUN_SERVERS: &str = "stun.l.google.com:19302,stun.cloudflare.com:3478";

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
    pub host_preset: HostPresetConfig,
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
    /// Transport mode: "serverless" (AWS Lambda WS signaling + STUN/UDP P2P + automatic WS relay)
    /// or "relay" (legacy standalone `civ5-relay.exe`).
    pub mode: String,
    /// AWS API Gateway WebSocket URL for "serverless" mode (`wss://...`).
    pub server_url: String,
    /// Comma-separated RFC 5389 STUN servers (`host:port`) for direct P2P UDP hole punching.
    pub stun_servers: String,
    /// Legacy UDP relay server address (`host:port`) when `mode = "relay"`.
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

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct HostPresetConfig {
    /// Preset identifier (e.g. "earth2x-43", "custom")
    pub preset_name: String,
    /// When true, MP Game Setup & Staging Room automatically apply this preset on entry
    pub auto_apply: bool,
    /// Number of AI major civ slots to populate (0..=42; 42 + 1 host = 43 Major Civs)
    pub ai_slots: u32,
    /// Extra open human slots to leave empty for friends joining (0..=42; clamped so 1 + open + ai <= 43)
    pub open_human_slots: u32,
    /// Number of City-States (0..=20 with 43-civ DLL)
    pub city_states: u32,
    /// Optional map filename to auto-select (e.g. "Earth_Giant_2x_TurboNet.Civ5Map")
    pub map_file: String,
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
            host_preset: HostPresetConfig::default(),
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

impl Default for HostPresetConfig {
    fn default() -> Self {
        Self {
            preset_name: "earth2x-43".to_string(),
            auto_apply: false,
            ai_slots: 42,
            open_human_slots: 0,
            city_states: 20,
            map_file: "Earth_Giant_2x_TurboNet.Civ5Map".to_string(),
        }
    }
}

impl HostPresetConfig {
    pub const MAX_MAJOR_CIVS: u32 = 43;
    pub const MAX_CITY_STATES: u32 = 20;

    /// Total major civ slots (1 host + open human slots + AI slots), clamped to 2..=43.
    pub fn total_major_slots(&self) -> u32 {
        let total = 1u32
            .saturating_add(self.open_human_slots)
            .saturating_add(self.ai_slots);
        total.clamp(2, Self::MAX_MAJOR_CIVS)
    }

    /// Generate the Lua table file read by Civ 5's MP Setup & Staging Room UI via `include("TurboNetHostPreset")`.
    pub fn to_lua_module(&self) -> String {
        let escaped_name = self.preset_name.replace('\\', "\\\\").replace('"', "\\\"");
        let escaped_map = self.map_file.replace('\\', "\\\\").replace('"', "\\\"");
        let open_slots = self.open_human_slots.min(Self::MAX_MAJOR_CIVS - 1);
        let max_ai = (Self::MAX_MAJOR_CIVS - 1).saturating_sub(open_slots);
        let ai_slots = self.ai_slots.min(max_ai);
        let total_slots = (1 + open_slots + ai_slots).clamp(2, Self::MAX_MAJOR_CIVS);
        let city_states = self.city_states.min(Self::MAX_CITY_STATES);
        format!(
            "-- Auto-generated by Civ5TurboNet (civ5-cli). Do not edit manually.\n\
             TURBONET_HOST_PRESET = {{\n\
             \tpreset_name = \"{escaped_name}\",\n\
             \tauto_apply = {},\n\
             \tai_slots = {ai_slots},\n\
             \topen_human_slots = {open_slots},\n\
             \ttotal_major_slots = {total_slots},\n\
             \tcity_states = {city_states},\n\
             \tmap_file = \"{escaped_map}\",\n\
             }};\n",
            if self.auto_apply { "true" } else { "false" }
        )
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
            enabled: true,
            mode: "serverless".to_string(),
            server_url: DEFAULT_SERVERLESS_URL.to_string(),
            stun_servers: DEFAULT_STUN_SERVERS.to_string(),
            relay_addr: "127.0.0.1:27055".to_string(),
            room_code: DEFAULT_SERVERLESS_ROOM.to_string(),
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

impl MultiplayerConfig {
    /// True if this config still matches the untouched v0.1.x disabled-relay default
    /// and should be transparently upgraded to seamless serverless AWS Lambda mode.
    pub fn is_legacy_v01_default(&self) -> bool {
        !self.enabled
            && self.mode.eq_ignore_ascii_case("relay")
            && self.relay_addr == "127.0.0.1:27055"
            && self.room_code == "CIV5-DEFAULT"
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
        assert!(cfg.multiplayer.enabled);
        assert_eq!(cfg.multiplayer.mode, "serverless");
        assert_eq!(cfg.multiplayer.server_url, DEFAULT_SERVERLESS_URL);
        assert_eq!(cfg.multiplayer.room_code, DEFAULT_SERVERLESS_ROOM);
        assert_eq!(cfg.multiplayer.lan_discovery_port_start, 62900);
        assert_eq!(cfg.multiplayer.lan_discovery_port_end, 62999);
        assert!(cfg.camera.enabled);
        assert!((cfg.camera.max_zoom_multiplier - 3.0).abs() < 1e-4);
        assert!(cfg.ultrawide.enabled);
        assert!(cfg.ultrawide.hor_plus_fov);
        assert!(cfg.ultrawide.ultrawide_leaderheads);
        assert!(cfg.engine_limits.unlock_large_maps);
        assert!(cfg.engine_limits.unlock_43_major_civs);
        assert_eq!(cfg.host_preset.preset_name, "earth2x-43");
        assert!(!cfg.host_preset.auto_apply);
        assert_eq!(cfg.host_preset.ai_slots, 42);
        assert_eq!(cfg.host_preset.city_states, 20);
        assert_eq!(cfg.host_preset.total_major_slots(), 43);
        let lua = cfg.host_preset.to_lua_module();
        assert!(lua.contains("TURBONET_HOST_PRESET"));
        assert!(lua.contains("total_major_slots = 43"));
        assert!(lua.contains("city_states = 20"));
    }

    #[test]
    fn detects_legacy_v01_default_for_migration() {
        let legacy_toml = r#"
[multiplayer]
enabled = false
mode = "relay"
relay_addr = "127.0.0.1:27055"
room_code = "CIV5-DEFAULT"
"#;
        let legacy: TurboNetConfig = toml::from_str(legacy_toml).unwrap();
        assert!(legacy.multiplayer.is_legacy_v01_default());

        let custom_relay_toml = r#"
[multiplayer]
enabled = true
mode = "relay"
relay_addr = "203.0.113.10:27055"
room_code = "MY-VPS"
"#;
        let custom: TurboNetConfig = toml::from_str(custom_relay_toml).unwrap();
        assert!(!custom.multiplayer.is_legacy_v01_default());
    }
}
