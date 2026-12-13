//! High-speed structured logger writing human-readable `.log`, machine-readable `.jsonl`,
//! and maintaining an in-memory ring buffer of recent log lines for instant crash-report inclusion.

use crate::win32::GetCurrentThreadId;
use civ5_protocol::LogEntry;
use std::collections::VecDeque;
use std::fs::{File, OpenOptions};
use std::io::{BufWriter, Write};
use std::path::{Path, PathBuf};
use std::sync::{Mutex, OnceLock};
use std::time::{Instant, SystemTime, UNIX_EPOCH};

const RING_CAPACITY: usize = 160;

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum LogLevel {
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
}

impl LogLevel {
    pub fn parse(s: &str) -> Self {
        match s.to_ascii_lowercase().as_str() {
            "trace" => Self::Trace,
            "debug" => Self::Debug,
            "warn" | "warning" => Self::Warn,
            "error" => Self::Error,
            _ => Self::Info,
        }
    }

    pub fn as_str(self) -> &'static str {
        match self {
            Self::Trace => "TRACE",
            Self::Debug => "DEBUG",
            Self::Info => "INFO",
            Self::Warn => "WARN",
            Self::Error => "ERROR",
        }
    }
}

struct LoggerInner {
    text_file: Option<BufWriter<File>>,
    jsonl_file: Option<BufWriter<File>>,
    ring: VecDeque<String>,
}

pub struct Logger {
    min_level: LogLevel,
    start: Instant,
    log_dir: PathBuf,
    inner: Mutex<LoggerInner>,
}

static GLOBAL_LOGGER: OnceLock<Logger> = OnceLock::new();

pub fn unix_ms_now() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_millis() as u64)
        .unwrap_or(0)
}

pub fn init_logger(log_dir: &Path, level_str: &str, structured_jsonl: bool) {
    let _ = std::fs::create_dir_all(log_dir);
    let ts = unix_ms_now();
    let text_path = log_dir.join(format!("civ5-turbonet-{ts}.log"));
    let jsonl_path = log_dir.join(format!("civ5-turbonet-{ts}.jsonl"));

    let text_file = OpenOptions::new()
        .create(true)
        .append(true)
        .open(&text_path)
        .ok()
        .map(BufWriter::new);

    let jsonl_file = if structured_jsonl {
        OpenOptions::new()
            .create(true)
            .append(true)
            .open(&jsonl_path)
            .ok()
            .map(BufWriter::new)
    } else {
        None
    };

    let _ = GLOBAL_LOGGER.set(Logger {
        min_level: LogLevel::parse(level_str),
        start: Instant::now(),
        log_dir: log_dir.to_path_buf(),
        inner: Mutex::new(LoggerInner {
            text_file,
            jsonl_file,
            ring: VecDeque::with_capacity(RING_CAPACITY),
        }),
    });
}

pub fn log_dir() -> PathBuf {
    GLOBAL_LOGGER
        .get()
        .map(|l| l.log_dir.clone())
        .unwrap_or_else(|| PathBuf::from("Civ5TurboNetLogs"))
}

pub fn log_event(
    level: LogLevel,
    subsystem: &str,
    message: &str,
    fields: Option<serde_json::Value>,
) {
    let Some(logger) = GLOBAL_LOGGER.get() else {
        return;
    };
    if level < logger.min_level {
        return;
    }

    let ts_unix_ms = unix_ms_now();
    let mono_us = logger.start.elapsed().as_micros() as u64;
    let tid = unsafe { GetCurrentThreadId() };

    let line = if let Some(ref f) = fields {
        format!(
            "[{ts_unix_ms} +{mono_us}us] [T:{tid}] [{:<5}] [{subsystem}] {message} | {f}",
            level.as_str()
        )
    } else {
        format!(
            "[{ts_unix_ms} +{mono_us}us] [T:{tid}] [{:<5}] [{subsystem}] {message}",
            level.as_str()
        )
    };

    if let Ok(mut guard) = logger.inner.lock() {
        if guard.ring.len() >= RING_CAPACITY {
            guard.ring.pop_front();
        }
        guard.ring.push_back(line.clone());

        if let Some(ref mut tf) = guard.text_file {
            let _ = writeln!(tf, "{line}");
            if level >= LogLevel::Info {
                let _ = tf.flush();
            }
        }

        if let Some(ref mut jf) = guard.jsonl_file {
            let entry = LogEntry {
                ts_unix_ms,
                mono_us,
                tid,
                level: level.as_str().to_string(),
                subsystem: subsystem.to_string(),
                message: message.to_string(),
                fields,
            };
            if let Ok(serialized) = serde_json::to_string(&entry) {
                let _ = writeln!(jf, "{serialized}");
                if level >= LogLevel::Info {
                    let _ = jf.flush();
                }
            }
        }
    }
}

pub fn flush_logs() {
    if let Some(logger) = GLOBAL_LOGGER.get() {
        if let Ok(mut guard) = logger.inner.lock() {
            if let Some(ref mut tf) = guard.text_file {
                let _ = tf.flush();
            }
            if let Some(ref mut jf) = guard.jsonl_file {
                let _ = jf.flush();
            }
        }
    }
}

pub fn snapshot_recent_logs() -> Vec<String> {
    if let Some(logger) = GLOBAL_LOGGER.get() {
        if let Ok(guard) = logger.inner.try_lock() {
            return guard.ring.iter().cloned().collect();
        }
    }
    Vec::new()
}

pub fn info(subsystem: &str, msg: &str) {
    log_event(LogLevel::Info, subsystem, msg, None);
}

pub fn warn(subsystem: &str, msg: &str) {
    log_event(LogLevel::Warn, subsystem, msg, None);
}

pub fn error(subsystem: &str, msg: &str) {
    log_event(LogLevel::Error, subsystem, msg, None);
}

pub fn debug(subsystem: &str, msg: &str) {
    log_event(LogLevel::Debug, subsystem, msg, None);
}
