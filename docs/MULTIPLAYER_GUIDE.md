# Civ5TurboNet Seamless LAN-over-Internet Multiplayer Guide

## How It Works (AWS Lambda Serverless + Direct STUN/UDP P2P)

Civilization V's native **Local Network (LAN)** multiplayer mode is dramatically more stable than Steam/Firaxis Internet matchmaking. Civ5TurboNet v0.2.0 ports the exact **AWS Lambda serverless virtual LAN architecture** from `kw-lan-installer` directly into Civ 5's `msimg32.dll` proxy:

1. **Zero Manual Infrastructure**: Out of the box, `msimg32.dll` connects automatically over native Windows WinHTTP WebSockets (`wss://s2wxcyxkv5.execute-api.eu-west-1.amazonaws.com/prod`) to the live pure-Rust ARM64 AWS Lambda endpoint. No `civ5-relay.exe`, no router port forwarding, and no raw IP addresses.
2. **Automatic Virtual LAN (`10.250.0.0/16`)**: The AWS Lambda assigns each player in the shared `room_code` (default: `civ5-turbonet-room`) a unique virtual LAN IP (`10.250.0.10`, `10.250.0.11`, ...).
3. **Direct STUN/UDP Hole-Punching (`DIRECT_P2P`) + Instant `WS_RELAY` Fallback**:
   - Each client discovers its local LAN and public STUN (`stun.l.google.com:19302`, `stun.cloudflare.com:3478`) UDP endpoints and exchanges them via Lambda `signal` messages.
   - Traffic starts flowing **immediately** via `WS_RELAY` so LAN game discovery never waits, and upgrades automatically to **`DIRECT_P2P`** UDP as soon as hole-punching succeeds (lowest possible latency, direct peer-to-peer).
   - If a player is behind a symmetric NAT or strict firewall, `WS_RELAY` seamlessly carries gameplay without dropping.
4. **Native Civ 5 LAN Discovery & `WSAECONNRESET` Bug Fix**:
   - Intercepts Civ 5's LAN discovery broadcasts (`255.255.255.255:62900..=62999`, `REQ\0Fire` / `RPLYFire`) and P2P UDP game sockets (`WSASendTo` / `WSARecvFrom` on port `62056`).
   - Permanently disables Windows `SIO_UDP_CONNRESET` (`10054`) on every UDP socket, preventing Civ 5's 20×250ms stall and forced disconnect bug (`0x43eae0`).
   - Applies redundant transmission + 256-packet sliding-window deduplication on direct P2P UDP for small critical sync packets.

## Seamless Workflow (2 Players or More)

### 1. Both Players Install Civ5TurboNet (One Command)
```powershell
$d="$env:TEMP\Civ5TurboNet"; Remove-Item $d -Recurse -Force -EA SilentlyContinue; Invoke-WebRequest "https://github.com/RS07GIT/civ5/releases/latest/download/Civ5TurboNet-v0.2.0-win.zip" -OutFile "$d.zip"; Expand-Archive "$d.zip" $d -Force; & "$d\civ5-cli.exe" install
```
*(Or from a local build: `.\dist\civ5-cli.exe install`)*

### 2. Play Normally via Steam!
1. Both players launch **Civilization V (DirectX 11)** from Steam and open **Multiplayer → Local Network**.
2. **Host** clicks **Host Game**:
   - Optionally click **`2x Earth (43 Civs)`** (or adjust the **Major Civs: 2–43** slider).
   - Inside the **Staging Room**, click **`Fill 43 AI`** and **`+Open Slot`** to leave open slots for friends.
3. **Friend** sees the Host's game appear automatically in the **Local Network** browser and clicks **Join**.

### 3. Optional: Custom Private Room or Host Preset Auto-Apply
```powershell
# Host with a custom room name & auto-applied 43-Civ 2x Giant Earth preset (1 open slot for a friend):
.\dist\civ5-cli.exe host --room friday-civ --preset earth2x-43 --open-slots 1 --launch

# Friend joins the same custom room:
.\dist\civ5-cli.exe join --room friday-civ --player FriendName --launch
```

### 4. Verify Live Connectivity Anytime
```powershell
.\dist\civ5-cli.exe test-tunnel
```
This spins up two simulated Civ 5 peers against the live AWS Lambda endpoint, verifies STUN candidate discovery, direct UDP hole punching (`DIRECT_P2P`), Civ 5 LAN discovery broadcast/reply (`62900`), and game UDP delivery (`62056`).

## Optional: Deploy Your Own Dedicated AWS Lambda Stack

Civ5TurboNet ships with the full pure-Rust ARM64 AWS Lambda implementation (`lambda/civ5-signaling/`) and SAM template (`lambda/template.yaml`). If you ever want your own dedicated endpoint:
```powershell
powershell -ExecutionPolicy Bypass -File .\lambda\deploy.ps1 -Region eu-west-1
.\dist\civ5-cli.exe install --server-url "wss://<your-api-id>.execute-api.eu-west-1.amazonaws.com/prod"
```

## Optional: Legacy Self-Hosted `civ5-relay.exe` Mode

If you ever prefer a self-hosted UDP relay server on a VPS instead of AWS Lambda:
```powershell
.\dist\civ5-relay.exe --bind 0.0.0.0:27055 --status 127.0.0.1:27056
.\dist\civ5-cli.exe host --room FRIDAY-CIV --relay 203.0.113.10:27055 --player HostName --launch
.\dist\civ5-cli.exe join --room FRIDAY-CIV --relay 203.0.113.10:27055 --player Friend --launch
```
