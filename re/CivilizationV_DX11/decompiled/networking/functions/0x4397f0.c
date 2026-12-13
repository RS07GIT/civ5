// rea decompile_all
// name: FUN_004397f0
// address: 0x4397f0
// body: available
// range: 0x4397f0-0x4399a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: Ghidra Listing reports a terminal call at 0x4398c1 to 0x88a09e MSVCR90.DLL::_CxxThrowException (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004397f0(void)

{
  longlong lVar1;
  char cVar2;
  int iVar3;
  void *_Dst;
  void *pvVar4;
  uint uVar5;
  int unaff_ESI;
  LPCRITICAL_SECTION lpCriticalSection;
  undefined4 local_8;
  LPCRITICAL_SECTION local_4;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(unaff_ESI + 8);
  local_4 = lpCriticalSection;
  EnterCriticalSection(lpCriticalSection);
  local_8 = 0;
  if (*(char *)(unaff_ESI + 0x25) != '\0') {
    if (*(char *)(unaff_ESI + 0x24) != '\0') {
      pvVar4 = *(void **)(unaff_ESI + 4);
      lVar1 = (ulonglong)(uint)(*(int *)(unaff_ESI + 0x20) * 2) * 8;
      uVar5 = -(uint)((int)((ulonglong)lVar1 >> 0x20) != 0) | (uint)lVar1;
      if (uVar5 == 0) {
        uVar5 = 1;
      }
      iVar3 = GetSmallObjectAllocator(1);
      if ((iVar3 == 0) || (*(char *)(iVar3 + 0xb8) != '\0')) {
LAB_00439870:
        _Dst = malloc(uVar5);
      }
      else {
        iVar3 = FUN_00467680();
        if (iVar3 == 0) goto LAB_00439870;
        _Dst = (void *)FUN_00467570();
        if (_Dst == (void *)0x0) goto LAB_00439870;
      }
      *(void **)(unaff_ESI + 4) = _Dst;
      memmove(_Dst,pvVar4,*(int *)(unaff_ESI + 0x20) * 8);
      cVar2 = FSBADeallocate(pvVar4);
      if (cVar2 == '\0') {
        free(pvVar4);
      }
      if (*(int *)(unaff_ESI + 4) == 0) {
        local_8 = 0xffffffff;
                    /* WARNING: Subroutine does not return */
        _CxxThrowException(&local_8,(ThrowInfo *)&DAT_00a1d2c0);
      }
      uVar5 = *(uint *)(unaff_ESI + 0x20);
      if (uVar5 < uVar5 * 2) {
        do {
          iVar3 = GetSmallObjectAllocator(1);
          if ((iVar3 == 0) || (*(char *)(iVar3 + 0xb8) != '\0')) {
LAB_00439906:
            pvVar4 = malloc(0xc);
          }
          else {
            iVar3 = FUN_00467680();
            if (iVar3 == 0) goto LAB_00439906;
            pvVar4 = (void *)FUN_00467570();
            if (pvVar4 == (void *)0x0) goto LAB_00439906;
          }
          *(void **)(*(int *)(unaff_ESI + 4) + uVar5 * 8) = pvVar4;
          *(undefined1 *)(*(int *)(unaff_ESI + 4) + 4 + uVar5 * 8) = 1;
          uVar5 = uVar5 + 1;
        } while (uVar5 < (uint)(*(int *)(unaff_ESI + 0x20) * 2));
      }
      *(int *)(unaff_ESI + 0x28) = *(int *)(unaff_ESI + 0x20);
      *(int *)(unaff_ESI + 0x20) = *(int *)(unaff_ESI + 0x20) * 2;
      *(undefined1 *)(unaff_ESI + 0x25) = 0;
      lpCriticalSection = local_4;
    }
    if (*(char *)(unaff_ESI + 0x25) != '\0') goto LAB_0043998f;
  }
  local_8 = *(undefined4 *)(*(int *)(unaff_ESI + 4) + *(int *)(unaff_ESI + 0x28) * 8);
  *(undefined1 *)(*(int *)(unaff_ESI + 4) + *(int *)(unaff_ESI + 0x28) * 8 + 4) = 0;
  *(undefined1 *)(unaff_ESI + 0x25) = 1;
  if (*(uint *)(unaff_ESI + 0x28) < *(uint *)(unaff_ESI + 0x20)) {
    while (*(char *)(*(int *)(unaff_ESI + 4) + 4 + *(int *)(unaff_ESI + 0x28) * 8) == '\0') {
      uVar5 = *(int *)(unaff_ESI + 0x28) + 1;
      *(uint *)(unaff_ESI + 0x28) = uVar5;
      if (*(uint *)(unaff_ESI + 0x20) <= uVar5) {
        LeaveCriticalSection(lpCriticalSection);
        return local_8;
      }
    }
    *(undefined1 *)(unaff_ESI + 0x25) = 0;
  }
LAB_0043998f:
  LeaveCriticalSection(lpCriticalSection);
  return local_8;
}

