// rea decompile_all
// name: FUN_0043c700
// address: 0x43c700
// body: available
// range: 0x43c700-0x43c899 inclusive
// range: 0x43c8a0-0x43c8b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043c700(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  rsize_t rVar2;
  int iVar3;
  uint uVar4;
  void *_Dst;
  undefined4 uVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  
  iVar3 = *(int *)(param_1 + 4);
  if (iVar3 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(int *)(param_1 + 0xc) - iVar3 >> 2;
  }
  iVar8 = *(int *)(param_1 + 8);
  iVar3 = iVar8 - iVar3 >> 2;
  if (iVar3 == 0x3fffffff) {
    FUN_00475740();
    return;
  }
  uVar4 = iVar3 + 1;
  if (uVar7 < uVar4) {
    if (0x3fffffff - (uVar7 >> 1) < uVar7) {
      uVar7 = 0;
    }
    else {
      uVar7 = uVar7 + (uVar7 >> 1);
    }
    if (uVar7 < uVar4) {
      uVar7 = uVar4;
    }
    _Dst = (void *)FUN_00448d00();
    iVar8 = (int)param_2 - *(int *)(param_1 + 4) >> 2;
    *(undefined4 *)((int)_Dst + iVar8 * 4) = *param_3;
    iVar3 = (int)param_2 - (int)*(void **)(param_1 + 4) >> 2;
    if (iVar3 != 0) {
      rVar2 = iVar3 * 4;
      memmove_s(_Dst,rVar2,*(void **)(param_1 + 4),rVar2);
    }
    iVar3 = *(int *)(param_1 + 8) - (int)param_2 >> 2;
    if (iVar3 != 0) {
      rVar2 = iVar3 * 4;
      memmove_s((void *)((int)_Dst + iVar8 * 4 + 4),rVar2,param_2,rVar2);
    }
    iVar3 = *(int *)(param_1 + 4);
    iVar8 = *(int *)(param_1 + 8);
    if (iVar3 != 0) {
      FUN_004168f0();
    }
    *(void **)(param_1 + 0xc) = (void *)((int)_Dst + uVar7 * 4);
    *(void **)(param_1 + 8) = (void *)((int)_Dst + ((iVar8 - iVar3 >> 2) + 1) * 4);
    *(void **)(param_1 + 4) = _Dst;
    return;
  }
  if (iVar8 - (int)param_2 >> 2 == 0) {
    uVar1 = *param_3;
    FUN_0048c5b0();
    puVar6 = *(undefined4 **)(param_1 + 8);
    iVar3 = 1 - ((int)puVar6 - (int)param_2 >> 2);
    if (iVar3 != 0) {
      for (; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = uVar1;
        puVar6 = puVar6 + 1;
      }
    }
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 4;
    puVar6 = (undefined4 *)(*(int *)(param_1 + 8) + -4);
    if (param_2 != puVar6) {
      do {
        *param_2 = uVar1;
        param_2 = param_2 + 1;
      } while (param_2 != puVar6);
      return;
    }
  }
  else {
    uVar1 = *param_3;
    uVar5 = FUN_0048c5b0();
    *(undefined4 *)(param_1 + 8) = uVar5;
    iVar3 = (iVar8 + -4) - (int)param_2 >> 2;
    if (0 < iVar3) {
      memmove_s((void *)(iVar8 + iVar3 * -4),iVar3 * 4,param_2,iVar3 * 4);
    }
    puVar6 = param_2;
    if (param_2 != param_2 + 1) {
      do {
        *puVar6 = uVar1;
        puVar6 = puVar6 + 1;
      } while (puVar6 != param_2 + 1);
    }
  }
  return;
}

