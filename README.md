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

2. **Robust LAN-over-Internet Multiplayer (`lan_tunnel` + `civ5-relay`)**
   - **Native LAN Mode over the Internet (CnCNet-style)**: Intercepts Civ 5's `WS2_32.dll` LAN discovery broadcasts (`255.255.255.255:62900..=62999`, verified via Ghidra decompilation) and peer UDP traffic (`WSASendTo`/`WSARecvFrom`) onto a virtual LAN subnet (`10.205.0.0/16`) routed through `civ5-relay`.
   - **Fixes Vanilla `WSAECONNRESET` 5-Second Stall & Drop Bug**: Permanently disables Windows `SIO_UDP_CONNRESET` on every Civ 5 UDP socket and filters spurious `10054` errors that otherwise trigger a 20×250ms sleep stall and forced disconnect in `CivilizationV_DX11.exe` (`0x43eae0`).
   - **Loss Resilience & Transparent Reconnect**: Redundant transmission + 256-packet sliding-window deduplication for small critical sync/control datagrams, plus persistent `session_token` identity so brief ISP/NAT blips reclaim the exact same virtual LAN IP (`10.205.0.x`).

3. **Extensive Structured Logging & Crash Recovery (`crash_guard` + `civ5-cli`)**
   - Captures human-readable `.log` + machine-readable `.jsonl` telemetry covering game turns, AI timings, RNG seeds / sync checksums, and network stats.
   - Vectored Exception Handler + locked `SetUnhandledExceptionFilter` writes rich Windows Minidumps (`.dmp`), live x86 `StackWalk64` + symbol + `Module+RVA` stack traces, CPU registers, 32-bit memory usage, last known game state, and a `last_session_recovery.json` manifest locating the newest autosave.

4. **One-Time Persistent Reverse Engineering (`re/CivilizationV_DX11/`)**
   - Contains a saved Ghidra 12.2 snapshot (`CivilizationV_DX11.rea-snapshot`), deterministic REA evidence bundle, 613 decompiled engine C functions (networking/Winsock/`FLANLobby`, GameCore loader, LAN lobby/resync, exception handlers), and [ANALYSIS_REPORT.md](re/CivilizationV_DX11/ANALYSIS_REPORT.md).

## Quick Start

```powershell
# 1. Build everything (Rust proxy DLL, relay server, CLI, and VC9 GameCore DLL)
powershell -ExecutionPolicy Bypass -File scripts\build-all.ps1

# 2. Inspect Civ 5 install & install safely (automatically backs up vanilla GameCore DLL)
.\dist\civ5-cli.exe status
.\dist\civ5-cli.exe install

# 3. Start the LAN-over-Internet relay server (on host machine or VPS)
.\dist\civ5-relay.exe --bind 0.0.0.0:27055 --status 127.0.0.1:27056

# 4. Configure Host & Clients (with optional one-click 43-civ 2x Earth preset), then use Civ 5 -> Multiplayer -> Local Network (LAN)
.\dist\civ5-cli.exe host --room PANGAEA-1 --relay <RELAY_IP>:27055 --player Host --preset earth2x-43 --open-slots 1 --launch
.\dist\civ5-cli.exe join --room PANGAEA-1 --relay <RELAY_IP>:27055 --player Friend1 --launch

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
