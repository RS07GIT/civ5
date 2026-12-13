// rea decompile_all
// name: FUN_00432370
// address: 0x432370
// body: available
// range: 0x432370-0x4324a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432370(int *param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  int local_18;
  int local_14;
  int local_10;
  int local_c [2];
  
  local_14 = 0;
  FUN_00432770(&local_10);
  if (local_10 != param_1[8]) {
    local_14 = *(int *)(local_10 + 0xc);
  }
  local_10 = param_3;
  local_18 = 0;
  FUN_00432770(local_c);
  if (local_c[0] != param_1[8]) {
    local_18 = *(int *)(local_c[0] + 0xc);
  }
  FUN_004326b0(&param_2);
  FUN_004326b0(&param_3);
  if (local_14 != 0) {
    *(int *)(local_14 + 0x14) = param_3;
    piVar2 = (int *)FUN_0042f0a0();
    *piVar2 = local_14;
  }
  iVar1 = param_2;
  if (local_18 != 0) {
    *(int *)(local_18 + 0x14) = param_2;
    piVar2 = (int *)FUN_0042f0a0();
    *piVar2 = local_18;
  }
  if (param_1[2] == iVar1) {
    param_1[2] = param_3;
  }
  else if (param_1[2] == param_3) {
    param_1[2] = iVar1;
  }
  if (param_1[1] == iVar1) {
    param_1[1] = param_3;
  }
  else if (param_1[1] == param_3) {
    param_1[1] = iVar1;
  }
  iVar1 = DAT_060273e8;
  local_c[0] = *param_1;
  FUN_00432770(&local_10);
  if (((local_10 != *(int *)(iVar1 + 8)) && (*(int *)(local_10 + 0xc) != 0)) &&
     (piVar2 = *(int **)(*(int *)(local_10 + 0xc) + 0x10), piVar2 != (int *)0x0)) {
    (**(code **)(*piVar2 + 0x28))(param_2,param_3);
  }
  return;
}

