// rea decompile_all
// name: FUN_004372a0
// address: 0x4372a0
// body: available
// range: 0x4372a0-0x437369 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004372a0(void)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  
  piVar3 = DAT_060274f4;
  if (*(char *)(in_ECX + 0xb5) == '\0') {
    return;
  }
  if (DAT_060274f4 == (int *)0x0) goto LAB_0043731b;
  cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
  if (cVar1 == '\0') goto LAB_0043731b;
  iVar2 = (**(code **)(*piVar3 + 0xc))("net_connection_debug.log",0,0);
  piVar3 = DAT_060274f4;
  if (iVar2 == 0) goto LAB_0043731b;
  if (DAT_060274f4 == (int *)0x0) {
LAB_00437309:
    piVar3 = (int *)0x0;
  }
  else {
    cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar1 == '\0') goto LAB_00437309;
    piVar3 = (int *)(**(code **)(*piVar3 + 0xc))("net_connection_debug.log",0,0);
  }
  (**(code **)(*piVar3 + 4))(piVar3,"STEAM: Shutting down game server.");
LAB_0043731b:
  iVar2 = FUN_004358b0();
  if (iVar2 != 0) {
    piVar3 = (int *)FUN_004358b0();
    (**(code **)(*piVar3 + 0xd4))();
  }
  iVar2 = SteamGameServer();
  if (iVar2 != 0) {
    piVar3 = (int *)SteamGameServer();
    (**(code **)(*piVar3 + 0x9c))(0);
    piVar3 = (int *)SteamGameServer();
    (**(code **)(*piVar3 + 0x1c))();
  }
                    /* WARNING: Could not recover jumptable at 0x00437362. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SteamGameServer_Shutdown();
  return;
}

