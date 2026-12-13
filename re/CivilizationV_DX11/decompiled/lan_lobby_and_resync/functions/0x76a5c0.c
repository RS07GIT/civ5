// rea decompile_all
// name: FUN_0076a5c0
// address: 0x76a5c0
// body: available
// range: 0x76a5c0-0x76a761 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0076a5c0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int unaff_EBP;
  int unaff_ESI;
  int iVar5;
  undefined1 auStack_50 [4];
  int iStack_4c;
  int iStack_48;
  undefined4 auStack_44 [17];
  
  lua_createtable(param_1,0,0);
  iVar4 = 1;
  iStack_4c = 0;
  iStack_48 = 0;
  auStack_44[0] = 0;
  FUN_007b3dd0(auStack_50);
  iVar5 = iStack_4c;
  if (iStack_4c != iStack_48) {
    do {
      lua_createtable(param_1,0,1);
      uVar2 = FUN_004d6b90();
      lua_pushstring(param_1,uVar2);
      lua_setfield(param_1,0xfffffffe,&DAT_0099b6b8);
      lua_rawseti(param_1,0xfffffffe,iVar4);
      iVar5 = iVar5 + 0x218;
      iVar4 = iVar4 + 1;
    } while (iVar5 != iStack_48);
  }
  (*(code *)&LAB_0061f47a_4)(0);
  cVar1 = FUN_0061f5b4(auStack_44,
                       "SELECT Name, Description, ModFiles.EvaluatedPath FROM ModEntryPoints inner join Mods on ModEntryPoints.ModID = Mods.ModID and ModEntryPoints.Version = Mods.Version inner join ModFiles on ModEntryPoints.ModID = ModFiles.ModID and ModEntryPoints.Version = ModFiles.Version and ModEntryPoints.File = ModFiles.Path WHERE ModEntryPoints.Type=\'Map\' and Mods.Activated = 1"
                       ,0xffffffff);
  if (cVar1 != '\0') {
    cVar1 = (*(code *)&LAB_0061f591_1)();
    while (cVar1 != '\0') {
      lua_createtable(param_1,0,3);
      uVar2 = lua_gettop(param_1);
      uVar3 = (*(code *)&LAB_0061f564_6)(0);
      lua_pushstring(param_1,uVar3);
      lua_setfield(param_1,uVar2,&DAT_0099b830);
      uVar3 = (*(code *)&LAB_0061f564_6)(1);
      lua_pushstring(param_1,uVar3);
      lua_setfield(param_1,uVar2,"Description");
      uVar3 = (*(code *)&LAB_0061f564_6)(2);
      lua_pushstring(param_1,uVar3);
      lua_setfield(param_1,uVar2,&DAT_0099b844);
      lua_rawseti(param_1,0xfffffffe,iVar4);
      iVar4 = iVar4 + 1;
      cVar1 = (*(code *)&LAB_0061f591_1)();
    }
  }
  (*(code *)&LAB_0061f4e3_1)();
  iVar4 = unaff_ESI;
  if (unaff_ESI != 0) {
    for (; iVar4 != unaff_EBP; iVar4 = iVar4 + 0x218) {
      FUN_00496290();
    }
    FUN_0045e060(unaff_ESI);
  }
  return 1;
}

