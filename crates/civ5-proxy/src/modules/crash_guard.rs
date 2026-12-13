//! Comprehensive Crash Guard & Multiplayer Recovery module.
//!
//! - Installs both Vectored Exception Handler (VEH) and Top-Level UnhandledExceptionFilter
//! - Hooks `KERNEL32.dll::SetUnhandledExceptionFilter` so Civ 5 / CRT / Steam cannot silently overwrite us
//! - Writes rich Windows Minidumps (`.dmp`) via `dbghelp.dll::MiniDumpWriteDump`
//! - Captures live x86 stack traces (`StackWalk64` + `SymFromAddr` + `Module+RVA`), CPU registers,
//!   32-bit memory headroom stats, last known Civ 5 game state, and recent log ring buffer
//! - Writes a `last_session_recovery.json` manifest locating the newest autosave for 1-step MP recovery

use crate::iat_hook::patch_iat_by_name;
use crate::logger::{self, unix_ms_now};
use crate::modules::{HookModule, ModuleContext};
use crate::state::{active_config, snapshot_game_state};
use crate::win32::{
    resolve_module_and_rva, to_wide_null, AddVectoredExceptionHandler, CloseHandle, CreateFileW,
    GetCurrentProcess, GetCurrentProcessId, GetCurrentThread, GetCurrentThreadId, GetProcAddress,
    GlobalMemoryStatusEx, LoadLibraryA, SetUnhandledExceptionFilter, BOOL, CONTEXT_X86, DWORD,
    EXCEPTION_CONTINUE_SEARCH, EXCEPTION_POINTERS, HANDLE, INVALID_HANDLE_VALUE, LONG,
    LPTOP_LEVEL_EXCEPTION_FILTER, LPVOID, MEMORYSTATUSEX, MINIDUMP_EXCEPTION_INFORMATION,
    PROCESS_MEMORY_COUNTERS_EX, STACKFRAME64, SYMBOL_INFO,
};
use civ5_protocol::{CrashReport, MemorySnapshot, RecoveryManifest, RegisterSnapshot, TurboNetConfig};
use std::ffi::CStr;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicBool, AtomicUsize, Ordering};

static CRASH_IN_PROGRESS: AtomicBool = AtomicBool::new(false);
static ORIG_SET_UEF: AtomicUsize = AtomicUsize::new(0);
static CHAINED_UEF: AtomicUsize = AtomicUsize::new(0);

pub struct CrashGuardModule;

impl HookModule for CrashGuardModule {
    fn name(&self) -> &'static str {
        "crash_guard"
    }

    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool {
        cfg.crash_guard.enabled
    }

    fn init(&self, ctx: &ModuleContext) -> Result<(), String> {
        let crash_dir = ctx.log_dir.join("crashes");
        let _ = std::fs::create_dir_all(&crash_dir);

        unsafe {
            AddVectoredExceptionHandler(1, Some(vectored_exception_handler));
            let prev = SetUnhandledExceptionFilter(Some(unhandled_exception_filter));
            if let Some(f) = prev {
                CHAINED_UEF.store(f as usize, Ordering::Relaxed);
            }

            // Prevent Civ 5 / CRT from overwriting our top-level crash filter
            if let Some(orig) = patch_iat_by_name(
                ctx.main_module,
                "KERNEL32.dll",
                "SetUnhandledExceptionFilter",
                hooked_set_unhandled_exception_filter as *const () as usize,
            ) {
                ORIG_SET_UEF.store(orig, Ordering::Relaxed);
                logger::info(
                    "CRASH",
                    "Installed VEH + locked SetUnhandledExceptionFilter hook",
                );
            } else {
                logger::info("CRASH", "Installed VEH + SetUnhandledExceptionFilter");
            }
        }
        Ok(())
    }
}

unsafe extern "system" fn hooked_set_unhandled_exception_filter(
    lp_top_level_exception_filter: LPTOP_LEVEL_EXCEPTION_FILTER,
) -> LPTOP_LEVEL_EXCEPTION_FILTER {
    let prev = CHAINED_UEF.swap(
        lp_top_level_exception_filter.map(|f| f as usize).unwrap_or(0),
        Ordering::SeqCst,
    );
    logger::debug(
        "CRASH",
        &format!(
            "Intercepted SetUnhandledExceptionFilter(0x{:08X}); keeping Civ5TurboNet handler active",
            lp_top_level_exception_filter.map(|f| f as usize).unwrap_or(0)
        ),
    );
    if prev != 0 {
        Some(std::mem::transmute(prev))
    } else {
        None
    }
}

/// In VEH (first-chance), only intercept exceptions that commonly bypass `SetUnhandledExceptionFilter`
/// (stack overflow, heap corruption, GS buffer overrun). Standard access violations are handled cleanly
/// in our locked `SetUnhandledExceptionFilter` so handled first-chance SEH blocks never trigger false reports.
fn is_fatal_veh_exception(code: DWORD) -> bool {
    matches!(
        code,
        0xC000_00FD // STACK_OVERFLOW
        | 0xC000_0374 // STATUS_HEAP_CORRUPTION
        | 0xC000_0409 // STATUS_STACK_BUFFER_OVERRUN
    )
}

fn exception_code_name(code: DWORD) -> &'static str {
    match code {
        0xC000_0005 => "EXCEPTION_ACCESS_VIOLATION",
        0xC000_00FD => "EXCEPTION_STACK_OVERFLOW",
        0xC000_0094 => "EXCEPTION_INT_DIVIDE_BY_ZERO",
        0xC000_001D => "EXCEPTION_ILLEGAL_INSTRUCTION",
        0xC000_008C => "EXCEPTION_ARRAY_BOUNDS_EXCEEDED",
        0xC000_0096 => "EXCEPTION_PRIV_INSTRUCTION",
        0xC000_0374 => "STATUS_HEAP_CORRUPTION",
        0xC000_0409 => "STATUS_STACK_BUFFER_OVERRUN",
        0xC000_0025 => "EXCEPTION_NONCONTINUABLE_EXCEPTION",
        0xC000_0006 => "EXCEPTION_IN_PAGE_ERROR",
        0xE06D_7363 => "MSVC_CXX_EXCEPTION",
        _ => "UNKNOWN_EXCEPTION",
    }
}

unsafe extern "system" fn vectored_exception_handler(ep: *mut EXCEPTION_POINTERS) -> LONG {
    if ep.is_null() || (*ep).ExceptionRecord.is_null() {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    let code = (*(*ep).ExceptionRecord).ExceptionCode;
    if is_fatal_veh_exception(code) {
        handle_fatal_crash(ep, "VEH");
    }
    EXCEPTION_CONTINUE_SEARCH
}

unsafe extern "system" fn unhandled_exception_filter(ep: *mut EXCEPTION_POINTERS) -> LONG {
    if !ep.is_null() {
        handle_fatal_crash(ep, "UnhandledExceptionFilter");
    }
    let chained = CHAINED_UEF.load(Ordering::Relaxed);
    if chained != 0 {
        let f: unsafe extern "system" fn(*mut EXCEPTION_POINTERS) -> LONG =
            std::mem::transmute(chained);
        return f(ep);
    }
    EXCEPTION_CONTINUE_SEARCH
}

pub fn capture_memory_snapshot() -> MemorySnapshot {
    let mut snap = MemorySnapshot::default();
    unsafe {
        let mut ms = MEMORYSTATUSEX {
            dwLength: std::mem::size_of::<MEMORYSTATUSEX>() as DWORD,
            ..Default::default()
        };
        if GlobalMemoryStatusEx(&mut ms) != 0 {
            let total = ms.ullTotalVirtual / (1024 * 1024);
            let avail = ms.ullAvailVirtual / (1024 * 1024);
            snap.virtual_total_mb = total as u32;
            snap.virtual_used_mb = total.saturating_sub(avail) as u32;
        }

        let psapi = LoadLibraryA(b"psapi.dll\0".as_ptr() as *const i8);
        if !psapi.is_null() {
            let p = GetProcAddress(psapi, b"GetProcessMemoryInfo\0".as_ptr() as *const i8);
            if !p.is_null() {
                type FnGetProcMem =
                    unsafe extern "system" fn(HANDLE, *mut PROCESS_MEMORY_COUNTERS_EX, DWORD) -> BOOL;
                let func: FnGetProcMem = std::mem::transmute(p);
                let mut pmc = PROCESS_MEMORY_COUNTERS_EX {
                    cb: std::mem::size_of::<PROCESS_MEMORY_COUNTERS_EX>() as DWORD,
                    ..Default::default()
                };
                if func(GetCurrentProcess(), &mut pmc, pmc.cb) != 0 {
                    snap.working_set_mb = (pmc.WorkingSetSize / (1024 * 1024)) as u32;
                    snap.private_commit_mb = (pmc.PrivateUsage / (1024 * 1024)) as u32;
                }
            }
        }
    }
    snap
}

unsafe fn write_minidump(path: &Path, ep: *mut EXCEPTION_POINTERS, rich: bool) -> bool {
    let dbghelp = LoadLibraryA(b"dbghelp.dll\0".as_ptr() as *const i8);
    if dbghelp.is_null() {
        return false;
    }
    let p = GetProcAddress(dbghelp, b"MiniDumpWriteDump\0".as_ptr() as *const i8);
    if p.is_null() {
        return false;
    }

    type FnMiniDumpWriteDump = unsafe extern "system" fn(
        HANDLE,
        DWORD,
        HANDLE,
        DWORD,
        *const MINIDUMP_EXCEPTION_INFORMATION,
        LPVOID,
        LPVOID,
    ) -> BOOL;
    let dump_fn: FnMiniDumpWriteDump = std::mem::transmute(p);

    let wide = to_wide_null(&path.to_string_lossy());
    // GENERIC_WRITE (0x40000000), CREATE_ALWAYS (2), FILE_ATTRIBUTE_NORMAL (0x80)
    let file = CreateFileW(
        wide.as_ptr(),
        0x4000_0000,
        0,
        std::ptr::null_mut(),
        2,
        0x80,
        std::ptr::null_mut(),
    );
    if file == INVALID_HANDLE_VALUE || file.is_null() {
        return false;
    }

    let exc_info = MINIDUMP_EXCEPTION_INFORMATION {
        ThreadId: GetCurrentThreadId(),
        ExceptionPointers: ep,
        ClientPointers: 0,
    };

    // MiniDumpWithDataSegs (0x1) | MiniDumpWithHandleData (0x4) | MiniDumpWithIndirectlyReferencedMemory (0x40) | MiniDumpWithThreadInfo (0x1000)
    let dump_type: DWORD = if rich { 0x0000_1045 } else { 0x0000_0000 };
    let ok = dump_fn(
        GetCurrentProcess(),
        GetCurrentProcessId(),
        file,
        dump_type,
        &exc_info,
        std::ptr::null_mut(),
        std::ptr::null_mut(),
    ) != 0;
    CloseHandle(file);
    ok
}

unsafe fn capture_stack_trace(ctx: *mut CONTEXT_X86) -> Vec<String> {
    let mut frames = Vec::new();
    if ctx.is_null() {
        return frames;
    }

    let dbghelp = LoadLibraryA(b"dbghelp.dll\0".as_ptr() as *const i8);
    if dbghelp.is_null() {
        frames.push(resolve_module_and_rva((*ctx).Eip as usize));
        return frames;
    }

    let p_init = GetProcAddress(dbghelp, b"SymInitialize\0".as_ptr() as *const i8);
    let p_walk = GetProcAddress(dbghelp, b"StackWalk64\0".as_ptr() as *const i8);
    let p_sym = GetProcAddress(dbghelp, b"SymFromAddr\0".as_ptr() as *const i8);
    let p_fta = GetProcAddress(dbghelp, b"SymFunctionTableAccess64\0".as_ptr() as *const i8);
    let p_gmb = GetProcAddress(dbghelp, b"SymGetModuleBase64\0".as_ptr() as *const i8);

    if p_walk.is_null() || p_fta.is_null() || p_gmb.is_null() {
        frames.push(resolve_module_and_rva((*ctx).Eip as usize));
        return frames;
    }

    let proc = GetCurrentProcess();
    if !p_init.is_null() {
        type FnSymInit = unsafe extern "system" fn(HANDLE, *const i8, BOOL) -> BOOL;
        let sym_init: FnSymInit = std::mem::transmute(p_init);
        let _ = sym_init(proc, std::ptr::null(), 1);
    }

    type FnStackWalk64 = unsafe extern "system" fn(
        DWORD,
        HANDLE,
        HANDLE,
        *mut STACKFRAME64,
        LPVOID,
        LPVOID,
        LPVOID,
        LPVOID,
        LPVOID,
    ) -> BOOL;
    let stack_walk: FnStackWalk64 = std::mem::transmute(p_walk);

    let mut ctx_copy = *ctx;
    let mut sf = STACKFRAME64::default();
    sf.AddrPC.Offset = ctx_copy.Eip as u64;
    sf.AddrPC.Mode = 3; // AddrModeFlat
    sf.AddrFrame.Offset = ctx_copy.Ebp as u64;
    sf.AddrFrame.Mode = 3;
    sf.AddrStack.Offset = ctx_copy.Esp as u64;
    sf.AddrStack.Mode = 3;

    let thread = GetCurrentThread();
    // IMAGE_FILE_MACHINE_I386 = 0x014C
    for idx in 0..48 {
        if stack_walk(
            0x014C,
            proc,
            thread,
            &mut sf,
            (&mut ctx_copy as *mut CONTEXT_X86) as LPVOID,
            std::ptr::null_mut(),
            p_fta as LPVOID,
            p_gmb as LPVOID,
            std::ptr::null_mut(),
        ) == 0
        {
            break;
        }
        let pc = sf.AddrPC.Offset as usize;
        if pc == 0 {
            break;
        }
        let loc = resolve_module_and_rva(pc);
        let mut sym_suffix = String::new();
        if !p_sym.is_null() {
            type FnSymFromAddr =
                unsafe extern "system" fn(HANDLE, u64, *mut u64, *mut SYMBOL_INFO) -> BOOL;
            let sym_from_addr: FnSymFromAddr = std::mem::transmute(p_sym);
            let mut info: SYMBOL_INFO = std::mem::zeroed();
            info.SizeOfStruct = (std::mem::size_of::<SYMBOL_INFO>() - 255) as u32;
            info.MaxNameLen = 255;
            let mut disp: u64 = 0;
            if sym_from_addr(proc, sf.AddrPC.Offset, &mut disp, &mut info) != 0 {
                let name = CStr::from_ptr(info.Name.as_ptr()).to_string_lossy();
                sym_suffix = format!(" ! {name}+0x{disp:X}");
            }
        }
        frames.push(format!("#{idx:02} 0x{pc:08X} {loc}{sym_suffix}"));
    }

    if frames.is_empty() {
        frames.push(format!(
            "#00 0x{:08X} {}",
            (*ctx).Eip,
            resolve_module_and_rva((*ctx).Eip as usize)
        ));
    }
    frames
}

pub fn find_latest_civ5_autosave() -> Option<String> {
    let userprofile = std::env::var("USERPROFILE").ok()?;
    let saves_root = PathBuf::from(userprofile)
        .join("Documents")
        .join("My Games")
        .join("Sid Meier's Civilization 5")
        .join("Saves");

    let candidate_dirs = [
        saves_root.join("multi").join("auto"),
        saves_root.join("single").join("auto"),
        saves_root.join("pitboss").join("auto"),
        saves_root.join("multi"),
    ];

    let mut newest: Option<(std::time::SystemTime, PathBuf)> = None;
    for dir in candidate_dirs {
        if let Ok(entries) = std::fs::read_dir(&dir) {
            for entry in entries.flatten() {
                let path = entry.path();
                if path
                    .extension()
                    .and_then(|e| e.to_str())
                    .map(|e| e.eq_ignore_ascii_case("Civ5Save"))
                    .unwrap_or(false)
                {
                    if let Ok(meta) = entry.metadata() {
                        if let Ok(modified) = meta.modified() {
                            if newest.as_ref().map(|(t, _)| modified > *t).unwrap_or(true) {
                                newest = Some((modified, path));
                            }
                        }
                    }
                }
            }
        }
    }
    newest.map(|(_, p)| p.to_string_lossy().into_owned())
}

unsafe fn handle_fatal_crash(ep: *mut EXCEPTION_POINTERS, source: &str) {
    if CRASH_IN_PROGRESS
        .compare_exchange(false, true, Ordering::SeqCst, Ordering::SeqCst)
        .is_err()
    {
        return;
    }

    let cfg = active_config();
    let ts = unix_ms_now();
    let crash_dir = logger::log_dir().join("crashes");
    let _ = std::fs::create_dir_all(&crash_dir);

    let rec = (*ep).ExceptionRecord;
    let ctx = (*ep).ContextRecord;
    let code = if !rec.is_null() { (*rec).ExceptionCode } else { 0 };
    let addr = if !rec.is_null() {
        (*rec).ExceptionAddress as usize
    } else {
        0
    };
    let module_location = resolve_module_and_rva(addr);

    logger::error(
        "CRASH",
        &format!(
            "FATAL EXCEPTION via {source}: {} (0x{code:08X}) at 0x{addr:08X} ({module_location})",
            exception_code_name(code)
        ),
    );
    logger::flush_logs();

    let minidump_path = if cfg.crash_guard.write_minidump {
        let dmp = crash_dir.join(format!("crash-{ts}.dmp"));
        if write_minidump(&dmp, ep, cfg.crash_guard.rich_minidump) {
            Some(dmp.to_string_lossy().into_owned())
        } else {
            None
        }
    } else {
        None
    };

    let registers = if !ctx.is_null() {
        let c = &*ctx;
        RegisterSnapshot {
            eax: c.Eax,
            ebx: c.Ebx,
            ecx: c.Ecx,
            edx: c.Edx,
            esi: c.Esi,
            edi: c.Edi,
            ebp: c.Ebp,
            esp: c.Esp,
            eip: c.Eip,
            eflags: c.EFlags,
        }
    } else {
        RegisterSnapshot::default()
    };

    let memory = capture_memory_snapshot();
    let stack_trace = capture_stack_trace(ctx);
    let game_state = snapshot_game_state();
    let recent_logs = logger::snapshot_recent_logs();

    let report = CrashReport {
        timestamp_unix_ms: ts,
        process_id: GetCurrentProcessId(),
        thread_id: GetCurrentThreadId(),
        exception_code: format!("0x{code:08X}"),
        exception_name: exception_code_name(code).to_string(),
        exception_address: format!("0x{addr:08X}"),
        module_location: module_location.clone(),
        registers: registers.clone(),
        memory: memory.clone(),
        stack_trace: stack_trace.clone(),
        game_state: game_state.clone(),
        minidump_path: minidump_path.clone(),
        recent_logs: recent_logs.clone(),
    };

    let report_json_path = crash_dir.join(format!("crash-{ts}.json"));
    let report_txt_path = crash_dir.join(format!("crash-{ts}.txt"));

    if cfg.crash_guard.write_crash_report {
        if let Ok(j) = serde_json::to_string_pretty(&report) {
            let _ = std::fs::write(&report_json_path, j);
        }

        let mut txt = String::new();
        txt.push_str("=== Civ5TurboNet Crash Report ===\n");
        txt.push_str(&format!("Timestamp (unix ms): {ts}\n"));
        txt.push_str(&format!("Source Handler:      {source}\n"));
        txt.push_str(&format!("PID / TID:           {} / {}\n", report.process_id, report.thread_id));
        txt.push_str(&format!("Exception:           {} ({})\n", report.exception_name, report.exception_code));
        txt.push_str(&format!("Address:             {} ({})\n", report.exception_address, report.module_location));
        txt.push_str(&format!(
            "Memory (32-bit):     Virtual {}/{} MB | WorkingSet {} MB | Private {} MB\n",
            memory.virtual_used_mb, memory.virtual_total_mb, memory.working_set_mb, memory.private_commit_mb
        ));
        txt.push_str(&format!(
            "Registers:           EAX={:08X} EBX={:08X} ECX={:08X} EDX={:08X}\n                     ESI={:08X} EDI={:08X} EBP={:08X} ESP={:08X} EIP={:08X} EFLAGS={:08X}\n",
            registers.eax, registers.ebx, registers.ecx, registers.edx,
            registers.esi, registers.edi, registers.ebp, registers.esp, registers.eip, registers.eflags
        ));
        txt.push_str(&format!(
            "\n--- Last Known Game State ---\nTurn: {} | ActivePlayer: {} ({}) | Phase: {}\nAlive: {} | Units: {} | Cities: {}\nRand Seeds: Soren=0x{:08X} Map=0x{:08X} | SyncChecksum=0x{:016X}\nLast Net Event: {}\n",
            game_state.game_turn, game_state.active_player, game_state.active_player_name, game_state.phase,
            game_state.num_players_alive, game_state.num_units, game_state.num_cities,
            game_state.rand_seed_soren, game_state.rand_seed_map, game_state.sync_checksum,
            game_state.last_net_event
        ));
        txt.push_str("\n--- Stack Trace ---\n");
        for f in &stack_trace {
            txt.push_str(f);
            txt.push('\n');
        }
        txt.push_str("\n--- Recent Log Ring Buffer ---\n");
        for l in &recent_logs {
            txt.push_str(l);
            txt.push('\n');
        }
        let _ = std::fs::write(&report_txt_path, txt);
    }

    if cfg.crash_guard.write_recovery_manifest {
        let latest_autosave = find_latest_civ5_autosave();
        let manifest = RecoveryManifest {
            created_unix_ms: ts,
            reason: format!("{} at {}", report.exception_name, report.module_location),
            room_code: cfg.multiplayer.room_code.clone(),
            relay_addr: cfg.multiplayer.relay_addr.clone(),
            player_name: cfg.multiplayer.player_name.clone(),
            last_game_state: game_state,
            latest_autosave: latest_autosave.clone(),
            crash_report_path: Some(report_txt_path.to_string_lossy().into_owned()),
            minidump_path,
            recovery_instructions: vec![
                "1. Run `civ5-cli analyze-crash` to inspect the exact module/stack frame and memory usage.".to_string(),
                format!(
                    "2. Re-launch in LAN-over-Internet mode using the same room `{}` on relay `{}`.",
                    cfg.multiplayer.room_code, cfg.multiplayer.relay_addr
                ),
                match latest_autosave {
                    Some(save) => format!("3. Host loads latest autosave: `{save}` in LAN Multiplayer -> Load Game."),
                    None => "3. Host loads the most recent turn autosave from Saves\\multi\\auto in LAN Multiplayer -> Load Game.".to_string(),
                },
                "4. All players rejoin via the native LAN Games browser (virtual LAN subnet 10.205.0.0/16).".to_string(),
            ],
        };
        if let Ok(j) = serde_json::to_string_pretty(&manifest) {
            let _ = std::fs::write(logger::log_dir().join("last_session_recovery.json"), j);
        }
    }

    logger::flush_logs();
}
