// rea decompile_all
// name: FUN_00440ba0
// address: 0x440ba0
// body: available
// range: 0x440ba0-0x440ca6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00440ba0(int param_1)

{
  uint in_EAX;
  int iVar1;
  void *pvVar2;
  char in_DL;
  
  *(uint *)(param_1 + 0x7c) = in_EAX;
  *(char *)(param_1 + 0x80) = in_DL;
  if (((in_EAX < 3) && (DAT_00b42010 = *(uint *)(&DAT_00b41fb8 + in_EAX * 4), DAT_00b42010 < 0x5aa))
     && (DAT_00b42010 != 0)) {
    if (DAT_00b42010 < 0x10) {
      DAT_00b42010 = 0x10;
    }
  }
  else {
    DAT_00b42010 = 0x5aa;
  }
  if (in_EAX == 2) {
    if (in_DL != '\0') {
      return 1;
    }
    iVar1 = GetSmallObjectAllocator(1);
    if ((((iVar1 == 0) || (*(char *)(iVar1 + 0xb8) != '\0')) ||
        ((iVar1 = FUN_00467680(), iVar1 == 0 || (iVar1 = FUN_00467570(), iVar1 == 0)))) &&
       (pvVar2 = malloc(0xe8), pvVar2 == (void *)0x0)) {
      iVar1 = 0;
    }
    else {
      iVar1 = FUN_00449070(0);
    }
    *(int *)(param_1 + 0x58) = iVar1;
    if ((iVar1 != 0) && (*(char *)(param_1 + 0x81) != '\0')) {
      FUN_00477090(0);
    }
    return 1;
  }
  if (in_EAX != 1) {
    return 1;
  }
  if (*(int *)(param_1 + 0x54) != 0) {
    return 1;
  }
  iVar1 = FUN_00440160();
  *(int *)(param_1 + 0x54) = iVar1;
  if (iVar1 == 0) {
    return 0;
  }
  return 1;
}

