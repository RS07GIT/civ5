use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct LogEntry {
    pub ts_unix_ms: u64,
    pub mono_us: u64,
    pub tid: u32,
    pub level: String,
    pub subsystem: String,
    pub message: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub fields: Option<serde_json::Value>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct GameStateSnapshot {
    pub game_turn: i32,
    pub active_player: i32,
    pub active_player_name: String,
    pub phase: String,
    pub num_players_alive: i32,
    pub num_units: i32,
    pub num_cities: i32,
    pub rand_seed_soren: u32,
    pub rand_seed_map: u32,
    pub sync_checksum: u64,
    pub last_net_event: String,
    pub last_updated_unix_ms: u64,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SubsystemTiming {
    pub name: String,
    pub duration_us: u64,
    pub calls: u32,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct TurnTimingRecord {
    pub game_turn: i32,
    pub player_id: i32,
    pub is_human: bool,
    pub total_us: u64,
    pub subsystems: Vec<SubsystemTiming>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct CrashReport {
    pub timestamp_unix_ms: u64,
    pub process_id: u32,
    pub thread_id: u32,
    pub exception_code: String,
    pub exception_name: String,
    pub exception_address: String,
    pub module_location: String,
    pub registers: RegisterSnapshot,
    pub memory: MemorySnapshot,
    pub stack_trace: Vec<String>,
    pub game_state: GameStateSnapshot,
    pub minidump_path: Option<String>,
    pub recent_logs: Vec<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct RegisterSnapshot {
    pub eax: u32,
    pub ebx: u32,
    pub ecx: u32,
    pub edx: u32,
    pub esi: u32,
    pub edi: u32,
    pub ebp: u32,
    pub esp: u32,
    pub eip: u32,
    pub eflags: u32,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct MemorySnapshot {
    pub virtual_used_mb: u32,
    pub virtual_total_mb: u32,
    pub working_set_mb: u32,
    pub private_commit_mb: u32,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RecoveryManifest {
    pub created_unix_ms: u64,
    pub reason: String,
    pub room_code: String,
    pub relay_addr: String,
    pub player_name: String,
    pub last_game_state: GameStateSnapshot,
    pub latest_autosave: Option<String>,
    pub crash_report_path: Option<String>,
    pub minidump_path: Option<String>,
    pub recovery_instructions: Vec<String>,
}
