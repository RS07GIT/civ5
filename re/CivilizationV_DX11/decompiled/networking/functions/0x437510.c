// rea decompile_all
// name: FUN_00437510
// address: 0x437510
// body: available
// range: 0x437510-0x4375fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00437510(int param_1)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int in_ECX;
  
  piVar2 = DAT_060274f4;
  piVar6 = *(int **)(in_ECX + 200);
  piVar4 = (int *)*piVar6;
  if (piVar4 != piVar6) {
    while (piVar1 = (int *)piVar4[2], *piVar1 != param_1) {
      piVar4 = (int *)*piVar4;
      if (piVar4 == piVar6) {
        return;
      }
    }
    if (piVar1 != (int *)0x0) {
      if (((DAT_060274f4 != (int *)0x0) &&
          (cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar3 != '\0')) &&
         (iVar5 = (**(code **)(*piVar2 + 0xc))("net_connection_debug.log",0,0),
         piVar6 = DAT_060274f4, iVar5 != 0)) {
        if ((DAT_060274f4 == (int *)0x0) ||
           (cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar3 == '\0')) {
          piVar6 = (int *)0x0;
        }
        else {
          piVar6 = (int *)(**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
        }
        (**(code **)(*piVar6 + 4))
                  (piVar6,"STEAM: Server connection closed to SteamID = %u:%u:%u",piVar1[1],
                   piVar1[2] & 0xfffff,(uint)piVar1[2] >> 0x14 & 0xf);
      }
      piVar6 = (int *)SteamGameServer();
      (**(code **)(*piVar6 + 0x78))(piVar1[1],piVar1[2]);
      FUN_00436040(in_ECX + 0xc4);
    }
  }
  return;
}

