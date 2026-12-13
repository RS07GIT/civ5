//! Civ5TurboNet Management, Installer, Crash Analyzer & Performance Reporter CLI.

mod map_scaler;

use civ5_protocol::{
    CrashReport, HostPresetConfig, LogEntry, RecoveryManifest, TurboNetConfig, TurnTimingRecord,
};
use std::collections::HashMap;
use std::path::{Path, PathBuf};
use std::process::Command;

const DEFAULT_STEAM_CIV5: &str =
    r"C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V";
const PROXY_DLL_NAME: &str = "msimg32.dll";
const LEGACY_PROXY_DLL_NAME: &str = "version.dll";
const GAMECORE_REL: &str = r"Assets\DLC\Expansion2\CvGameCore_Expansion2.dll";
const HOST_PRESET_LUA_REL: &str = r"Assets\UI\FrontEnd\Multiplayer\TurboNetHostPreset.lua";
const MP_UI_FILES: &[&str] = &[
    r"FrontEnd\Multiplayer\StagingRoom.lua",
    r"FrontEnd\Multiplayer\StagingRoom.xml",
    r"FrontEnd\Multiplayer\GameSetup\MPGameSetupScreen.lua",
    r"FrontEnd\Multiplayer\GameSetup\MPGameSetupScreen.xml",
    r"FrontEnd\Multiplayer\GameSetup\MPGameOptions.lua",
];

fn detect_game_dir(override_dir: Option<&str>) -> PathBuf {
    if let Some(d) = override_dir {
        return PathBuf::from(d);
    }
    if let Ok(env_d) = std::env::var("CIV5_DIR") {
        return PathBuf::from(env_d);
    }
    PathBuf::from(DEFAULT_STEAM_CIV5)
}

fn detect_dist_dir(override_dir: Option<&str>) -> PathBuf {
    if let Some(d) = override_dir {
        return PathBuf::from(d);
    }
    if let Ok(exe) = std::env::current_exe() {
        if let Some(p) = exe.parent() {
            if p.join(PROXY_DLL_NAME).exists() {
                return p.to_path_buf();
            }
        }
    }
    PathBuf::from("dist")
}

fn find_arg(args: &[String], flag: &str) -> Option<String> {
    args.windows(2)
        .find(|w| w[0] == flag)
        .map(|w| w[1].clone())
}

fn has_flag(args: &[String], flag: &str) -> bool {
    args.iter().any(|a| a == flag)
}

fn print_usage() {
    println!(
        "civ5-cli — Civ5TurboNet Installer, Launcher & Diagnostics\n\n\
         Commands:\n\
           status        [--game-dir PATH]\n\
           install       [--game-dir PATH] [--dist-dir PATH] [--force-config]\n\
           uninstall     [--game-dir PATH]\n\
           host          [--room CODE --relay HOST:PORT] [--player NAME] [--password PASS]\n\
                         [--preset earth2x-43|off] [--ai-slots N] [--open-slots N] [--city-states N]\n\
                         [--map FILE] [--no-auto-apply] [--game-dir PATH] [--launch]\n\
           join          --room CODE --relay HOST:PORT [--player NAME] [--password PASS] [--game-dir PATH] [--launch]\n\
           analyze-crash [--log-dir PATH] [--game-dir PATH]\n\
           perf-report   [--log-dir PATH] [--game-dir PATH]\n\
           scale-map     <INPUT.Civ5Map> <OUTPUT.Civ5Map> [--area-scale F | --scale F | --width W --height H]\n\
                         [--tsl-xml PATH] [--minor-tsl-xml PATH] [--tsl-table NAME] [--tsl-out PATH]\n\
                         [--name TITLE] [--smooth N] [--seed N] [--no-chokepoints]\n"
    );
}

fn cmd_status(args: &[String]) {
    let game_dir = detect_game_dir(find_arg(args, "--game-dir").as_deref());
    let exe_dx11 = game_dir.join("CivilizationV_DX11.exe");
    let proxy_dll = game_dir.join(PROXY_DLL_NAME);
    let cfg_path = game_dir.join("civ5-turbonet.toml");
    let gamecore = game_dir.join(GAMECORE_REL);
    let backup = game_dir.join("Civ5TurboNetBackups").join("CvGameCore_Expansion2.vanilla.dll");
    let preset_lua = game_dir.join(HOST_PRESET_LUA_REL);
    let ui_backup_ok = MP_UI_FILES
        .iter()
        .all(|rel| game_dir.join("Civ5TurboNetBackups").join("ui").join(rel).exists());

    println!("=== Civ5TurboNet Status ===");
    println!("Game directory:     {}", game_dir.display());
    println!("DX11 executable:    {}", if exe_dx11.exists() { "FOUND" } else { "MISSING" });
    println!("Proxy msimg32.dll:  {}", if proxy_dll.exists() { "INSTALLED" } else { "not installed" });
    println!("Config file:        {}", if cfg_path.exists() { "PRESENT" } else { "missing (defaults active)" });
    println!("GameCore Exp2 DLL:  {}", if gamecore.exists() { "FOUND" } else { "MISSING" });
    println!("Vanilla DLL backup: {}", if backup.exists() { "SAFE BACKUP PRESENT" } else { "none yet" });
    println!(
        "MP Auto-Fill UI:    {} (vanilla UI backup: {})",
        if preset_lua.exists() { "INSTALLED" } else { "not installed" },
        if ui_backup_ok { "SAFE BACKUP PRESENT" } else { "none yet" }
    );

    if cfg_path.exists() {
        let (cfg, err) = TurboNetConfig::load_or_default(&cfg_path);
        if let Some(e) = err {
            println!("Config warning:     {e}");
        } else {
            println!(
                "Multiplayer tunnel: enabled={}, relay={}, room='{}', player='{}'",
                cfg.multiplayer.enabled,
                cfg.multiplayer.relay_addr,
                cfg.multiplayer.room_code,
                cfg.multiplayer.player_name
            );
            println!(
                "Camera zoom-out:    enabled={}, max_zoom={}x, far_clip={}x, no_horizon_fog={}",
                cfg.camera.enabled,
                cfg.camera.max_zoom_multiplier,
                cfg.camera.far_clip_multiplier,
                cfg.camera.disable_horizon_fog
            );
            println!(
                "Ultrawide support:  enabled={}, hor_plus_fov={}, fov_scale={}, leaderheads={}",
                cfg.ultrawide.enabled,
                cfg.ultrawide.hor_plus_fov,
                cfg.ultrawide.fov_scale,
                cfg.ultrawide.ultrawide_leaderheads
            );
            println!(
                "Engine limits:      enabled={}, large_maps_256x156={}, major_civs_43={}",
                cfg.engine_limits.enabled,
                cfg.engine_limits.unlock_large_maps,
                cfg.engine_limits.unlock_43_major_civs
            );
            println!(
                "Host MP preset:     preset='{}', auto_apply={}, total={}, ai={}, open={}, cs={}, map='{}'",
                cfg.host_preset.preset_name,
                cfg.host_preset.auto_apply,
                cfg.host_preset.total_major_slots(),
                cfg.host_preset.ai_slots,
                cfg.host_preset.open_human_slots,
                cfg.host_preset.city_states,
                cfg.host_preset.map_file
            );
        }
    }
}

fn write_host_preset_lua(game_dir: &Path, preset: &HostPresetConfig) -> Result<(), String> {
    let dst = game_dir.join(HOST_PRESET_LUA_REL);
    if let Some(parent) = dst.parent() {
        std::fs::create_dir_all(parent)
            .map_err(|e| format!("Failed creating {}: {e}", parent.display()))?;
    }
    std::fs::write(&dst, preset.to_lua_module())
        .map_err(|e| format!("Failed writing {}: {e}", dst.display()))
}

fn install_mp_ui_overlays(game_dir: &Path, dist_dir: &Path) -> Result<usize, String> {
    let ui_src = if dist_dir.join("ui").exists() {
        Some(dist_dir.join("ui"))
    } else if PathBuf::from("assets").join("ui").exists() {
        Some(PathBuf::from("assets").join("ui"))
    } else {
        None
    };

    let Some(src_root) = ui_src else {
        return Ok(0);
    };

    let mut installed = 0usize;
    let backup_root = game_dir.join("Civ5TurboNetBackups").join("ui");
    for rel in MP_UI_FILES {
        let src = src_root.join(rel);
        if !src.exists() {
            continue;
        }
        let dst = game_dir.join("Assets").join("UI").join(rel);
        let backup = backup_root.join(rel);
        if dst.exists() && !backup.exists() {
            if let Some(p) = backup.parent() {
                std::fs::create_dir_all(p)
                    .map_err(|e| format!("Failed creating UI backup dir {}: {e}", p.display()))?;
            }
            std::fs::copy(&dst, &backup)
                .map_err(|e| format!("Failed backing up vanilla UI {}: {e}", dst.display()))?;
        }
        if let Some(p) = dst.parent() {
            std::fs::create_dir_all(p)
                .map_err(|e| format!("Failed creating UI dir {}: {e}", p.display()))?;
        }
        std::fs::copy(&src, &dst)
            .map_err(|e| format!("Failed installing UI overlay {}: {e}", dst.display()))?;
        installed += 1;
    }
    Ok(installed)
}

fn restore_mp_ui_overlays(game_dir: &Path) -> Result<usize, String> {
    let backup_root = game_dir.join("Civ5TurboNetBackups").join("ui");
    let mut restored = 0usize;
    for rel in MP_UI_FILES {
        let backup = backup_root.join(rel);
        let dst = game_dir.join("Assets").join("UI").join(rel);
        if backup.exists() {
            std::fs::copy(&backup, &dst)
                .map_err(|e| format!("Failed restoring vanilla UI {}: {e}", dst.display()))?;
            restored += 1;
        }
    }
    let preset_lua = game_dir.join(HOST_PRESET_LUA_REL);
    if preset_lua.exists() {
        std::fs::remove_file(&preset_lua)
            .map_err(|e| format!("Failed removing {}: {e}", preset_lua.display()))?;
    }
    Ok(restored)
}

fn cmd_install(args: &[String]) -> Result<(), String> {
    let game_dir = detect_game_dir(find_arg(args, "--game-dir").as_deref());
    let dist_dir = detect_dist_dir(find_arg(args, "--dist-dir").as_deref());
    let force_cfg = has_flag(args, "--force-config");

    if !game_dir.join("CivilizationV_DX11.exe").exists() {
        return Err(format!(
            "CivilizationV_DX11.exe not found in {}",
            game_dir.display()
        ));
    }

    let src_proxy = dist_dir.join(PROXY_DLL_NAME);
    if !src_proxy.exists() {
        return Err(format!(
            "Built proxy DLL not found at {}. Run scripts/build-all.ps1 first.",
            src_proxy.display()
        ));
    }

    // Remove legacy version.dll if left over from an earlier install
    let legacy_proxy = game_dir.join(LEGACY_PROXY_DLL_NAME);
    if legacy_proxy.exists() {
        let _ = std::fs::remove_file(&legacy_proxy);
        println!("[install] Removed legacy {}", legacy_proxy.display());
    }

    let dst_proxy = game_dir.join(PROXY_DLL_NAME);
    std::fs::copy(&src_proxy, &dst_proxy)
        .map_err(|e| format!("Failed copying {PROXY_DLL_NAME}: {e}"))?;
    println!("[install] Installed {PROXY_DLL_NAME} -> {}", dst_proxy.display());
    let src_proxy_pdb = dist_dir.join("msimg32.pdb");
    if src_proxy_pdb.exists() {
        let _ = std::fs::copy(&src_proxy_pdb, game_dir.join("msimg32.pdb"));
    }

    // Optional optimized CvGameCore_Expansion2.dll with guaranteed pristine vanilla backup
    let src_gc = dist_dir.join("CvGameCore_Expansion2.dll");
    let dst_gc = game_dir.join(GAMECORE_REL);
    if src_gc.exists() && dst_gc.exists() {
        let backup_dir = game_dir.join("Civ5TurboNetBackups");
        let _ = std::fs::create_dir_all(&backup_dir);
        let backup_gc = backup_dir.join("CvGameCore_Expansion2.vanilla.dll");
        if !backup_gc.exists() {
            std::fs::copy(&dst_gc, &backup_gc)
                .map_err(|e| format!("Failed backing up vanilla CvGameCore_Expansion2.dll: {e}"))?;
            println!("[install] Backed up pristine vanilla GameCore DLL -> {}", backup_gc.display());
        }
        std::fs::copy(&src_gc, &dst_gc)
            .map_err(|e| format!("Failed installing optimized CvGameCore_Expansion2.dll: {e}"))?;
        println!("[install] Installed optimized CvGameCore_Expansion2.dll -> {}", dst_gc.display());
        let src_pdb = dist_dir.join("CvGameCore_Expansion2.pdb");
        if src_pdb.exists() {
            let _ = std::fs::copy(&src_pdb, dst_gc.with_extension("pdb"));
        }
    }

    // Install bundled 2x Giant Earth map into user's Civ 5 Maps directory if available
    let map_name = "Earth_Giant_2x_TurboNet.Civ5Map";
    let src_map = if dist_dir.join(map_name).exists() {
        Some(dist_dir.join(map_name))
    } else if PathBuf::from("assets").join("maps").join(map_name).exists() {
        Some(PathBuf::from("assets").join("maps").join(map_name))
    } else {
        None
    };
    if let Some(src_m) = src_map {
        if let Ok(profile) = std::env::var("USERPROFILE") {
            let maps_dir = PathBuf::from(profile)
                .join("Documents")
                .join("My Games")
                .join("Sid Meier's Civilization 5")
                .join("Maps");
            let _ = std::fs::create_dir_all(&maps_dir);
            let dst_m = maps_dir.join(map_name);
            match std::fs::copy(&src_m, &dst_m) {
                Ok(_) => println!("[install] Installed 2x Giant Earth map -> {}", dst_m.display()),
                Err(e) => println!("[install] Warning: could not copy {map_name}: {e}"),
            }
        }
    }

    let cfg_dst = game_dir.join("civ5-turbonet.toml");
    let active_cfg = if !cfg_dst.exists() || force_cfg {
        let cfg = TurboNetConfig::default();
        cfg.save(&cfg_dst)?;
        println!("[install] Wrote default config -> {}", cfg_dst.display());
        cfg
    } else {
        println!("[install] Preserved existing config -> {}", cfg_dst.display());
        TurboNetConfig::load_or_default(&cfg_dst).0
    };

    // Install Multiplayer Auto-Fill & 43-Civ Staging Room UI overlays (with pristine vanilla backup)
    let ui_count = install_mp_ui_overlays(&game_dir, &dist_dir)?;
    if ui_count > 0 {
        write_host_preset_lua(&game_dir, &active_cfg.host_preset)?;
        println!(
            "[install] Installed {ui_count} MP Auto-Fill UI files + {} (vanilla UI backed up)",
            HOST_PRESET_LUA_REL
        );
    }

    Ok(())
}

fn cmd_uninstall(args: &[String]) -> Result<(), String> {
    let game_dir = detect_game_dir(find_arg(args, "--game-dir").as_deref());
    for name in [PROXY_DLL_NAME, LEGACY_PROXY_DLL_NAME, "msimg32.pdb", "version.pdb"] {
        let proxy = game_dir.join(name);
        if proxy.exists() {
            std::fs::remove_file(&proxy).map_err(|e| format!("Failed removing {name}: {e}"))?;
            println!("[uninstall] Removed {}", proxy.display());
        }
    }

    let backup_gc = game_dir
        .join("Civ5TurboNetBackups")
        .join("CvGameCore_Expansion2.vanilla.dll");
    let dst_gc = game_dir.join(GAMECORE_REL);
    if backup_gc.exists() {
        std::fs::copy(&backup_gc, &dst_gc)
            .map_err(|e| format!("Failed restoring vanilla GameCore DLL: {e}"))?;
        println!("[uninstall] Restored pristine vanilla CvGameCore_Expansion2.dll");
    }

    let restored_ui = restore_mp_ui_overlays(&game_dir)?;
    if restored_ui > 0 {
        println!("[uninstall] Restored {restored_ui} pristine vanilla Multiplayer UI files & removed TurboNetHostPreset.lua");
    }
    Ok(())
}

fn apply_host_preset_args(preset: &mut HostPresetConfig, args: &[String]) -> Result<bool, String> {
    let preset_arg = find_arg(args, "--preset");
    let ai_arg = find_arg(args, "--ai-slots");
    let open_arg = find_arg(args, "--open-slots");
    let cs_arg = find_arg(args, "--city-states");
    let map_arg = find_arg(args, "--map");
    let no_auto = has_flag(args, "--no-auto-apply");

    let touched = preset_arg.is_some()
        || ai_arg.is_some()
        || open_arg.is_some()
        || cs_arg.is_some()
        || map_arg.is_some()
        || no_auto;
    if !touched {
        return Ok(false);
    }

    let mut applied_earth43 = false;
    if let Some(ref name) = preset_arg {
        match name.to_ascii_lowercase().as_str() {
            "earth2x-43" | "earth2x" | "43" => {
                preset.preset_name = "earth2x-43".to_string();
                preset.map_file = "Earth_Giant_2x_TurboNet.Civ5Map".to_string();
                preset.open_human_slots = 0;
                preset.ai_slots = HostPresetConfig::MAX_MAJOR_CIVS - 1;
                preset.city_states = HostPresetConfig::MAX_CITY_STATES;
                preset.auto_apply = true;
                applied_earth43 = true;
            }
            "off" | "none" | "default" => {
                preset.auto_apply = false;
            }
            other => {
                preset.preset_name = other.to_string();
                preset.auto_apply = true;
            }
        }
    }

    if let Some(open_s) = open_arg {
        let open = open_s
            .parse::<u32>()
            .map_err(|_| format!("invalid --open-slots '{open_s}'"))?;
        preset.open_human_slots = open.min(HostPresetConfig::MAX_MAJOR_CIVS - 1);
        preset.auto_apply = true;
        // If user asked for `--preset earth2x-43 --open-slots N` without explicit `--ai-slots`,
        // automatically keep total at 43 (1 host + N open + remaining AI).
        if applied_earth43 && ai_arg.is_none() {
            preset.ai_slots =
                (HostPresetConfig::MAX_MAJOR_CIVS - 1).saturating_sub(preset.open_human_slots);
        }
    }

    if let Some(ai_s) = ai_arg {
        let ai = ai_s
            .parse::<u32>()
            .map_err(|_| format!("invalid --ai-slots '{ai_s}'"))?;
        let max_ai = (HostPresetConfig::MAX_MAJOR_CIVS - 1).saturating_sub(preset.open_human_slots);
        preset.ai_slots = ai.min(max_ai);
        if preset_arg.is_none() {
            preset.preset_name = "custom".to_string();
        }
        preset.auto_apply = true;
    }

    if let Some(cs_s) = cs_arg {
        let cs = cs_s
            .parse::<u32>()
            .map_err(|_| format!("invalid --city-states '{cs_s}'"))?;
        preset.city_states = cs.min(HostPresetConfig::MAX_CITY_STATES);
        preset.auto_apply = true;
    }

    if let Some(m) = map_arg {
        preset.map_file = m;
        preset.auto_apply = true;
    }

    if no_auto {
        preset.auto_apply = false;
    }

    Ok(true)
}

fn cmd_configure_mp(args: &[String], role: &str) -> Result<(), String> {
    let game_dir = detect_game_dir(find_arg(args, "--game-dir").as_deref());
    let room_opt = find_arg(args, "--room");
    let relay_opt = find_arg(args, "--relay");
    let player = find_arg(args, "--player").unwrap_or_else(|| role.to_string());
    let password = find_arg(args, "--password").unwrap_or_default();

    let cfg_path = game_dir.join("civ5-turbonet.toml");
    let (mut cfg, _) = TurboNetConfig::load_or_default(&cfg_path);

    let preset_updated = if role == "host" {
        apply_host_preset_args(&mut cfg.host_preset, args)?
    } else {
        false
    };

    let configure_tunnel = room_opt.is_some() || relay_opt.is_some() || role == "join";
    if configure_tunnel {
        let room = room_opt.ok_or("Missing required --room CODE")?;
        let relay = relay_opt.ok_or("Missing required --relay HOST:PORT")?;
        cfg.multiplayer.enabled = true;
        cfg.multiplayer.room_code = room.clone();
        cfg.multiplayer.relay_addr = relay.clone();
        cfg.multiplayer.player_name = player.clone();
        cfg.multiplayer.room_password = password;
        println!(
            "[{role}] Configured LAN-over-Internet: room='{room}' relay='{relay}' player='{player}'"
        );
    } else if !preset_updated {
        return Err(
            "Missing required --room CODE --relay HOST:PORT (or host preset flags like --preset earth2x-43 / --ai-slots N / --city-states N)"
                .into(),
        );
    }

    cfg.save(&cfg_path)?;

    if role == "host" {
        if game_dir.join("Assets").join("UI").exists() {
            write_host_preset_lua(&game_dir, &cfg.host_preset)?;
        }
        if preset_updated {
            println!(
                "[host] Configured host preset '{}': auto_apply={}, total={} Major Civs (1 Host + {} Open + {} AI), {} City-States, map='{}'",
                cfg.host_preset.preset_name,
                cfg.host_preset.auto_apply,
                cfg.host_preset.total_major_slots(),
                cfg.host_preset.open_human_slots,
                cfg.host_preset.ai_slots,
                cfg.host_preset.city_states,
                cfg.host_preset.map_file
            );
        }
    }
    println!("[{role}] Next: Open Civ 5 -> Multiplayer -> Local Network (LAN).");

    if has_flag(args, "--launch") {
        let exe = game_dir.join("CivilizationV_DX11.exe");
        if !exe.exists() {
            return Err(format!("Cannot launch: {} not found", exe.display()));
        }
        Command::new(&exe)
            .current_dir(&game_dir)
            .env("SteamAppId", "8930")
            .env("SteamGameId", "8930")
            .spawn()
            .map_err(|e| format!("Failed launching Civ 5: {e}"))?;
        println!("[{role}] Launched {}", exe.display());
    }
    Ok(())
}

fn resolve_log_dir(args: &[String]) -> PathBuf {
    if let Some(d) = find_arg(args, "--log-dir") {
        return PathBuf::from(d);
    }
    detect_game_dir(find_arg(args, "--game-dir").as_deref()).join("Civ5TurboNetLogs")
}

fn cmd_analyze_crash(args: &[String]) -> Result<(), String> {
    let log_dir = resolve_log_dir(args);
    let crash_dir = log_dir.join("crashes");
    let mut reports: Vec<PathBuf> = std::fs::read_dir(&crash_dir)
        .map_err(|_| format!("No crash directory found at {}", crash_dir.display()))?
        .flatten()
        .map(|e| e.path())
        .filter(|p| p.extension().and_then(|e| e.to_str()) == Some("json"))
        .collect();
    reports.sort();
    let latest = reports
        .last()
        .ok_or_else(|| format!("No crash JSON reports found in {}", crash_dir.display()))?;

    let raw = std::fs::read_to_string(latest).map_err(|e| format!("Read error: {e}"))?;
    let r: CrashReport = serde_json::from_str(&raw).map_err(|e| format!("Parse error: {e}"))?;

    println!("=== Civ5TurboNet Crash Analysis ({}) ===", latest.display());
    println!("Exception:      {} ({})", r.exception_name, r.exception_code);
    println!("Fault location: {} ({})", r.exception_address, r.module_location);
    println!(
        "Memory (32-bit): {}/{} MB virtual | {} MB working set | {} MB private",
        r.memory.virtual_used_mb,
        r.memory.virtual_total_mb,
        r.memory.working_set_mb,
        r.memory.private_commit_mb
    );
    if r.memory.virtual_used_mb >= 3500 {
        println!("DIAGNOSIS HINT: Virtual memory was near the 32-bit 4GB LAA ceiling (likely OOM).");
    }
    println!(
        "Game state:     Turn {} | Player {} ({}) | Phase {} | Units {} | Cities {}",
        r.game_state.game_turn,
        r.game_state.active_player,
        r.game_state.active_player_name,
        r.game_state.phase,
        r.game_state.num_units,
        r.game_state.num_cities
    );
    println!(
        "Sync seeds:     Soren=0x{:08X} Map=0x{:08X} Checksum=0x{:016X}",
        r.game_state.rand_seed_soren, r.game_state.rand_seed_map, r.game_state.sync_checksum
    );
    if let Some(ref dmp) = r.minidump_path {
        println!("Minidump:       {dmp}");
    }
    println!("\nTop stack frames:");
    for f in r.stack_trace.iter().take(12) {
        println!("  {f}");
    }

    let recovery_path = log_dir.join("last_session_recovery.json");
    if let Ok(rec_raw) = std::fs::read_to_string(&recovery_path) {
        if let Ok(rec) = serde_json::from_str::<RecoveryManifest>(&rec_raw) {
            println!("\n=== Multiplayer Recovery Plan ===");
            for step in rec.recovery_instructions {
                println!("  {step}");
            }
        }
    }
    Ok(())
}

fn cmd_perf_report(args: &[String]) -> Result<(), String> {
    let log_dir = resolve_log_dir(args);
    let mut jsonls: Vec<PathBuf> = std::fs::read_dir(&log_dir)
        .map_err(|_| format!("No log directory found at {}", log_dir.display()))?
        .flatten()
        .map(|e| e.path())
        .filter(|p| p.extension().and_then(|e| e.to_str()) == Some("jsonl"))
        .collect();
    jsonls.sort();
    let latest = jsonls
        .last()
        .ok_or_else(|| format!("No .jsonl logs found in {}", log_dir.display()))?;

    let content = std::fs::read_to_string(latest).map_err(|e| format!("Read error: {e}"))?;
    let mut turns: Vec<TurnTimingRecord> = Vec::new();
    let mut sub_totals: HashMap<String, (u64, u64)> = HashMap::new();

    for line in content.lines() {
        if let Ok(entry) = serde_json::from_str::<LogEntry>(line) {
            if entry.subsystem == "PERF" {
                if let Some(fields) = entry.fields {
                    if let Ok(rec) = serde_json::from_value::<TurnTimingRecord>(fields) {
                        for s in &rec.subsystems {
                            let e = sub_totals.entry(s.name.clone()).or_insert((0, 0));
                            e.0 += s.duration_us;
                            e.1 += s.calls as u64;
                        }
                        turns.push(rec);
                    }
                }
            }
        }
    }

    println!("=== Civ5TurboNet Performance Report ({}) ===", latest.display());
    println!("Recorded player turns: {}", turns.len());
    if turns.is_empty() {
        println!("No turn timing records found yet. Play a game with the optimized GameCore DLL installed.");
        return Ok(());
    }

    let total_us: u64 = turns.iter().map(|t| t.total_us).sum();
    let avg_ms = (total_us as f64 / turns.len() as f64) / 1000.0;
    turns.sort_by(|a, b| b.total_us.cmp(&a.total_us));
    println!("Average player turn:   {avg_ms:.2} ms");
    println!("\nSlowest 10 player turns:");
    for t in turns.iter().take(10) {
        println!(
            "  Turn {:>4} | Player {:>2} ({}) | {:>8.2} ms",
            t.game_turn,
            t.player_id,
            if t.is_human { "Human" } else { "AI" },
            t.total_us as f64 / 1000.0
        );
    }

    let mut subs: Vec<(String, u64, u64)> = sub_totals
        .into_iter()
        .map(|(k, (us, calls))| (k, us, calls))
        .collect();
    subs.sort_by(|a, b| b.1.cmp(&a.1));
    println!("\nTop AI Subsystems by Cumulative CPU Time:");
    for (name, us, calls) in subs.iter().take(15) {
        println!(
            "  {:<28} {:>10.2} ms  ({} calls)",
            name,
            *us as f64 / 1000.0,
            calls
        );
    }
    Ok(())
}

fn cmd_scale_map(args: &[String]) -> Result<(), String> {
    let positional: Vec<&str> = args
        .iter()
        .enumerate()
        .filter(|(i, a)| {
            if a.starts_with("--") {
                return false;
            }
            if *i > 0 {
                let prev = args[*i - 1].as_str();
                if matches!(
                    prev,
                    "--area-scale"
                        | "--scale"
                        | "--width"
                        | "--height"
                        | "--tsl-xml"
                        | "--minor-tsl-xml"
                        | "--tsl-table"
                        | "--tsl-out"
                        | "--name"
                        | "--smooth"
                        | "--seed"
                ) {
                    return false;
                }
            }
            true
        })
        .map(|(_, a)| a.as_str())
        .collect();

    if positional.len() < 2 {
        return Err(
            "Usage: civ5-cli scale-map <INPUT.Civ5Map> <OUTPUT.Civ5Map> [--area-scale F | --scale F | --width W --height H]"
                .into(),
        );
    }

    let in_path = PathBuf::from(positional[0]);
    let out_path = PathBuf::from(positional[1]);
    let src = map_scaler::Civ5Map::load(&in_path)?;

    let (target_width, target_height) = if let (Some(w), Some(h)) =
        (find_arg(args, "--width"), find_arg(args, "--height"))
    {
        (
            w.parse::<u32>().map_err(|_| format!("invalid --width '{w}'"))?,
            h.parse::<u32>().map_err(|_| format!("invalid --height '{h}'"))?,
        )
    } else if let Some(s) = find_arg(args, "--scale") {
        let f = s.parse::<f64>().map_err(|_| format!("invalid --scale '{s}'"))?;
        if f <= 0.0 {
            return Err("--scale must be positive".into());
        }
        let w = ((src.width as f64 * f).round() as u32).max(8);
        let h = (((src.height as f64 * f).round() as u32) & !1).max(8);
        (w, h)
    } else {
        let area_f = find_arg(args, "--area-scale")
            .map(|s| s.parse::<f64>().map_err(|_| format!("invalid --area-scale '{s}'")))
            .transpose()?
            .unwrap_or(2.0);
        if area_f <= 0.0 {
            return Err("--area-scale must be positive".into());
        }
        let lin = area_f.sqrt();
        let w = (((src.width as f64 * lin).round() as u32) & !1).max(8);
        let h = (((src.height as f64 * lin).round() as u32) & !1).max(8);
        (w, h)
    };

    let smooth_passes = find_arg(args, "--smooth")
        .map(|s| s.parse::<u32>().map_err(|_| format!("invalid --smooth '{s}'")))
        .transpose()?
        .unwrap_or(2);
    let seed = find_arg(args, "--seed")
        .map(|s| s.parse::<u64>().map_err(|_| format!("invalid --seed '{s}'")))
        .transpose()?
        .unwrap_or(0xC1F5_2026);
    let table_substr = find_arg(args, "--tsl-table").unwrap_or_else(|| "YagemStartPosition".into());

    let mut tsl_entries = Vec::new();
    if let Some(p) = find_arg(args, "--tsl-xml") {
        let xml = std::fs::read_to_string(&p)
            .map_err(|e| format!("failed to read --tsl-xml '{p}': {e}"))?;
        tsl_entries.extend(map_scaler::parse_ynaemp_tsl_xml(&xml, &table_substr, false));
    }
    if let Some(p) = find_arg(args, "--minor-tsl-xml") {
        let xml = std::fs::read_to_string(&p)
            .map_err(|e| format!("failed to read --minor-tsl-xml '{p}': {e}"))?;
        tsl_entries.extend(map_scaler::parse_ynaemp_tsl_xml(&xml, &table_substr, true));
    }

    let opts = map_scaler::ScaleOptions {
        target_width,
        target_height,
        smooth_passes,
        preserve_chokepoints: !has_flag(args, "--no-chokepoints"),
        map_name: find_arg(args, "--name"),
        description: None,
        seed,
        tsl_entries,
    };

    let (dst, rep) = map_scaler::scale_map(&src, &opts)?;
    dst.save(&out_path)?;

    if let Some(tsl_out) = find_arg(args, "--tsl-out") {
        let json = serde_json::to_string_pretty(&rep)
            .map_err(|e| format!("failed to serialize scale report: {e}"))?;
        std::fs::write(&tsl_out, json)
            .map_err(|e| format!("failed to write --tsl-out '{tsl_out}': {e}"))?;
        println!("[scale-map] Wrote TSL & scale report -> {tsl_out}");
    }

    println!("=== Civ5TurboNet Map Upscaler ===");
    println!("Input:         {} ({}x{} = {} plots)", in_path.display(), rep.src_width, rep.src_height, rep.src_plots);
    println!("Output:        {} ({}x{} = {} plots, {:.2}x area)", out_path.display(), rep.dst_width, rep.dst_height, rep.dst_plots, rep.area_ratio);
    println!("Land tiles:    {} -> {}", rep.src_land_plots, rep.dst_land_plots);
    println!("River edges:   {} -> {} (continuous dual-vertex rerouted)", rep.src_river_edges, rep.dst_river_edges);
    println!("Wonders:       {} -> {}", rep.src_wonders, rep.dst_wonders);
    println!("Resources:     {} -> {}", rep.src_resources, rep.dst_resources);
    println!("Start plots:   {} major, {} minor (TSL mapped: {})", rep.major_starts_placed, rep.minor_starts_placed, rep.tsl_scaled.len());
    for w in &rep.warnings {
        println!("WARNING:       {w}");
    }
    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let Some(cmd) = args.first().map(|s| s.as_str()) else {
        print_usage();
        return;
    };
    let rest = &args[1..];

    let res = match cmd {
        "status" => {
            cmd_status(rest);
            Ok(())
        }
        "install" => cmd_install(rest),
        "uninstall" => cmd_uninstall(rest),
        "host" => cmd_configure_mp(rest, "host"),
        "join" => cmd_configure_mp(rest, "join"),
        "analyze-crash" => cmd_analyze_crash(rest),
        "perf-report" => cmd_perf_report(rest),
        "scale-map" => cmd_scale_map(rest),
        "--help" | "-h" | "help" => {
            print_usage();
            Ok(())
        }
        other => Err(format!("Unknown command '{other}'. Run `civ5-cli --help`.")),
    };

    if let Err(e) = res {
        eprintln!("Error: {e}");
        std::process::exit(1);
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn s(v: &[&str]) -> Vec<String> {
        v.iter().map(|x| x.to_string()).collect()
    }

    #[test]
    fn host_preset_earth2x_43_and_open_slots() {
        let mut p = HostPresetConfig::default();
        let touched = apply_host_preset_args(
            &mut p,
            &s(&["--preset", "earth2x-43", "--open-slots", "2"]),
        )
        .unwrap();
        assert!(touched);
        assert!(p.auto_apply);
        assert_eq!(p.preset_name, "earth2x-43");
        assert_eq!(p.open_human_slots, 2);
        assert_eq!(p.ai_slots, 40);
        assert_eq!(p.total_major_slots(), 43);
        assert_eq!(p.city_states, 20);
        assert_eq!(p.map_file, "Earth_Giant_2x_TurboNet.Civ5Map");
    }

    #[test]
    fn host_preset_custom_ai_and_cs_clamping() {
        let mut p = HostPresetConfig::default();
        let touched = apply_host_preset_args(
            &mut p,
            &s(&["--ai-slots", "99", "--city-states", "99"]),
        )
        .unwrap();
        assert!(touched);
        assert!(p.auto_apply);
        assert_eq!(p.ai_slots, 42);
        assert_eq!(p.city_states, 20);
        assert_eq!(p.total_major_slots(), 43);
    }

    #[test]
    fn ui_overlay_backup_and_restore_roundtrip() {
        let tmp = std::env::temp_dir().join("civ5_turbonet_ui_roundtrip_test");
        let _ = std::fs::remove_dir_all(&tmp);
        let game = tmp.join("game");
        let dist = tmp.join("dist");

        for rel in MP_UI_FILES {
            let vanilla_dst = game.join("Assets").join("UI").join(rel);
            std::fs::create_dir_all(vanilla_dst.parent().unwrap()).unwrap();
            std::fs::write(&vanilla_dst, format!("VANILLA:{rel}")).unwrap();

            let mod_src = dist.join("ui").join(rel);
            std::fs::create_dir_all(mod_src.parent().unwrap()).unwrap();
            std::fs::write(&mod_src, format!("TURBONET:{rel}")).unwrap();
        }

        let installed = install_mp_ui_overlays(&game, &dist).unwrap();
        assert_eq!(installed, MP_UI_FILES.len());
        write_host_preset_lua(&game, &HostPresetConfig::default()).unwrap();
        assert!(game.join(HOST_PRESET_LUA_REL).exists());

        for rel in MP_UI_FILES {
            let content = std::fs::read_to_string(game.join("Assets").join("UI").join(rel)).unwrap();
            assert_eq!(content, format!("TURBONET:{rel}"));
        }

        // Second install must preserve pristine vanilla backup
        let _ = install_mp_ui_overlays(&game, &dist).unwrap();

        let restored = restore_mp_ui_overlays(&game).unwrap();
        assert_eq!(restored, MP_UI_FILES.len());
        assert!(!game.join(HOST_PRESET_LUA_REL).exists());

        for rel in MP_UI_FILES {
            let content = std::fs::read_to_string(game.join("Assets").join("UI").join(rel)).unwrap();
            assert_eq!(content, format!("VANILLA:{rel}"));
        }

        let _ = std::fs::remove_dir_all(&tmp);
    }
}
