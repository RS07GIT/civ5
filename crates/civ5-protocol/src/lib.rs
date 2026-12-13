pub mod config;
pub mod dedup;
pub mod serverless;
#[cfg(windows)]
pub mod serverless_tunnel;
pub mod telemetry;
pub mod virtual_ip;
#[cfg(windows)]
pub mod winhttp_ws;
pub mod wire;

pub use config::{
    HostPresetConfig, TurboNetConfig, DEFAULT_SERVERLESS_ROOM, DEFAULT_SERVERLESS_URL,
    DEFAULT_STUN_SERVERS,
};
pub use dedup::SeqDeduplicator;
pub use serverless::{
    base64_decode, base64_encode, CandidateEndpoint, CandidateKind, ClientMsg, P2pFrame,
    PeerSummary, ServerMsg, WsEndpoint,
};
#[cfg(windows)]
pub use serverless_tunnel::{
    InboundLanPacket, PeerStatusSnapshot, ServerlessStatusSnapshot, ServerlessTunnel,
    ServerlessTunnelConfig,
};
pub use telemetry::{
    CrashReport, GameStateSnapshot, LogEntry, MemorySnapshot, RecoveryManifest, RegisterSnapshot,
    SubsystemTiming, TurnTimingRecord,
};
pub use virtual_ip::{
    is_broadcast_ipv4, is_serverless_virtual_ip, is_virtual_lan_ip, peer_id_from_virtual_ip,
    virtual_ip_from_peer_id, SERVERLESS_SUBNET_PREFIX, VIRTUAL_SUBNET_PREFIX,
};
pub use wire::{PacketFlags, PacketKind, PeerInfo, TunnelPacket, MAGIC, PROTOCOL_VERSION};
