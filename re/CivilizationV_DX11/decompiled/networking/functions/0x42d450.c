// rea decompile_all
// name: FUN_0042d450
// address: 0x42d450
// body: available
// range: 0x42d450-0x42d616 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042d450(uint param_1)

{
  char cVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  undefined1 *puVar6;
  uint _Size;
  undefined1 auStack_862 [6];
  uint local_85c;
  undefined1 local_858 [12];
  int local_84c [10];
  undefined1 auStack_824 [1024];
  uint uStack_424;
  undefined1 auStack_41c [12];
  undefined1 auStack_410 [1036];
  
  iVar4 = DAT_060273e8;
  piVar5 = (int *)0x0;
  FUN_00432770(local_84c);
  if (local_84c[0] != *(int *)(iVar4 + 8)) {
    piVar5 = *(int **)(local_84c[0] + 0xc);
  }
  _Size = param_1;
  (**(code **)(*piVar5 + 0x11c))(local_858);
  uVar2 = local_85c >> 0x14 & 0xf;
  if ((uVar2 != 3) && (uVar2 != 4)) {
    return 2;
  }
  FUN_00435c10(0,0);
  piVar3 = (int *)SteamUser();
  uVar2 = 0x400;
  puVar6 = auStack_410;
  iVar4 = (**(code **)(*piVar3 + 0x34))(puVar6,0x400,auStack_862 + -6);
  piVar3 = DAT_060274f4;
  if (iVar4 == 0) {
    if (DAT_060274f4 != (int *)0x0) {
      cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
      if (cVar1 != '\0') {
        iVar4 = (**(code **)(*piVar3 + 0xc))("net_connection_debug.log",0,0);
        if (iVar4 != 0) {
          piVar5 = (int *)FUN_00429a50();
          (**(code **)(*piVar5 + 4))(piVar5,"STEAM: Failed to get authentication ticket");
        }
      }
    }
    return 0;
  }
  if (_Size < 0x400) {
    memcpy(auStack_824,auStack_41c,_Size);
    uStack_424 = _Size;
  }
  else {
    uStack_424 = 0;
  }
  (**(code **)(*piVar5 + 0x40))(&local_85c,param_1,1);
  FUN_0042d330(iVar4);
  piVar5 = DAT_060274f4;
  if (DAT_060274f4 != (int *)0x0) {
    cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar1 != '\0') {
      iVar4 = (**(code **)(*piVar5 + 0xc))("net_connection_debug.log",0,0);
      if (iVar4 != 0) {
        piVar5 = (int *)FUN_00429a50();
        (**(code **)(*piVar5 + 4))
                  (piVar5,"STEAM: Sending authentication request to SteamID = %u:%u:%u",puVar6,
                   uVar2 & 0xfffff,uVar2 >> 0x14 & 0xf);
      }
    }
  }
  return 1;
}

