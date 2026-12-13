//! Extensible module registry for Civ5TurboNet.
//!
//! Adding a new feature/patch/hook is as simple as implementing `HookModule`
//! and registering it inside `build_default_registry()`.

pub mod camera_ultrawide;
pub mod crash_guard;
pub mod engine_limits;
pub mod engine_perf;
pub mod lan_tunnel;

use crate::logger;
use crate::win32::HMODULE;
use civ5_protocol::TurboNetConfig;
use std::path::PathBuf;

#[allow(dead_code)]
pub struct ModuleContext {
    pub main_module: HMODULE,
    pub game_dir: PathBuf,
    pub log_dir: PathBuf,
    pub config: TurboNetConfig,
}

pub trait HookModule: Send + Sync {
    fn name(&self) -> &'static str;
    fn is_enabled(&self, cfg: &TurboNetConfig) -> bool;
    fn init(&self, ctx: &ModuleContext) -> Result<(), String>;
    fn shutdown(&self) {}
}

pub struct ModuleRegistry {
    modules: Vec<Box<dyn HookModule>>,
}

impl ModuleRegistry {
    pub fn build_default() -> Self {
        Self {
            modules: vec![
                Box::new(crash_guard::CrashGuardModule),
                Box::new(engine_perf::EnginePerfModule),
                Box::new(lan_tunnel::LanTunnelModule),
                Box::new(camera_ultrawide::CameraUltrawideModule),
                Box::new(engine_limits::EngineLimitsModule),
            ],
        }
    }

    pub fn init_all(&self, ctx: &ModuleContext) {
        for m in &self.modules {
            if !m.is_enabled(&ctx.config) {
                logger::info("CORE", &format!("Module '{}' disabled by config", m.name()));
                continue;
            }
            match m.init(ctx) {
                Ok(()) => logger::info("CORE", &format!("Module '{}' initialized", m.name())),
                Err(e) => logger::error(
                    "CORE",
                    &format!("Module '{}' failed to initialize: {e}", m.name()),
                ),
            }
        }
    }

    pub fn shutdown_all(&self) {
        for m in self.modules.iter().rev() {
            m.shutdown();
        }
    }
}
