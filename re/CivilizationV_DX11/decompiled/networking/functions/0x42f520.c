// rea decompile_all
// name: FUN_0042f520
// address: 0x42f520
// body: available
// range: 0x42f520-0x42f5a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: Ghidra Listing reports a terminal call at 0x42f583 to 0x43e250 FUN_0043e250 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x42f5a5 to 0x43e250 FUN_0043e250 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042f520(void)

{
  int *piVar1;
  int unaff_ESI;
  undefined4 *unaff_EDI;
  int iVar2;
  
  if ((_DAT_06028890 & 1) == 0) {
    _DAT_06028890 = _DAT_06028890 | 1;
    DAT_0602888c = (int *)FUN_00468360();
  }
  iVar2 = 0;
  piVar1 = (int *)(**(code **)(*DAT_0602888c + 0xc))("net_message_debug.log",0,0);
  (**(code **)(*piVar1 + 4))(piVar1,"*** enet_protocol_notify_disconnect");
  if (2 < *(int *)(unaff_ESI + 0x18)) {
    *(undefined4 *)(iVar2 + 0x1c) = 1;
  }
  if ((*(int *)(unaff_ESI + 0x18) != 1) && (*(int *)(unaff_ESI + 0x18) < 4)) {
    FUN_0043e250();
    return;
  }
  if (unaff_EDI == (undefined4 *)0x0) {
    *(undefined4 *)(unaff_ESI + 0x18) = 9;
    return;
  }
  *unaff_EDI = 3;
  unaff_EDI[1] = unaff_ESI;
  unaff_EDI[3] = *(undefined4 *)(unaff_ESI + 8);
  FUN_0043e250();
  return;
}

