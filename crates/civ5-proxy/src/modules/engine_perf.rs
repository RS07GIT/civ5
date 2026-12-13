//! Engine-level late-game performance & health monitoring module.
//!
//! - Enables Windows Low-Fragmentation Heap (LFH) across process heaps to reduce 32-bit heap
//!   fragmentation during long late-game sessions on large maps
//! - Configures 1ms multimedia timer resolution (`timeBeginPeriod(1)`) cleanly restored on exit
//! - Runs a low-overhead background watchdog that monitors 32-bit virtual memory headroom
//!   (warning before Civ 5 hits the 4GB LAA OOM crash wall) and flags AI turn / frame stalls

use crate::logger;
use crate::modules::crash_guard::capture_memory_snapshot;
use crate::modules::{HookModule, ModuleContext};
use crate::state::{ms_since_last_progress, snapshot_game_state};
use crate::win32::{
    timeBeginPeriod, timeEndPeriod, GetProcessHeaps, HeapSetInformation, DWORD, HANDLE,
    HEAP_COMPATIBILITY_INFORMATION, LPVOID,
};
use civ5_protocol::TurboNetConfig;
use std::sync::atomic::{AtomicBool, Ordering};
use std::time::Duration;

static SHUTDOWN: AtomicBool = AtomicBool::new(false);
static TIMER_ACTIVE: AtomicBool = AtomicBool::new(false);

pub struct EnginePerfModule;

impl HookModule for EnginePerfModule {
    fn name(&self) -> &'static str {
        "engine_perf"
    }

    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool {
        cfg.performance.enabled
    }

    fn init(&self, ctx: &ModuleContext) -> Result<(), String> {
        if ctx.config.performance.enable_lfh {
            let enabled_count = enable_low_fragmentation_heaps();
            logger::info(
                "PERF",
                &format!("Enabled Windows Low-Fragmentation Heap (LFH) on {enabled_count} process heap(s)"),
            );
        }

        if ctx.config.performance.high_res_timer {
            unsafe {
                if timeBeginPeriod(1) == 0 {
                    TIMER_ACTIVE.store(true, Ordering::Relaxed);
                    logger::info("PERF", "Enabled 1ms multimedia timer resolution");
                }
            }
        }

        let mem_warn_mb = ctx.config.performance.memory_warn_mb;
        let stall_ms = ctx.config.crash_guard.stall_watchdog_ms;
        SHUTDOWN.store(false, Ordering::Relaxed);

        let _ = std::thread::Builder::new()
            .name("civ5-perf-watchdog".into())
            .spawn(move || watchdog_loop(mem_warn_mb, stall_ms));

        Ok(())
    }

    fn shutdown(&self) {
        SHUTDOWN.store(true, Ordering::Relaxed);
        if TIMER_ACTIVE.swap(false, Ordering::Relaxed) {
            unsafe {
                timeEndPeriod(1);
            }
        }
    }
}

fn enable_low_fragmentation_heaps() -> usize {
    let mut enabled = 0usize;
    unsafe {
        let mut heaps: [HANDLE; 64] = [std::ptr::null_mut(); 64];
        let count = GetProcessHeaps(heaps.len() as DWORD, heaps.as_mut_ptr()) as usize;
        let capped = count.min(heaps.len());
        for &h in &heaps[..capped] {
            if h.is_null() {
                continue;
            }
            let mut lfh: DWORD = 2; // LFH
            if HeapSetInformation(
                h,
                HEAP_COMPATIBILITY_INFORMATION,
                (&mut lfh as *mut DWORD) as LPVOID,
                std::mem::size_of::<DWORD>(),
            ) != 0
            {
                enabled += 1;
            }
        }
    }
    enabled
}

fn watchdog_loop(mem_warn_mb: u32, stall_ms: u64) {
    let mut mem_warn_cooldown: u32 = 0;
    let mut stall_logged = false;

    while !SHUTDOWN.load(Ordering::Relaxed) {
        std::thread::sleep(Duration::from_secs(1));
        if SHUTDOWN.load(Ordering::Relaxed) {
            break;
        }

        // 1. Check 32-bit virtual address space pressure (Civ 5 LAA ceiling = 4096 MB)
        let mem = capture_memory_snapshot();
        if mem.virtual_used_mb >= mem_warn_mb {
            if mem_warn_cooldown == 0 {
                let state = snapshot_game_state();
                logger::log_event(
                    logger::LogLevel::Warn,
                    "PERF",
                    &format!(
                        "32-bit virtual memory pressure high: {}/{} MB (WorkingSet {} MB, Turn {}, ActivePlayer {})",
                        mem.virtual_used_mb, mem.virtual_total_mb, mem.working_set_mb, state.game_turn, state.active_player
                    ),
                    Some(serde_json::json!({
                        "virtual_used_mb": mem.virtual_used_mb,
                        "virtual_total_mb": mem.virtual_total_mb,
                        "working_set_mb": mem.working_set_mb,
                        "private_commit_mb": mem.private_commit_mb,
                        "turn": state.game_turn
                    })),
                );
                mem_warn_cooldown = 30;
            } else {
                mem_warn_cooldown -= 1;
            }
        } else {
            mem_warn_cooldown = 0;
        }

        // 2. Check for AI turn / frame stalls when GameCore bridge is active
        if stall_ms > 0 {
            let state = snapshot_game_state();
            if state.phase == "PlayerTurn" {
                let elapsed = ms_since_last_progress();
                if elapsed >= stall_ms && !stall_logged {
                    logger::log_event(
                        logger::LogLevel::Warn,
                        "PERF",
                        &format!(
                            "Stall detected: no GameCore progress for {elapsed} ms (Turn {}, Player {} [{}], Units {}, Cities {})",
                            state.game_turn, state.active_player, state.active_player_name, state.num_units, state.num_cities
                        ),
                        Some(serde_json::json!({
                            "stall_ms": elapsed,
                            "turn": state.game_turn,
                            "player_id": state.active_player,
                            "player_name": state.active_player_name,
                            "units": state.num_units,
                            "cities": state.num_cities
                        })),
                    );
                    stall_logged = true;
                } else if elapsed < stall_ms {
                    stall_logged = false;
                }
            } else {
                stall_logged = false;
            }
        }
    }
}
