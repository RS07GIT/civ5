// rea decompile_all
// name: FUN_00440f70
// address: 0x440f70
// body: available
// range: 0x440f70-0x44108b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00440f70(int param_1,int param_2,char param_3)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined4 uStack_10;
  uint uStack_c;
  
  if (*(int *)(param_1 + 0x7c) == 2) {
    if (*(char *)(param_1 + 0x80) == '\0') {
      iVar2 = SteamNetworking();
    }
    else {
      iVar2 = SteamGameServerNetworking();
    }
    if ((iVar2 != 0) && (param_2 != 0)) {
      FUN_00441ef0(param_2);
      if (*(int *)(param_1 + 0x58) != 0) {
        FUN_00449bc0(uStack_10,uStack_c);
      }
      cVar1 = FUN_00429470();
      if (cVar1 != '\0') {
        piVar3 = (int *)FUN_00429a50();
        if (piVar3 != (int *)0x0) {
          iVar2 = SteamFriends();
          if (iVar2 == 0) {
            puVar5 = &DAT_00a13f97;
          }
          else {
            piVar4 = (int *)SteamFriends();
            puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uStack_10,uStack_c);
          }
          (**(code **)(*piVar3 + 4))
                    (piVar3,"Connection closed with (%s [%u:%u:%u])",puVar5,uStack_10,
                     uStack_c & 0xfffff,uStack_c >> 0x14 & 0xf);
        }
        FUN_00442040();
        return;
      }
    }
  }
  else if ((*(int *)(param_1 + 0x54) != 0) && (param_2 != 0)) {
    iVar2 = FUN_00441dd0();
    if (iVar2 != 0) {
      if (param_3 == '\0') {
        FUN_0043e3c0(iVar2,0);
        return;
      }
      FUN_0043e340();
      FUN_00442040();
    }
  }
  return;
}

