//! Native Windows WinHTTP WebSocket client (`winhttp.dll`, dynamically loaded).
//!
//! Matches `kw-lan-installer`'s zero-bloat approach:
//!   - Uses OS-native Schannel TLS 1.2/1.3 & Windows certificate store
//!   - Zero extra Cargo TLS/WebSocket dependencies (works identically on 32-bit x86 MSVC
//!     `msimg32.dll` and 64-bit x86_64 GNU `civ5-cli.exe` / integration tests)
//!   - Thread-safe concurrent receive + serialized send

#![cfg(windows)]
#![allow(non_snake_case, non_camel_case_types)]

use crate::serverless::parse_ws_url;
use std::ffi::c_void;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Mutex, OnceLock};

type BOOL = i32;
type DWORD = u32;
type WORD = u16;
type USHORT = u16;
type INT = i32;
type HMODULE = *mut c_void;
type HINTERNET = *mut c_void;
type LPVOID = *mut c_void;
type LPCWSTR = *const u16;
type LPCSTR = *const i8;
type FARPROC = *const c_void;

const WINHTTP_ACCESS_TYPE_DEFAULT_PROXY: DWORD = 0;
const WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY: DWORD = 4;
const WINHTTP_FLAG_SECURE: DWORD = 0x0080_0000;
const WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET: DWORD = 114;
const WINHTTP_QUERY_STATUS_CODE: DWORD = 19;
const WINHTTP_QUERY_FLAG_NUMBER: DWORD = 0x2000_0000;

const WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE: DWORD = 2;
const WINHTTP_WEB_SOCKET_UTF8_FRAGMENT_BUFFER_TYPE: DWORD = 3;
const WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE: DWORD = 4;
const WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS: USHORT = 1000;

const ERROR_SUCCESS: DWORD = 0;
const MAX_WS_MESSAGE_BYTES: usize = 256 * 1024;

#[link(name = "kernel32")]
extern "system" {
    fn LoadLibraryA(lpLibFileName: LPCSTR) -> HMODULE;
    fn GetProcAddress(hModule: HMODULE, lpProcName: LPCSTR) -> FARPROC;
    fn GetLastError() -> DWORD;
}

type FnWinHttpOpen = unsafe extern "system" fn(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, DWORD) -> HINTERNET;
type FnWinHttpSetTimeouts = unsafe extern "system" fn(HINTERNET, INT, INT, INT, INT) -> BOOL;
type FnWinHttpConnect = unsafe extern "system" fn(HINTERNET, LPCWSTR, WORD, DWORD) -> HINTERNET;
type FnWinHttpOpenRequest = unsafe extern "system" fn(
    HINTERNET,
    LPCWSTR,
    LPCWSTR,
    LPCWSTR,
    LPCWSTR,
    *const LPCWSTR,
    DWORD,
) -> HINTERNET;
type FnWinHttpSetOption = unsafe extern "system" fn(HINTERNET, DWORD, LPVOID, DWORD) -> BOOL;
type FnWinHttpSendRequest =
    unsafe extern "system" fn(HINTERNET, LPCWSTR, DWORD, LPVOID, DWORD, DWORD, usize) -> BOOL;
type FnWinHttpReceiveResponse = unsafe extern "system" fn(HINTERNET, LPVOID) -> BOOL;
type FnWinHttpQueryHeaders =
    unsafe extern "system" fn(HINTERNET, DWORD, LPCWSTR, LPVOID, *mut DWORD, *mut DWORD) -> BOOL;
type FnWinHttpWebSocketCompleteUpgrade = unsafe extern "system" fn(HINTERNET, usize) -> HINTERNET;
type FnWinHttpWebSocketSend =
    unsafe extern "system" fn(HINTERNET, DWORD, LPVOID, DWORD) -> DWORD;
type FnWinHttpWebSocketReceive =
    unsafe extern "system" fn(HINTERNET, LPVOID, DWORD, *mut DWORD, *mut DWORD) -> DWORD;
type FnWinHttpWebSocketClose =
    unsafe extern "system" fn(HINTERNET, USHORT, LPVOID, DWORD) -> DWORD;
type FnWinHttpCloseHandle = unsafe extern "system" fn(HINTERNET) -> BOOL;

struct WinHttpApi {
    open: FnWinHttpOpen,
    set_timeouts: FnWinHttpSetTimeouts,
    connect: FnWinHttpConnect,
    open_request: FnWinHttpOpenRequest,
    set_option: FnWinHttpSetOption,
    send_request: FnWinHttpSendRequest,
    receive_response: FnWinHttpReceiveResponse,
    query_headers: FnWinHttpQueryHeaders,
    ws_complete_upgrade: FnWinHttpWebSocketCompleteUpgrade,
    ws_send: FnWinHttpWebSocketSend,
    ws_receive: FnWinHttpWebSocketReceive,
    ws_close: FnWinHttpWebSocketClose,
    close_handle: FnWinHttpCloseHandle,
}

unsafe impl Send for WinHttpApi {}
unsafe impl Sync for WinHttpApi {}

static WINHTTP_API: OnceLock<Result<WinHttpApi, String>> = OnceLock::new();

unsafe fn load_fn<T>(hmod: HMODULE, name: &[u8]) -> Result<T, String> {
    let ptr = GetProcAddress(hmod, name.as_ptr() as LPCSTR);
    if ptr.is_null() {
        return Err(format!(
            "winhttp.dll missing symbol {}",
            String::from_utf8_lossy(&name[..name.len().saturating_sub(1)])
        ));
    }
    Ok(std::mem::transmute_copy(&ptr))
}

fn api() -> Result<&'static WinHttpApi, String> {
    let res = WINHTTP_API.get_or_init(|| unsafe {
        let hmod = LoadLibraryA(b"winhttp.dll\0".as_ptr() as LPCSTR);
        if hmod.is_null() {
            return Err(format!("LoadLibraryA(winhttp.dll) failed (err={})", GetLastError()));
        }
        Ok(WinHttpApi {
            open: load_fn(hmod, b"WinHttpOpen\0")?,
            set_timeouts: load_fn(hmod, b"WinHttpSetTimeouts\0")?,
            connect: load_fn(hmod, b"WinHttpConnect\0")?,
            open_request: load_fn(hmod, b"WinHttpOpenRequest\0")?,
            set_option: load_fn(hmod, b"WinHttpSetOption\0")?,
            send_request: load_fn(hmod, b"WinHttpSendRequest\0")?,
            receive_response: load_fn(hmod, b"WinHttpReceiveResponse\0")?,
            query_headers: load_fn(hmod, b"WinHttpQueryHeaders\0")?,
            ws_complete_upgrade: load_fn(hmod, b"WinHttpWebSocketCompleteUpgrade\0")?,
            ws_send: load_fn(hmod, b"WinHttpWebSocketSend\0")?,
            ws_receive: load_fn(hmod, b"WinHttpWebSocketReceive\0")?,
            ws_close: load_fn(hmod, b"WinHttpWebSocketClose\0")?,
            close_handle: load_fn(hmod, b"WinHttpCloseHandle\0")?,
        })
    });
    match res {
        Ok(a) => Ok(a),
        Err(e) => Err(e.clone()),
    }
}

fn to_wide(s: &str) -> Vec<u16> {
    s.encode_utf16().chain(std::iter::once(0)).collect()
}

pub struct WinHttpWebSocket {
    h_session: HINTERNET,
    h_connect: HINTERNET,
    h_ws: HINTERNET,
    send_lock: Mutex<()>,
    closed: AtomicBool,
}

// WinHTTP allows concurrent send (serialized via send_lock) and receive on the same HINTERNET handle.
unsafe impl Send for WinHttpWebSocket {}
unsafe impl Sync for WinHttpWebSocket {}

impl WinHttpWebSocket {
    pub fn connect(url: &str, user_agent: &str) -> Result<Self, String> {
        let ep = parse_ws_url(url)?;
        let api = api()?;

        unsafe {
            let ua_w = to_wide(user_agent);
            let mut h_session = (api.open)(
                ua_w.as_ptr(),
                WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                std::ptr::null(),
                std::ptr::null(),
                0,
            );
            if h_session.is_null() {
                h_session = (api.open)(
                    ua_w.as_ptr(),
                    WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                    std::ptr::null(),
                    std::ptr::null(),
                    0,
                );
            }
            if h_session.is_null() {
                return Err(format!("WinHttpOpen failed (err={})", GetLastError()));
            }

            // Resolve: 10s, Connect: 10s, Send: 10s, Receive: 60s (we send keepalive pings every 15s)
            let _ = (api.set_timeouts)(h_session, 10_000, 10_000, 10_000, 60_000);

            let host_w = to_wide(&ep.host);
            let h_connect = (api.connect)(h_session, host_w.as_ptr(), ep.port, 0);
            if h_connect.is_null() {
                let err = GetLastError();
                (api.close_handle)(h_session);
                return Err(format!("WinHttpConnect({}) failed (err={err})", ep.host));
            }

            let verb_w = to_wide("GET");
            let path_w = to_wide(&ep.path);
            let flags = if ep.secure { WINHTTP_FLAG_SECURE } else { 0 };
            let h_request = (api.open_request)(
                h_connect,
                verb_w.as_ptr(),
                path_w.as_ptr(),
                std::ptr::null(),
                std::ptr::null(),
                std::ptr::null(),
                flags,
            );
            if h_request.is_null() {
                let err = GetLastError();
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WinHttpOpenRequest failed (err={err})"));
            }

            if (api.set_option)(
                h_request,
                WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET,
                std::ptr::null_mut(),
                0,
            ) == 0
            {
                let err = GetLastError();
                (api.close_handle)(h_request);
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET failed (err={err})"));
            }

            if (api.send_request)(
                h_request,
                std::ptr::null(),
                0,
                std::ptr::null_mut(),
                0,
                0,
                0,
            ) == 0
            {
                let err = GetLastError();
                (api.close_handle)(h_request);
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WinHttpSendRequest failed (err={err})"));
            }

            if (api.receive_response)(h_request, std::ptr::null_mut()) == 0 {
                let err = GetLastError();
                (api.close_handle)(h_request);
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WinHttpReceiveResponse failed (err={err})"));
            }

            let mut status_code: DWORD = 0;
            let mut status_len: DWORD = std::mem::size_of::<DWORD>() as DWORD;
            let _ = (api.query_headers)(
                h_request,
                WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                std::ptr::null(),
                (&mut status_code as *mut DWORD) as LPVOID,
                &mut status_len,
                std::ptr::null_mut(),
            );
            if status_code != 101 {
                (api.close_handle)(h_request);
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WebSocket upgrade rejected (HTTP {status_code})"));
            }

            let h_ws = (api.ws_complete_upgrade)(h_request, 0);
            (api.close_handle)(h_request);
            if h_ws.is_null() {
                let err = GetLastError();
                (api.close_handle)(h_connect);
                (api.close_handle)(h_session);
                return Err(format!("WinHttpWebSocketCompleteUpgrade failed (err={err})"));
            }

            Ok(Self {
                h_session,
                h_connect,
                h_ws,
                send_lock: Mutex::new(()),
                closed: AtomicBool::new(false),
            })
        }
    }

    pub fn send_text(&self, text: &str) -> Result<(), String> {
        if self.closed.load(Ordering::Relaxed) {
            return Err("WebSocket closed".into());
        }
        let api = api()?;
        let _guard = self.send_lock.lock().map_err(|_| "send_lock poisoned")?;
        if self.closed.load(Ordering::Relaxed) {
            return Err("WebSocket closed".into());
        }
        let bytes = text.as_bytes();
        let rc = unsafe {
            (api.ws_send)(
                self.h_ws,
                WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
                bytes.as_ptr() as LPVOID,
                bytes.len() as DWORD,
            )
        };
        if rc != ERROR_SUCCESS {
            Err(format!("WinHttpWebSocketSend failed (err={rc})"))
        } else {
            Ok(())
        }
    }

    /// Blocking receive of a complete UTF-8 text message (handles multi-fragment reassembly).
    /// Returns `Ok(None)` when the server closes the connection cleanly.
    pub fn recv_text(&self) -> Result<Option<String>, String> {
        let api = api()?;
        let mut assembled = Vec::with_capacity(4096);
        let mut chunk = [0u8; 16384];

        loop {
            if self.closed.load(Ordering::Relaxed) {
                return Ok(None);
            }
            let mut bytes_read: DWORD = 0;
            let mut buf_type: DWORD = 0;
            let rc = unsafe {
                (api.ws_receive)(
                    self.h_ws,
                    chunk.as_mut_ptr() as LPVOID,
                    chunk.len() as DWORD,
                    &mut bytes_read,
                    &mut buf_type,
                )
            };
            if rc != ERROR_SUCCESS {
                if self.closed.load(Ordering::Relaxed) {
                    return Ok(None);
                }
                return Err(format!("WinHttpWebSocketReceive failed (err={rc})"));
            }
            match buf_type {
                WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE => return Ok(None),
                WINHTTP_WEB_SOCKET_UTF8_FRAGMENT_BUFFER_TYPE => {
                    if assembled.len() + (bytes_read as usize) > MAX_WS_MESSAGE_BYTES {
                        return Err("WebSocket message exceeded max size".into());
                    }
                    assembled.extend_from_slice(&chunk[..bytes_read as usize]);
                }
                WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE => {
                    if assembled.len() + (bytes_read as usize) > MAX_WS_MESSAGE_BYTES {
                        return Err("WebSocket message exceeded max size".into());
                    }
                    assembled.extend_from_slice(&chunk[..bytes_read as usize]);
                    let s = String::from_utf8(assembled)
                        .map_err(|e| format!("Invalid UTF-8 WebSocket message: {e}"))?;
                    return Ok(Some(s));
                }
                _ => {
                    // Ignore binary frames if any
                    assembled.clear();
                }
            }
        }
    }

    pub fn close(&self) {
        if self.closed.swap(true, Ordering::SeqCst) {
            return;
        }
        if let Ok(api) = api() {
            let _guard = self.send_lock.lock();
            unsafe {
                let _ = (api.ws_close)(
                    self.h_ws,
                    WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS,
                    std::ptr::null_mut(),
                    0,
                );
            }
        }
    }
}

impl Drop for WinHttpWebSocket {
    fn drop(&mut self) {
        self.close();
        if let Ok(api) = api() {
            unsafe {
                if !self.h_ws.is_null() {
                    (api.close_handle)(self.h_ws);
                }
                if !self.h_connect.is_null() {
                    (api.close_handle)(self.h_connect);
                }
                if !self.h_session.is_null() {
                    (api.close_handle)(self.h_session);
                }
            }
        }
    }
}
