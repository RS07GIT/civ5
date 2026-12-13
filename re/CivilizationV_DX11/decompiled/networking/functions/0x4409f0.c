// rea decompile_all
// name: FUN_004409f0
// address: 0x4409f0
// body: available
// range: 0x4409f0-0x440b92 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004409f0(undefined4 *param_1)

{
  int *piVar1;
  void *_Memory;
  char cVar2;
  int iVar3;
  DWORD DVar4;
  uint uVar5;
  int iVar6;
  
  iVar6 = param_1[0x1e];
  while (iVar6 != 0) {
    piVar1 = (int *)param_1[0x17];
    uVar5 = (uint)param_1[0x1d] >> 2;
    if (piVar1 == (int *)0x0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *piVar1;
    }
    if (*(uint *)(iVar6 + 0x14) <= uVar5) {
      if (piVar1 == (int *)0x0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *piVar1;
      }
      uVar5 = uVar5 - *(int *)(iVar6 + 0x14);
    }
    if (piVar1 == (int *)0x0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *piVar1;
    }
    iVar6 = *(int *)(*(int *)(*(int *)(iVar6 + 0x10) + uVar5 * 4) + (param_1[0x1d] & 3) * 4);
    if (param_1[0x1e] != 0) {
      param_1[0x1d] = param_1[0x1d] + 1;
      if ((uint)(param_1[0x1c] * 4) <= (uint)param_1[0x1d]) {
        param_1[0x1d] = 0;
      }
      iVar3 = param_1[0x1e] + -1;
      param_1[0x1e] = iVar3;
      if (iVar3 == 0) {
        param_1[0x1d] = 0;
      }
    }
    if (iVar6 != 0) {
      if (*(code **)(iVar6 + 0x10) != (code *)0x0) {
        (**(code **)(iVar6 + 0x10))(iVar6);
      }
      if (((*(byte *)(iVar6 + 4) & 4) == 0) && (*(int *)(iVar6 + 8) != 0)) {
        (*DAT_00b48c8c)(*(int *)(iVar6 + 8));
      }
      (*DAT_00b48c8c)(iVar6);
    }
    iVar6 = param_1[0x1e];
  }
  FUN_00441090(param_1);
  if (param_1[0x15] != 0) {
    FUN_004402f0();
  }
  iVar6 = param_1[0x16];
  if (iVar6 != 0) {
    if (*(char *)((int)param_1 + 0x81) != '\0') {
      *(undefined1 *)(iVar6 + 7) = 1;
      DVar4 = GetCurrentThreadId();
      if ((*(DWORD *)(iVar6 + 0x30) == DVar4) &&
         (DVar4 = GetCurrentThreadId(), *(DWORD *)(iVar6 + 0x30) == DVar4)) {
        FUN_004770e0();
      }
      WaitForSingleObject(*(HANDLE *)(param_1[0x16] + 0x28),0xffffffff);
    }
    if ((undefined4 *)param_1[0x16] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)param_1[0x16])(1);
    }
  }
  DAT_00b42010 = 0x5aa;
  FUN_00443030(param_1 + 0x17);
  _Memory = (void *)param_1[0x17];
  cVar2 = FSBADeallocate(_Memory);
  if (cVar2 == '\0') {
    free(_Memory);
  }
  param_1[0xf] = &PTR_LAB_00a19b4c;
  if ((*(byte *)(param_1 + 0x10) & 1) != 0) {
    SteamAPI_UnregisterCallback(param_1 + 0xf);
  }
  param_1[10] = &PTR_LAB_00a19b58;
  if ((*(byte *)(param_1 + 0xb) & 1) != 0) {
    SteamAPI_UnregisterCallback(param_1 + 10);
  }
  param_1[5] = &PTR_LAB_00a19b4c;
  if ((*(byte *)(param_1 + 6) & 1) != 0) {
    SteamAPI_UnregisterCallback(param_1 + 5);
  }
  *param_1 = &PTR_LAB_00a19b58;
  if ((*(byte *)(param_1 + 1) & 1) != 0) {
    SteamAPI_UnregisterCallback(param_1);
  }
  return;
}

