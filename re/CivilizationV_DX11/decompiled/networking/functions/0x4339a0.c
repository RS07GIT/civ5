// rea decompile_all
// name: FUN_004339a0
// address: 0x4339a0
// body: available
// range: 0x4339a0-0x433a61 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004339a0(char param_1)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  int *in_ECX;
  undefined4 *_Memory;
  int iVar4;
  int local_10;
  undefined1 local_c [8];
  
  if (param_1 == '\0') {
    return 1;
  }
  FUN_004218f0(&DAT_00a13f97);
  if ((int *)in_ECX[5] != (int *)0x0) {
    uVar3 = (**(code **)(*(int *)in_ECX[5] + 0x18))(local_c);
    FUN_00422d30(uVar3);
    FUN_0040a6b0();
  }
  if (*(int *)(local_10 + -8) == 0) {
    FUN_00422d30(in_ECX + 0x11);
  }
  iVar1 = *in_ECX;
  iVar4 = 0;
  uVar3 = (**(code **)(iVar1 + 100))();
  uVar3 = (**(code **)(iVar1 + 0x38))(&local_10,uVar3);
  _Memory = (undefined4 *)(iVar4 + -0xc);
  if (((_Memory != (undefined4 *)0x0) && (_Memory != &DAT_060274bc)) &&
     (*(short *)(iVar4 + -2) == 0)) {
    cVar2 = FSBADeallocate(_Memory);
    if (cVar2 == '\0') {
      free(_Memory);
    }
  }
  return uVar3;
}

