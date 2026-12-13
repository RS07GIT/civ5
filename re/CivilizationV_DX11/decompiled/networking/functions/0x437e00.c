// rea decompile_all
// name: FUN_00437e00
// address: 0x437e00
// body: available
// range: 0x437e00-0x437e58 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: Ghidra Listing reports a terminal call at 0x437e54 to 0x439580 FUN_00439580 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00437e00(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_FUN_00a193c8;
  iVar2 = in_ECX[2];
  while (iVar2 != 0) {
    if (*(undefined4 **)in_ECX[0xe] != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)in_ECX[0xe])(1);
    }
    iVar2 = in_ECX[0xe];
    if (iVar2 != 0) {
      iVar3 = *(int *)(iVar2 + 8);
      in_ECX[0xe] = iVar3;
      if (iVar3 != 0) {
        *(undefined4 *)(iVar3 + 4) = 0;
      }
      FUN_004399b0(iVar2);
      piVar1 = in_ECX + 2;
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        in_ECX[0xf] = 0;
      }
    }
    iVar2 = in_ECX[2];
  }
  FUN_00439580();
  return;
}

