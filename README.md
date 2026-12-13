<img src="assets/icon.svg" width="64" height="64" alt="">

# Civ5TurboNet — Civilization V Engine Optimization, LAN-over-Internet Multiplayer & Crash Diagnostics

Modular, extensible engineering suite for **Sid Meier's Civilization V (Brave New World v1.0.3.279)**.

## Capabilities

1. **Late-Game Performance Optimization (`CvGameCore_Expansion2.dll` + `engine_perf`)**
   - **Deterministic AI Turn-Slice Batching** (`CvGame.cpp`): Eliminates the ~100ms per-AI-player idle engine wait between consecutive AI and City-State turns by deterministically batching up to 8 fast AI-only slices per engine tick (preserving exact `changeTurnSlice(1)` progression and 100% multiplayer sync determinism — measured **2.8×–3.3× faster** full turn times on Huge 35-AI late-game maps).
   - **O(log N) Binary Min-Heap A* Pathfinder** (`CvAStar.cpp`): Replaces Firaxis's O(N) doubly-linked list open set with a contiguous array-backed binary min-heap and deterministic FIFO tie-breaking for 100% multiplayer sync safety.
   - **Cached Citadel & Fast-Path Danger Plots** (`CvDangerPlots.cpp`): Eliminates the O(MapPlots) 10,000+ plot full-map citadel scan on every `UpdateDanger()` call, uses `memset` clearing, and hoists melee/ranged checks out of inner loops.
   - **Engine Heap & Timer Hygiene** (`engine_perf`): Enables Windows Low-Fragmentation Heap (LFH) across process heaps, 1ms multimedia timer pacing, and 32-bit 4GB virtual memory pressure warnings.
   - **Per-Turn AI Subsystem Profiling** (`CvPlayer.cpp`, `CvPlayerAI.cpp` + `TurboNetBridge`): Records exact per-turn and per-subsystem CPU times (`CitiesDoTurn`, `EconomicAI`, `TacticalAnalysisMap`, `DangerPlots`, `DiplomacyAI`, `MilitaryAI`, etc.) into structured JSONL logs for `civ5-cli perf-report`.

2. **Seamless Serverless LAN-over-Internet Multiplayer (`lan_tunnel` + AWS Lambda)**
   - **Zero-Config AWS Lambda + Direct STUN/UDP P2P (matching `kw-lan-installer`)**: Works out of the box with **no `civ5-relay.exe`, no router port forwarding, and no IP addresses**. Connects automatically to the live AWS API Gateway WebSocket ARM64 Lambda (`eu-west-1`), assigns each player a `10.250.0.x` virtual LAN IP, punches direct STUN/UDP peer-to-peer tunnels (`DIRECT_P2P`), and falls back transparently to WebSocket relay (`WS_RELAY`) on strict/symmetric NATs.
   - **Native Civ 5 LAN Mode**: Intercepts Civ 5's `WS2_32.dll` LAN discovery broadcasts (`255.255.255.255:62900..=62999`, verified via Ghidra decompilation) and peer UDP traffic (`WSASendTo`/`WSARecvFrom`) so remote games appear directly inside **Multiplayer → Local Network (LAN)**.
   - **Fixes Vanilla `WSAECONNRESET` 5-Second Stall & Drop Bug**: Permanently disables Windows `SIO_UDP_CONNRESET` on every Civ 5 UDP socket and filters spurious `10054` errors that otherwise trigger a 20×250ms sleep stall and forced disconnect in `CivilizationV_DX11.exe` (`0x43eae0`).
   - **Loss Resilience & Self-Host Option**: Redundant transmission + 256-packet sliding-window deduplication on direct P2P UDP, automatic WebSocket reconnect, optional self-deployable AWS SAM Rust Lambda (`lambda/`), and backwards compatibility with legacy `civ5-relay.exe`.

3. **Extensive Structured Logging & Crash Recovery (`crash_guard` + `civ5-cli`)**
   - Captures human-readable `.log` + machine-readable `.jsonl` telemetry covering game turns, AI timings, RNG seeds / sync checksums, and network stats.
   - Vectored Exception Handler + locked `SetUnhandledExceptionFilter` writes rich Windows Minidumps (`.dmp`), live x86 `StackWalk64` + symbol + `Module+RVA` stack traces, CPU registers, 32-bit memory usage, last known game state, and a `last_session_recovery.json` manifest locating the newest autosave.

4. **One-Time Persistent Reverse Engineering (`re/CivilizationV_DX11/`)**
   - Contains a saved Ghidra 12.2 snapshot (`CivilizationV_DX11.rea-snapshot`), deterministic REA evidence bundle, 613 decompiled engine C functions (networking/Winsock/`FLANLobby`, GameCore loader, LAN lobby/resync, exception handlers), and [ANALYSIS_REPORT.md](re/CivilizationV_DX11/ANALYSIS_REPORT.md).

## Quick Start (Seamless Out-of-the-Box Multiplayer)

### For Players (One-Command Download & Install from GitHub Release)

```powershell
# Download & install Civ5TurboNet v0.2.0 (seamless AWS Lambda LAN enabled out of the box!)
$d="$env:TEMP\Civ5TurboNet"; Remove-Item $d -Recurse -Force -EA SilentlyContinue; Invoke-WebRequest "https://github.com/RS07GIT/civ5/releases/latest/download/Civ5TurboNet-v0.2.0-win.zip" -OutFile "$d.zip"; Expand-Archive "$d.zip" $d -Force; & "$d\civ5-cli.exe" install
```

Then both players simply launch **Civilization V (DirectX 11)** from Steam and open **Multiplayer → Local Network (LAN)**:
- **Host** clicks **Host Game** (optionally click **`2x Earth (43 Civs)`** or **`Fill 43 AI`** + **`+Open Slot`**).
- **Friend** sees the Host's game appear automatically in the Local Network list and clicks **Join**!
- No `civ5-relay.exe`, no port forwarding, and no IP addresses required.

### Building from Source & Advanced CLI Commands

```powershell
# 1. Build everything (Rust proxy DLL, CLI, relay, and VC9 GameCore DLL)
powershell -ExecutionPolicy Bypass -File scripts\build-all.ps1

# 2. Install safely (backs up vanilla GameCore DLL & UI; enables serverless AWS Lambda LAN)
.\dist\civ5-cli.exe install

# 3. Verify live AWS Lambda + STUN/UDP P2P end-to-end tunnel
.\dist\civ5-cli.exe test-tunnel

# 4. Optional: customize room name or enable one-click 43-civ 2x Earth host preset
.\dist\civ5-cli.exe host --room my-room --preset earth2x-43 --open-slots 1 --launch
.\dist\civ5-cli.exe join --room my-room --player Friend1 --launch

# 5. Diagnose crashes or late-game bottlenecks
.\dist\civ5-cli.exe analyze-crash
.\dist\civ5-cli.exe perf-report

# 6. Cleanly revert to 100% vanilla at any time
.\dist\civ5-cli.exe uninstall
```

## Documentation

- [Architecture & Extensibility Guide](docs/ARCHITECTURE.md)
- [LAN-over-Internet Multiplayer Guide](docs/MULTIPLAYER_GUIDE.md)
- [Late-Game Performance & Profiling Guide](docs/PERFORMANCE_TUNING.md)
- [Engine Reverse-Engineering Report](re/CivilizationV_DX11/ANALYSIS_REPORT.md)
