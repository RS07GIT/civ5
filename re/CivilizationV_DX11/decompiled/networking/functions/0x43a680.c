// rea decompile_all
// name: FUN_0043a680
// address: 0x43a680
// body: available
// range: 0x43a680-0x43a849 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0043a680(undefined4 param_1,int param_2,char param_3)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  int *piVar4;
  int in_ECX;
  undefined4 *puVar5;
  undefined1 *local_150;
  undefined1 auStack_14c [4];
  undefined4 uStack_148;
  undefined4 uStack_144;
  char acStack_140 [316];
  
  local_150 = &DAT_060274c8;
  if (param_2 == 0) {
    puVar5 = (undefined4 *)SteamFriends();
    if ((param_3 == '\0') && (puVar5 != (undefined4 *)0x0)) {
      uVar3 = (**(code **)*puVar5)();
      FUN_00422de0(uVar3);
      auStack_14c[0] = 0x40;
      iVar1 = *(int *)(local_150 + -8);
      if (iVar1 < iVar1 + 1) {
        FUN_00460580(iVar1 + 1);
        local_150[*(int *)(local_150 + -8)] = 0;
      }
      memmove(local_150 + iVar1,auStack_14c,1);
      piVar4 = (int *)SteamUser();
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 8))(&uStack_148);
        acStack_140[1] = '\0';
        acStack_140[2] = '\0';
        acStack_140[3] = '\0';
        acStack_140[4] = '\0';
        acStack_140[5] = '\0';
        acStack_140[6] = '\0';
        acStack_140[7] = '\0';
        acStack_140[8] = '\0';
        acStack_140[9] = '\0';
        acStack_140[10] = '\0';
        acStack_140[0xb] = '\0';
        acStack_140[0xc] = '\0';
        acStack_140[0xd] = '\0';
        acStack_140[0xe] = '\0';
        acStack_140[0xf] = '\0';
        acStack_140[0x10] = '\0';
        acStack_140[0x11] = '\0';
        acStack_140[0x12] = '\0';
        acStack_140[0x13] = '\0';
        acStack_140[0x14] = '\0';
        acStack_140[0x15] = '\0';
        acStack_140[0x16] = '\0';
        acStack_140[0x17] = '\0';
        acStack_140[0x18] = '\0';
        acStack_140[0x19] = '\0';
        acStack_140[0x1a] = '\0';
        acStack_140[0x1b] = '\0';
        acStack_140[0x1c] = '\0';
        acStack_140[0x1d] = '\0';
        acStack_140[0x1e] = '\0';
        acStack_140[0x1f] = 0;
        acStack_140[0] = '\0';
        _ui64toa(CONCAT44(uStack_144,uStack_148),acStack_140,10);
        FUN_00429410(acStack_140);
      }
    }
    else {
      piVar4 = (int *)**(int **)(in_ECX + 8);
      if (piVar4 != *(int **)(in_ECX + 8)) {
        uVar3 = (**(code **)(**(int **)(piVar4[3] + 0x10) + 0x70))(&uStack_148);
        FUN_00422d30(uVar3);
        FUN_0040a6b0();
        if (*(int *)(local_150 + -8) != 0) goto LAB_0043a807;
      }
      memset(acStack_140 + 0x20,0,0x111);
      cVar2 = FUN_0048fc40();
      if (cVar2 == '\0') {
        FUN_0048f9b0("..\\FireWireMgr.cpp",0x185);
      }
      else {
        FUN_00460040(acStack_140 + 0x20,&local_150);
      }
    }
  }
LAB_0043a807:
  FUN_0040a570(&local_150);
  puVar5 = (undefined4 *)(local_150 + -0xc);
  if ((((puVar5 != (undefined4 *)0x0) && (puVar5 != &DAT_060274bc)) &&
      (*(short *)(local_150 + -2) == 0)) && (cVar2 = FSBADeallocate(puVar5), cVar2 == '\0')) {
    free(puVar5);
  }
  return param_1;
}

