pub mod config;
pub mod dedup;
pub mod telemetry;
pub mod virtual_ip;
pub mod wire;

pub use config::{HostPresetConfig, TurboNetConfig};
pub use dedup::SeqDeduplicator;
pub use telemetry::{
    CrashReport, GameStateSnapshot, LogEntry, MemorySnapshot, RecoveryManifest, RegisterSnapshot,
    SubsystemTiming, TurnTimingRecord,
};
pub use virtual_ip::{
    is_broadcast_ipv4, is_virtual_lan_ip, peer_id_from_virtual_ip, virtual_ip_from_peer_id,
    VIRTUAL_SUBNET_PREFIX,
};
pub use wire::{PacketFlags, PacketKind, PeerInfo, TunnelPacket, MAGIC, PROTOCOL_VERSION};
