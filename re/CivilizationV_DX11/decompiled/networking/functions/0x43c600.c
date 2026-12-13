// rea decompile_all
// name: FUN_0043c600
// address: 0x43c600
// body: available
// range: 0x43c600-0x43c6f1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043c600(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined **local_34;
  undefined1 local_30;
  undefined1 local_2f;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined4 local_4;
  
  iVar2 = 0;
  if ((param_1[3] - param_1[2] & 0xfffffffcU) != 0) {
    iVar2 = *(int *)param_1[2];
  }
  *(undefined4 *)(iVar2 + 0x28) = 9;
  FUN_00422eb0(1,"Pending connection failed.");
  piVar1 = (int *)*param_1;
  if (piVar1 != (int *)0x0) {
    if (*(char *)(iVar2 + 0x24) != '\0') {
      FUN_00422eb0(1,"Telling session about the failed connection attempt.");
      (**(code **)(*piVar1 + 0xf4))();
      return;
    }
    FUN_00422eb0(1,"Telling the host about the failed connection attempt.");
    local_4 = *(undefined4 *)(iVar2 + 0x1c);
    local_1c = 0xffffffff;
    local_20 = 0xffffffff;
    local_18 = 0xffffffff;
    local_24 = 0x4b3;
    local_2c = 0;
    local_28 = 0;
    local_14 = 0;
    local_10 = 0;
    local_c = 1;
    local_8 = 0;
    local_30 = 1;
    local_2f = 1;
    local_34 = &PTR_LAB_00a17cb0;
    iVar2 = (**(code **)(*piVar1 + 0x124))();
    (**(code **)(*(int *)*param_1 + 0x44))(&local_34,*(undefined4 *)(iVar2 + 4),1);
  }
  return;
}

