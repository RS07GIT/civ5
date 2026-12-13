// rea decompile_all
// name: FUN_00430100
// address: 0x430100
// body: available
// range: 0x430100-0x43035b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00430100(int param_1,undefined4 *param_2,int param_3,int param_4)

{
  u_short uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined *puVar6;
  uint uVar7;
  
  uVar1 = ntohs(*(u_short *)(param_4 + 6));
  uVar7 = *(uint *)(param_1 + 0x28);
  uVar2 = (uint)uVar1 | uVar7 & 0xffff0000;
  if ((uVar7 & 0x8000) < (uVar1 & 0x8000)) {
    uVar2 = uVar2 - 0x10000;
  }
  if (86399999 < uVar7 - uVar2) {
    return 0;
  }
  *(uint *)(param_3 + 0x40) = uVar7;
  *(undefined4 *)(param_3 + 0x48) = 0;
  uVar7 = *(int *)(param_1 + 0x28) - uVar2;
  if (86399999 < uVar7) {
    uVar7 = uVar2 - *(int *)(param_1 + 0x28);
  }
  FUN_0043dde0();
  iVar5 = *(uint *)(param_3 + 0x90) - (*(uint *)(param_3 + 0x90) >> 2);
  uVar2 = *(uint *)(param_3 + 0x8c);
  *(int *)(param_3 + 0x90) = iVar5;
  if (uVar7 < uVar2) {
    iVar3 = uVar2 - (uVar2 - uVar7 >> 3);
    *(int *)(param_3 + 0x8c) = iVar3;
    *(uint *)(param_3 + 0x90) = (iVar3 - uVar7 >> 2) + iVar5;
  }
  else {
    iVar3 = uVar2 + (uVar7 - uVar2 >> 3);
    *(int *)(param_3 + 0x8c) = iVar3;
    *(uint *)(param_3 + 0x90) = (uVar7 - iVar3 >> 2) + iVar5;
  }
  uVar7 = *(uint *)(param_3 + 0x8c);
  if (uVar7 < *(uint *)(param_3 + 0x80)) {
    *(uint *)(param_3 + 0x80) = uVar7;
  }
  uVar2 = *(uint *)(param_3 + 0x90);
  if (*(uint *)(param_3 + 0x88) < uVar2) {
    *(uint *)(param_3 + 0x88) = uVar2;
  }
  iVar5 = *(int *)(param_3 + 0x6c);
  if (iVar5 != 0) {
    puVar6 = (undefined *)(*(int *)(param_1 + 0x28) - iVar5);
    if (&DAT_05265c00 <= puVar6) {
      puVar6 = (undefined *)(iVar5 - *(int *)(param_1 + 0x28));
    }
    if (puVar6 < *(undefined **)(param_3 + 0x78)) goto LAB_0043023f;
  }
  *(undefined4 *)(param_3 + 0x7c) = *(undefined4 *)(param_3 + 0x80);
  *(undefined4 *)(param_3 + 0x84) = *(undefined4 *)(param_3 + 0x88);
  *(uint *)(param_3 + 0x80) = uVar7;
  *(uint *)(param_3 + 0x88) = uVar2;
  *(undefined4 *)(param_3 + 0x6c) = *(undefined4 *)(param_1 + 0x28);
LAB_0043023f:
  ntohs(*(u_short *)(param_4 + 4));
  iVar3 = FUN_0042f630(param_3);
  iVar5 = *(int *)(param_3 + 0x18);
  if (iVar5 == 2) {
    if (iVar3 != 3) {
      return 0xffffffff;
    }
    *(undefined4 *)(param_1 + 0x1c) = 1;
    if (param_2 == (undefined4 *)0x0) {
      *(uint *)(param_3 + 0x18) = 4 - (uint)(*(int *)(param_3 + 0x18) != 1);
      return 0;
    }
    *(undefined4 *)(param_3 + 0x18) = 5;
    *param_2 = 2;
    param_2[1] = param_3;
    param_2[4] = 0;
  }
  else if (iVar5 == 6) {
    if (((*(int **)(param_3 + 0xbc) == (int *)(param_3 + 0xbc)) &&
        (*(int **)(param_3 + 0xc4) == (int *)(param_3 + 0xc4))) &&
       (*(int **)(param_3 + 0xac) == (int *)(param_3 + 0xac))) {
      FUN_0043e3c0(param_3,*(undefined4 *)(param_3 + 0x150));
      return 0;
    }
  }
  else if (iVar5 == 7) {
    if (iVar3 != 4) {
      return 0xffffffff;
    }
    if ((_DAT_06028908 & 1) == 0) {
      _DAT_06028908 = _DAT_06028908 | 1;
      DAT_06028904 = (int *)FUN_00468360();
    }
    piVar4 = (int *)(**(code **)(*DAT_06028904 + 0xc))("net_message_debug.log",0,0);
    (**(code **)(*piVar4 + 4))(piVar4,"*** ENET_PEER_STATE_DISCONNECTING");
    FUN_0042f520(param_1);
    return 0;
  }
  return 0;
}

