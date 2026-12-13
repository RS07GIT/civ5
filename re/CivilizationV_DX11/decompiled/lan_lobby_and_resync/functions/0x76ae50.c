// rea decompile_all
// name: FUN_0076ae50
// address: 0x76ae50
// body: available
// range: 0x76ae50-0x76af04 inclusive
// range: 0x76af70-0x76af85 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0076ae50(undefined4 param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  float10 fVar5;
  undefined1 auStack_3e [62];
  
  uVar3 = luaL_checklstring(param_1,1,0);
  iVar4 = lua_gettop(param_1);
  if (2 < iVar4) {
    luaL_error(param_1,"SetValue takes 2 arguments; Name and Value");
  }
  lua_pushnil(param_1);
  iVar4 = lua_touserdata(param_1,0xffffd8ed);
  if (iVar4 != 0) {
    (*(code *)&LAB_0061f47a_4)(0);
    cVar1 = FUN_0061f5b4(auStack_3e + -6,"SELECT Value from SimpleValues where Name = ?",0xffffffff)
    ;
    if (cVar1 != '\0') {
      (*(code *)&LAB_0061f6ac_2)(1,uVar3,0xffffffff,0);
      cVar1 = (*(code *)&LAB_0061f591_1)();
      if (cVar1 != '\0') {
        uVar3 = (*(code *)&LAB_0061fbd4_2)(0);
        switch(uVar3) {
        case 1:
          uVar3 = (*(code *)&LAB_0061f686_4)(0);
          lua_pushinteger(param_1,uVar3);
          break;
        case 2:
          fVar5 = (float10)(*(code *)&LAB_0061fc0e_2)(0);
          lua_pushnumber(param_1,(double)fVar5);
          break;
        case 3:
          uVar3 = (*(code *)&LAB_0061f564_6)(0);
          lua_pushstring(param_1,uVar3);
          break;
        case 5:
          lua_pushnil(param_1);
          break;
        case 6:
          uVar2 = (*(code *)&LAB_0061fbae_2)(0);
          lua_pushboolean(param_1,uVar2);
        }
      }
    }
    (*(code *)&LAB_0061f4e3_1)();
  }
  return 1;
}

