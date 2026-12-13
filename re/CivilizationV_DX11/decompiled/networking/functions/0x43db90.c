// rea decompile_all
// name: FUN_0043db90
// address: 0x43db90
// body: available
// range: 0x43db90-0x43dc0a inclusive
// range: 0x43dc10-0x43dc76 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0043db90(int param_1,float param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uStack_4;
  
  *(float *)(param_1 + 0x10) = param_2 + *(float *)(param_1 + 0x10);
  iVar2 = DAT_060273e8;
  FUN_00432770(&param_2);
  if ((param_2 != *(float *)(iVar2 + 8)) &&
     (piVar1 = *(int **)((int)param_2 + 0xc), piVar1 != (int *)0x0)) {
    (**(code **)(*piVar1 + 0xfc))();
    iVar2 = FUN_0043dd90();
    if (iVar2 == 0) {
      return 0;
    }
    puVar3 = (undefined4 *)FUN_0043dc80(param_1);
    while (puVar3 != (undefined4 *)0x0) {
      (**(code **)(*piVar1 + 0x104))(puVar3);
      if (puVar3 != (undefined4 *)0x0) {
        (**(code **)*puVar3)(1);
      }
      iVar2 = DAT_060273e8;
      param_2 = *(float *)(param_1 + 4);
      FUN_00432770(&uStack_4);
      if (uStack_4 == *(uint *)(iVar2 + 8)) {
        return 0;
      }
      if (*(int *)(uStack_4 + 0xc) == 0) {
        return 0;
      }
      if (*(int *)(param_1 + 8) == 0) {
        return 0;
      }
      puVar3 = (undefined4 *)FUN_0043dc80(param_1);
    }
  }
  return 1;
}

