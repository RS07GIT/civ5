//! Seamless AWS Lambda Serverless LAN Tunnel Engine (STUN + Direct P2P UDP + Automatic WS Relay).
//!
//! Mirrors `kw-lan-installer`'s architecture:
//!   1. Connects to AWS API Gateway WebSocket + ARM64 Lambda (`wss://...`) using native WinHTTP.
//!   2. Joins the configured `room` and receives a unique virtual LAN IP (`10.250.0.x`).
//!   3. Discovers local LAN + public STUN candidates on its P2P UDP socket and exchanges them
//!      with every peer in the room via Lambda `signal` messages.
//!   4. Simultaneously punches direct P2P UDP (`DIRECT_P2P`) while routing game packets
//!      immediately via AWS WebSocket relay (`WS_RELAY`) so discovery & joining never wait.
//!   5. Upgrades transparently to `DIRECT_P2P` as soon as UDP hole-punch succeeds, and falls
//!      back to `WS_RELAY` automatically if a peer's NAT mapping times out or is symmetric.

#![cfg(windows)]

use crate::dedup::SeqDeduplicator;
use crate::serverless::{
    base64_decode, base64_encode, build_stun_binding_request, gather_candidates,
    parse_stun_binding_response, CandidateEndpoint, CandidateKind, ClientMsg, P2pFrame,
    PeerSummary, ServerMsg,
};
use crate::winhttp_ws::WinHttpWebSocket;
use crate::wire::{fnv1a_64, PacketFlags};
use std::collections::HashMap;
use std::net::{Ipv4Addr, SocketAddr, SocketAddrV4, ToSocketAddrs, UdpSocket};
use std::sync::atomic::{AtomicBool, AtomicU32, AtomicU64, Ordering};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant, SystemTime, UNIX_EPOCH};

const P2P_ACTIVE_TIMEOUT: Duration = Duration::from_secs(8);
const P2P_KEEPALIVE_INTERVAL: Duration = Duration::from_secs(2);
const P2P_REPUNCH_INTERVAL: Duration = Duration::from_millis(1500);
const SIGNAL_REFRESH_INTERVAL: Duration = Duration::from_secs(15);
const WS_PING_INTERVAL: Duration = Duration::from_secs(15);
const STUN_KEEPALIVE_INTERVAL: Duration = Duration::from_secs(25);

#[derive(Debug, Clone)]
pub struct ServerlessTunnelConfig {
    pub server_url: String,
    pub room: String,
    pub secret: Option<String>,
    pub player_name: String,
    pub stun_servers: String,
    pub critical_redundancy: u8,
    pub critical_max_bytes: usize,
    pub discovery_port_start: u16,
    pub discovery_port_end: u16,
    pub net_stats_interval_sec: u64,
}

#[derive(Debug, Clone)]
pub struct InboundLanPacket {
    pub src_ip: Ipv4Addr,
    pub src_port: u16,
    pub dst_port: u16,
    pub payload: Vec<u8>,
    pub is_broadcast: bool,
    pub via_p2p: bool,
}

#[derive(Debug, Clone)]
pub struct PeerStatusSnapshot {
    pub name: String,
    pub virtual_ip: Ipv4Addr,
    pub transport: &'static str,
    pub direct_addr: Option<SocketAddrV4>,
    pub rtt_ms: Option<u32>,
}

#[derive(Debug, Clone)]
pub struct ServerlessStatusSnapshot {
    pub ws_connected: bool,
    pub my_virtual_ip: Option<Ipv4Addr>,
    pub stun_addr: Option<SocketAddrV4>,
    pub ws_rtt_ms: u32,
    pub tx_p2p: u64,
    pub tx_ws: u64,
    pub rx_p2p: u64,
    pub rx_ws: u64,
    pub dedup_drops: u64,
    pub peers: Vec<PeerStatusSnapshot>,
}

#[derive(Debug, Clone)]
struct PeerState {
    peer_id: String,
    virtual_ip: Ipv4Addr,
    name: String,
    candidates: Vec<CandidateEndpoint>,
    remote_punch_token: u64,
    direct_addr: Option<SocketAddrV4>,
    last_p2p_rx: Option<Instant>,
    p2p_rtt_ms: Option<u32>,
    last_signaled: Option<Instant>,
    last_punched: Option<Instant>,
    last_keepalive: Option<Instant>,
    logged_direct: bool,
}

impl PeerState {
    fn is_direct_active(&self, now: Instant) -> bool {
        match (self.direct_addr, self.last_p2p_rx) {
            (Some(_), Some(rx)) => now.duration_since(rx) <= P2P_ACTIVE_TIMEOUT,
            _ => false,
        }
    }
}

struct InnerState {
    my_peer_id: Option<String>,
    my_virtual_ip: Option<Ipv4Addr>,
    stun_addr: Option<SocketAddrV4>,
    local_candidates: Vec<CandidateEndpoint>,
    peers_by_ip: HashMap<Ipv4Addr, PeerState>,
    peer_ip_by_id: HashMap<String, Ipv4Addr>,
    active_ws: Option<Arc<WinHttpWebSocket>>,
}

type InboundCallback = Arc<dyn Fn(InboundLanPacket) + Send + Sync + 'static>;
type LogCallback = Arc<dyn Fn(&str, &str) + Send + Sync + 'static>;

pub struct ServerlessTunnel {
    cfg: ServerlessTunnelConfig,
    my_punch_token: u64,
    p2p_sock: Option<Arc<UdpSocket>>,
    state: Mutex<InnerState>,
    dedup: Mutex<HashMap<(Ipv4Addr, u16), SeqDeduplicator>>,
    next_seq: AtomicU32,
    ping_seq: AtomicU64,
    ws_connected: AtomicBool,
    shutdown: AtomicBool,
    ws_rtt_ms: AtomicU32,
    tx_p2p: AtomicU64,
    tx_ws: AtomicU64,
    rx_p2p: AtomicU64,
    rx_ws: AtomicU64,
    dedup_drops: AtomicU64,
    on_inbound: InboundCallback,
    on_log: LogCallback,
}

fn unix_ms_now() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_millis() as u64)
        .unwrap_or(0)
}

fn disable_udp_connreset_raw(sock: &UdpSocket) {
    use std::os::windows::io::AsRawSocket;
    const SIO_UDP_CONNRESET: u32 = 0x9800_000C;
    #[link(name = "ws2_32")]
    extern "system" {
        fn WSAIoctl(
            s: usize,
            dwIoControlCode: u32,
            lpvInBuffer: *mut std::ffi::c_void,
            cbInBuffer: u32,
            lpvOutBuffer: *mut std::ffi::c_void,
            cbOutBuffer: u32,
            lpcbBytesReturned: *mut u32,
            lpOverlapped: *mut std::ffi::c_void,
            lpCompletionRoutine: *mut std::ffi::c_void,
        ) -> i32;
    }
    unsafe {
        let mut flag: i32 = 0;
        let mut returned: u32 = 0;
        let _ = WSAIoctl(
            sock.as_raw_socket() as usize,
            SIO_UDP_CONNRESET,
            (&mut flag as *mut i32) as *mut std::ffi::c_void,
            std::mem::size_of::<i32>() as u32,
            std::ptr::null_mut(),
            0,
            &mut returned,
            std::ptr::null_mut(),
            std::ptr::null_mut(),
        );
    }
}

impl ServerlessTunnel {
    /// Start the serverless tunnel on background worker threads.
    /// Safe to invoke from outside `DllMain`.
    pub fn start(
        cfg: ServerlessTunnelConfig,
        on_inbound: InboundCallback,
        on_log: LogCallback,
    ) -> Arc<Self> {
        let seed_str = format!(
            "{}:{}:{}:{}",
            unix_ms_now(),
            std::process::id(),
            cfg.room,
            cfg.player_name
        );
        let my_punch_token = fnv1a_64(seed_str.as_bytes()) ^ 0xA5A5_5A5A_C570_0001;

        let p2p_sock = match UdpSocket::bind("0.0.0.0:0") {
            Ok(s) => {
                disable_udp_connreset_raw(&s);
                let _ = s.set_read_timeout(Some(Duration::from_millis(50)));
                let _ = s.set_write_timeout(Some(Duration::from_millis(50)));
                Some(Arc::new(s))
            }
            Err(e) => {
                on_log(
                    "WARN",
                    &format!("Failed to bind P2P UDP socket ({e}); using WS_RELAY only"),
                );
                None
            }
        };

        let tunnel = Arc::new(Self {
            cfg,
            my_punch_token,
            p2p_sock,
            state: Mutex::new(InnerState {
                my_peer_id: None,
                my_virtual_ip: None,
                stun_addr: None,
                local_candidates: Vec::new(),
                peers_by_ip: HashMap::new(),
                peer_ip_by_id: HashMap::new(),
                active_ws: None,
            }),
            dedup: Mutex::new(HashMap::new()),
            next_seq: AtomicU32::new(1),
            ping_seq: AtomicU64::new(1),
            ws_connected: AtomicBool::new(false),
            shutdown: AtomicBool::new(false),
            ws_rtt_ms: AtomicU32::new(0),
            tx_p2p: AtomicU64::new(0),
            tx_ws: AtomicU64::new(0),
            rx_p2p: AtomicU64::new(0),
            rx_ws: AtomicU64::new(0),
            dedup_drops: AtomicU64::new(0),
            on_inbound,
            on_log,
        });

        // Gather local LAN + STUN candidates first, then spawn P2P receiver, WS supervisor, and maintenance loop.
        let t_ws = Arc::clone(&tunnel);
        let _ = std::thread::Builder::new()
            .name("civ5-serverless-ws".into())
            .spawn(move || t_ws.ws_supervisor_loop());

        if tunnel.p2p_sock.is_some() {
            let t_p2p = Arc::clone(&tunnel);
            let _ = std::thread::Builder::new()
                .name("civ5-serverless-p2p".into())
                .spawn(move || t_p2p.p2p_recv_loop());
        }

        let t_maint = Arc::clone(&tunnel);
        let _ = std::thread::Builder::new()
            .name("civ5-serverless-maint".into())
            .spawn(move || t_maint.maintenance_loop());

        tunnel
    }

    pub fn shutdown(&self) {
        self.shutdown.store(true, Ordering::SeqCst);
        if let Ok(mut st) = self.state.lock() {
            if let Some(ws) = st.active_ws.take() {
                ws.close();
            }
        }
    }

    pub fn my_virtual_ip(&self) -> Option<Ipv4Addr> {
        self.state.lock().ok().and_then(|s| s.my_virtual_ip)
    }

    pub fn is_connected(&self) -> bool {
        self.ws_connected.load(Ordering::Relaxed)
    }

    pub fn snapshot(&self) -> ServerlessStatusSnapshot {
        let now = Instant::now();
        let (my_virtual_ip, stun_addr, peers) = if let Ok(st) = self.state.lock() {
            let mut list: Vec<PeerStatusSnapshot> = st
                .peers_by_ip
                .values()
                .map(|p| {
                    let direct = p.is_direct_active(now);
                    PeerStatusSnapshot {
                        name: p.name.clone(),
                        virtual_ip: p.virtual_ip,
                        transport: if direct { "DIRECT_P2P" } else { "WS_RELAY" },
                        direct_addr: if direct { p.direct_addr } else { None },
                        rtt_ms: if direct { p.p2p_rtt_ms } else { None },
                    }
                })
                .collect();
            list.sort_by_key(|p| p.virtual_ip);
            (st.my_virtual_ip, st.stun_addr, list)
        } else {
            (None, None, Vec::new())
        };

        ServerlessStatusSnapshot {
            ws_connected: self.ws_connected.load(Ordering::Relaxed),
            my_virtual_ip,
            stun_addr,
            ws_rtt_ms: self.ws_rtt_ms.load(Ordering::Relaxed),
            tx_p2p: self.tx_p2p.load(Ordering::Relaxed),
            tx_ws: self.tx_ws.load(Ordering::Relaxed),
            rx_p2p: self.rx_p2p.load(Ordering::Relaxed),
            rx_ws: self.rx_ws.load(Ordering::Relaxed),
            dedup_drops: self.dedup_drops.load(Ordering::Relaxed),
            peers,
        }
    }

    fn log(&self, level: &str, msg: &str) {
        (self.on_log)(level, msg);
    }

    fn send_ws_msg(&self, ws: &WinHttpWebSocket, msg: &ClientMsg) -> Result<(), String> {
        let json = serde_json::to_string(msg).map_err(|e| format!("JSON encode error: {e}"))?;
        ws.send_text(&json)
    }

    fn refresh_candidates(&self) {
        let Some(ref sock) = self.p2p_sock else {
            return;
        };
        let (cands, stun) = gather_candidates(sock, &self.cfg.stun_servers, self.my_punch_token);
        if let Ok(mut st) = self.state.lock() {
            st.local_candidates = cands.clone();
            st.stun_addr = stun;
        }
        let stun_str = stun
            .map(|a| a.to_string())
            .unwrap_or_else(|| "none (WS_RELAY fallback ready)".to_string());
        self.log(
            "INFO",
            &format!(
                "Gathered {} P2P UDP candidate(s) (STUN reflexive: {stun_str})",
                cands.len()
            ),
        );
    }

    fn ws_supervisor_loop(self: Arc<Self>) {
        // Gather STUN/LAN candidates once before initial WebSocket handshake so Signal goes out immediately.
        self.refresh_candidates();

        let mut backoff_ms = 1000u64;
        while !self.shutdown.load(Ordering::Relaxed) {
            self.log(
                "INFO",
                &format!(
                    "Connecting to AWS Lambda serverless LAN '{}' (room='{}', player='{}')",
                    self.cfg.server_url, self.cfg.room, self.cfg.player_name
                ),
            );

            match WinHttpWebSocket::connect(&self.cfg.server_url, "Civ5TurboNet/0.2") {
                Ok(ws) => {
                    let ws = Arc::new(ws);
                    if let Ok(mut st) = self.state.lock() {
                        st.active_ws = Some(Arc::clone(&ws));
                    }

                    let hello = ClientMsg::Hello {
                        room: self.cfg.room.clone(),
                        name: self.cfg.player_name.clone(),
                        secret: self.cfg.secret.clone().filter(|s| !s.is_empty()),
                    };

                    if let Err(e) = self.send_ws_msg(&ws, &hello) {
                        self.log("WARN", &format!("Failed sending serverless Hello: {e}"));
                    } else {
                        backoff_ms = 1000;
                        loop {
                            if self.shutdown.load(Ordering::Relaxed) {
                                break;
                            }
                            match ws.recv_text() {
                                Ok(Some(text)) => match serde_json::from_str::<ServerMsg>(&text) {
                                    Ok(msg) => self.handle_server_msg(&ws, msg),
                                    Err(e) => self.log(
                                        "WARN",
                                        &format!("Failed parsing ServerMsg ({e}): {text}"),
                                    ),
                                },
                                Ok(None) => {
                                    self.log("INFO", "AWS Lambda WebSocket closed by server");
                                    break;
                                }
                                Err(e) => {
                                    if !self.shutdown.load(Ordering::Relaxed) {
                                        self.log(
                                            "WARN",
                                            &format!("AWS Lambda WebSocket read error: {e}"),
                                        );
                                    }
                                    break;
                                }
                            }
                        }
                    }

                    self.ws_connected.store(false, Ordering::SeqCst);
                    ws.close();
                    if let Ok(mut st) = self.state.lock() {
                        st.active_ws = None;
                        st.peers_by_ip.clear();
                        st.peer_ip_by_id.clear();
                    }
                }
                Err(e) => {
                    self.log(
                        "WARN",
                        &format!("AWS Lambda WebSocket connect failed: {e}"),
                    );
                }
            }

            if self.shutdown.load(Ordering::Relaxed) {
                break;
            }
            self.log(
                "INFO",
                &format!("Reconnecting to AWS Lambda in {backoff_ms}ms..."),
            );
            let mut slept = 0u64;
            while slept < backoff_ms && !self.shutdown.load(Ordering::Relaxed) {
                std::thread::sleep(Duration::from_millis(100));
                slept += 100;
            }
            backoff_ms = (backoff_ms * 2).min(5000);
        }
    }

    fn send_signal_to_peer(&self, ws: &WinHttpWebSocket, peer_id: &str) {
        let candidates = self
            .state
            .lock()
            .ok()
            .map(|st| st.local_candidates.clone())
            .unwrap_or_default();
        if candidates.is_empty() {
            return;
        }
        let msg = ClientMsg::Signal {
            to: peer_id.to_string(),
            candidates,
            punch_token: self.my_punch_token,
        };
        let _ = self.send_ws_msg(ws, &msg);
    }

    fn punch_candidates(&self, my_ip: Ipv4Addr, remote_token: u64, candidates: &[CandidateEndpoint]) {
        let Some(ref sock) = self.p2p_sock else {
            return;
        };
        let ping = P2pFrame::PunchPing {
            punch_token: remote_token,
            src_virtual_ip: my_ip,
            sent_ms: unix_ms_now(),
        };
        let bytes = ping.encode();
        for cand in candidates {
            let _ = sock.send_to(&bytes, SocketAddr::V4(cand.addr));
        }
    }

    fn handle_server_msg(&self, ws: &WinHttpWebSocket, msg: ServerMsg) {
        match msg {
            ServerMsg::Welcome {
                peer_id,
                virtual_ip,
                peers,
            } => {
                self.ws_connected.store(true, Ordering::SeqCst);
                let mut to_signal = Vec::new();
                if let Ok(mut st) = self.state.lock() {
                    st.my_peer_id = Some(peer_id.clone());
                    st.my_virtual_ip = Some(virtual_ip);
                    st.peers_by_ip.clear();
                    st.peer_ip_by_id.clear();
                    for p in &peers {
                        to_signal.push(p.peer_id.clone());
                        st.peer_ip_by_id.insert(p.peer_id.clone(), p.virtual_ip);
                        st.peers_by_ip.insert(
                            p.virtual_ip,
                            PeerState {
                                peer_id: p.peer_id.clone(),
                                virtual_ip: p.virtual_ip,
                                name: p.name.clone(),
                                candidates: Vec::new(),
                                remote_punch_token: 0,
                                direct_addr: None,
                                last_p2p_rx: None,
                                p2p_rtt_ms: None,
                                last_signaled: Some(Instant::now()),
                                last_punched: None,
                                last_keepalive: None,
                                logged_direct: false,
                            },
                        );
                    }
                }
                let peer_names: Vec<String> = peers
                    .iter()
                    .map(|p| format!("{}({})", p.name, p.virtual_ip))
                    .collect();
                self.log(
                    "INFO",
                    &format!(
                        "Connected to AWS Lambda room '{}' as {} (peer_id={}, existing_peers={}: [{}])",
                        self.cfg.room,
                        virtual_ip,
                        peer_id,
                        peers.len(),
                        peer_names.join(", ")
                    ),
                );
                for pid in to_signal {
                    self.send_signal_to_peer(ws, &pid);
                }
            }
            ServerMsg::PeerJoined { peer } => {
                self.insert_or_update_peer(&peer);
                self.log(
                    "INFO",
                    &format!(
                        "Peer '{}' ({}) joined room '{}' — punching direct P2P UDP (WS_RELAY active immediately)",
                        peer.name, peer.virtual_ip, self.cfg.room
                    ),
                );
                self.send_signal_to_peer(ws, &peer.peer_id);
            }
            ServerMsg::PeerLeft {
                peer_id,
                virtual_ip,
            } => {
                let name = self
                    .state
                    .lock()
                    .ok()
                    .and_then(|mut st| {
                        st.peer_ip_by_id.remove(&peer_id);
                        st.peers_by_ip.remove(&virtual_ip).map(|p| p.name)
                    })
                    .unwrap_or_else(|| "Peer".to_string());
                self.log(
                    "INFO",
                    &format!("Peer '{name}' ({virtual_ip}) left room '{}'", self.cfg.room),
                );
            }
            ServerMsg::Signal {
                from_peer_id,
                from_ip,
                candidates,
                punch_token,
            } => {
                let mut should_reply_signal = false;
                let my_ip = if let Ok(mut st) = self.state.lock() {
                    let my_ip = st.my_virtual_ip;
                    let now = Instant::now();
                    st.peer_ip_by_id.insert(from_peer_id.clone(), from_ip);
                    let entry = st.peers_by_ip.entry(from_ip).or_insert_with(|| PeerState {
                        peer_id: from_peer_id.clone(),
                        virtual_ip: from_ip,
                        name: format!("Peer_{from_ip}"),
                        candidates: Vec::new(),
                        remote_punch_token: 0,
                        direct_addr: None,
                        last_p2p_rx: None,
                        p2p_rtt_ms: None,
                        last_signaled: None,
                        last_punched: None,
                        last_keepalive: None,
                        logged_direct: false,
                    });
                    entry.peer_id = from_peer_id.clone();
                    entry.candidates = candidates.clone();
                    entry.remote_punch_token = punch_token;
                    entry.last_punched = Some(now);
                    if entry
                        .last_signaled
                        .map(|t| now.duration_since(t) >= Duration::from_secs(2))
                        .unwrap_or(true)
                    {
                        entry.last_signaled = Some(now);
                        should_reply_signal = true;
                    }
                    my_ip
                } else {
                    None
                };

                self.log(
                    "INFO",
                    &format!(
                        "Received {} P2P candidate(s) from {from_ip}; starting direct UDP hole punch",
                        candidates.len()
                    ),
                );
                if should_reply_signal {
                    self.send_signal_to_peer(ws, &from_peer_id);
                }
                if let Some(my_ip) = my_ip {
                    self.punch_candidates(my_ip, punch_token, &candidates);
                }
            }
            ServerMsg::Udp {
                from_ip,
                src_port,
                dst_port,
                payload_b64,
                ..
            } => {
                if let Ok(payload) = base64_decode(&payload_b64) {
                    self.rx_ws.fetch_add(1, Ordering::Relaxed);
                    let is_broadcast = dst_port >= self.cfg.discovery_port_start
                        && dst_port <= self.cfg.discovery_port_end;
                    (self.on_inbound)(InboundLanPacket {
                        src_ip: from_ip,
                        src_port,
                        dst_port,
                        payload,
                        is_broadcast,
                        via_p2p: false,
                    });
                } else {
                    self.log("WARN", "Failed decoding base64 WS_RELAY UDP payload");
                }
            }
            ServerMsg::Pong { sent_ms, .. } => {
                let now = unix_ms_now();
                if now >= sent_ms {
                    self.ws_rtt_ms
                        .store((now - sent_ms).min(60_000) as u32, Ordering::Relaxed);
                }
            }
            ServerMsg::Error { message } => {
                self.log("WARN", &format!("AWS Lambda server error: {message}"));
            }
        }
    }

    fn insert_or_update_peer(&self, peer: &PeerSummary) {
        if let Ok(mut st) = self.state.lock() {
            st.peer_ip_by_id
                .insert(peer.peer_id.clone(), peer.virtual_ip);
            st.peers_by_ip
                .entry(peer.virtual_ip)
                .and_modify(|e| {
                    e.peer_id = peer.peer_id.clone();
                    e.name = peer.name.clone();
                })
                .or_insert_with(|| PeerState {
                    peer_id: peer.peer_id.clone(),
                    virtual_ip: peer.virtual_ip,
                    name: peer.name.clone(),
                    candidates: Vec::new(),
                    remote_punch_token: 0,
                    direct_addr: None,
                    last_p2p_rx: None,
                    p2p_rtt_ms: None,
                    last_signaled: Some(Instant::now()),
                    last_punched: None,
                    last_keepalive: None,
                    logged_direct: false,
                });
        }
    }

    fn p2p_recv_loop(self: Arc<Self>) {
        let Some(ref sock) = self.p2p_sock else {
            return;
        };
        let mut stun_tx_id = [0u8; 12];
        stun_tx_id[0..8].copy_from_slice(&self.my_punch_token.to_le_bytes());
        stun_tx_id[8..12].copy_from_slice(b"C5KA");

        let mut buf = vec![0u8; 65536];
        while !self.shutdown.load(Ordering::Relaxed) {
            match sock.recv_from(&mut buf) {
                Ok((n, SocketAddr::V4(from_v4))) if n >= 6 => {
                    if let Ok(frame) = P2pFrame::decode(&buf[..n]) {
                        self.handle_p2p_frame(sock, from_v4, frame);
                    } else if let Some(srflx) = parse_stun_binding_response(&buf[..n], &stun_tx_id) {
                        if let Ok(mut st) = self.state.lock() {
                            if st.stun_addr != Some(srflx) {
                                st.stun_addr = Some(srflx);
                                st.local_candidates
                                    .retain(|c| c.kind != CandidateKind::ServerReflexive);
                                st.local_candidates.push(CandidateEndpoint {
                                    addr: srflx,
                                    kind: CandidateKind::ServerReflexive,
                                });
                            }
                        }
                    }
                }
                _ => {}
            }
        }
    }

    fn handle_p2p_frame(&self, sock: &UdpSocket, from: SocketAddrV4, frame: P2pFrame) {
        let my_ip = self.my_virtual_ip();
        match frame {
            P2pFrame::PunchPing {
                punch_token,
                src_virtual_ip,
                sent_ms,
            } => {
                if punch_token != self.my_punch_token || Some(src_virtual_ip) == my_ip {
                    return;
                }
                let reply_token = self.mark_peer_direct(src_virtual_ip, from, None);
                if let (Some(my_ip), Some(rtok)) = (my_ip, reply_token) {
                    let pong = P2pFrame::PunchPong {
                        punch_token: rtok,
                        src_virtual_ip: my_ip,
                        echoed_ms: sent_ms,
                    };
                    let _ = sock.send_to(&pong.encode(), SocketAddr::V4(from));
                }
            }
            P2pFrame::PunchPong {
                punch_token,
                src_virtual_ip,
                echoed_ms,
            } => {
                if punch_token != self.my_punch_token || Some(src_virtual_ip) == my_ip {
                    return;
                }
                let now_ms = unix_ms_now();
                let rtt = if now_ms >= echoed_ms {
                    Some((now_ms - echoed_ms).min(60_000) as u32)
                } else {
                    None
                };
                self.mark_peer_direct(src_virtual_ip, from, rtt);
            }
            P2pFrame::Keepalive {
                punch_token,
                src_virtual_ip,
                ..
            } => {
                if punch_token != self.my_punch_token || Some(src_virtual_ip) == my_ip {
                    return;
                }
                self.mark_peer_direct(src_virtual_ip, from, None);
            }
            P2pFrame::GameData {
                src_virtual_ip,
                src_port,
                dst_port,
                seq,
                flags,
                payload,
            } => {
                if Some(src_virtual_ip) == my_ip {
                    return;
                }
                if !self.accept_seq(src_virtual_ip, src_port, seq) {
                    return;
                }
                self.mark_peer_direct(src_virtual_ip, from, None);
                self.rx_p2p.fetch_add(1, Ordering::Relaxed);
                let is_broadcast = flags.contains(PacketFlags::DISCOVERY)
                    || (dst_port >= self.cfg.discovery_port_start
                        && dst_port <= self.cfg.discovery_port_end);
                (self.on_inbound)(InboundLanPacket {
                    src_ip: src_virtual_ip,
                    src_port,
                    dst_port,
                    payload,
                    is_broadcast,
                    via_p2p: true,
                });
            }
        }
    }

    fn mark_peer_direct(
        &self,
        peer_ip: Ipv4Addr,
        from: SocketAddrV4,
        rtt_ms: Option<u32>,
    ) -> Option<u64> {
        let mut newly_direct = None;
        let mut remote_token = None;
        if let Ok(mut st) = self.state.lock() {
            if let Some(p) = st.peers_by_ip.get_mut(&peer_ip) {
                p.direct_addr = Some(from);
                p.last_p2p_rx = Some(Instant::now());
                if let Some(r) = rtt_ms {
                    p.p2p_rtt_ms = Some(r);
                }
                remote_token = Some(p.remote_punch_token);
                if !p.logged_direct {
                    p.logged_direct = true;
                    newly_direct = Some((p.name.clone(), p.p2p_rtt_ms));
                }
            }
        }
        if let Some((name, rtt)) = newly_direct {
            let rtt_str = rtt
                .map(|r| format!(" rtt={r}ms"))
                .unwrap_or_default();
            self.log(
                "INFO",
                &format!("DIRECT_P2P UDP tunnel active with '{name}' ({peer_ip}) via {from}{rtt_str}"),
            );
        }
        remote_token
    }

    fn accept_seq(&self, src_ip: Ipv4Addr, src_port: u16, seq: u32) -> bool {
        if let Ok(mut map) = self.dedup.lock() {
            let dedup = map.entry((src_ip, src_port)).or_default();
            if !dedup.accept(seq) {
                self.dedup_drops.fetch_add(1, Ordering::Relaxed);
                return false;
            }
        }
        true
    }

    fn maintenance_loop(self: Arc<Self>) {
        let mut last_ws_ping = Instant::now();
        let mut last_stun_ka = Instant::now();
        let mut last_stats = Instant::now();
        let mut stun_tx_id = [0u8; 12];
        stun_tx_id[0..8].copy_from_slice(&self.my_punch_token.to_le_bytes());
        stun_tx_id[8..12].copy_from_slice(b"C5KA");
        let stun_ka_pkt = build_stun_binding_request(stun_tx_id);

        while !self.shutdown.load(Ordering::Relaxed) {
            std::thread::sleep(Duration::from_millis(500));
            if self.shutdown.load(Ordering::Relaxed) {
                break;
            }
            let now = Instant::now();

            let mut keepalives: Vec<(SocketAddrV4, u64, Ipv4Addr)> = Vec::new();
            let mut repunches: Vec<(Ipv4Addr, u64, Vec<CandidateEndpoint>)> = Vec::new();
            let mut resignals: Vec<String> = Vec::new();
            let mut timed_out_names: Vec<(String, Ipv4Addr)> = Vec::new();
            let mut active_ws: Option<Arc<WinHttpWebSocket>> = None;

            if let Ok(mut st) = self.state.lock() {
                active_ws = st.active_ws.clone();
                if let Some(my_ip) = st.my_virtual_ip {
                    for p in st.peers_by_ip.values_mut() {
                        if p.is_direct_active(now) {
                            if p.last_keepalive
                                .map(|t| now.duration_since(t) >= P2P_KEEPALIVE_INTERVAL)
                                .unwrap_or(true)
                            {
                                p.last_keepalive = Some(now);
                                if let Some(addr) = p.direct_addr {
                                    keepalives.push((addr, p.remote_punch_token, my_ip));
                                }
                            }
                        } else {
                            if p.logged_direct {
                                p.logged_direct = false;
                                timed_out_names.push((p.name.clone(), p.virtual_ip));
                            }
                            if !p.candidates.is_empty()
                                && p.last_punched
                                    .map(|t| now.duration_since(t) >= P2P_REPUNCH_INTERVAL)
                                    .unwrap_or(true)
                            {
                                p.last_punched = Some(now);
                                repunches.push((my_ip, p.remote_punch_token, p.candidates.clone()));
                            }
                            if p.last_signaled
                                .map(|t| now.duration_since(t) >= SIGNAL_REFRESH_INTERVAL)
                                .unwrap_or(true)
                            {
                                p.last_signaled = Some(now);
                                resignals.push(p.peer_id.clone());
                            }
                        }
                    }
                }
            }

            for (name, ip) in timed_out_names {
                self.log(
                    "WARN",
                    &format!("P2P timed out with '{name}' ({ip}); using AWS WS_RELAY fallback & re-punching"),
                );
            }

            if let Some(ref sock) = self.p2p_sock {
                for (addr, rtok, my_ip) in keepalives {
                    let ka = P2pFrame::Keepalive {
                        punch_token: rtok,
                        src_virtual_ip: my_ip,
                        sent_ms: unix_ms_now(),
                    };
                    let _ = sock.send_to(&ka.encode(), SocketAddr::V4(addr));
                }
                for (my_ip, rtok, cands) in repunches {
                    self.punch_candidates(my_ip, rtok, &cands);
                }
                // Keep the router's UDP NAT mapping warm while waiting for peers
                if now.duration_since(last_stun_ka) >= STUN_KEEPALIVE_INTERVAL {
                    last_stun_ka = now;
                    if let Some(first_stun) = self
                        .cfg
                        .stun_servers
                        .split(',')
                        .map(str::trim)
                        .find(|s| !s.is_empty())
                    {
                        if let Ok(addrs) = first_stun.to_socket_addrs() {
                            if let Some(v4) = addrs.into_iter().find(|a| a.is_ipv4()) {
                                let _ = sock.send_to(&stun_ka_pkt, v4);
                            }
                        }
                    }
                }
            }

            if let Some(ref ws) = active_ws {
                for pid in resignals {
                    self.send_signal_to_peer(ws, &pid);
                }
                if now.duration_since(last_ws_ping) >= WS_PING_INTERVAL {
                    last_ws_ping = now;
                    let seq = self.ping_seq.fetch_add(1, Ordering::Relaxed);
                    let _ = self.send_ws_msg(
                        ws,
                        &ClientMsg::Ping {
                            seq,
                            sent_ms: unix_ms_now(),
                        },
                    );
                }
            }

            if self.cfg.net_stats_interval_sec > 0
                && now.duration_since(last_stats).as_secs() >= self.cfg.net_stats_interval_sec
            {
                last_stats = now;
                let snap = self.snapshot();
                let vip = snap
                    .my_virtual_ip
                    .map(|ip| ip.to_string())
                    .unwrap_or_else(|| "connecting".to_string());
                let peer_desc: Vec<String> = snap
                    .peers
                    .iter()
                    .map(|p| format!("{}({}:{})", p.name, p.virtual_ip, p.transport))
                    .collect();
                self.log(
                    "INFO",
                    &format!(
                        "Serverless tunnel stats: ip={vip} ws_ok={} ws_rtt={}ms peers=[{}] tx_p2p={} tx_ws={} rx_p2p={} rx_ws={} dedup_drops={}",
                        snap.ws_connected,
                        snap.ws_rtt_ms,
                        peer_desc.join(", "),
                        snap.tx_p2p,
                        snap.tx_ws,
                        snap.rx_p2p,
                        snap.rx_ws,
                        snap.dedup_drops
                    ),
                );
            }
        }
    }

    /// Send a unicast game UDP datagram to a remote virtual LAN peer (`10.250.0.x`).
    /// Automatically uses `DIRECT_P2P` when punched, falling back seamlessly to `WS_RELAY`.
    pub fn send_unicast(
        &self,
        dst_ip: Ipv4Addr,
        src_port: u16,
        dst_port: u16,
        payload: &[u8],
    ) -> bool {
        let now = Instant::now();
        let (my_ip, direct_addr, active_ws) = match self.state.lock() {
            Ok(st) => {
                let daddr = st
                    .peers_by_ip
                    .get(&dst_ip)
                    .filter(|p| p.is_direct_active(now))
                    .and_then(|p| p.direct_addr);
                (st.my_virtual_ip, daddr, st.active_ws.clone())
            }
            Err(_) => return false,
        };

        let Some(my_ip) = my_ip else {
            return false;
        };

        // Fast-path: Direct P2P UDP (with critical packet redundancy + sliding-window seq)
        if let (Some(sock), Some(addr)) = (&self.p2p_sock, direct_addr) {
            let seq = self.next_seq.fetch_add(1, Ordering::Relaxed);
            let is_critical = payload.len() <= self.cfg.critical_max_bytes;
            let copies = if is_critical {
                self.cfg.critical_redundancy.clamp(1, 4)
            } else {
                1
            };
            let flags = if is_critical && copies > 1 {
                PacketFlags::CRITICAL_REDUNDANT
            } else {
                PacketFlags::NONE
            };
            let frame = P2pFrame::GameData {
                src_virtual_ip: my_ip,
                src_port,
                dst_port,
                seq,
                flags,
                payload: payload.to_vec(),
            };
            let encoded = frame.encode();
            for _ in 0..copies {
                let _ = sock.send_to(&encoded, SocketAddr::V4(addr));
            }
            self.tx_p2p.fetch_add(1, Ordering::Relaxed);
            return true;
        }

        // Automatic fallback: AWS API Gateway WebSocket relay
        if let Some(ws) = active_ws {
            let msg = ClientMsg::Udp {
                to_ip: Some(dst_ip),
                src_port,
                dst_port,
                payload_b64: base64_encode(payload),
            };
            if self.send_ws_msg(&ws, &msg).is_ok() {
                self.tx_ws.fetch_add(1, Ordering::Relaxed);
                return true;
            }
        }
        false
    }

    /// Send a LAN discovery broadcast to every other peer in the room.
    /// Uses `DIRECT_P2P` for punched peers and `WS_RELAY` for peers still punching or behind symmetric NAT.
    pub fn send_broadcast(&self, src_port: u16, dst_port: u16, payload: &[u8]) -> bool {
        let now = Instant::now();
        let (my_ip, direct_targets, ws_targets, active_ws) = match self.state.lock() {
            Ok(st) => {
                let mut direct = Vec::new();
                let mut ws_only = Vec::new();
                for p in st.peers_by_ip.values() {
                    if p.is_direct_active(now) {
                        if let Some(addr) = p.direct_addr {
                            direct.push(addr);
                            continue;
                        }
                    }
                    ws_only.push(p.virtual_ip);
                }
                (st.my_virtual_ip, direct, ws_only, st.active_ws.clone())
            }
            Err(_) => return false,
        };

        let Some(my_ip) = my_ip else {
            return false;
        };

        if direct_targets.is_empty() && ws_targets.is_empty() {
            return false;
        }

        let mut sent_any = false;
        if let Some(ref sock) = self.p2p_sock {
            if !direct_targets.is_empty() {
                let seq = self.next_seq.fetch_add(1, Ordering::Relaxed);
                let frame = P2pFrame::GameData {
                    src_virtual_ip: my_ip,
                    src_port,
                    dst_port,
                    seq,
                    flags: PacketFlags::DISCOVERY,
                    payload: payload.to_vec(),
                };
                let encoded = frame.encode();
                for addr in direct_targets {
                    if sock.send_to(&encoded, SocketAddr::V4(addr)).is_ok() {
                        self.tx_p2p.fetch_add(1, Ordering::Relaxed);
                        sent_any = true;
                    }
                }
            }
        }

        if let Some(ws) = active_ws {
            if !ws_targets.is_empty() {
                let b64 = base64_encode(payload);
                // If ALL peers are on WS_RELAY and there are multiple, let Lambda fan out in one message (`to_ip: None`)
                if !sent_any && ws_targets.len() > 1 {
                    let msg = ClientMsg::Udp {
                        to_ip: None,
                        src_port,
                        dst_port,
                        payload_b64: b64,
                    };
                    if self.send_ws_msg(&ws, &msg).is_ok() {
                        self.tx_ws.fetch_add(1, Ordering::Relaxed);
                        sent_any = true;
                    }
                } else {
                    for target_ip in ws_targets {
                        let msg = ClientMsg::Udp {
                            to_ip: Some(target_ip),
                            src_port,
                            dst_port,
                            payload_b64: b64.clone(),
                        };
                        if self.send_ws_msg(&ws, &msg).is_ok() {
                            self.tx_ws.fetch_add(1, Ordering::Relaxed);
                            sent_any = true;
                        }
                    }
                }
            }
        }
        sent_any
    }
}
