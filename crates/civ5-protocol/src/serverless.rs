//! Serverless AWS API Gateway WebSocket + STUN/UDP Direct P2P Protocol.
//!
//! 100% wire-compatible with the `kw-lan-installer` pure-Rust ARM64 AWS Lambda
//! WebSocket signaling & fallback relay architecture:
//!   - JSON over `wss://` WebSocket (`ClientMsg` / `ServerMsg`, `#[serde(tag = "type", rename_all = "snake_case")]`)
//!   - Virtual LAN subnet assigned by Lambda (`10.250.0.0/16`, e.g. `10.250.0.10`, `10.250.0.11`, ...)
//!   - RFC 5389 STUN Binding discovery (`stun.l.google.com:19302`, `stun.cloudflare.com:3478`)
//!   - Direct P2P UDP hole-punching (`C5P2` binary frames) with automatic `WS_RELAY` fallback

use crate::wire::PacketFlags;
use serde::{Deserialize, Serialize};
use std::net::{Ipv4Addr, SocketAddr, SocketAddrV4, ToSocketAddrs, UdpSocket};
use std::time::{Duration, Instant};

pub const P2P_MAGIC: [u8; 4] = *b"C5P2";
pub const P2P_VERSION: u8 = 1;
pub const MAX_P2P_PAYLOAD: usize = 65000;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum CandidateKind {
    Host,
    ServerReflexive,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct CandidateEndpoint {
    pub addr: SocketAddrV4,
    pub kind: CandidateKind,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct PeerSummary {
    pub peer_id: String,
    pub virtual_ip: Ipv4Addr,
    pub name: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(tag = "type", rename_all = "snake_case")]
pub enum ClientMsg {
    Hello {
        room: String,
        name: String,
        #[serde(skip_serializing_if = "Option::is_none")]
        secret: Option<String>,
    },
    Signal {
        to: String,
        candidates: Vec<CandidateEndpoint>,
        punch_token: u64,
    },
    Udp {
        to_ip: Option<Ipv4Addr>,
        src_port: u16,
        dst_port: u16,
        payload_b64: String,
    },
    Ping {
        seq: u64,
        sent_ms: u64,
    },
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(tag = "type", rename_all = "snake_case")]
pub enum ServerMsg {
    Welcome {
        peer_id: String,
        virtual_ip: Ipv4Addr,
        peers: Vec<PeerSummary>,
    },
    PeerJoined {
        peer: PeerSummary,
    },
    PeerLeft {
        peer_id: String,
        virtual_ip: Ipv4Addr,
    },
    Signal {
        from_peer_id: String,
        from_ip: Ipv4Addr,
        candidates: Vec<CandidateEndpoint>,
        punch_token: u64,
    },
    Udp {
        from_peer_id: String,
        from_ip: Ipv4Addr,
        src_port: u16,
        dst_port: u16,
        payload_b64: String,
    },
    Pong {
        seq: u64,
        sent_ms: u64,
    },
    Error {
        message: String,
    },
}

// ============================================================================
// Direct P2P UDP Hole-Punching & Game Data Framing (`C5P2`)
// ============================================================================

#[repr(u8)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum P2pFrameKind {
    PunchPing = 1,
    PunchPong = 2,
    GameData = 3,
    Keepalive = 4,
}

impl P2pFrameKind {
    pub fn from_u8(v: u8) -> Option<Self> {
        match v {
            1 => Some(Self::PunchPing),
            2 => Some(Self::PunchPong),
            3 => Some(Self::GameData),
            4 => Some(Self::Keepalive),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum P2pFrame {
    PunchPing {
        punch_token: u64,
        src_virtual_ip: Ipv4Addr,
        sent_ms: u64,
    },
    PunchPong {
        punch_token: u64,
        src_virtual_ip: Ipv4Addr,
        echoed_ms: u64,
    },
    GameData {
        src_virtual_ip: Ipv4Addr,
        src_port: u16,
        dst_port: u16,
        seq: u32,
        flags: PacketFlags,
        payload: Vec<u8>,
    },
    Keepalive {
        punch_token: u64,
        src_virtual_ip: Ipv4Addr,
        sent_ms: u64,
    },
}

impl P2pFrame {
    pub fn encode(&self) -> Vec<u8> {
        let mut buf = Vec::with_capacity(64);
        buf.extend_from_slice(&P2P_MAGIC);
        buf.push(P2P_VERSION);
        match self {
            P2pFrame::PunchPing {
                punch_token,
                src_virtual_ip,
                sent_ms,
            } => {
                buf.push(P2pFrameKind::PunchPing as u8);
                buf.extend_from_slice(&punch_token.to_le_bytes());
                buf.extend_from_slice(&src_virtual_ip.octets());
                buf.extend_from_slice(&sent_ms.to_le_bytes());
            }
            P2pFrame::PunchPong {
                punch_token,
                src_virtual_ip,
                echoed_ms,
            } => {
                buf.push(P2pFrameKind::PunchPong as u8);
                buf.extend_from_slice(&punch_token.to_le_bytes());
                buf.extend_from_slice(&src_virtual_ip.octets());
                buf.extend_from_slice(&echoed_ms.to_le_bytes());
            }
            P2pFrame::GameData {
                src_virtual_ip,
                src_port,
                dst_port,
                seq,
                flags,
                payload,
            } => {
                buf.push(P2pFrameKind::GameData as u8);
                buf.extend_from_slice(&src_virtual_ip.octets());
                buf.extend_from_slice(&src_port.to_le_bytes());
                buf.extend_from_slice(&dst_port.to_le_bytes());
                buf.extend_from_slice(&seq.to_le_bytes());
                buf.push(flags.0);
                let len = payload.len().min(MAX_P2P_PAYLOAD) as u16;
                buf.extend_from_slice(&len.to_le_bytes());
                buf.extend_from_slice(&payload[..len as usize]);
            }
            P2pFrame::Keepalive {
                punch_token,
                src_virtual_ip,
                sent_ms,
            } => {
                buf.push(P2pFrameKind::Keepalive as u8);
                buf.extend_from_slice(&punch_token.to_le_bytes());
                buf.extend_from_slice(&src_virtual_ip.octets());
                buf.extend_from_slice(&sent_ms.to_le_bytes());
            }
        }
        buf
    }

    pub fn decode(data: &[u8]) -> Result<Self, &'static str> {
        if data.len() < 6 {
            return Err("p2p frame too short");
        }
        if data[0..4] != P2P_MAGIC {
            return Err("invalid p2p magic");
        }
        if data[4] != P2P_VERSION {
            return Err("unsupported p2p version");
        }
        let kind = P2pFrameKind::from_u8(data[5]).ok_or("unknown p2p frame kind")?;
        match kind {
            P2pFrameKind::PunchPing | P2pFrameKind::PunchPong | P2pFrameKind::Keepalive => {
                if data.len() < 26 {
                    return Err("truncated p2p control frame");
                }
                let punch_token = u64::from_le_bytes(data[6..14].try_into().unwrap());
                let src_virtual_ip = Ipv4Addr::new(data[14], data[15], data[16], data[17]);
                let ts = u64::from_le_bytes(data[18..26].try_into().unwrap());
                Ok(match kind {
                    P2pFrameKind::PunchPing => P2pFrame::PunchPing {
                        punch_token,
                        src_virtual_ip,
                        sent_ms: ts,
                    },
                    P2pFrameKind::PunchPong => P2pFrame::PunchPong {
                        punch_token,
                        src_virtual_ip,
                        echoed_ms: ts,
                    },
                    P2pFrameKind::Keepalive => P2pFrame::Keepalive {
                        punch_token,
                        src_virtual_ip,
                        sent_ms: ts,
                    },
                    _ => unreachable!(),
                })
            }
            P2pFrameKind::GameData => {
                if data.len() < 21 {
                    return Err("truncated p2p data header");
                }
                let src_virtual_ip = Ipv4Addr::new(data[6], data[7], data[8], data[9]);
                let src_port = u16::from_le_bytes([data[10], data[11]]);
                let dst_port = u16::from_le_bytes([data[12], data[13]]);
                let seq = u32::from_le_bytes([data[14], data[15], data[16], data[17]]);
                let flags = PacketFlags(data[18]);
                let len = u16::from_le_bytes([data[19], data[20]]) as usize;
                if 21 + len > data.len() {
                    return Err("truncated p2p data payload");
                }
                Ok(P2pFrame::GameData {
                    src_virtual_ip,
                    src_port,
                    dst_port,
                    seq,
                    flags,
                    payload: data[21..21 + len].to_vec(),
                })
            }
        }
    }
}

// ============================================================================
// WebSocket URL Parser (`ws://` / `wss://`)
// ============================================================================

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct WsEndpoint {
    pub host: String,
    pub port: u16,
    pub path: String,
    pub secure: bool,
}

pub fn parse_ws_url(url: &str) -> Result<WsEndpoint, String> {
    let trimmed = url.trim();
    let (secure, rest) = if let Some(r) = trimmed.strip_prefix("wss://") {
        (true, r)
    } else if let Some(r) = trimmed.strip_prefix("ws://") {
        (false, r)
    } else {
        return Err(format!("Server URL must start with wss:// or ws:// (got '{trimmed}')"));
    };

    let (authority, path) = match rest.find('/') {
        Some(idx) => (&rest[..idx], &rest[idx..]),
        None => (rest, "/"),
    };
    if authority.is_empty() {
        return Err(format!("Missing host in WebSocket URL '{trimmed}'"));
    }

    let (host, port) = match authority.rfind(':') {
        Some(colon) => {
            let h = &authority[..colon];
            let p_str = &authority[colon + 1..];
            let p = p_str
                .parse::<u16>()
                .map_err(|_| format!("Invalid port '{p_str}' in WebSocket URL '{trimmed}'"))?;
            (h.to_string(), p)
        }
        None => (authority.to_string(), if secure { 443 } else { 80 }),
    };

    if host.is_empty() {
        return Err(format!("Empty host in WebSocket URL '{trimmed}'"));
    }

    Ok(WsEndpoint {
        host,
        port,
        path: path.to_string(),
        secure,
    })
}

// ============================================================================
// Zero-Dependency RFC 4648 Base64 Codec
// ============================================================================

const B64_ENCODE: &[u8; 64] =
    b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

pub fn base64_encode(input: &[u8]) -> String {
    let mut out = String::with_capacity(input.len().div_ceil(3) * 4);
    let mut i = 0;
    while i + 3 <= input.len() {
        let n = ((input[i] as u32) << 16) | ((input[i + 1] as u32) << 8) | (input[i + 2] as u32);
        out.push(B64_ENCODE[((n >> 18) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[((n >> 12) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[((n >> 6) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[(n & 0x3F) as usize] as char);
        i += 3;
    }
    let rem = input.len() - i;
    if rem == 1 {
        let n = (input[i] as u32) << 16;
        out.push(B64_ENCODE[((n >> 18) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[((n >> 12) & 0x3F) as usize] as char);
        out.push('=');
        out.push('=');
    } else if rem == 2 {
        let n = ((input[i] as u32) << 16) | ((input[i + 1] as u32) << 8);
        out.push(B64_ENCODE[((n >> 18) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[((n >> 12) & 0x3F) as usize] as char);
        out.push(B64_ENCODE[((n >> 6) & 0x3F) as usize] as char);
        out.push('=');
    }
    out
}

fn b64_val(b: u8) -> Option<u8> {
    match b {
        b'A'..=b'Z' => Some(b - b'A'),
        b'a'..=b'z' => Some(b - b'a' + 26),
        b'0'..=b'9' => Some(b - b'0' + 52),
        b'+' => Some(62),
        b'/' => Some(63),
        _ => None,
    }
}

pub fn base64_decode(input: &str) -> Result<Vec<u8>, &'static str> {
    let bytes: Vec<u8> = input
        .bytes()
        .filter(|b| !b.is_ascii_whitespace())
        .collect();
    if bytes.is_empty() {
        return Ok(Vec::new());
    }
    if bytes.len() % 4 != 0 {
        return Err("invalid base64 length");
    }
    let mut out = Vec::with_capacity((bytes.len() / 4) * 3);
    for chunk in bytes.chunks_exact(4) {
        let a = b64_val(chunk[0]).ok_or("invalid base64 char")?;
        let b = b64_val(chunk[1]).ok_or("invalid base64 char")?;
        out.push((a << 2) | (b >> 4));
        if chunk[2] != b'=' {
            let c = b64_val(chunk[2]).ok_or("invalid base64 char")?;
            out.push((b << 4) | (c >> 2));
            if chunk[3] != b'=' {
                let d = b64_val(chunk[3]).ok_or("invalid base64 char")?;
                out.push((c << 6) | d);
            }
        } else if chunk[3] != b'=' {
            return Err("invalid base64 padding");
        }
    }
    Ok(out)
}

// ============================================================================
// RFC 5389 STUN Binding Request / XOR-MAPPED-ADDRESS Discovery
// ============================================================================

const STUN_BINDING_REQUEST: u16 = 0x0001;
const STUN_BINDING_SUCCESS: u16 = 0x0101;
const STUN_MAGIC_COOKIE: u32 = 0x2112_A442;
const STUN_ATTR_MAPPED_ADDRESS: u16 = 0x0001;
const STUN_ATTR_XOR_MAPPED_ADDRESS: u16 = 0x0020;

pub fn build_stun_binding_request(tx_id: [u8; 12]) -> [u8; 20] {
    let mut req = [0u8; 20];
    req[0..2].copy_from_slice(&STUN_BINDING_REQUEST.to_be_bytes());
    req[2..4].copy_from_slice(&0u16.to_be_bytes()); // message length = 0
    req[4..8].copy_from_slice(&STUN_MAGIC_COOKIE.to_be_bytes());
    req[8..20].copy_from_slice(&tx_id);
    req
}

pub fn parse_stun_binding_response(
    buf: &[u8],
    expected_tx_id: &[u8; 12],
) -> Option<SocketAddrV4> {
    if buf.len() < 20 {
        return None;
    }
    let msg_type = u16::from_be_bytes([buf[0], buf[1]]);
    let msg_len = u16::from_be_bytes([buf[2], buf[3]]) as usize;
    let cookie = u32::from_be_bytes([buf[4], buf[5], buf[6], buf[7]]);
    if msg_type != STUN_BINDING_SUCCESS
        || cookie != STUN_MAGIC_COOKIE
        || &buf[8..20] != expected_tx_id
    {
        return None;
    }
    let end = (20 + msg_len).min(buf.len());
    let mut off = 20usize;
    let mut mapped_fallback = None;

    while off + 4 <= end {
        let attr_type = u16::from_be_bytes([buf[off], buf[off + 1]]);
        let attr_len = u16::from_be_bytes([buf[off + 2], buf[off + 3]]) as usize;
        off += 4;
        if off + attr_len > end {
            break;
        }
        if attr_len >= 8 {
            let family = buf[off + 1];
            if family == 0x01 {
                // IPv4
                let raw_port = u16::from_be_bytes([buf[off + 2], buf[off + 3]]);
                let raw_ip = u32::from_be_bytes([
                    buf[off + 4],
                    buf[off + 5],
                    buf[off + 6],
                    buf[off + 7],
                ]);
                if attr_type == STUN_ATTR_XOR_MAPPED_ADDRESS {
                    let port = raw_port ^ ((STUN_MAGIC_COOKIE >> 16) as u16);
                    let ip = Ipv4Addr::from(raw_ip ^ STUN_MAGIC_COOKIE);
                    return Some(SocketAddrV4::new(ip, port));
                } else if attr_type == STUN_ATTR_MAPPED_ADDRESS {
                    mapped_fallback = Some(SocketAddrV4::new(Ipv4Addr::from(raw_ip), raw_port));
                }
            }
        }
        // STUN attributes are padded to 4-byte boundaries
        let padded = (attr_len + 3) & !3;
        off += padded;
    }
    mapped_fallback
}

/// Probe configured comma-separated STUN servers using the exact P2P UDP socket
/// so the discovered public `ip:port` reflects the real NAT mapping for that socket.
pub fn discover_stun_reflexive_addr(
    sock: &UdpSocket,
    stun_servers_csv: &str,
    seed: u64,
) -> Option<SocketAddrV4> {
    let mut tx_id = [0u8; 12];
    tx_id[0..8].copy_from_slice(&seed.to_le_bytes());
    tx_id[8..12].copy_from_slice(b"C5TN");
    let req = build_stun_binding_request(tx_id);

    let prev_timeout = sock.read_timeout().ok().flatten();
    let _ = sock.set_read_timeout(Some(Duration::from_millis(200)));

    let mut result = None;
    let mut recv_buf = [0u8; 512];

    for server in stun_servers_csv
        .split(',')
        .map(str::trim)
        .filter(|s| !s.is_empty())
    {
        let Ok(addrs) = server.to_socket_addrs() else {
            continue;
        };
        let v4_addrs: Vec<SocketAddr> = addrs.filter(|a| a.is_ipv4()).take(2).collect();
        if v4_addrs.is_empty() {
            continue;
        }
        for addr in &v4_addrs {
            let _ = sock.send_to(&req, addr);
        }
        let deadline = Instant::now() + Duration::from_millis(700);
        while Instant::now() < deadline {
            match sock.recv_from(&mut recv_buf) {
                Ok((n, _)) => {
                    if let Some(reflexive) = parse_stun_binding_response(&recv_buf[..n], &tx_id) {
                        result = Some(reflexive);
                        break;
                    }
                }
                Err(_) => {
                    // Re-send once mid-window in case of UDP drop
                    for addr in &v4_addrs {
                        let _ = sock.send_to(&req, addr);
                    }
                }
            }
        }
        if result.is_some() {
            break;
        }
    }

    let _ = sock.set_read_timeout(prev_timeout);
    result
}

/// Gather local LAN host candidates + optional STUN server-reflexive candidate for `sock`.
pub fn gather_candidates(
    sock: &UdpSocket,
    stun_servers_csv: &str,
    seed: u64,
) -> (Vec<CandidateEndpoint>, Option<SocketAddrV4>) {
    let mut candidates = Vec::new();
    let local_port = sock.local_addr().map(|a| a.port()).unwrap_or(0);

    // Discover primary outbound LAN IPv4 address without sending any packets
    if local_port != 0 {
        let mut seen_ips = Vec::new();
        for probe_target in ["8.8.8.8:80", "1.1.1.1:80"] {
            if let Ok(probe) = UdpSocket::bind("0.0.0.0:0") {
                if probe.connect(probe_target).is_ok() {
                    if let Ok(SocketAddr::V4(v4)) = probe.local_addr() {
                        let ip = *v4.ip();
                        if !ip.is_unspecified() && !ip.is_loopback() && !seen_ips.contains(&ip) {
                            seen_ips.push(ip);
                            candidates.push(CandidateEndpoint {
                                addr: SocketAddrV4::new(ip, local_port),
                                kind: CandidateKind::Host,
                            });
                        }
                    }
                }
            }
        }
    }

    let reflexive = discover_stun_reflexive_addr(sock, stun_servers_csv, seed);
    if let Some(srflx) = reflexive {
        if !candidates.iter().any(|c| c.addr == srflx) {
            candidates.push(CandidateEndpoint {
                addr: srflx,
                kind: CandidateKind::ServerReflexive,
            });
        }
    }

    (candidates, reflexive)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn round_trip_serverless_json_messages() {
        let hello = ClientMsg::Hello {
            room: "civ5-turbonet-room".into(),
            name: "Caesar".into(),
            secret: None,
        };
        let hello_json = serde_json::to_string(&hello).unwrap();
        assert!(hello_json.contains(r#""type":"hello""#));
        assert!(!hello_json.contains("secret"));

        let bcast = ClientMsg::Udp {
            to_ip: None,
            src_port: 51000,
            dst_port: 62900,
            payload_b64: base64_encode(b"REQ\0Fire"),
        };
        let bcast_json = serde_json::to_string(&bcast).unwrap();
        assert!(bcast_json.contains(r#""to_ip":null"#));
        let parsed_bcast: ClientMsg = serde_json::from_str(&bcast_json).unwrap();
        assert_eq!(parsed_bcast, bcast);

        let welcome_raw = r#"{"type":"welcome","peer_id":"abc123==","virtual_ip":"10.250.0.10","peers":[{"peer_id":"def456==","virtual_ip":"10.250.0.11","name":"Friend"}]}"#;
        let welcome: ServerMsg = serde_json::from_str(welcome_raw).unwrap();
        match welcome {
            ServerMsg::Welcome {
                peer_id,
                virtual_ip,
                peers,
            } => {
                assert_eq!(peer_id, "abc123==");
                assert_eq!(virtual_ip, Ipv4Addr::new(10, 250, 0, 10));
                assert_eq!(peers.len(), 1);
                assert_eq!(peers[0].virtual_ip, Ipv4Addr::new(10, 250, 0, 11));
            }
            _ => panic!("expected Welcome"),
        }
    }

    #[test]
    fn round_trip_base64() {
        for sample in [
            b"".as_slice(),
            b"a",
            b"ab",
            b"abc",
            b"REQ\0Fire",
            b"HELLO_CIV5_BROADCAST_1234567890",
        ] {
            let enc = base64_encode(sample);
            let dec = base64_decode(&enc).unwrap();
            assert_eq!(dec, sample);
        }
    }

    #[test]
    fn round_trip_p2p_frames() {
        let frames = vec![
            P2pFrame::PunchPing {
                punch_token: 0x1122_3344_5566_7788,
                src_virtual_ip: Ipv4Addr::new(10, 250, 0, 10),
                sent_ms: 999999,
            },
            P2pFrame::PunchPong {
                punch_token: 0xAABB_CCDD_EEFF_0011,
                src_virtual_ip: Ipv4Addr::new(10, 250, 0, 11),
                echoed_ms: 999999,
            },
            P2pFrame::GameData {
                src_virtual_ip: Ipv4Addr::new(10, 250, 0, 10),
                src_port: 62056,
                dst_port: 62056,
                seq: 42,
                flags: PacketFlags::CRITICAL_REDUNDANT,
                payload: b"CIV5_TURN_SYNC".to_vec(),
            },
            P2pFrame::Keepalive {
                punch_token: 77,
                src_virtual_ip: Ipv4Addr::new(10, 250, 0, 11),
                sent_ms: 12345,
            },
        ];
        for f in frames {
            let enc = f.encode();
            let dec = P2pFrame::decode(&enc).unwrap();
            assert_eq!(dec, f);
        }
    }

    #[test]
    fn stun_xor_mapped_address_parses() {
        let tx_id = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12];
        let ip = Ipv4Addr::new(203, 0, 113, 42);
        let port = 54321u16;
        let xport = port ^ ((STUN_MAGIC_COOKIE >> 16) as u16);
        let xip = u32::from(ip) ^ STUN_MAGIC_COOKIE;

        let mut resp = Vec::new();
        resp.extend_from_slice(&STUN_BINDING_SUCCESS.to_be_bytes());
        resp.extend_from_slice(&12u16.to_be_bytes()); // attr header (4) + body (8)
        resp.extend_from_slice(&STUN_MAGIC_COOKIE.to_be_bytes());
        resp.extend_from_slice(&tx_id);
        // XOR-MAPPED-ADDRESS attr
        resp.extend_from_slice(&STUN_ATTR_XOR_MAPPED_ADDRESS.to_be_bytes());
        resp.extend_from_slice(&8u16.to_be_bytes());
        resp.push(0);
        resp.push(0x01); // IPv4
        resp.extend_from_slice(&xport.to_be_bytes());
        resp.extend_from_slice(&xip.to_be_bytes());

        let parsed = parse_stun_binding_response(&resp, &tx_id).unwrap();
        assert_eq!(parsed, SocketAddrV4::new(ip, port));
    }

    #[test]
    fn parses_ws_urls() {
        let ep = parse_ws_url("wss://s2wxcyxkv5.execute-api.eu-west-1.amazonaws.com/prod").unwrap();
        assert_eq!(ep.host, "s2wxcyxkv5.execute-api.eu-west-1.amazonaws.com");
        assert_eq!(ep.port, 443);
        assert_eq!(ep.path, "/prod");
        assert!(ep.secure);

        let local = parse_ws_url("ws://127.0.0.1:8080/ws").unwrap();
        assert_eq!(local.host, "127.0.0.1");
        assert_eq!(local.port, 8080);
        assert_eq!(local.path, "/ws");
        assert!(!local.secure);
    }
}
