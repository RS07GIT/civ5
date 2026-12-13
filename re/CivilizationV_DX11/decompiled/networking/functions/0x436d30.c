// rea decompile_all
// name: FUN_00436d30
// address: 0x436d30
// body: available
// range: 0x436d30-0x436f2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436d30(int param_1,int param_2,undefined4 param_3,char *param_4)

{
  int *piVar1;
  char *pcVar2;
  int *piVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  char *pcStack_64;
  uint uStack_60;
  uint uStack_5c;
  undefined **ppuStack_4c;
  undefined1 uStack_48;
  undefined1 uStack_47;
  undefined4 uStack_44;
  int local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined1 uStack_20;
  int iStack_1c;
  
  piVar3 = DAT_060274f4;
  piVar7 = *(int **)(param_1 + 200);
  local_40 = param_1 + 0xc4;
  piVar5 = (int *)*piVar7;
  if (piVar5 == piVar7) {
    return;
  }
  while (piVar1 = (int *)piVar5[2], *piVar1 != param_2) {
    piVar5 = (int *)*piVar5;
    if (piVar5 == piVar7) {
      return;
    }
  }
  if (piVar1 == (int *)0x0) {
    return;
  }
  if (DAT_060274f4 == (int *)0x0) goto LAB_00436dfa;
  uStack_5c = 0x436d90;
  cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
  if (cVar4 == '\0') goto LAB_00436dfa;
  uStack_5c = 0;
  uStack_60 = 0;
  pcStack_64 = "net_connection_debug.log";
  iVar6 = (**(code **)(*piVar3 + 0xc))();
  piVar7 = DAT_060274f4;
  if (iVar6 == 0) goto LAB_00436dfa;
  if (DAT_060274f4 == (int *)0x0) {
LAB_00436dd1:
    piVar7 = (int *)0x0;
  }
  else {
    uStack_5c = 0x436dbb;
    cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar4 == '\0') goto LAB_00436dd1;
    uStack_5c = 0;
    uStack_60 = 0;
    pcStack_64 = "net_connection_debug.log";
    piVar7 = (int *)(**(code **)(*piVar7 + 0xc))();
  }
  uStack_5c = (uint)piVar1[2] >> 0x14 & 0xf;
  uStack_60 = piVar1[2] & 0xfffff;
  pcStack_64 = (char *)piVar1[1];
  (**(code **)(*piVar7 + 4))
            (piVar7,"STEAM: Server received authentication request from SteamID = %u:%u:%u");
LAB_00436dfa:
  uStack_5c = 0x436e00;
  piVar7 = (int *)SteamGameServer();
  uStack_5c = piVar1[2];
  uStack_60 = piVar1[1];
  pcStack_64 = param_4;
  iVar6 = (**(code **)(*piVar7 + 0x74))(param_3);
  piVar7 = DAT_060274f4;
  if (iVar6 != 0) {
    if (((DAT_060274f4 != (int *)0x0) &&
        (cVar4 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar4 != '\0')) &&
       (iVar8 = (**(code **)(*piVar7 + 0xc))("net_connection_debug.log",0,0), iVar8 != 0)) {
      piVar7 = (int *)FUN_00429a50();
      (**(code **)(*piVar7 + 4))
                (piVar7,"STEAM: Server authentication session with SteamID = %u:%u:%u failed (%u)",
                 piVar1[1],piVar1[2] & 0xfffff,(uint)piVar1[2] >> 0x14 & 0xf,iVar6);
    }
    uStack_34 = 0xffffffff;
    uStack_38 = 0xffffffff;
    uStack_30 = 0xffffffff;
    uStack_3c = 0x4bc;
    uStack_47 = 0;
    uStack_44 = 0;
    local_40 = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 1;
    uStack_20 = 0;
    uStack_48 = 1;
    ppuStack_4c = &PTR_LAB_00a19050;
    iStack_1c = iVar6;
    piVar7 = (int *)FUN_004358b0();
    (**(code **)(*piVar7 + 0x40))(&ppuStack_4c,*piVar1,1);
    pcVar2 = (char *)*piVar1;
    pcStack_64 = pcVar2;
    FUN_004428d0(&pcStack_64);
    if ((uStack_60 != DAT_06027600) && (*(int *)(uStack_60 + 0x10) != 0)) {
      FUN_00440f70(*(int *)(uStack_60 + 0x10),pcVar2,0);
    }
    FUN_00436040(uStack_5c);
  }
  return;
}

