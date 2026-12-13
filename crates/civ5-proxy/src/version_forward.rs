//! Transparent proxy forwarding for all 16 standard Windows `version.dll` exports.
//! Loads the real `%SystemRoot%\System32\version.dll` (WOW64 -> `SysWOW64\version.dll`) lazily
//! and dispatches every call with exact `stdcall` calling convention.

#![allow(non_snake_case, non_camel_case_types)]

use crate::win32::{
    from_wide_buf, to_wide_null, GetProcAddress, GetSystemDirectoryW, LoadLibraryW, BOOL, DWORD,
    FARPROC, HANDLE, HMODULE, LPCSTR, LPCVOID, LPCWSTR, LPSTR, LPVOID, LPWSTR, UINT,
};
use std::ffi::CStr;
use std::sync::atomic::{AtomicPtr, Ordering};

// Local alias for clarity
type PUINT_PTR = *mut UINT;
type LPUINT = *mut UINT;
type LPDWORD = *mut DWORD;

static REAL_VERSION_DLL: AtomicPtr<std::ffi::c_void> = AtomicPtr::new(std::ptr::null_mut());

fn load_real_version_dll() -> HMODULE {
    let existing = REAL_VERSION_DLL.load(Ordering::Acquire);
    if !existing.is_null() {
        return existing;
    }
    unsafe {
        let mut sys_dir = [0u16; 512];
        let len = GetSystemDirectoryW(sys_dir.as_mut_ptr(), sys_dir.len() as UINT);
        let dir = if len > 0 {
            from_wide_buf(&sys_dir[..len as usize])
        } else {
            r"C:\Windows\System32".to_string()
        };
        let path = format!("{dir}\\version.dll");
        let wide = to_wide_null(&path);
        let handle = LoadLibraryW(wide.as_ptr());
        if !handle.is_null() {
            REAL_VERSION_DLL.store(handle, Ordering::Release);
        }
        handle
    }
}

fn resolve_export(name: &'static [u8]) -> FARPROC {
    let h = load_real_version_dll();
    if h.is_null() {
        return std::ptr::null();
    }
    unsafe {
        let cstr = CStr::from_bytes_with_nul_unchecked(name);
        GetProcAddress(h, cstr.as_ptr())
    }
}

macro_rules! forward_fn {
    ($proxy_name:ident, $orig_name:literal, ($($arg:ident : $ty:ty),*) -> $ret:ty, $default:expr) => {
        #[no_mangle]
        pub unsafe extern "system" fn $proxy_name($($arg: $ty),*) -> $ret {
            static CACHED: AtomicPtr<std::ffi::c_void> = AtomicPtr::new(std::ptr::null_mut());
            let mut ptr = CACHED.load(Ordering::Acquire);
            if ptr.is_null() {
                ptr = resolve_export(concat!($orig_name, "\0").as_bytes()) as *mut std::ffi::c_void;
                if !ptr.is_null() {
                    CACHED.store(ptr, Ordering::Release);
                }
            }
            if ptr.is_null() {
                return $default;
            }
            let f: unsafe extern "system" fn($($ty),*) -> $ret = std::mem::transmute(ptr);
            f($($arg),*)
        }
    };
}

forward_fn!(proxy_GetFileVersionInfoA, "GetFileVersionInfoA", (lptstrFilename: LPCSTR, dwHandle: DWORD, dwLen: DWORD, lpData: LPVOID) -> BOOL, 0);
forward_fn!(proxy_GetFileVersionInfoByHandle, "GetFileVersionInfoByHandle", (dwFlags: DWORD, hFile: HANDLE, lplpData: *mut LPVOID, pdwLen: LPDWORD) -> BOOL, 0);
forward_fn!(proxy_GetFileVersionInfoExA, "GetFileVersionInfoExA", (dwFlags: DWORD, lpwstrFilename: LPCSTR, dwHandle: DWORD, dwLen: DWORD, lpData: LPVOID) -> BOOL, 0);
forward_fn!(proxy_GetFileVersionInfoExW, "GetFileVersionInfoExW", (dwFlags: DWORD, lpwstrFilename: LPCWSTR, dwHandle: DWORD, dwLen: DWORD, lpData: LPVOID) -> BOOL, 0);
forward_fn!(proxy_GetFileVersionInfoSizeA, "GetFileVersionInfoSizeA", (lptstrFilename: LPCSTR, lpdwHandle: LPDWORD) -> DWORD, 0);
forward_fn!(proxy_GetFileVersionInfoSizeExA, "GetFileVersionInfoSizeExA", (dwFlags: DWORD, lpwstrFilename: LPCSTR, lpdwHandle: LPDWORD) -> DWORD, 0);
forward_fn!(proxy_GetFileVersionInfoSizeExW, "GetFileVersionInfoSizeExW", (dwFlags: DWORD, lpwstrFilename: LPCWSTR, lpdwHandle: LPDWORD) -> DWORD, 0);
forward_fn!(proxy_GetFileVersionInfoSizeW, "GetFileVersionInfoSizeW", (lptstrFilename: LPCWSTR, lpdwHandle: LPDWORD) -> DWORD, 0);
forward_fn!(proxy_VerFindFileA, "VerFindFileA", (uFlags: DWORD, szFileName: LPCSTR, szWinDir: LPCSTR, szAppDir: LPCSTR, szCurDir: LPSTR, puCurDirLen: PUINT_PTR, szDestDir: LPSTR, puDestDirLen: PUINT_PTR) -> DWORD, 0);
forward_fn!(proxy_VerFindFileW, "VerFindFileW", (uFlags: DWORD, szFileName: LPCWSTR, szWinDir: LPCWSTR, szAppDir: LPCWSTR, szCurDir: LPWSTR, puCurDirLen: PUINT_PTR, szDestDir: LPWSTR, puDestDirLen: PUINT_PTR) -> DWORD, 0);
forward_fn!(proxy_VerInstallFileA, "VerInstallFileA", (uFlags: DWORD, szSrcFileName: LPCSTR, szDestFileName: LPCSTR, szSrcDir: LPCSTR, szDestDir: LPCSTR, szCurDir: LPCSTR, szTmpFile: LPSTR, puTmpFileLen: PUINT_PTR) -> DWORD, 0);
forward_fn!(proxy_VerInstallFileW, "VerInstallFileW", (uFlags: DWORD, szSrcFileName: LPCWSTR, szDestFileName: LPCWSTR, szSrcDir: LPCWSTR, szDestDir: LPCWSTR, szCurDir: LPCWSTR, szTmpFile: LPWSTR, puTmpFileLen: PUINT_PTR) -> DWORD, 0);
forward_fn!(proxy_VerLanguageNameA, "VerLanguageNameA", (wLang: DWORD, szLang: LPSTR, cchLang: DWORD) -> DWORD, 0);
forward_fn!(proxy_VerLanguageNameW, "VerLanguageNameW", (wLang: DWORD, szLang: LPWSTR, cchLang: DWORD) -> DWORD, 0);
forward_fn!(proxy_VerQueryValueA, "VerQueryValueA", (pBlock: LPCVOID, lpSubBlock: LPCSTR, lplpBuffer: *mut LPVOID, puLen: LPUINT) -> BOOL, 0);
forward_fn!(proxy_VerQueryValueW, "VerQueryValueW", (pBlock: LPCVOID, lpSubBlock: LPCWSTR, lplpBuffer: *mut LPVOID, puLen: LPUINT) -> BOOL, 0);
