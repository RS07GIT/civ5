// rea decompile_all
// name: FUN_00434d80
// address: 0x434d80
// body: available
// range: 0x434d80-0x435000 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00434d80(uint param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  undefined1 local_1c [28];
  
  uVar2 = param_1;
  iVar1 = *(int *)(param_1 + 4);
  if (iVar1 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = (*(int *)(param_1 + 0xc) - iVar1) / 0x1c;
  }
  iVar1 = (*(int *)(param_1 + 8) - iVar1) / 0x1c;
  if (iVar1 == 0x9249249) {
    FUN_00475740();
    return;
  }
  uVar3 = iVar1 + 1;
  if (uVar6 < uVar3) {
    if (0x9249249 - (uVar6 >> 1) < uVar6) {
      uVar6 = 0;
    }
    else {
      uVar6 = uVar6 + (uVar6 >> 1);
    }
    if (uVar6 < uVar3) {
      uVar6 = uVar3;
    }
    iVar4 = FUN_00435290();
    iVar1 = (param_2 - *(int *)(param_1 + 4)) / 0x1c;
    param_1 = param_1 & 0xffffff00;
    FUN_00435420(iVar4 + iVar1 * 0x1c,1,param_3,param_2,param_1);
    uVar3 = param_3 >> 8;
    param_3 = uVar3 << 8;
    FUN_00435770(*(undefined4 *)(uVar2 + 4),param_2,iVar4,param_2,param_3);
    param_3 = uVar3 << 8;
    FUN_00435770(param_2,*(undefined4 *)(uVar2 + 8),iVar4 + (iVar1 + 1) * 0x1c,param_2,param_3);
    iVar1 = *(int *)(uVar2 + 4);
    iVar7 = *(int *)(uVar2 + 8);
    if (iVar1 != 0) {
      FUN_00434d60();
      FUN_004168f0();
    }
    *(uint *)(uVar2 + 0xc) = iVar4 + uVar6 * 0x1c;
    *(int *)(uVar2 + 8) = iVar4 + ((iVar7 - iVar1) / 0x1c + 1) * 0x1c;
    *(int *)(uVar2 + 4) = iVar4;
    return;
  }
  iVar7 = *(int *)(param_1 + 8) - param_2;
  iVar1 = iVar7 >> 0x1f;
  if (iVar7 / 0x1c + iVar1 == iVar1) {
    FUN_00435010();
    FUN_00435260(param_2,*(undefined4 *)(param_1 + 8));
    FUN_00434580();
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 0x1c;
    FUN_00435550(param_2,*(int *)(param_1 + 8) + -0x1c,local_1c);
    FUN_00432a10();
    return;
  }
  FUN_00435010();
  iVar1 = *(int *)(param_1 + 8);
  uVar5 = FUN_00435260(iVar1 + -0x1c,iVar1);
  *(undefined4 *)(param_1 + 8) = uVar5;
  param_3 = param_3 & 0xffffff00;
  FUN_00435660(param_2,iVar1 + -0x1c,iVar1,param_2,param_2,param_3);
  FUN_00435550(param_2,param_2 + 0x1c,local_1c);
  FUN_00432a10();
  return;
}

