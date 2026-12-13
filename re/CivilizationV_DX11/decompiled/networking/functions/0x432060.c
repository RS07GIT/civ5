// rea decompile_all
// name: FUN_00432060
// address: 0x432060
// body: available
// range: 0x432060-0x432164 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432060(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_ECX;
  undefined **local_7c;
  int local_78 [10];
  undefined1 uStack_50;
  undefined4 uStack_4c;
  undefined **local_40;
  undefined1 local_3c;
  undefined1 local_3b;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar3 = DAT_060273e8;
  local_7c = (undefined **)*in_ECX;
  FUN_00432770(local_78);
  if ((local_78[0] != *(int *)(iVar3 + 8)) &&
     (piVar1 = *(int **)(local_78[0] + 0xc), piVar1 != (int *)0x0)) {
    local_10 = param_2;
    local_c = param_1;
    local_30 = 0x3ed;
    local_3b = 0;
    local_38 = 0;
    local_34 = 0;
    local_28 = 0xffffffff;
    local_2c = 0xffffffff;
    local_24 = 0xffffffff;
    local_20 = 0;
    local_1c = 0;
    local_18 = 1;
    local_14 = 0;
    local_3c = 1;
    local_40 = &PTR_LAB_00a17dec;
    (**(code **)(*piVar1 + 0x4c))(&local_40,1);
    uStack_4c = param_1;
    local_78[3] = 0x3ee;
    uVar2 = (uint)local_78[0] >> 8;
    local_78[1] = 0;
    local_78[2] = 0;
    local_78[5] = 0xffffffff;
    local_78[4] = 0xffffffff;
    local_78[6] = 0xffffffff;
    local_78[7] = 0;
    local_78[8] = 0;
    local_78[9] = 1;
    uStack_50 = 0;
    local_78[0] = CONCAT31((uint3)uVar2 & 0xffff00,1);
    local_7c = &PTR_LAB_00a17e28;
    (**(code **)(*piVar1 + 0x4c))(&local_7c,1);
  }
  return;
}

