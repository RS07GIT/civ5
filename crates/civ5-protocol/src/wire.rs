use serde::{Deserialize, Serialize};
use std::net::Ipv4Addr;

pub const MAGIC: [u8; 4] = *b"C5TN";
pub const PROTOCOL_VERSION: u8 = 1;
pub const MAX_TUNNEL_PAYLOAD: usize = 65000;

#[repr(u8)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum PacketKind {
    JoinRoom = 1,
    JoinAck = 2,
    Heartbeat = 3,
    PeerList = 4,
    LanBroadcast = 5,
    LanUnicast = 6,
    Ack = 7,
    LeaveRoom = 8,
}

impl PacketKind {
    pub fn from_u8(v: u8) -> Option<Self> {
        match v {
            1 => Some(Self::JoinRoom),
            2 => Some(Self::JoinAck),
            3 => Some(Self::Heartbeat),
            4 => Some(Self::PeerList),
            5 => Some(Self::LanBroadcast),
            6 => Some(Self::LanUnicast),
            7 => Some(Self::Ack),
            8 => Some(Self::LeaveRoom),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct PacketFlags(pub u8);

impl PacketFlags {
    pub const NONE: Self = Self(0);
    pub const CRITICAL_REDUNDANT: Self = Self(1 << 0);
    pub const RETRANSMIT: Self = Self(1 << 1);
    pub const DISCOVERY: Self = Self(1 << 2);

    #[inline]
    pub fn contains(self, other: Self) -> bool {
        (self.0 & other.0) == other.0
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct PeerInfo {
    pub peer_id: u16,
    pub virtual_ip: Ipv4Addr,
    pub player_name: String,
    pub last_rtt_ms: u32,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum TunnelPacket {
    JoinRoom {
        session_token: u64,
        room_code: String,
        password_hash: u64,
        player_name: String,
    },
    JoinAck {
        peer_id: u16,
        virtual_ip: Ipv4Addr,
        peers: Vec<PeerInfo>,
    },
    Heartbeat {
        peer_id: u16,
        session_token: u64,
        client_timestamp_ms: u64,
        packets_sent: u32,
        packets_dropped: u32,
    },
    PeerList {
        peers: Vec<PeerInfo>,
    },
    LanBroadcast {
        src_peer_id: u16,
        src_port: u16,
        dst_port: u16,
        seq: u32,
        flags: PacketFlags,
        payload: Vec<u8>,
    },
    LanUnicast {
        src_peer_id: u16,
        dst_peer_id: u16,
        src_port: u16,
        dst_port: u16,
        seq: u32,
        flags: PacketFlags,
        payload: Vec<u8>,
    },
    Ack {
        src_peer_id: u16,
        dst_peer_id: u16,
        ack_seq: u32,
        ack_bits: u32,
    },
    LeaveRoom {
        peer_id: u16,
        session_token: u64,
    },
}

/// Fast, deterministic FNV-1a 64-bit hash (used for room password hashing & checksums).
pub fn fnv1a_64(bytes: &[u8]) -> u64 {
    let mut hash: u64 = 0xcbf29ce484222325;
    for &b in bytes {
        hash ^= b as u64;
        hash = hash.wrapping_mul(0x100000001b3);
    }
    hash
}

fn push_str(buf: &mut Vec<u8>, s: &str) {
    let bytes = s.as_bytes();
    let len = bytes.len().min(255) as u8;
    buf.push(len);
    buf.extend_from_slice(&bytes[..len as usize]);
}

fn read_str(data: &[u8], cursor: &mut usize) -> Result<String, &'static str> {
    if *cursor >= data.len() {
        return Err("truncated string length");
    }
    let len = data[*cursor] as usize;
    *cursor += 1;
    if *cursor + len > data.len() {
        return Err("truncated string bytes");
    }
    let s = String::from_utf8_lossy(&data[*cursor..*cursor + len]).into_owned();
    *cursor += len;
    Ok(s)
}

fn read_u16(data: &[u8], cursor: &mut usize) -> Result<u16, &'static str> {
    if *cursor + 2 > data.len() {
        return Err("truncated u16");
    }
    let v = u16::from_le_bytes([data[*cursor], data[*cursor + 1]]);
    *cursor += 2;
    Ok(v)
}

fn read_u32(data: &[u8], cursor: &mut usize) -> Result<u32, &'static str> {
    if *cursor + 4 > data.len() {
        return Err("truncated u32");
    }
    let v = u32::from_le_bytes([
        data[*cursor],
        data[*cursor + 1],
        data[*cursor + 2],
        data[*cursor + 3],
    ]);
    *cursor += 4;
    Ok(v)
}

fn read_u64(data: &[u8], cursor: &mut usize) -> Result<u64, &'static str> {
    if *cursor + 8 > data.len() {
        return Err("truncated u64");
    }
    let mut arr = [0u8; 8];
    arr.copy_from_slice(&data[*cursor..*cursor + 8]);
    *cursor += 8;
    Ok(u64::from_le_bytes(arr))
}

impl TunnelPacket {
    pub fn encode(&self) -> Vec<u8> {
        let mut buf = Vec::with_capacity(64);
        buf.extend_from_slice(&MAGIC);
        buf.push(PROTOCOL_VERSION);

        match self {
            TunnelPacket::JoinRoom {
                session_token,
                room_code,
                password_hash,
                player_name,
            } => {
                buf.push(PacketKind::JoinRoom as u8);
                buf.extend_from_slice(&session_token.to_le_bytes());
                buf.extend_from_slice(&password_hash.to_le_bytes());
                push_str(&mut buf, room_code);
                push_str(&mut buf, player_name);
            }
            TunnelPacket::JoinAck {
                peer_id,
                virtual_ip,
                peers,
            } => {
                buf.push(PacketKind::JoinAck as u8);
                buf.extend_from_slice(&peer_id.to_le_bytes());
                buf.extend_from_slice(&virtual_ip.octets());
                let count = peers.len().min(255) as u8;
                buf.push(count);
                for p in peers.iter().take(count as usize) {
                    buf.extend_from_slice(&p.peer_id.to_le_bytes());
                    buf.extend_from_slice(&p.virtual_ip.octets());
                    buf.extend_from_slice(&p.last_rtt_ms.to_le_bytes());
                    push_str(&mut buf, &p.player_name);
                }
            }
            TunnelPacket::Heartbeat {
                peer_id,
                session_token,
                client_timestamp_ms,
                packets_sent,
                packets_dropped,
            } => {
                buf.push(PacketKind::Heartbeat as u8);
                buf.extend_from_slice(&peer_id.to_le_bytes());
                buf.extend_from_slice(&session_token.to_le_bytes());
                buf.extend_from_slice(&client_timestamp_ms.to_le_bytes());
                buf.extend_from_slice(&packets_sent.to_le_bytes());
                buf.extend_from_slice(&packets_dropped.to_le_bytes());
            }
            TunnelPacket::PeerList { peers } => {
                buf.push(PacketKind::PeerList as u8);
                let count = peers.len().min(255) as u8;
                buf.push(count);
                for p in peers.iter().take(count as usize) {
                    buf.extend_from_slice(&p.peer_id.to_le_bytes());
                    buf.extend_from_slice(&p.virtual_ip.octets());
                    buf.extend_from_slice(&p.last_rtt_ms.to_le_bytes());
                    push_str(&mut buf, &p.player_name);
                }
            }
            TunnelPacket::LanBroadcast {
                src_peer_id,
                src_port,
                dst_port,
                seq,
                flags,
                payload,
            } => {
                buf.push(PacketKind::LanBroadcast as u8);
                buf.extend_from_slice(&src_peer_id.to_le_bytes());
                buf.extend_from_slice(&src_port.to_le_bytes());
                buf.extend_from_slice(&dst_port.to_le_bytes());
                buf.extend_from_slice(&seq.to_le_bytes());
                buf.push(flags.0);
                let len = payload.len().min(MAX_TUNNEL_PAYLOAD) as u16;
                buf.extend_from_slice(&len.to_le_bytes());
                buf.extend_from_slice(&payload[..len as usize]);
            }
            TunnelPacket::LanUnicast {
                src_peer_id,
                dst_peer_id,
                src_port,
                dst_port,
                seq,
                flags,
                payload,
            } => {
                buf.push(PacketKind::LanUnicast as u8);
                buf.extend_from_slice(&src_peer_id.to_le_bytes());
                buf.extend_from_slice(&dst_peer_id.to_le_bytes());
                buf.extend_from_slice(&src_port.to_le_bytes());
                buf.extend_from_slice(&dst_port.to_le_bytes());
                buf.extend_from_slice(&seq.to_le_bytes());
                buf.push(flags.0);
                let len = payload.len().min(MAX_TUNNEL_PAYLOAD) as u16;
                buf.extend_from_slice(&len.to_le_bytes());
                buf.extend_from_slice(&payload[..len as usize]);
            }
            TunnelPacket::Ack {
                src_peer_id,
                dst_peer_id,
                ack_seq,
                ack_bits,
            } => {
                buf.push(PacketKind::Ack as u8);
                buf.extend_from_slice(&src_peer_id.to_le_bytes());
                buf.extend_from_slice(&dst_peer_id.to_le_bytes());
                buf.extend_from_slice(&ack_seq.to_le_bytes());
                buf.extend_from_slice(&ack_bits.to_le_bytes());
            }
            TunnelPacket::LeaveRoom {
                peer_id,
                session_token,
            } => {
                buf.push(PacketKind::LeaveRoom as u8);
                buf.extend_from_slice(&peer_id.to_le_bytes());
                buf.extend_from_slice(&session_token.to_le_bytes());
            }
        }
        buf
    }

    pub fn decode(data: &[u8]) -> Result<Self, &'static str> {
        if data.len() < 6 {
            return Err("packet too short");
        }
        if data[0..4] != MAGIC {
            return Err("invalid magic");
        }
        if data[4] != PROTOCOL_VERSION {
            return Err("unsupported protocol version");
        }
        let kind = PacketKind::from_u8(data[5]).ok_or("unknown packet kind")?;
        let mut cursor = 6usize;

        match kind {
            PacketKind::JoinRoom => {
                let session_token = read_u64(data, &mut cursor)?;
                let password_hash = read_u64(data, &mut cursor)?;
                let room_code = read_str(data, &mut cursor)?;
                let player_name = read_str(data, &mut cursor)?;
                Ok(TunnelPacket::JoinRoom {
                    session_token,
                    room_code,
                    password_hash,
                    player_name,
                })
            }
            PacketKind::JoinAck => {
                let peer_id = read_u16(data, &mut cursor)?;
                if cursor + 5 > data.len() {
                    return Err("truncated JoinAck");
                }
                let virtual_ip = Ipv4Addr::new(
                    data[cursor],
                    data[cursor + 1],
                    data[cursor + 2],
                    data[cursor + 3],
                );
                cursor += 4;
                let count = data[cursor] as usize;
                cursor += 1;
                let mut peers = Vec::with_capacity(count);
                for _ in 0..count {
                    let pid = read_u16(data, &mut cursor)?;
                    if cursor + 4 > data.len() {
                        return Err("truncated peer ip");
                    }
                    let vip = Ipv4Addr::new(
                        data[cursor],
                        data[cursor + 1],
                        data[cursor + 2],
                        data[cursor + 3],
                    );
                    cursor += 4;
                    let last_rtt_ms = read_u32(data, &mut cursor)?;
                    let player_name = read_str(data, &mut cursor)?;
                    peers.push(PeerInfo {
                        peer_id: pid,
                        virtual_ip: vip,
                        player_name,
                        last_rtt_ms,
                    });
                }
                Ok(TunnelPacket::JoinAck {
                    peer_id,
                    virtual_ip,
                    peers,
                })
            }
            PacketKind::Heartbeat => {
                let peer_id = read_u16(data, &mut cursor)?;
                let session_token = read_u64(data, &mut cursor)?;
                let client_timestamp_ms = read_u64(data, &mut cursor)?;
                let packets_sent = read_u32(data, &mut cursor)?;
                let packets_dropped = read_u32(data, &mut cursor)?;
                Ok(TunnelPacket::Heartbeat {
                    peer_id,
                    session_token,
                    client_timestamp_ms,
                    packets_sent,
                    packets_dropped,
                })
            }
            PacketKind::PeerList => {
                if cursor >= data.len() {
                    return Err("truncated PeerList");
                }
                let count = data[cursor] as usize;
                cursor += 1;
                let mut peers = Vec::with_capacity(count);
                for _ in 0..count {
                    let pid = read_u16(data, &mut cursor)?;
                    if cursor + 4 > data.len() {
                        return Err("truncated peer ip");
                    }
                    let vip = Ipv4Addr::new(
                        data[cursor],
                        data[cursor + 1],
                        data[cursor + 2],
                        data[cursor + 3],
                    );
                    cursor += 4;
                    let last_rtt_ms = read_u32(data, &mut cursor)?;
                    let player_name = read_str(data, &mut cursor)?;
                    peers.push(PeerInfo {
                        peer_id: pid,
                        virtual_ip: vip,
                        player_name,
                        last_rtt_ms,
                    });
                }
                Ok(TunnelPacket::PeerList { peers })
            }
            PacketKind::LanBroadcast => {
                let src_peer_id = read_u16(data, &mut cursor)?;
                let src_port = read_u16(data, &mut cursor)?;
                let dst_port = read_u16(data, &mut cursor)?;
                let seq = read_u32(data, &mut cursor)?;
                if cursor >= data.len() {
                    return Err("truncated flags");
                }
                let flags = PacketFlags(data[cursor]);
                cursor += 1;
                let len = read_u16(data, &mut cursor)? as usize;
                if cursor + len > data.len() {
                    return Err("truncated broadcast payload");
                }
                Ok(TunnelPacket::LanBroadcast {
                    src_peer_id,
                    src_port,
                    dst_port,
                    seq,
                    flags,
                    payload: data[cursor..cursor + len].to_vec(),
                })
            }
            PacketKind::LanUnicast => {
                let src_peer_id = read_u16(data, &mut cursor)?;
                let dst_peer_id = read_u16(data, &mut cursor)?;
                let src_port = read_u16(data, &mut cursor)?;
                let dst_port = read_u16(data, &mut cursor)?;
                let seq = read_u32(data, &mut cursor)?;
                if cursor >= data.len() {
                    return Err("truncated flags");
                }
                let flags = PacketFlags(data[cursor]);
                cursor += 1;
                let len = read_u16(data, &mut cursor)? as usize;
                if cursor + len > data.len() {
                    return Err("truncated unicast payload");
                }
                Ok(TunnelPacket::LanUnicast {
                    src_peer_id,
                    dst_peer_id,
                    src_port,
                    dst_port,
                    seq,
                    flags,
                    payload: data[cursor..cursor + len].to_vec(),
                })
            }
            PacketKind::Ack => {
                let src_peer_id = read_u16(data, &mut cursor)?;
                let dst_peer_id = read_u16(data, &mut cursor)?;
                let ack_seq = read_u32(data, &mut cursor)?;
                let ack_bits = read_u32(data, &mut cursor)?;
                Ok(TunnelPacket::Ack {
                    src_peer_id,
                    dst_peer_id,
                    ack_seq,
                    ack_bits,
                })
            }
            PacketKind::LeaveRoom => {
                let peer_id = read_u16(data, &mut cursor)?;
                let session_token = read_u64(data, &mut cursor)?;
                Ok(TunnelPacket::LeaveRoom {
                    peer_id,
                    session_token,
                })
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn round_trip_all_packet_types() {
        let samples = vec![
            TunnelPacket::JoinRoom {
                session_token: 0xDEAD_BEEF_CAFE_1234,
                room_code: "PANGAEA-8P".into(),
                password_hash: fnv1a_64(b"secret"),
                player_name: "Augustus".into(),
            },
            TunnelPacket::JoinAck {
                peer_id: 2,
                virtual_ip: Ipv4Addr::new(10, 205, 0, 2),
                peers: vec![PeerInfo {
                    peer_id: 1,
                    virtual_ip: Ipv4Addr::new(10, 205, 0, 1),
                    player_name: "Host".into(),
                    last_rtt_ms: 28,
                }],
            },
            TunnelPacket::Heartbeat {
                peer_id: 2,
                session_token: 99,
                client_timestamp_ms: 1234567,
                packets_sent: 500,
                packets_dropped: 1,
            },
            TunnelPacket::LanBroadcast {
                src_peer_id: 1,
                src_port: 62900,
                dst_port: 62900,
                seq: 7,
                flags: PacketFlags::DISCOVERY,
                payload: vec![1, 2, 3, 4, 5, 6, 7, 8],
            },
            TunnelPacket::LanUnicast {
                src_peer_id: 1,
                dst_peer_id: 2,
                src_port: 55100,
                dst_port: 55101,
                seq: 42,
                flags: PacketFlags::CRITICAL_REDUNDANT,
                payload: b"CIV5_SYNC_FRAME".to_vec(),
            },
            TunnelPacket::Ack {
                src_peer_id: 2,
                dst_peer_id: 1,
                ack_seq: 42,
                ack_bits: 0b1011,
            },
            TunnelPacket::LeaveRoom {
                peer_id: 2,
                session_token: 99,
            },
        ];

        for pkt in samples {
            let encoded = pkt.encode();
            let decoded = TunnelPacket::decode(&encoded).expect("must decode");
            assert_eq!(pkt, decoded);
        }
    }
}
