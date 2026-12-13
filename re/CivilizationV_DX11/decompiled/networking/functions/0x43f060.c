// rea decompile_all
// name: FUN_0043f060
// address: 0x43f060
// body: available
// range: 0x43f060-0x43f17e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_0043f060(undefined4 *param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  uint *in_EAX;
  undefined4 *puVar3;
  
  if (DAT_060275f8 == 0) {
    FUN_0043f580(param_1,1,in_EAX);
    return param_1;
  }
  if (param_2 == (int *)*DAT_060275f4) {
    if (*in_EAX < (uint)param_2[3]) {
LAB_0043f0aa:
      FUN_0043f580(param_1,1,in_EAX);
      return param_1;
    }
  }
  else if (param_2 == DAT_060275f4) {
    if (*(uint *)(DAT_060275f4[2] + 0xc) < *in_EAX) {
LAB_0043f0d1:
      FUN_0043f580(param_1,0,in_EAX);
      return param_1;
    }
  }
  else {
    uVar1 = *in_EAX;
    uVar2 = param_2[3];
    if (uVar1 < uVar2) {
      FUN_0043fec0();
      if ((uint)param_2[3] < uVar1) {
        if (*(char *)(param_2[2] + 0x1d) != '\0') {
          FUN_0043f580(param_1,0,in_EAX);
          return param_1;
        }
        goto LAB_0043f0aa;
      }
      uVar2 = param_2[3];
    }
    if ((uVar2 < uVar1) && ((FUN_0043ff20(), param_2 == DAT_060275f4 || (uVar1 < (uint)param_2[3])))
       ) {
      if (*(char *)(param_2[2] + 0x1d) == '\0') {
        FUN_0043f580(param_1,1,in_EAX);
        return param_1;
      }
      goto LAB_0043f0d1;
    }
  }
  puVar3 = (undefined4 *)FUN_0043f3d0(in_EAX);
  *param_1 = *puVar3;
  return param_1;
}

