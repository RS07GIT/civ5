//! Civ5TurboNet LAN-over-Internet Relay Server (`civ5-relay`).
//!
//! Lightweight, zero-dependency-bloat UDP room relay enabling Civ 5's native LAN Multiplayer mode
//! to operate reliably over the Internet without port-forwarding or fragile Steam lobby drops.
//!
//! Features:
//!   - Multi-room isolation with optional room password verification
//!   - Deterministic virtual LAN IP assignment (`10.205.0.1 .. 10.205.253.232`)
//!   - Transparent session resumption: if a player's NAT endpoint changes mid-game, presenting the
//!     same `session_token` reclaims their exact `peer_id` & virtual IP so Civ 5 never sees a disconnect
//!   - LAN broadcast fan-out (`62900..=62999` discovery & lobby beacons) and low-latency unicast routing
//!   - Built-in lightweight HTTP `/status` JSON endpoint for live room/peer/packet observability

use civ5_protocol::{virtual_ip_from_peer_id, PeerInfo, TunnelPacket};
use serde::Serialize;
use std::collections::HashMap;
use std::io::{Read, Write};
use std::net::{Ipv4Addr, SocketAddr, TcpListener, UdpSocket};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

#[derive(Debug, Clone)]
struct PeerState {
    peer_id: u16,
    virtual_ip: Ipv4Addr,
    session_token: u64,
    player_name: String,
    endpoint: SocketAddr,
    last_seen: Instant,
    last_rtt_ms: u32,
    packets_rx: u64,
    packets_tx: u64,
}

#[derive(Debug, Default)]
struct RoomState {
    password_hash: u64,
    next_peer_id: u16,
    peers: HashMap<u16, PeerState>,
    token_to_peer: HashMap<u64, u16>,
}

impl RoomState {
    fn new(password_hash: u64) -> Self {
        Self {
            password_hash,
            next_peer_id: 1,
            peers: HashMap::new(),
            token_to_peer: HashMap::new(),
        }
    }

    fn peer_infos(&self) -> Vec<PeerInfo> {
        let mut list: Vec<PeerInfo> = self
            .peers
            .values()
            .map(|p| PeerInfo {
                peer_id: p.peer_id,
                virtual_ip: p.virtual_ip,
                player_name: p.player_name.clone(),
                last_rtt_ms: p.last_rtt_ms,
            })
            .collect();
        list.sort_by_key(|p| p.peer_id);
        list
    }

    fn allocate_peer_id(&mut self) -> Option<u16> {
        for _ in 0..65000 {
            let candidate = self.next_peer_id;
            self.next_peer_id = if self.next_peer_id >= 65000 {
                1
            } else {
                self.next_peer_id + 1
            };
            if !self.peers.contains_key(&candidate) && virtual_ip_from_peer_id(candidate).is_some()
            {
                return Some(candidate);
            }
        }
        None
    }
}

#[derive(Default)]
struct RelayState {
    rooms: HashMap<String, RoomState>,
    endpoint_to_room: HashMap<SocketAddr, (String, u16)>,
    total_packets_routed: u64,
    total_broadcasts_fanned: u64,
}

#[derive(Serialize)]
struct StatusSnapshot {
    uptime_sec: u64,
    total_packets_routed: u64,
    total_broadcasts_fanned: u64,
    rooms: Vec<RoomStatus>,
}

#[derive(Serialize)]
struct RoomStatus {
    room_code: String,
    password_protected: bool,
    peers: Vec<PeerStatus>,
}

#[derive(Serialize)]
struct PeerStatus {
    peer_id: u16,
    virtual_ip: String,
    player_name: String,
    endpoint: String,
    idle_ms: u64,
    packets_rx: u64,
    packets_tx: u64,
}

pub struct RelayConfig {
    pub bind_addr: String,
    pub status_http_addr: Option<String>,
    pub peer_timeout: Duration,
}

impl Default for RelayConfig {
    fn default() -> Self {
        Self {
            bind_addr: "0.0.0.0:27055".to_string(),
            status_http_addr: Some("127.0.0.1:27056".to_string()),
            peer_timeout: Duration::from_secs(30),
        }
    }
}

fn parse_args() -> RelayConfig {
    let mut cfg = RelayConfig::default();
    let args: Vec<String> = std::env::args().skip(1).collect();
    let mut i = 0;
    while i < args.len() {
        match args[i].as_str() {
            "--bind" | "-b" if i + 1 < args.len() => {
                cfg.bind_addr = args[i + 1].clone();
                i += 2;
            }
            "--status" if i + 1 < args.len() => {
                let v = &args[i + 1];
                cfg.status_http_addr = if v == "none" || v == "off" {
                    None
                } else {
                    Some(v.clone())
                };
                i += 2;
            }
            "--timeout-sec" if i + 1 < args.len() => {
                if let Ok(sec) = args[i + 1].parse::<u64>() {
                    cfg.peer_timeout = Duration::from_secs(sec.max(5));
                }
                i += 2;
            }
            "--help" | "-h" => {
                println!(
                    "civ5-relay — Civ5TurboNet LAN-over-Internet Relay Server\n\n\
                     Usage: civ5-relay [--bind 0.0.0.0:27055] [--status 127.0.0.1:27056|off] [--timeout-sec 30]"
                );
                std::process::exit(0);
            }
            _ => i += 1,
        }
    }
    cfg
}

fn spawn_status_http(addr: String, state: Arc<Mutex<RelayState>>, started: Instant) {
    let _ = std::thread::Builder::new()
        .name("civ5-relay-http".into())
        .spawn(move || {
            let Ok(listener) = TcpListener::bind(&addr) else {
                eprintln!("[relay] Failed to bind status HTTP server on {addr}");
                return;
            };
            println!("[relay] Status HTTP endpoint listening on http://{addr}/status");
            for stream in listener.incoming().flatten() {
                let mut stream = stream;
                let _ = stream.set_read_timeout(Some(Duration::from_millis(500)));
                let mut req = [0u8; 512];
                let _ = stream.read(&mut req);

                let snap = {
                    let guard = state.lock().unwrap();
                    let rooms = guard
                        .rooms
                        .iter()
                        .map(|(code, room)| RoomStatus {
                            room_code: code.clone(),
                            password_protected: room.password_hash != 0,
                            peers: room
                                .peers
                                .values()
                                .map(|p| PeerStatus {
                                    peer_id: p.peer_id,
                                    virtual_ip: p.virtual_ip.to_string(),
                                    player_name: p.player_name.clone(),
                                    endpoint: p.endpoint.to_string(),
                                    idle_ms: p.last_seen.elapsed().as_millis() as u64,
                                    packets_rx: p.packets_rx,
                                    packets_tx: p.packets_tx,
                                })
                                .collect(),
                        })
                        .collect();
                    StatusSnapshot {
                        uptime_sec: started.elapsed().as_secs(),
                        total_packets_routed: guard.total_packets_routed,
                        total_broadcasts_fanned: guard.total_broadcasts_fanned,
                        rooms,
                    }
                };

                let body = serde_json::to_string_pretty(&snap).unwrap_or_else(|_| "{}".into());
                let resp = format!(
                    "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{}",
                    body.len(),
                    body
                );
                let _ = stream.write_all(resp.as_bytes());
            }
        });
}

fn broadcast_peer_list(sock: &UdpSocket, room: &RoomState) {
    let pkt = TunnelPacket::PeerList {
        peers: room.peer_infos(),
    };
    let encoded = pkt.encode();
    for p in room.peers.values() {
        let _ = sock.send_to(&encoded, p.endpoint);
    }
}

fn handle_packet(sock: &UdpSocket, state: &mut RelayState, from: SocketAddr, pkt: TunnelPacket) {
    let now = Instant::now();
    match pkt {
        TunnelPacket::JoinRoom {
            session_token,
            room_code,
            password_hash,
            player_name,
        } => {
            let room = state
                .rooms
                .entry(room_code.clone())
                .or_insert_with(|| RoomState::new(password_hash));

            // Enforce room password if set when room was created
            if room.password_hash != 0 && room.password_hash != password_hash {
                eprintln!("[relay] Rejected JoinRoom for '{room_code}' from {from}: bad password");
                return;
            }

            // Reclaim existing peer_id on session_token match (seamless mid-game NAT roam / reconnect!)
            let (peer_id, virtual_ip, is_new) = if let Some(&existing_id) =
                room.token_to_peer.get(&session_token)
            {
                if let Some(peer) = room.peers.get_mut(&existing_id) {
                    let old_ep = peer.endpoint;
                    peer.endpoint = from;
                    peer.last_seen = now;
                    peer.player_name = player_name.clone();
                    if old_ep != from {
                        state.endpoint_to_room.remove(&old_ep);
                        println!(
                            "[relay] Room '{room_code}': peer {} ({}) roamed {old_ep} -> {from}",
                            existing_id, peer.virtual_ip
                        );
                    }
                    (existing_id, peer.virtual_ip, false)
                } else {
                    return;
                }
            } else {
                let Some(new_id) = room.allocate_peer_id() else {
                    eprintln!("[relay] Room '{room_code}' full!");
                    return;
                };
                let vip = virtual_ip_from_peer_id(new_id).unwrap();
                room.peers.insert(
                    new_id,
                    PeerState {
                        peer_id: new_id,
                        virtual_ip: vip,
                        session_token,
                        player_name: player_name.clone(),
                        endpoint: from,
                        last_seen: now,
                        last_rtt_ms: 0,
                        packets_rx: 0,
                        packets_tx: 0,
                    },
                );
                room.token_to_peer.insert(session_token, new_id);
                println!(
                    "[relay] Room '{room_code}': +peer {new_id} ({vip}) '{player_name}' from {from}"
                );
                (new_id, vip, true)
            };

            state
                .endpoint_to_room
                .insert(from, (room_code.clone(), peer_id));

            let ack = TunnelPacket::JoinAck {
                peer_id,
                virtual_ip,
                peers: room.peer_infos(),
            };
            let _ = sock.send_to(&ack.encode(), from);
            if is_new {
                broadcast_peer_list(sock, room);
            }
        }

        TunnelPacket::Heartbeat {
            peer_id,
            session_token,
            client_timestamp_ms,
            packets_sent,
            packets_dropped,
        } => {
            if let Some((room_code, _)) = state.endpoint_to_room.get(&from).cloned() {
                if let Some(room) = state.rooms.get_mut(&room_code) {
                    if let Some(peer) = room.peers.get_mut(&peer_id) {
                        if peer.session_token == session_token {
                            peer.last_seen = now;
                            peer.endpoint = from;
                            let echo = TunnelPacket::Heartbeat {
                                peer_id,
                                session_token,
                                client_timestamp_ms,
                                packets_sent,
                                packets_dropped,
                            };
                            let _ = sock.send_to(&echo.encode(), from);
                        }
                    }
                }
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
            let Some((room_code, ep_peer_id)) = state.endpoint_to_room.get(&from).cloned() else {
                return;
            };
            if ep_peer_id != src_peer_id {
                return;
            }
            let Some(room) = state.rooms.get_mut(&room_code) else {
                return;
            };
            if let Some(sender) = room.peers.get_mut(&src_peer_id) {
                sender.last_seen = now;
                sender.packets_rx += 1;
            }
            let encoded = TunnelPacket::LanBroadcast {
                src_peer_id,
                src_port,
                dst_port,
                seq,
                flags,
                payload,
            }
            .encode();
            let mut fan = 0u64;
            for peer in room.peers.values_mut() {
                if peer.peer_id != src_peer_id {
                    let _ = sock.send_to(&encoded, peer.endpoint);
                    peer.packets_tx += 1;
                    fan += 1;
                }
            }
            state.total_broadcasts_fanned += 1;
            state.total_packets_routed += fan;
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
            let Some((room_code, ep_peer_id)) = state.endpoint_to_room.get(&from).cloned() else {
                return;
            };
            if ep_peer_id != src_peer_id {
                return;
            }
            let Some(room) = state.rooms.get_mut(&room_code) else {
                return;
            };
            if let Some(sender) = room.peers.get_mut(&src_peer_id) {
                sender.last_seen = now;
                sender.packets_rx += 1;
            }
            if let Some(dst) = room.peers.get_mut(&dst_peer_id) {
                let encoded = TunnelPacket::LanUnicast {
                    src_peer_id,
                    dst_peer_id,
                    src_port,
                    dst_port,
                    seq,
                    flags,
                    payload,
                }
                .encode();
                let _ = sock.send_to(&encoded, dst.endpoint);
                dst.packets_tx += 1;
                state.total_packets_routed += 1;
            }
        }

        TunnelPacket::Ack {
            src_peer_id,
            dst_peer_id,
            ack_seq,
            ack_bits,
        } => {
            let Some((room_code, ep_peer_id)) = state.endpoint_to_room.get(&from).cloned() else {
                return;
            };
            if ep_peer_id != src_peer_id {
                return;
            }
            if let Some(room) = state.rooms.get_mut(&room_code) {
                if let Some(dst) = room.peers.get_mut(&dst_peer_id) {
                    let encoded = TunnelPacket::Ack {
                        src_peer_id,
                        dst_peer_id,
                        ack_seq,
                        ack_bits,
                    }
                    .encode();
                    let _ = sock.send_to(&encoded, dst.endpoint);
                }
            }
        }

        TunnelPacket::LeaveRoom {
            peer_id,
            session_token,
        } => {
            if let Some((room_code, _)) = state.endpoint_to_room.remove(&from) {
                if let Some(room) = state.rooms.get_mut(&room_code) {
                    let matches = room
                        .peers
                        .get(&peer_id)
                        .map(|p| p.session_token == session_token)
                        .unwrap_or(false);
                    if matches {
                        room.peers.remove(&peer_id);
                        room.token_to_peer.remove(&session_token);
                        println!("[relay] Room '{room_code}': -peer {peer_id} left cleanly");
                        broadcast_peer_list(sock, room);
                    }
                    if room.peers.is_empty() {
                        state.rooms.remove(&room_code);
                    }
                }
            }
        }

        _ => {}
    }
}

fn evict_stale_peers(sock: &UdpSocket, state: &mut RelayState, timeout: Duration) {
    let mut empty_rooms = Vec::new();
    for (room_code, room) in state.rooms.iter_mut() {
        let stale: Vec<(u16, u64, SocketAddr)> = room
            .peers
            .values()
            .filter(|p| p.last_seen.elapsed() > timeout)
            .map(|p| (p.peer_id, p.session_token, p.endpoint))
            .collect();
        if !stale.is_empty() {
            for (pid, tok, ep) in stale {
                room.peers.remove(&pid);
                room.token_to_peer.remove(&tok);
                state.endpoint_to_room.remove(&ep);
                println!("[relay] Room '{room_code}': -peer {pid} timed out");
            }
            if room.peers.is_empty() {
                empty_rooms.push(room_code.clone());
            } else {
                broadcast_peer_list(sock, room);
            }
        }
    }
    for code in empty_rooms {
        state.rooms.remove(&code);
    }
}

fn main() {
    let cfg = parse_args();
    let sock = UdpSocket::bind(&cfg.bind_addr)
        .unwrap_or_else(|e| panic!("Failed to bind UDP relay on {}: {e}", cfg.bind_addr));
    let _ = sock.set_read_timeout(Some(Duration::from_millis(200)));

    println!(
        "[relay] Civ5TurboNet LAN-over-Internet Relay listening on UDP {}",
        cfg.bind_addr
    );

    let started = Instant::now();
    let state = Arc::new(Mutex::new(RelayState::default()));

    if let Some(http_addr) = cfg.status_http_addr {
        spawn_status_http(http_addr, Arc::clone(&state), started);
    }

    let mut buf = vec![0u8; 65536];
    let mut last_evict = Instant::now();

    loop {
        if let Ok((n, from)) = sock.recv_from(&mut buf) {
            if let Ok(pkt) = TunnelPacket::decode(&buf[..n]) {
                let mut guard = state.lock().unwrap();
                handle_packet(&sock, &mut guard, from, pkt);
            }
        }
        if last_evict.elapsed() >= Duration::from_secs(2) {
            last_evict = Instant::now();
            let mut guard = state.lock().unwrap();
            evict_stale_peers(&sock, &mut guard, cfg.peer_timeout);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use civ5_protocol::PacketFlags;

    #[test]
    fn end_to_end_room_join_broadcast_unicast_and_roam() {
        let server_sock = UdpSocket::bind("127.0.0.1:0").unwrap();
        let server_addr = server_sock.local_addr().unwrap();
        server_sock
            .set_read_timeout(Some(Duration::from_millis(200)))
            .unwrap();

        let p1 = UdpSocket::bind("127.0.0.1:0").unwrap();
        let p2 = UdpSocket::bind("127.0.0.1:0").unwrap();
        p1.set_read_timeout(Some(Duration::from_millis(500)))
            .unwrap();
        p2.set_read_timeout(Some(Duration::from_millis(500)))
            .unwrap();

        let mut state = RelayState::default();
        let mut buf = [0u8; 4096];

        // Player 1 joins
        p1.send_to(
            &TunnelPacket::JoinRoom {
                session_token: 111,
                room_code: "TEST-ROOM".into(),
                password_hash: 0,
                player_name: "Host".into(),
            }
            .encode(),
            server_addr,
        )
        .unwrap();
        let (n, from) = server_sock.recv_from(&mut buf).unwrap();
        handle_packet(&server_sock, &mut state, from, TunnelPacket::decode(&buf[..n]).unwrap());
        let (n, _) = p1.recv_from(&mut buf).unwrap();
        let ack1 = TunnelPacket::decode(&buf[..n]).unwrap();
        assert!(matches!(ack1, TunnelPacket::JoinAck { peer_id: 1, .. }));

        // Drain PeerList sent to p1
        let _ = p1.recv_from(&mut buf);

        // Player 2 joins
        p2.send_to(
            &TunnelPacket::JoinRoom {
                session_token: 222,
                room_code: "TEST-ROOM".into(),
                password_hash: 0,
                player_name: "Client".into(),
            }
            .encode(),
            server_addr,
        )
        .unwrap();
        let (n, from) = server_sock.recv_from(&mut buf).unwrap();
        handle_packet(&server_sock, &mut state, from, TunnelPacket::decode(&buf[..n]).unwrap());
        let (n, _) = p2.recv_from(&mut buf).unwrap();
        let ack2 = TunnelPacket::decode(&buf[..n]).unwrap();
        assert!(matches!(ack2, TunnelPacket::JoinAck { peer_id: 2, .. }));
        // Drain PeerList notifications
        let _ = p1.recv_from(&mut buf);
        let _ = p2.recv_from(&mut buf);

        // Player 2 broadcasts Civ 5 LAN discovery on port 62900 -> Player 1 receives it
        p2.send_to(
            &TunnelPacket::LanBroadcast {
                src_peer_id: 2,
                src_port: 54321,
                dst_port: 62900,
                seq: 1,
                flags: PacketFlags::DISCOVERY,
                payload: vec![0; 8],
            }
            .encode(),
            server_addr,
        )
        .unwrap();
        let (n, from) = server_sock.recv_from(&mut buf).unwrap();
        handle_packet(&server_sock, &mut state, from, TunnelPacket::decode(&buf[..n]).unwrap());
        let (n, _) = p1.recv_from(&mut buf).unwrap();
        let bcast = TunnelPacket::decode(&buf[..n]).unwrap();
        assert!(matches!(
            bcast,
            TunnelPacket::LanBroadcast {
                src_peer_id: 2,
                dst_port: 62900,
                ..
            }
        ));

        // Player 2 roams to a new UDP socket (simulating ISP IP/NAT port change) with same session_token 222
        let p2_roamed = UdpSocket::bind("127.0.0.1:0").unwrap();
        p2_roamed
            .set_read_timeout(Some(Duration::from_millis(500)))
            .unwrap();
        p2_roamed
            .send_to(
                &TunnelPacket::JoinRoom {
                    session_token: 222,
                    room_code: "TEST-ROOM".into(),
                    password_hash: 0,
                    player_name: "Client".into(),
                }
                .encode(),
                server_addr,
            )
            .unwrap();
        let (n, from) = server_sock.recv_from(&mut buf).unwrap();
        handle_packet(&server_sock, &mut state, from, TunnelPacket::decode(&buf[..n]).unwrap());
        let (n, _) = p2_roamed.recv_from(&mut buf).unwrap();
        let ack_roam = TunnelPacket::decode(&buf[..n]).unwrap();
        // Same peer_id (2) & virtual IP preserved!
        assert!(matches!(ack_roam, TunnelPacket::JoinAck { peer_id: 2, .. }));

        // Player 1 sends unicast to peer 2 -> delivered to p2_roamed!
        p1.send_to(
            &TunnelPacket::LanUnicast {
                src_peer_id: 1,
                dst_peer_id: 2,
                src_port: 62900,
                dst_port: 54321,
                seq: 9,
                flags: PacketFlags::CRITICAL_REDUNDANT,
                payload: b"LOBBY_INFO".to_vec(),
            }
            .encode(),
            server_addr,
        )
        .unwrap();
        let (n, from) = server_sock.recv_from(&mut buf).unwrap();
        handle_packet(&server_sock, &mut state, from, TunnelPacket::decode(&buf[..n]).unwrap());
        let (n, _) = p2_roamed.recv_from(&mut buf).unwrap();
        let uni = TunnelPacket::decode(&buf[..n]).unwrap();
        assert!(matches!(
            uni,
            TunnelPacket::LanUnicast {
                src_peer_id: 1,
                dst_peer_id: 2,
                ..
            }
        ));
    }
}
