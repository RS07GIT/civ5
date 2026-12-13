//! Clean, reusable PE32 Import Address Table (IAT) hook engine for 32-bit x86 modules.
//! Patches IAT entries atomically with `VirtualProtect` and returns the original function pointer
//! so hooks can chain cleanly and cleanly unhook on shutdown.

use crate::win32::{VirtualProtect, DWORD, HMODULE, LPVOID, PAGE_READWRITE};
use std::ffi::CStr;

const IMAGE_DOS_SIGNATURE: u16 = 0x5A4D;
const IMAGE_NT_SIGNATURE: u32 = 0x0000_4550;
const IMAGE_DIRECTORY_ENTRY_IMPORT: usize = 1;
const IMAGE_ORDINAL_FLAG32: u32 = 0x8000_0000;

#[repr(C)]
struct ImageDosHeader {
    e_magic: u16,
    _pad: [u8; 58],
    e_lfanew: i32,
}

#[repr(C)]
struct ImageFileHeader {
    machine: u16,
    number_of_sections: u16,
    time_date_stamp: u32,
    pointer_to_symbol_table: u32,
    number_of_symbols: u32,
    size_of_optional_header: u16,
    characteristics: u16,
}

#[repr(C)]
#[derive(Clone, Copy)]
struct ImageDataDirectory {
    virtual_address: u32,
    size: u32,
}

#[repr(C)]
struct ImageOptionalHeader32 {
    magic: u16,
    _pad: [u8; 94],
    data_directory: [ImageDataDirectory; 16],
}

#[repr(C)]
struct ImageNtHeaders32 {
    signature: u32,
    file_header: ImageFileHeader,
    optional_header: ImageOptionalHeader32,
}

#[repr(C)]
struct ImageImportDescriptor {
    original_first_thunk: u32,
    time_date_stamp: u32,
    forwarder_chain: u32,
    name: u32,
    first_thunk: u32,
}

/// Patch a named import in `module`'s IAT. Returns the previous function pointer if found and patched.
///
/// # Safety
/// `module` must be a valid loaded PE32 module handle in the current 32-bit process, and
/// `replacement` must match the exact ABI/calling convention of the hooked import.
pub unsafe fn patch_iat_by_name(
    module: HMODULE,
    target_dll: &str,
    target_func: &str,
    replacement: usize,
) -> Option<usize> {
    if module.is_null() {
        return None;
    }
    let base = module as usize;
    let dos = &*(base as *const ImageDosHeader);
    if dos.e_magic != IMAGE_DOS_SIGNATURE {
        return None;
    }
    let nt = &*((base + dos.e_lfanew as usize) as *const ImageNtHeaders32);
    if nt.signature != IMAGE_NT_SIGNATURE {
        return None;
    }
    let import_dir = nt.optional_header.data_directory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if import_dir.virtual_address == 0 {
        return None;
    }

    let mut desc = (base + import_dir.virtual_address as usize) as *const ImageImportDescriptor;
    while (*desc).name != 0 {
        let dll_name_ptr = (base + (*desc).name as usize) as *const i8;
        let dll_name = CStr::from_ptr(dll_name_ptr).to_string_lossy();
        if dll_name.eq_ignore_ascii_case(target_dll) {
            let oft_rva = if (*desc).original_first_thunk != 0 {
                (*desc).original_first_thunk
            } else {
                (*desc).first_thunk
            };
            let mut orig_thunk = (base + oft_rva as usize) as *const u32;
            let mut iat_thunk = (base + (*desc).first_thunk as usize) as *mut u32;

            while *orig_thunk != 0 {
                let thunk_val = *orig_thunk;
                if (thunk_val & IMAGE_ORDINAL_FLAG32) == 0 {
                    // IMAGE_IMPORT_BY_NAME: u16 Hint followed by null-terminated ASCII Name
                    let name_ptr = (base + thunk_val as usize + 2) as *const i8;
                    let fn_name = CStr::from_ptr(name_ptr).to_string_lossy();
                    if fn_name == target_func {
                        let old_ptr = *iat_thunk as usize;
                        let mut old_prot: DWORD = 0;
                        if VirtualProtect(
                            iat_thunk as LPVOID,
                            std::mem::size_of::<u32>(),
                            PAGE_READWRITE,
                            &mut old_prot,
                        ) != 0
                        {
                            std::ptr::write_volatile(iat_thunk, replacement as u32);
                            let mut ignored: DWORD = 0;
                            VirtualProtect(
                                iat_thunk as LPVOID,
                                std::mem::size_of::<u32>(),
                                old_prot,
                                &mut ignored,
                            );
                            return Some(old_ptr);
                        }
                        return None;
                    }
                }
                orig_thunk = orig_thunk.add(1);
                iat_thunk = iat_thunk.add(1);
            }
        }
        desc = desc.add(1);
    }
    None
}

/// Patch an ordinal import in `module`'s IAT (for Winsock2 functions that may be imported by ordinal).
///
/// # Safety
/// Same invariants as `patch_iat_by_name`.
pub unsafe fn patch_iat_by_ordinal(
    module: HMODULE,
    target_dll: &str,
    ordinal: u16,
    replacement: usize,
) -> Option<usize> {
    if module.is_null() {
        return None;
    }
    let base = module as usize;
    let dos = &*(base as *const ImageDosHeader);
    if dos.e_magic != IMAGE_DOS_SIGNATURE {
        return None;
    }
    let nt = &*((base + dos.e_lfanew as usize) as *const ImageNtHeaders32);
    if nt.signature != IMAGE_NT_SIGNATURE {
        return None;
    }
    let import_dir = nt.optional_header.data_directory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if import_dir.virtual_address == 0 {
        return None;
    }

    let mut desc = (base + import_dir.virtual_address as usize) as *const ImageImportDescriptor;
    while (*desc).name != 0 {
        let dll_name_ptr = (base + (*desc).name as usize) as *const i8;
        let dll_name = CStr::from_ptr(dll_name_ptr).to_string_lossy();
        if dll_name.eq_ignore_ascii_case(target_dll) {
            let oft_rva = if (*desc).original_first_thunk != 0 {
                (*desc).original_first_thunk
            } else {
                (*desc).first_thunk
            };
            let mut orig_thunk = (base + oft_rva as usize) as *const u32;
            let mut iat_thunk = (base + (*desc).first_thunk as usize) as *mut u32;

            while *orig_thunk != 0 {
                let thunk_val = *orig_thunk;
                if (thunk_val & IMAGE_ORDINAL_FLAG32) != 0 && (thunk_val & 0xFFFF) as u16 == ordinal
                {
                    let old_ptr = *iat_thunk as usize;
                    let mut old_prot: DWORD = 0;
                    if VirtualProtect(
                        iat_thunk as LPVOID,
                        std::mem::size_of::<u32>(),
                        PAGE_READWRITE,
                        &mut old_prot,
                    ) != 0
                    {
                        std::ptr::write_volatile(iat_thunk, replacement as u32);
                        let mut ignored: DWORD = 0;
                        VirtualProtect(
                            iat_thunk as LPVOID,
                            std::mem::size_of::<u32>(),
                            old_prot,
                            &mut ignored,
                        );
                        return Some(old_ptr);
                    }
                    return None;
                }
                orig_thunk = orig_thunk.add(1);
                iat_thunk = iat_thunk.add(1);
            }
        }
        desc = desc.add(1);
    }
    None
}

/// Patch either named or ordinal import in `module`'s IAT (WS2_32.dll on VS2008 often imports by ordinal!).
///
/// # Safety
/// Same invariants as `patch_iat_by_name`.
pub unsafe fn patch_iat_name_or_ordinal(
    module: HMODULE,
    target_dll: &str,
    target_func: &str,
    ordinal: Option<u16>,
    replacement: usize,
) -> Option<usize> {
    if let Some(orig) = patch_iat_by_name(module, target_dll, target_func, replacement) {
        return Some(orig);
    }
    if let Some(ord) = ordinal {
        return patch_iat_by_ordinal(module, target_dll, ord, replacement);
    }
    None
}
