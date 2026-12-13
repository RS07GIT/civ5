# Civ5TurboNet Architecture & Extensibility Guide

Civ5TurboNet is structured into **four decoupled layers** so new engine hooks, multiplayer enhancements, crash diagnostics, and C++ gameplay optimizations can be added independently without breaking existing features.

## Repository Layout

```
civ5/
├── crates/
│   ├── civ5-protocol/      # Shared wire protocol (C5TN), virtual subnet (10.205.0.0/16), config, telemetry JSON schemas
│   ├── civ5-proxy/         # 32-bit x86 `version.dll` proxy loaded automatically by CivilizationV_DX11.exe & CivilizationV.exe
│   ├── civ5-relay/         # 64-bit standalone multi-room UDP LAN-over-Internet relay + HTTP /status server
│   └── civ5-cli/           # 64-bit installer, backup manager, MP launcher, crash analyzer & perf reporter
├── gamecore/
│   ├── overlays/           # Modular C++ edits applied over Firaxis SDK `CvGameCoreDLL_Expansion2` + `TurboNetBridge`
│   └── scripts/            # User-space VC9 setup (`setup-vc9.ps1`) & parallel VC9 build (`build-gamecore.ps1`)
├── re/
│   └── CivilizationV_DX11/ # One-time persistent Ghidra 12.2 snapshot, evidence bundle, 613 decompiled functions & report
├── scripts/
│   └── build-all.ps1       # Full workspace build + test pipeline -> `dist/`
└── docs/                   # Architecture, Multiplayer, and Performance documentation
```

## Extending the Native Engine Proxy (`crates/civ5-proxy`)

All engine-level patches implement the `HookModule` trait in `crates/civ5-proxy/src/modules/mod.rs`:

```rust
pub trait HookModule: Send + Sync {
    fn name(&self) -> &'static str;
    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool;
    fn init(&self, ctx: &ModuleContext) -> Result<(), String>;
    fn shutdown(&self) {}
}
```

### How to Add a New Engine Feature / Patch
1. Add any new config knobs to `crates/civ5-protocol/src/config.rs` (with `#[serde(default)]` so old config files remain valid) and document them in `civ5-turbonet.example.toml`.
2. Create `crates/civ5-proxy/src/modules/<feature>.rs` implementing `HookModule`.
   - Use `crate::iat_hook::patch_iat_name_or_ordinal(...)` to hook Win32 / engine imports cleanly.
   - Use `crate::logger::log_event(...)` for structured logging (automatically captured in `.log`, `.jsonl`, and crash ring buffers).
3. Register `Box::new(<feature>::MyModule)` inside `ModuleRegistry::build_default()`.
4. Rebuild with `scripts/build-all.ps1`.

## Extending the Game Core (`gamecore/overlays/`)

`CvGameCore_Expansion2.dll` is compiled with **Microsoft VC9 (`cl.exe 15.00.30729.01`, `v90`)** so its ABI matches `CivilizationV_DX11.exe` (`MSVCR90.dll` / `MSVCP90.dll`) 100%.

### How to Add a New C++ Optimization or Telemetry Hook
1. Copy the target `.h` or `.cpp` file from Firaxis SDK `CvGameCoreSource\CvGameCoreDLL_Expansion2\` into `gamecore/overlays/`.
2. Wrap all edits in `#ifdef TURBONET_ENABLED` guards so changes are easy to audit and toggle.
3. For timing/telemetry, include `"TurboNetBridge.h"` and use `TURBONET_SCOPE_TIMER("MySubsystem")` or `CTurboNetBridge::LogEvent(...)`.
4. **Multiplayer Determinism Rule**: Never alter the order or count of calls to `getSorenRandNum()` / `getMapRandNum()`, and preserve deterministic tie-breaking when changing data structures.
5. Run `powershell -ExecutionPolicy Bypass -File gamecore\scripts\build-gamecore.ps1`.

## C ABI Bridge (`version.dll` <-> `CvGameCore_Expansion2.dll`)

`version.dll` exports 7 C ABI functions (`TurboNet_GetApiVersion` .. `TurboNet_HeartbeatTick`, ordinals 100–106). `CvGameCore_Expansion2.dll` resolves them dynamically at runtime via `GetModuleHandleA("version.dll")` + `GetProcAddress`, so either DLL can be updated or run independently with zero hard link coupling.
