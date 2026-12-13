//! Robust LAN-over-Internet Multiplayer Tunnel (C&C / CnCNet style).
//!
//! Civ 5 runs in its native local LAN Multiplayer mode (verified via decompilation of
//! `CivilizationV_DX11.exe` at `0x432b50`–`0x43ed12`):
//!   - Host binds UDP listener in `62900..=62999` (`FUN_004334c0`)
//!   - Client broadcasts discovery probes to `255.255.255.255:62900..=62999` (`FUN_00433610`)
//!   - Game traffic uses non-blocking UDP `WSASendTo` (`0x43ea40`) & `WSARecvFrom` (`0x43eae0`)
//!
//! This module intercepts Civ 5's `WS2_32.dll` IAT calls to:
//!   1. Permanently fix the Windows `SIO_UDP_CONNRESET` (10054) 5-second stall & peer-drop bug (`0x43eae0`)
//!   2. Tunnel LAN discovery broadcasts + virtual subnet (`10.205.0.0/16`) peer packets over Internet via `civ5-relay`
//!   3. Apply redundant transmission + 256-packet sliding-window deduplication for small critical control/sync packets
//!   4. Survive transient ISP blips via persistent `session_token` identity & automatic relay heartbeats/reconnects

#![allow(non_snake_case)]

use crate::iat_hook::patch_iat_name_or_ordinal;
use crate::logger::{self, unix_ms_now};
use crate::modules::{HookModule, ModuleContext};
use crate::state::update_net_event;
use crate::win32::{
    getsockname, WSAGetLastError, WSAIoctl, WSASetLastError, AF_INET, DWORD, FD_SET, INT,
    INVALID_SOCKET, LPVOID, SIO_UDP_CONNRESET, SOCKADDR, SOCKADDR_IN, SOCKET, SOCKET_ERROR,
    SOCK_DGRAM, TIMEVAL, WSABUF, WSAECONNRESET, WSAEWOULDBLOCK,
};
use civ5_protocol::wire::fnv1a_64;
use civ5_protocol::{
    is_broadcast_ipv4, peer_id_from_virtual_ip, virtual_ip_from_peer_id, PacketFlags,
    SeqDeduplicator, TunnelPacket, TurboNetConfig,
};
use std::collections::{HashMap, VecDeque};
use std::net::{Ipv4Addr, SocketAddr, UdpSocket};
use std::sync::atomic::{AtomicBool, AtomicU16, AtomicU32, AtomicU64, AtomicUsize, Ordering};
use std::sync::{Mutex, OnceLock};
use std::time::{Duration, Instant};

const MAX_INBOUND_QUEUE_PER_SOCKET: usize = 512;

type FnSocket = unsafe extern "system" fn(i32, i32, i32) -> SOCKET;
type FnBind = unsafe extern "system" fn(SOCKET, *const SOCKADDR, i32) -> i32;
type FnCloseSocket = unsafe extern "system" fn(SOCKET) -> i32;
type FnSendTo =
    unsafe extern "system" fn(SOCKET, *const u8, i32, i32, *const SOCKADDR, i32) -> i32;
type FnRecvFrom =
    unsafe extern "system" fn(SOCKET, *mut u8, i32, i32, *mut SOCKADDR, *mut i32) -> i32;
type FnWSASendTo = unsafe extern "system" fn(
    SOCKET,
    *const WSABUF,
    DWORD,
    *mut DWORD,
    DWORD,
    *const SOCKADDR,
    i32,
    LPVOID,
    LPVOID,
) -> i32;
type FnWSARecvFrom = unsafe extern "system" fn(
    SOCKET,
    *mut WSABUF,
    DWORD,
    *mut DWORD,
    *mut DWORD,
    *mut SOCKADDR,
    *mut i32,
    LPVOID,
    LPVOID,
) -> i32;
type FnSelect =
    unsafe extern "system" fn(i32, *mut FD_SET, *mut FD_SET, *mut FD_SET, *const TIMEVAL) -> i32;

static ORIG_SOCKET: AtomicUsize = AtomicUsize::new(0);
static ORIG_BIND: AtomicUsize = AtomicUsize::new(0);
static ORIG_CLOSESOCKET: AtomicUsize = AtomicUsize::new(0);
static ORIG_SENDTO: AtomicUsize = AtomicUsize::new(0);
static ORIG_RECVFROM: AtomicUsize = AtomicUsize::new(0);
static ORIG_WSASENDTO: AtomicUsize = AtomicUsize::new(0);
static ORIG_WSARECVFROM: AtomicUsize = AtomicUsize::new(0);
static ORIG_SELECT: AtomicUsize = AtomicUsize::new(0);

static SHUTDOWN: AtomicBool = AtomicBool::new(false);
static FIX_CONNRESET: AtomicBool = AtomicBool::new(true);
static TUNNEL_ENABLED: AtomicBool = AtomicBool::new(false);

struct InboundDatagram {
    src_ip: Ipv4Addr,
    src_port: u16,
    payload: Vec<u8>,
}

struct TrackedSocket {
    bound_port: u16,
    is_udp: bool,
    inbound: VecDeque<InboundDatagram>,
}

struct TunnelRuntime {
    relay_socket: OnceLock<UdpSocket>,
    relay_addr: SocketAddr,
    room_code: String,
    password_hash: u64,
    player_name: String,
    session_token: u64,
    assigned_peer_id: AtomicU16,
    next_seq: AtomicU32,
    critical_redundancy: u8,
    critical_max_bytes: usize,
    discovery_port_start: u16,
    discovery_port_end: u16,
    heartbeat_interval_ms: u64,
    reconnect_grace_ms: u64,
    net_stats_interval_sec: u64,
    tx_packets: AtomicU64,
    rx_packets: AtomicU64,
    dedup_drops: AtomicU64,
    connreset_suppressed: AtomicU64,
    last_rtt_ms: AtomicU32,
    sockets: Mutex<HashMap<SOCKET, TrackedSocket>>,
    dedup: Mutex<HashMap<(u16, u16), SeqDeduplicator>>,
}

static RUNTIME: OnceLock<TunnelRuntime> = OnceLock::new();

pub struct LanTunnelModule;

impl HookModule for LanTunnelModule {
    fn name(&self) -> &'static str {
        "lan_tunnel"
    }

    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool {
        cfg.multiplayer.enabled || cfg.multiplayer.fix_udp_connreset
    }

    fn init(&self, ctx: &ModuleContext) -> Result<(), String> {
        let mp = &ctx.config.multiplayer;
        FIX_CONNRESET.store(mp.fix_udp_connreset, Ordering::Relaxed);
        TUNNEL_ENABLED.store(mp.enabled, Ordering::Relaxed);
        SHUTDOWN.store(false, Ordering::Relaxed);

        if mp.enabled {
            let relay_addr: SocketAddr = mp
                .relay_addr
                .parse()
                .map_err(|e| format!("Invalid multiplayer.relay_addr '{}': {e}", mp.relay_addr))?;

            // Derive deterministic-per-run random session token
            let seed_str = format!(
                "{}:{}:{}:{}",
                unix_ms_now(),
                std::process::id(),
                mp.room_code,
                mp.player_name
            );
            let session_token = fnv1a_64(seed_str.as_bytes());
            let password_hash = if mp.room_password.is_empty() {
                0
            } else {
                fnv1a_64(mp.room_password.as_bytes())
            };

            let rt = TunnelRuntime {
                relay_socket: OnceLock::new(),
                relay_addr,
                room_code: mp.room_code.clone(),
                password_hash,
                player_name: mp.player_name.clone(),
                session_token,
                assigned_peer_id: AtomicU16::new(0),
                next_seq: AtomicU32::new(1),
                critical_redundancy: mp.critical_packet_redundancy.clamp(1, 4),
                critical_max_bytes: mp.critical_packet_max_bytes,
                discovery_port_start: mp.lan_discovery_port_start,
                discovery_port_end: mp.lan_discovery_port_end,
                heartbeat_interval_ms: mp.heartbeat_interval_ms.max(250),
                reconnect_grace_ms: mp.reconnect_grace_ms.max(3000),
                net_stats_interval_sec: mp.net_stats_interval_sec,
                tx_packets: AtomicU64::new(0),
                rx_packets: AtomicU64::new(0),
                dedup_drops: AtomicU64::new(0),
                connreset_suppressed: AtomicU64::new(0),
                last_rtt_ms: AtomicU32::new(0),
                sockets: Mutex::new(HashMap::new()),
                dedup: Mutex::new(HashMap::new()),
            };

            let _ = RUNTIME.set(rt);
        }

        // Install WS2_32.dll IAT hooks on the main Civ 5 executable
        let mut hooked_count = 0usize;
        unsafe {
            let m = ctx.main_module;
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "socket",
                Some(23),
                hooked_socket as *const () as usize,
            ) {
                ORIG_SOCKET.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "bind",
                Some(2),
                hooked_bind as *const () as usize,
            ) {
                ORIG_BIND.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "closesocket",
                Some(3),
                hooked_closesocket as *const () as usize,
            ) {
                ORIG_CLOSESOCKET.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "sendto",
                Some(20),
                hooked_sendto as *const () as usize,
            ) {
                ORIG_SENDTO.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "recvfrom",
                Some(17),
                hooked_recvfrom as *const () as usize,
            ) {
                ORIG_RECVFROM.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "WSASendTo",
                None,
                hooked_wsa_send_to as *const () as usize,
            ) {
                ORIG_WSASENDTO.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "WSARecvFrom",
                None,
                hooked_wsa_recv_from as *const () as usize,
            ) {
                ORIG_WSARECVFROM.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
            if let Some(o) = patch_iat_name_or_ordinal(
                m,
                "WS2_32.dll",
                "select",
                Some(18),
                hooked_select as *const () as usize,
            ) {
                ORIG_SELECT.store(o, Ordering::Relaxed);
                hooked_count += 1;
            }
        }

        logger::info(
            "NET",
            &format!(
                "WS2_32 hooks installed ({hooked_count}/8 active; tunnel_enabled={}, fix_udp_connreset={}, relay={}, room={})",
                mp.enabled, mp.fix_udp_connreset, mp.relay_addr, mp.room_code
            ),
        );

        if mp.enabled {
            let _ = std::thread::Builder::new()
                .name("civ5-lan-tunnel".into())
                .spawn(tunnel_worker_loop);
        }

        Ok(())
    }

    fn shutdown(&self) {
        SHUTDOWN.store(true, Ordering::Relaxed);
        if let Some(rt) = RUNTIME.get() {
            let pid = rt.assigned_peer_id.load(Ordering::Relaxed);
            if pid != 0 {
                if let Some(sock) = rt.relay_socket.get() {
                    let pkt = TunnelPacket::LeaveRoom {
                        peer_id: pid,
                        session_token: rt.session_token,
                    };
                    let _ = sock.send_to(&pkt.encode(), rt.relay_addr);
                }
            }
        }
    }
}

fn disable_udp_connreset(s: SOCKET) {
    unsafe {
        let mut new_behavior: i32 = 0; // FALSE
        let mut bytes_returned: DWORD = 0;
        let _ = WSAIoctl(
            s,
            SIO_UDP_CONNRESET,
            (&mut new_behavior as *mut i32) as LPVOID,
            std::mem::size_of::<i32>() as DWORD,
            std::ptr::null_mut(),
            0,
            &mut bytes_returned,
            std::ptr::null_mut(),
            std::ptr::null_mut(),
        );
    }
}

fn parse_sockaddr_in(addr: *const SOCKADDR, addrlen: i32) -> Option<(Ipv4Addr, u16)> {
    if addr.is_null() || (addrlen as usize) < std::mem::size_of::<SOCKADDR_IN>() {
        return None;
    }
    unsafe {
        let sin = &*(addr as *const SOCKADDR_IN);
        if sin.sin_family as i32 != AF_INET {
            return None;
        }
        let ip = Ipv4Addr::from(u32::from_be(sin.sin_addr.s_addr));
        let port = u16::from_be(sin.sin_port);
        Some((ip, port))
    }
}

fn write_sockaddr_in(addr: *mut SOCKADDR, addrlen: *mut i32, ip: Ipv4Addr, port: u16) {
    if addr.is_null() || addrlen.is_null() {
        return;
    }
    unsafe {
        let needed = std::mem::size_of::<SOCKADDR_IN>() as i32;
        if *addrlen < needed {
            return;
        }
        let sin = &mut *(addr as *mut SOCKADDR_IN);
        sin.sin_family = AF_INET as u16;
        sin.sin_port = port.to_be();
        sin.sin_addr.s_addr = u32::from(ip).to_be();
        sin.sin_zero = [0; 8];
        *addrlen = needed;
    }
}

fn send_join_room(rt: &TunnelRuntime, sock: &UdpSocket) {
    let pkt = TunnelPacket::JoinRoom {
        session_token: rt.session_token,
        room_code: rt.room_code.clone(),
        password_hash: rt.password_hash,
        player_name: rt.player_name.clone(),
    };
    let _ = sock.send_to(&pkt.encode(), rt.relay_addr);
}

fn tunnel_worker_loop() {
    let Some(rt) = RUNTIME.get() else {
        return;
    };

    // Bind the relay UDP socket outside DllMain (never call Winsock under the Windows loader lock)
    let sock = match UdpSocket::bind("0.0.0.0:0") {
        Ok(s) => {
            let _ = s.set_read_timeout(Some(Duration::from_millis(50)));
            let _ = s.set_write_timeout(Some(Duration::from_millis(50)));
            let _ = rt.relay_socket.set(s);
            match rt.relay_socket.get() {
                Some(bound) => bound,
                None => return,
            }
        }
        Err(e) => {
            logger::error("NET", &format!("Failed to bind tunnel UDP socket: {e}"));
            return;
        }
    };

    logger::info(
        "NET",
        &format!(
            "LAN-over-Internet tunnel connecting to relay {} (room='{}', player='{}')",
            rt.relay_addr, rt.room_code, rt.player_name
        ),
    );
    send_join_room(rt, sock);

    let mut recv_buf = vec![0u8; 65536];
    let mut last_hb = Instant::now();
    let mut last_relay_rx = Instant::now();
    let mut last_stats = Instant::now();

    while !SHUTDOWN.load(Ordering::Relaxed) {
        // 1. Poll incoming relay packets
        match sock.recv_from(&mut recv_buf) {
            Ok((n, _from)) if n >= 6 => {
                last_relay_rx = Instant::now();
                if let Ok(pkt) = TunnelPacket::decode(&recv_buf[..n]) {
                    handle_relay_packet(rt, pkt);
                }
            }
            _ => {}
        }

        // 2. Periodic heartbeat / auto-reconnect
        let now = Instant::now();
        if now.duration_since(last_hb).as_millis() as u64 >= rt.heartbeat_interval_ms {
            last_hb = now;
            let pid = rt.assigned_peer_id.load(Ordering::Relaxed);
            let since_rx_ms = now.duration_since(last_relay_rx).as_millis() as u64;
            if pid == 0 || since_rx_ms >= rt.reconnect_grace_ms / 3 {
                if pid != 0 {
                    logger::warn(
                        "NET",
                        &format!(
                            "Relay quiet for {since_rx_ms}ms; sending transparent JoinRoom reconnect (token=0x{:016X})",
                            rt.session_token
                        ),
                    );
                }
                send_join_room(rt, sock);
            } else {
                let hb = TunnelPacket::Heartbeat {
                    peer_id: pid,
                    session_token: rt.session_token,
                    client_timestamp_ms: unix_ms_now(),
                    packets_sent: rt.tx_packets.load(Ordering::Relaxed) as u32,
                    packets_dropped: rt.dedup_drops.load(Ordering::Relaxed) as u32,
                };
                let _ = sock.send_to(&hb.encode(), rt.relay_addr);
            }
        }

        // 3. Periodic structured network stats
        if rt.net_stats_interval_sec > 0
            && now.duration_since(last_stats).as_secs() >= rt.net_stats_interval_sec
        {
            last_stats = now;
            let pid = rt.assigned_peer_id.load(Ordering::Relaxed);
            let vip = virtual_ip_from_peer_id(pid)
                .map(|ip| ip.to_string())
                .unwrap_or_else(|| "unassigned".to_string());
            let tx = rt.tx_packets.load(Ordering::Relaxed);
            let rx = rt.rx_packets.load(Ordering::Relaxed);
            let dup = rt.dedup_drops.load(Ordering::Relaxed);
            let rtt = rt.last_rtt_ms.load(Ordering::Relaxed);
            let cr = rt.connreset_suppressed.load(Ordering::Relaxed);
            logger::log_event(
                logger::LogLevel::Info,
                "NET",
                &format!(
                    "Tunnel stats: peer_id={pid} ({vip}) rtt={rtt}ms tx={tx} rx={rx} dedup_drops={dup} connreset_fixed={cr}"
                ),
                Some(serde_json::json!({
                    "peer_id": pid,
                    "virtual_ip": vip,
                    "rtt_ms": rtt,
                    "tx_packets": tx,
                    "rx_packets": rx,
                    "dedup_drops": dup,
                    "connreset_suppressed": cr
                })),
            );
        }
    }
}

fn handle_relay_packet(rt: &TunnelRuntime, pkt: TunnelPacket) {
    match pkt {
        TunnelPacket::JoinAck {
            peer_id,
            virtual_ip,
            peers,
        } => {
            let prev = rt.assigned_peer_id.swap(peer_id, Ordering::SeqCst);
            let msg = format!(
                "Joined room '{}' as peer_id={peer_id} virtual_ip={virtual_ip} (room_peers={})",
                rt.room_code,
                peers.len()
            );
            if prev != peer_id {
                logger::info("NET", &msg);
            } else {
                logger::debug("NET", &format!("Reconnected: {msg}"));
            }
            update_net_event(msg);
        }
        TunnelPacket::Heartbeat {
            client_timestamp_ms,
            ..
        } => {
            let now = unix_ms_now();
            if now >= client_timestamp_ms {
                rt.last_rtt_ms
                    .store((now - client_timestamp_ms).min(60_000) as u32, Ordering::Relaxed);
            }
        }
        TunnelPacket::PeerList { peers } => {
            let summary: Vec<String> = peers
                .iter()
                .map(|p| format!("{}({})", p.player_name, p.virtual_ip))
                .collect();
            let msg = format!("Room peers updated ({}): [{}]", peers.len(), summary.join(", "));
            logger::info("NET", &msg);
            update_net_event(msg);
        }
        TunnelPacket::LanBroadcast {
            src_peer_id,
            src_port,
            dst_port,
            seq,
            payload,
            ..
        } => {
            if src_peer_id == rt.assigned_peer_id.load(Ordering::Relaxed) {
                return;
            }
            if !accept_seq(rt, src_peer_id, src_port, seq) {
                return;
            }
            let Some(src_ip) = virtual_ip_from_peer_id(src_peer_id) else {
                return;
            };
            enqueue_inbound(rt, src_ip, src_port, dst_port, payload, true);
        }
        TunnelPacket::LanUnicast {
            src_peer_id,
            src_port,
            dst_port,
            seq,
            payload,
            ..
        } => {
            if !accept_seq(rt, src_peer_id, src_port, seq) {
                return;
            }
            let Some(src_ip) = virtual_ip_from_peer_id(src_peer_id) else {
                return;
            };
            enqueue_inbound(rt, src_ip, src_port, dst_port, payload, false);
        }
        _ => {}
    }
}

fn accept_seq(rt: &TunnelRuntime, src_peer_id: u16, src_port: u16, seq: u32) -> bool {
    if let Ok(mut map) = rt.dedup.lock() {
        let dedup = map.entry((src_peer_id, src_port)).or_default();
        if !dedup.accept(seq) {
            rt.dedup_drops.fetch_add(1, Ordering::Relaxed);
            return false;
        }
    }
    true
}

fn enqueue_inbound(
    rt: &TunnelRuntime,
    src_ip: Ipv4Addr,
    src_port: u16,
    dst_port: u16,
    payload: Vec<u8>,
    is_broadcast: bool,
) {
    rt.rx_packets.fetch_add(1, Ordering::Relaxed);
    let Ok(mut socks) = rt.sockets.lock() else {
        return;
    };

    // 1. Exact bound port match
    let mut delivered = false;
    for ts in socks.values_mut() {
        if !ts.is_udp {
            continue;
        }
        let matches_port = ts.bound_port == dst_port
            || (is_broadcast
                && dst_port >= rt.discovery_port_start
                && dst_port <= rt.discovery_port_end
                && ts.bound_port >= rt.discovery_port_start
                && ts.bound_port <= rt.discovery_port_end);
        if matches_port {
            if ts.inbound.len() >= MAX_INBOUND_QUEUE_PER_SOCKET {
                ts.inbound.pop_front();
            }
            ts.inbound.push_back(InboundDatagram {
                src_ip,
                src_port,
                payload: payload.clone(),
            });
            delivered = true;
            if !is_broadcast {
                break;
            }
        }
    }

    // 2. Fallback: if Civ 5 sent from an ephemeral (unbound) UDP socket, deliver to UDP sockets with bound_port == 0
    if !delivered {
        for ts in socks.values_mut() {
            if ts.is_udp && ts.bound_port == 0 {
                if ts.inbound.len() >= MAX_INBOUND_QUEUE_PER_SOCKET {
                    ts.inbound.pop_front();
                }
                ts.inbound.push_back(InboundDatagram {
                    src_ip,
                    src_port,
                    payload: payload.clone(),
                });
                break;
            }
        }
    }
}

fn try_send_via_tunnel(s: SOCKET, dst_ip: Ipv4Addr, dst_port: u16, payload: &[u8]) -> Option<bool> {
    if !TUNNEL_ENABLED.load(Ordering::Relaxed) {
        return None;
    }
    let rt = RUNTIME.get()?;
    let sock = rt.relay_socket.get()?;
    let my_peer_id = rt.assigned_peer_id.load(Ordering::Relaxed);
    if my_peer_id == 0 {
        return None;
    }

    let mut src_port = rt
        .sockets
        .lock()
        .ok()
        .and_then(|map| map.get(&s).map(|t| t.bound_port))
        .unwrap_or(0);

    // If Civ 5 sends from an unbound UDP socket (like FLANLobby discovery broadcast FUN_00433610),
    // resolve or assign an ephemeral local port via bind(0.0.0.0:0) + getsockname so remote peers
    // always receive a valid non-zero reply port and inbound replies route cleanly back to this socket.
    if src_port == 0 {
        unsafe {
            let mut sa: SOCKADDR_IN = std::mem::zeroed();
            let mut sa_len = std::mem::size_of::<SOCKADDR_IN>() as INT;
            if getsockname(s, (&mut sa as *mut SOCKADDR_IN) as *mut SOCKADDR, &mut sa_len) != 0
                || sa.sin_port == 0
            {
                let orig_bind_ptr = ORIG_BIND.load(Ordering::Relaxed);
                if orig_bind_ptr != 0 {
                    let orig_bind: FnBind = std::mem::transmute(orig_bind_ptr);
                    let mut any_sa: SOCKADDR_IN = std::mem::zeroed();
                    any_sa.sin_family = AF_INET as u16;
                    any_sa.sin_port = 0;
                    any_sa.sin_addr.s_addr = 0;
                    let _ = orig_bind(
                        s,
                        (&any_sa as *const SOCKADDR_IN) as *const SOCKADDR,
                        std::mem::size_of::<SOCKADDR_IN>() as i32,
                    );
                }
                sa_len = std::mem::size_of::<SOCKADDR_IN>() as INT;
                if getsockname(s, (&mut sa as *mut SOCKADDR_IN) as *mut SOCKADDR, &mut sa_len) == 0 {
                    src_port = u16::from_be(sa.sin_port);
                }
            } else {
                src_port = u16::from_be(sa.sin_port);
            }
        }
        if src_port != 0 {
            if let Ok(mut map) = rt.sockets.lock() {
                let entry = map.entry(s).or_insert_with(|| TrackedSocket {
                    bound_port: src_port,
                    is_udp: true,
                    inbound: VecDeque::new(),
                });
                entry.bound_port = src_port;
            }
        }
    }

    // Case A: Virtual LAN unicast peer (10.205.0.x) — fully intercepted!
    if let Some(dst_peer_id) = peer_id_from_virtual_ip(dst_ip) {
        let seq = rt.next_seq.fetch_add(1, Ordering::Relaxed);
        let is_critical = payload.len() <= rt.critical_max_bytes;
        let copies = if is_critical {
            rt.critical_redundancy
        } else {
            1
        };
        let flags = if is_critical && copies > 1 {
            PacketFlags::CRITICAL_REDUNDANT
        } else {
            PacketFlags::NONE
        };
        let pkt = TunnelPacket::LanUnicast {
            src_peer_id: my_peer_id,
            dst_peer_id,
            src_port,
            dst_port,
            seq,
            flags,
            payload: payload.to_vec(),
        };
        let encoded = pkt.encode();
        for _ in 0..copies {
            let _ = sock.send_to(&encoded, rt.relay_addr);
        }
        rt.tx_packets.fetch_add(1, Ordering::Relaxed);
        return Some(true); // Fully handled — do NOT send to physical NIC
    }

    // Case B: LAN discovery broadcast (255.255.255.255:62900..=62999 or subnet broadcast)
    if is_broadcast_ipv4(dst_ip) {
        // Civ 5 scans all 100 ports (62900..62999) in a tight loop (`FUN_00433610`);
        // forward only the primary discovery port (62900) plus non-scan broadcasts to avoid 100x amplification!
        let is_discovery_scan =
            dst_port > rt.discovery_port_start && dst_port <= rt.discovery_port_end;
        if !is_discovery_scan {
            let seq = rt.next_seq.fetch_add(1, Ordering::Relaxed);
            let pkt = TunnelPacket::LanBroadcast {
                src_peer_id: my_peer_id,
                src_port,
                dst_port,
                seq,
                flags: PacketFlags::DISCOVERY,
                payload: payload.to_vec(),
            };
            let _ = sock.send_to(&pkt.encode(), rt.relay_addr);
            let tx_n = rt.tx_packets.fetch_add(1, Ordering::Relaxed) + 1;
            if tx_n <= 5 || tx_n % 50 == 0 {
                logger::info(
                    "NET",
                    &format!(
                        "Tunneled LAN broadcast #{tx_n} to relay ({dst_ip}:{dst_port}, src_port={src_port}, {} bytes)",
                        payload.len()
                    ),
                );
            }
        }
        return Some(false); // Also allow real local LAN broadcast to proceed
    }

    None
}

fn pop_inbound_for_socket(s: SOCKET) -> Option<InboundDatagram> {
    let rt = RUNTIME.get()?;
    let mut socks = rt.sockets.lock().ok()?;
    socks.get_mut(&s)?.inbound.pop_front()
}

fn socket_has_inbound(s: SOCKET) -> bool {
    let Some(rt) = RUNTIME.get() else {
        return false;
    };
    rt.sockets
        .lock()
        .ok()
        .and_then(|map| map.get(&s).map(|t| !t.inbound.is_empty()))
        .unwrap_or(false)
}

unsafe extern "system" fn hooked_socket(af: i32, sock_type: i32, protocol: i32) -> SOCKET {
    let orig_ptr = ORIG_SOCKET.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return INVALID_SOCKET;
    }
    let orig: FnSocket = std::mem::transmute(orig_ptr);
    let s = orig(af, sock_type, protocol);
    if s != INVALID_SOCKET && af == AF_INET && sock_type == SOCK_DGRAM {
        if FIX_CONNRESET.load(Ordering::Relaxed) {
            disable_udp_connreset(s);
        }
        if let Some(rt) = RUNTIME.get() {
            if let Ok(mut map) = rt.sockets.lock() {
                map.insert(
                    s,
                    TrackedSocket {
                        bound_port: 0,
                        is_udp: true,
                        inbound: VecDeque::new(),
                    },
                );
            }
        }
    }
    s
}

unsafe extern "system" fn hooked_bind(s: SOCKET, name: *const SOCKADDR, namelen: i32) -> i32 {
    let orig_ptr = ORIG_BIND.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnBind = std::mem::transmute(orig_ptr);
    let res = orig(s, name, namelen);
    if res == 0 {
        if let (Some(rt), Some((_ip, mut port))) = (RUNTIME.get(), parse_sockaddr_in(name, namelen)) {
            if port == 0 {
                let mut bound_sa: SOCKADDR_IN = std::mem::zeroed();
                let mut bound_len = std::mem::size_of::<SOCKADDR_IN>() as INT;
                if getsockname(s, (&mut bound_sa as *mut SOCKADDR_IN) as *mut SOCKADDR, &mut bound_len) == 0 {
                    port = u16::from_be(bound_sa.sin_port);
                }
            }
            if let Ok(mut map) = rt.sockets.lock() {
                let entry = map.entry(s).or_insert_with(|| TrackedSocket {
                    bound_port: port,
                    is_udp: true,
                    inbound: VecDeque::new(),
                });
                entry.bound_port = port;
            }
            if port >= rt.discovery_port_start && port <= rt.discovery_port_end {
                logger::info(
                    "NET",
                    &format!("Civ 5 LAN discovery listener bound on UDP port {port}"),
                );
            }
        }
    }
    res
}

unsafe extern "system" fn hooked_closesocket(s: SOCKET) -> i32 {
    if let Some(rt) = RUNTIME.get() {
        if let Ok(mut map) = rt.sockets.lock() {
            map.remove(&s);
        }
    }
    let orig_ptr = ORIG_CLOSESOCKET.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnCloseSocket = std::mem::transmute(orig_ptr);
    orig(s)
}

unsafe extern "system" fn hooked_sendto(
    s: SOCKET,
    buf: *const u8,
    len: i32,
    flags: i32,
    to: *const SOCKADDR,
    tolen: i32,
) -> i32 {
    if !buf.is_null() && len >= 0 {
        if let Some((ip, port)) = parse_sockaddr_in(to, tolen) {
            let slice = std::slice::from_raw_parts(buf, len as usize);
            if let Some(true) = try_send_via_tunnel(s, ip, port, slice) {
                return len;
            }
        }
    }
    let orig_ptr = ORIG_SENDTO.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnSendTo = std::mem::transmute(orig_ptr);
    orig(s, buf, len, flags, to, tolen)
}

unsafe extern "system" fn hooked_recvfrom(
    s: SOCKET,
    buf: *mut u8,
    len: i32,
    flags: i32,
    from: *mut SOCKADDR,
    fromlen: *mut i32,
) -> i32 {
    if !buf.is_null() && len > 0 {
        if let Some(dgram) = pop_inbound_for_socket(s) {
            let copy_len = dgram.payload.len().min(len as usize);
            std::ptr::copy_nonoverlapping(dgram.payload.as_ptr(), buf, copy_len);
            write_sockaddr_in(from, fromlen, dgram.src_ip, dgram.src_port);
            return copy_len as i32;
        }
    }

    let orig_ptr = ORIG_RECVFROM.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnRecvFrom = std::mem::transmute(orig_ptr);
    let ret = orig(s, buf, len, flags, from, fromlen);
    if ret == SOCKET_ERROR && FIX_CONNRESET.load(Ordering::Relaxed) && WSAGetLastError() == WSAECONNRESET {
        if let Some(rt) = RUNTIME.get() {
            rt.connreset_suppressed.fetch_add(1, Ordering::Relaxed);
        }
        WSASetLastError(WSAEWOULDBLOCK);
    }
    ret
}

unsafe extern "system" fn hooked_wsa_send_to(
    s: SOCKET,
    lp_buffers: *const WSABUF,
    dw_buffer_count: DWORD,
    lp_number_of_bytes_sent: *mut DWORD,
    dw_flags: DWORD,
    lp_to: *const SOCKADDR,
    i_to_len: i32,
    lp_overlapped: LPVOID,
    lp_completion_routine: LPVOID,
) -> i32 {
    if !lp_buffers.is_null() && dw_buffer_count > 0 && lp_overlapped.is_null() {
        if let Some((ip, port)) = parse_sockaddr_in(lp_to, i_to_len) {
            let mut combined = Vec::new();
            let bufs = std::slice::from_raw_parts(lp_buffers, dw_buffer_count as usize);
            for b in bufs {
                if !b.buf.is_null() && b.len > 0 {
                    combined.extend_from_slice(std::slice::from_raw_parts(b.buf, b.len as usize));
                }
            }
            if let Some(true) = try_send_via_tunnel(s, ip, port, &combined) {
                if !lp_number_of_bytes_sent.is_null() {
                    *lp_number_of_bytes_sent = combined.len() as DWORD;
                }
                return 0;
            }
        }
    }

    let orig_ptr = ORIG_WSASENDTO.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnWSASendTo = std::mem::transmute(orig_ptr);
    orig(
        s,
        lp_buffers,
        dw_buffer_count,
        lp_number_of_bytes_sent,
        dw_flags,
        lp_to,
        i_to_len,
        lp_overlapped,
        lp_completion_routine,
    )
}

unsafe extern "system" fn hooked_wsa_recv_from(
    s: SOCKET,
    lp_buffers: *mut WSABUF,
    dw_buffer_count: DWORD,
    lp_number_of_bytes_recvd: *mut DWORD,
    lp_flags: *mut DWORD,
    lp_from: *mut SOCKADDR,
    lp_from_len: *mut i32,
    lp_overlapped: LPVOID,
    lp_completion_routine: LPVOID,
) -> i32 {
    if !lp_buffers.is_null() && dw_buffer_count > 0 && lp_overlapped.is_null() {
        if let Some(dgram) = pop_inbound_for_socket(s) {
            let bufs = std::slice::from_raw_parts_mut(lp_buffers, dw_buffer_count as usize);
            let mut offset = 0usize;
            for b in bufs {
                if offset >= dgram.payload.len() {
                    break;
                }
                if !b.buf.is_null() && b.len > 0 {
                    let take = (dgram.payload.len() - offset).min(b.len as usize);
                    std::ptr::copy_nonoverlapping(dgram.payload[offset..].as_ptr(), b.buf, take);
                    offset += take;
                }
            }
            if !lp_number_of_bytes_recvd.is_null() {
                *lp_number_of_bytes_recvd = offset as DWORD;
            }
            if !lp_flags.is_null() {
                *lp_flags = 0;
            }
            write_sockaddr_in(lp_from, lp_from_len, dgram.src_ip, dgram.src_port);
            return 0;
        }
    }

    let orig_ptr = ORIG_WSARECVFROM.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnWSARecvFrom = std::mem::transmute(orig_ptr);
    let ret = orig(
        s,
        lp_buffers,
        dw_buffer_count,
        lp_number_of_bytes_recvd,
        lp_flags,
        lp_from,
        lp_from_len,
        lp_overlapped,
        lp_completion_routine,
    );
    if ret == SOCKET_ERROR && FIX_CONNRESET.load(Ordering::Relaxed) && WSAGetLastError() == WSAECONNRESET {
        if let Some(rt) = RUNTIME.get() {
            rt.connreset_suppressed.fetch_add(1, Ordering::Relaxed);
        }
        WSASetLastError(WSAEWOULDBLOCK);
    }
    ret
}

unsafe extern "system" fn hooked_select(
    nfds: i32,
    readfds: *mut FD_SET,
    writefds: *mut FD_SET,
    exceptfds: *mut FD_SET,
    timeout: *const TIMEVAL,
) -> i32 {
    // Fast-path: if any socket in readfds already has queued tunneled LAN packets, return immediately!
    if !readfds.is_null() && TUNNEL_ENABLED.load(Ordering::Relaxed) {
        let count = ((*readfds).fd_count as usize).min(crate::win32::FD_SETSIZE);
        let mut ready_socks = [0usize; crate::win32::FD_SETSIZE];
        let mut ready_count = 0usize;
        for i in 0..count {
            let s = (*readfds).fd_array[i];
            if socket_has_inbound(s) {
                ready_socks[ready_count] = s;
                ready_count += 1;
            }
        }
        if ready_count > 0 {
            (*readfds).fd_count = ready_count as u32;
            for i in 0..ready_count {
                (*readfds).fd_array[i] = ready_socks[i];
            }
            if !writefds.is_null() {
                (*writefds).fd_count = 0;
            }
            if !exceptfds.is_null() {
                (*exceptfds).fd_count = 0;
            }
            return ready_count as INT;
        }
    }

    let orig_ptr = ORIG_SELECT.load(Ordering::Relaxed);
    if orig_ptr == 0 {
        return SOCKET_ERROR;
    }
    let orig: FnSelect = std::mem::transmute(orig_ptr);
    orig(nfds, readfds, writefds, exceptfds, timeout)
}
