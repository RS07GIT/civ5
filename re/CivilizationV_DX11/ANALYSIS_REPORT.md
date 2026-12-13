# Civilization V (`CivilizationV_DX11.exe`) Reverse-Engineering Reference

Generated once via REA (Ghidra 12.2) so future sessions do not need to re-analyze the binary.

## Target Inventory

- **Game Installation**: `C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V`
- **SDK Installation**: `C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V SDK` (includes full `CvGameCoreSource`)
- **Version**: `1.0.3.279 (403694)` (`11/19/2014`), Steam AppID `8930`, BuildID `26577625`
- **Installed Expansions / DLC**:
  - `DLC_01`, `DLC_07`, `Shared`, `Tablet`
  - `Expansion` (Gods & Kings — `CvGameCore_Expansion1.dll`, `3,511,064` bytes)
  - `Expansion2` (Brave New World — `CvGameCore_Expansion2.dll`, `4,077,336` bytes, SHA-256 `ee97e23b0b9502451881511a13fd3ff6fd8800bcc6cb0bab9ae4c08a6c0403a3`)
- **Primary Executable**: `CivilizationV_DX11.exe` (`15,466,264` bytes, PE32 x86, ImageBase `0x00400000`, SHA-256 `a7b4f52048bb5890b1f316852f1c0e12bbd6e5e9685d20b167fbd352196bd586`)
- **Runtime / CRT**: Visual C++ 2008 (`MSVCR90.dll`, `MSVCP90.dll`, `v90` toolset)

## Persistent Artifacts in This Directory

| Artifact | Purpose |
|---|---|
| `CivilizationV_DX11.rea-snapshot` | Full Ghidra 12.2 analysis snapshot (21,831 procedures, 37,636 strings) — reopen instantly with `open_binary(snapshot_path=...)` |
| `evidence-bundle.json` | Complete REA deterministic Evidence bundle (imports, exports, xrefs, inventories) |
| `decompiled/networking/` | 397 decompiled C functions (`0x42d000`–`0x442000`): Winsock2, UDP/TCP sockets, `FLANLobby`, LAN discovery & P2P transport |
| `decompiled/gamecore_loader/` | 32 decompiled C functions (`0x6c8000`–`0x6c9500`): `DllGetGameContext` & `CvGameCore_Expansion2.dll` loader |
| `decompiled/lan_lobby_and_resync/` | 84 decompiled C functions (`0x765000`–`0x76f000`): `InitLanLobby`, `HostLANGame`, `RefreshLANGameList`, `ForceResync`, `QueueForceResync` |
| `decompiled/crash_and_version/` | 100 decompiled C functions (`0x889000`–`0x88b000`): `VERSION.dll` thunks & `__CxxUnhandledExceptionFilter` |

## Key Engine Findings

### 1. Clean Proxy DLL Entry Point (`VERSION.dll`)
`CivilizationV_DX11.exe` imports only 3 functions from `VERSION.dll` (`GetFileVersionInfoSizeW`, `GetFileVersionInfoW`, `VerQueryValueW`). `VERSION.dll` is **not** in Windows `KnownDLLs`, so dropping a 32-bit proxy `version.dll` into the Civ 5 root directory loads automatically at process startup for both `CivilizationV_DX11.exe` and `CivilizationV.exe`, forwarding all 17 standard exports to `%SystemRoot%\SysWOW64\version.dll`.

### 2. Exact LAN Discovery & P2P Multiplayer Transport (`0x432b50`–`0x43ed12`)
Decompilation of the FireWire networking layer revealed Civ 5's exact LAN socket architecture:

- **LAN Discovery Host Listener (`FUN_004334c0`, `0x4334c0`)**:
  - Creates UDP socket `socket(AF_INET=2, SOCK_DGRAM=2, IPPROTO_UDP=17)`.
  - Binds to the first available UDP port in **`62900..=62999`** (`0xf5b4..0xf618`).
- **LAN Discovery Client Broadcast (`FUN_00433610`, `0x433610`)**:
  - Creates UDP socket with `SO_BROADCAST` (`0x20`).
  - Broadcasts an 8-byte probe to **`255.255.255.255`** across ports **`62900..=62999`**.
- **LAN Discovery Pump (`FUN_00432b50`, `0x432b50`)**:
  - Uses `recvfrom` / `sendto` with max payload `0x5aa` (`1450` bytes) to advertise/discover LAN games.
- **LAN Session Handshake (`FUN_00433b60`, `0x433b60`)**:
  - `FLANLobby::ConnectionAttempt` validates peer connection payload size and session keys.
- **Main Peer-to-Peer UDP Game Transport (`0x43e940`, `0x43ea40`, `0x43eae0`)**:
  - Creates non-blocking UDP socket `socket(AF_INET=2, SOCK_DGRAM=2, 0)` and `bind(...)`.
  - Sends game packets via **`WSASendTo`** (`0x43ea40`).
  - Receives game packets via **`WSARecvFrom`** (`0x43eae0`).
- **Critical Vanilla Multiplayer Bug Found (`0x43eae0`, lines 55–101)**:
  - On `WSAECONNRESET` (`10054` / `0x2746` — Windows UDP ICMP Port Unreachable), `FUN_0043eae0` loops up to 20 times calling `sendto(0)` + `recvfrom` + **`_sleep(250ms)`**, stalling the network thread for up to **5 seconds** and returning `-1` (disconnecting peers).
  - **Engine Fix**: Disable `SIO_UDP_CONNRESET` (`0x9800000C`) on every UDP socket in our Winsock hook and shield `WSARecvFrom` / `recvfrom` from spurious ICMP reset errors.

### 3. Key Addresses & IAT Slots (`CivilizationV_DX11.exe`, ImageBase `0x00400000`)

| Symbol / Subsystem | Address | Notes |
|---|---|---|
| `WS2_32.dll::socket` IAT | `0x939a3c` | Called from `0x42e018`, `0x42e7b4`, `0x433542`, `0x433638`, `0x43e94a`, `0x7de36c` |
| `WS2_32.dll::recvfrom` IAT | `0x939a70` | Called from `0x432c5e`, `0x432ed5`, `0x43ec0c` |
| `WS2_32.dll::bind` IAT | `0x939a74` | Called from `0x42e48e`, `0x433593`, `0x43e99d` |
| `WS2_32.dll::sendto` IAT | `0x939a78` | Called from `0x432de2`, `0x4336cc`, `0x43ebdf` |
| `WS2_32.dll::WSASendTo` | `0x43ea40` | Main P2P game send wrapper |
| `WS2_32.dll::WSARecvFrom` | `0x43eae0` | Main P2P game recv wrapper + `WSAECONNRESET` stall bug |
| `DllGetGameContext` loader | `0x6c8746` | Loads `CvGameCore_Expansion2.dll` (`DllGetGameContext`, ordinal 2) |
| `InitLanLobby` Lua/Engine ref | `0x7656c6` | LAN lobby initialization |
| `ForceResync` Lua/Engine ref | `0x76dd88` | Multiplayer resync trigger (`AutoSave_Resync%s`) |
| `__CxxUnhandledExceptionFilter` | `0x88a713` | Default CRT exception filter |

### 4. `CvGameCore_Expansion2.dll` Export Surface
Only 2 exports:
- Ordinal 2: `DllGetGameContext` (RVA `0x000e42b0`)
- Ordinal 1: `??4_Init_locks@std@@QAEAAV01@ABV01@@Z` (compiler-emitted VC9 CRT lock symbol)

GameCore DLL links statically against Firaxis VC9 libraries (`FireWorksWin32.lib`, `CvWorldBuilderMapWin32.lib`, `CvGameCoreDLLUtilWin32.lib`, `FLuaWin32.lib`) and dynamically against `MSVCR90.dll` and `MSVCP90.dll`.
