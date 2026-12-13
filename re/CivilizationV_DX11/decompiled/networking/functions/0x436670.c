// rea decompile_all
// name: FUN_00436670
// address: 0x436670
// body: available
// range: 0x436670-0x436948 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00436670(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  undefined4 uVar8;
  int unaff_ESI;
  char *pcVar9;
  
  piVar6 = DAT_060274f4;
  if (*(char *)(unaff_ESI + 0xb5) == '\0') {
    if (DAT_060274f4 != (int *)0x0) {
      cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
      if (cVar4 != '\0') {
        iVar5 = (**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
        piVar6 = DAT_060274f4;
        if (iVar5 != 0) {
          if (DAT_060274f4 == (int *)0x0) {
LAB_004366e5:
            piVar6 = (int *)0x0;
          }
          else {
            cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
            if (cVar4 == '\0') goto LAB_004366e5;
            piVar6 = (int *)(**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
          }
          (**(code **)(*piVar6 + 4))
                    (piVar6,
                     "STEAM: Creating server at %2u:%2u:%2u:%2u, Authentication port=%4u, Server port=%4u, Master Server Update Port=%4u, Auth Mode=%u, Version=%s"
                     ,*(undefined1 *)(unaff_ESI + 0x83),*(undefined1 *)(unaff_ESI + 0x82),
                     *(undefined1 *)(unaff_ESI + 0x81),*(undefined1 *)(unaff_ESI + 0x80),
                     *(undefined4 *)(unaff_ESI + 0x84),*(undefined4 *)(unaff_ESI + 0x88),
                     *(undefined4 *)(unaff_ESI + 0x8c),*(undefined4 *)(unaff_ESI + 0x90),
                     *(undefined4 *)(unaff_ESI + 0x94));
        }
      }
    }
    cVar4 = SteamGameServer_Init
                      (*(undefined4 *)(unaff_ESI + 0x80),*(undefined2 *)(unaff_ESI + 0x84),
                       *(undefined2 *)(unaff_ESI + 0x88),*(undefined2 *)(unaff_ESI + 0x8c),
                       (*(char *)(unaff_ESI + 0xb4) == '\0') * '\x02' + '\x01',
                       *(undefined4 *)(unaff_ESI + 0x94));
    *(char *)(unaff_ESI + 0xb5) = cVar4;
    piVar6 = DAT_060274f4;
    if (cVar4 != '\0') {
      if (DAT_060274f4 != (int *)0x0) {
        cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
        if (cVar4 != '\0') {
          iVar5 = (**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
          if (iVar5 != 0) {
            piVar6 = (int *)SteamGameServerUtils();
            piVar7 = (int *)FUN_00429a50();
            uVar1 = *(undefined4 *)(unaff_ESI + 0x9c);
            uVar2 = *(undefined4 *)(unaff_ESI + 0xa0);
            uVar3 = *(undefined4 *)(unaff_ESI + 0x98);
            iVar5 = *piVar7;
            uVar8 = (**(code **)(*piVar6 + 0x24))();
            (**(code **)(iVar5 + 4))
                      (piVar7,
                       "STEAM: Server creation successful, Product ID = %s, Game Description = %s, Game Dir = %s, AppID = %u"
                       ,uVar3,uVar1,uVar2,uVar8);
          }
        }
      }
      iVar5 = SteamGameServer();
      if (iVar5 != 0) {
        piVar6 = (int *)SteamGameServer();
        (**(code **)(*piVar6 + 4))(*(undefined4 *)(unaff_ESI + 0x98));
        piVar6 = (int *)SteamGameServer();
        (**(code **)(*piVar6 + 8))(*(undefined4 *)(unaff_ESI + 0x9c));
        piVar6 = (int *)SteamGameServer();
        (**(code **)(*piVar6 + 0xc))(*(undefined4 *)(unaff_ESI + 0xa0));
        piVar6 = (int *)SteamGameServer();
        (**(code **)(*piVar6 + 0x18))();
        piVar6 = (int *)SteamGameServer();
        (**(code **)(*piVar6 + 0x9c))(1);
      }
      iVar5 = FUN_004358b0();
      if (iVar5 != 0) {
        piVar6 = (int *)FUN_004358b0();
        (**(code **)(*piVar6 + 0xd0))();
        return *(undefined1 *)(unaff_ESI + 0xb5);
      }
      goto LAB_0043693e;
    }
    if (DAT_060274f4 == (int *)0x0) goto LAB_0043693e;
    cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar4 == '\0') goto LAB_0043693e;
    iVar5 = (**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
    if (iVar5 == 0) goto LAB_0043693e;
    piVar6 = (int *)FUN_00429a50();
    pcVar9 = "STEAM: Server creation failed! Steam didn\'t initialize.";
  }
  else {
    if (DAT_060274f4 == (int *)0x0) goto LAB_0043693e;
    cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar4 == '\0') goto LAB_0043693e;
    iVar5 = (**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
    piVar6 = DAT_060274f4;
    if (iVar5 == 0) goto LAB_0043693e;
    if (DAT_060274f4 == (int *)0x0) {
LAB_0043692c:
      piVar6 = (int *)0x0;
    }
    else {
      cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
      if (cVar4 == '\0') goto LAB_0043692c;
      piVar6 = (int *)(**(code **)(*piVar6 + 0xc))("net_connection_debug.log",0,0);
    }
    pcVar9 = "STEAM: InitSteamGameServer() called when steam game server is already initialized.";
  }
  (**(code **)(*piVar6 + 4))(piVar6,pcVar9);
LAB_0043693e:
  return *(undefined1 *)(unaff_ESI + 0xb5);
}

