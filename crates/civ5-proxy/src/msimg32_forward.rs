//! Transparent proxy forwarding for all 5 standard Windows `msimg32.dll` exports.
//! Loads the real `%SystemRoot%\System32\msimg32.dll` (WOW64 -> `SysWOW64\msimg32.dll`) lazily
//! and dispatches every call with exact x86 `stdcall` calling convention (verified against
//! `SysWOW64\msimg32.dll` disassembly: AlphaBlend=ret 2Ch, GradientFill=ret 18h,
//! DllInitialize=ret 0Ch, TransparentBlt=ret 2Ch, vSetDdrawflag=ret 0).

#![allow(non_snake_case, non_camel_case_types)]

use crate::win32::{
    from_wide_buf, to_wide_null, GetProcAddress, GetSystemDirectoryW, LoadLibraryW, BOOL, DWORD,
    FARPROC, HMODULE, INT, LPVOID, UINT, ULONG,
};
use std::ffi::CStr;
use std::sync::atomic::{AtomicPtr, Ordering};

type HDC = LPVOID;

static REAL_MSIMG32_DLL: AtomicPtr<std::ffi::c_void> = AtomicPtr::new(std::ptr::null_mut());

fn load_real_msimg32_dll() -> HMODULE {
    let existing = REAL_MSIMG32_DLL.load(Ordering::Acquire);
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
        let path = format!("{dir}\\msimg32.dll");
        let wide = to_wide_null(&path);
        let handle = LoadLibraryW(wide.as_ptr());
        if !handle.is_null() {
            REAL_MSIMG32_DLL.store(handle, Ordering::Release);
        }
        handle
    }
}

fn resolve_export(name: &'static [u8]) -> FARPROC {
    let h = load_real_msimg32_dll();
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

forward_fn!(
    proxy_vSetDdrawflag,
    "vSetDdrawflag",
    () -> (),
    ()
);

// BLENDFUNCTION is 4 bytes passed by value on x86 (DWORD).
forward_fn!(
    proxy_AlphaBlend,
    "AlphaBlend",
    (
        hdcDest: HDC,
        xoriginDest: INT,
        yoriginDest: INT,
        wDest: INT,
        hDest: INT,
        hdcSrc: HDC,
        xoriginSrc: INT,
        yoriginSrc: INT,
        wSrc: INT,
        hSrc: INT,
        ftn: DWORD
    ) -> BOOL,
    0
);

forward_fn!(
    proxy_DllInitialize,
    "DllInitialize",
    (hinst: HMODULE, reason: DWORD, reserved: LPVOID) -> BOOL,
    1
);

forward_fn!(
    proxy_GradientFill,
    "GradientFill",
    (
        hdc: HDC,
        pVertex: LPVOID,
        nVertex: ULONG,
        pMesh: LPVOID,
        nMesh: ULONG,
        ulMode: ULONG
    ) -> BOOL,
    0
);

forward_fn!(
    proxy_TransparentBlt,
    "TransparentBlt",
    (
        hdcDest: HDC,
        xoriginDest: INT,
        yoriginDest: INT,
        wDest: INT,
        hDest: INT,
        hdcSrc: HDC,
        xoriginSrc: INT,
        yoriginSrc: INT,
        wSrc: INT,
        hSrc: INT,
        crTransparent: UINT
    ) -> BOOL,
    0
);
