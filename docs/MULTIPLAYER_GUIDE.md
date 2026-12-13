# Civ5TurboNet LAN-over-Internet Multiplayer Guide

## How It Works

Civilization V's native **Local Network (LAN)** multiplayer mode is substantially simpler and more stable than Steam/Firaxis Internet matchmaking, which suffers from lobby timeouts, NAT traversal failures, and opaque relay drops.

Civ5TurboNet uses a **CnCNet-style virtual LAN tunnel**:
1. Civ 5 believes every player is on the same local LAN subnet (`10.205.0.0/16`).
2. When a player opens **Multiplayer -> Local Network (LAN)**, Civ 5 broadcasts discovery probes to `255.255.255.255` on UDP ports `62900..=62999` (confirmed via decompilation of `FUN_004334c0` / `FUN_00433610`).
3. `version.dll` intercepts those broadcasts and forwards them over the Internet to `civ5-relay`, which fans them out to every peer in the same `room_code`.
4. The Host's LAN lobby reply returns through the tunnel stamped with the Host's virtual LAN IP (`10.205.0.1`), so the remote game appears directly inside Civ 5's native LAN Games browser.
5. All subsequent peer-to-peer game UDP traffic (`WSASendTo` / `WSARecvFrom` to `10.205.0.x`) tunnels through `civ5-relay` with:
   - **Redundant small-packet transmission + 256-packet sliding-window deduplication** to mask Internet packet loss without head-of-line blocking.
   - **Persistent `session_token` identity**: if a player's Wi-Fi/ISP NAT port changes mid-match, automatic reconnect reclaims their exact `peer_id` and `10.205.0.x` address so Civ 5 never drops them.
   - **`SIO_UDP_CONNRESET` (10054) engine bug fix**: prevents Windows ICMP unreachable packets from triggering Civ 5's 20×250ms stall & forced disconnect loop (`0x43eae0`).

## Step-by-Step Setup

### 1. Run `civ5-relay`
Run `dist\civ5-relay.exe` on any machine reachable by all players (a small VPS with UDP port `27055` open, or the Host PC with UDP `27055` forwarded):
```powershell
.\dist\civ5-relay.exe --bind 0.0.0.0:27055 --status 127.0.0.1:27056
```
Check live connected rooms & peers at `http://127.0.0.1:27056/status`.

### 2. Install Civ5TurboNet on Each Player's PC
```powershell
.\dist\civ5-cli.exe install
```

### 3. Configure Room & Launch
**Host (with optional one-click 43-Civ 2× Giant Earth preset):**
```powershell
# Auto-apply 2x Giant Earth, 43 Major Civs (1 Host + 1 Open friend slot + 41 AI), 20 City-States:
.\dist\civ5-cli.exe host --room FRIDAY-CIV --relay 203.0.113.10:27055 --player HostName --preset earth2x-43 --open-slots 1 --launch

# Or customize AI / open / City-State counts directly:
.\dist\civ5-cli.exe host --room FRIDAY-CIV --relay 203.0.113.10:27055 --player HostName --ai-slots 40 --open-slots 2 --city-states 20 --launch
```
**Other Players:**
```powershell
.\dist\civ5-cli.exe join --room FRIDAY-CIV --relay 203.0.113.10:27055 --player Player2 --password optionalpass --launch
```

### 4. In-Game (One-Click 43-Civ Auto-Fill)
- **Host**: Multiplayer → **Local Network** → **Host Game**:
  - Click **`2x Earth (43 Civs)`** (or adjust the **Major Civs: 2–43** slider), or let `--preset earth2x-43` apply automatically.
  - Inside the **Staging Room**:
    - Click **`Fill 43 AI`** to populate all remaining open slots up to 43 Major Civs with AI (connected human friends stay untouched) and set City-States to 20.
    - Left-click **`+Open Slot`** to open an AI slot at the top of the list for a friend to join (right-click to reset all AI slots back to Open).
- **Clients**: Multiplayer → **Local Network** → the Host's game appears in the LAN Games list → **Join**.

## Crash & Desync Recovery

If a crash or desync occurs mid-match:
1. Run `.\dist\civ5-cli.exe analyze-crash` on the affected player's PC.
2. Check `Sync seeds` (`Soren`, `Map`, `Checksum`) in the `.jsonl` logs (`SYNC` subsystem) to verify the exact turn where any desync occurred.
3. Host re-hosts in **Local Network -> Load Game** using the autosave path printed by `last_session_recovery.json`, and all players rejoin in the same room.
