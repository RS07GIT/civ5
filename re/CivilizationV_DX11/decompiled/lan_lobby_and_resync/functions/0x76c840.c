// rea decompile_all
// name: FUN_0076c840
// address: 0x76c840
// body: available
// range: 0x76c840-0x76ca41 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0076c840(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined1 local_54 [12];
  int iStack_48;
  undefined4 uStack_44;
  int iStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  undefined4 uStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  int iStack_18;
  undefined4 uStack_14;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  iVar2 = luaL_checklstring(param_1,1,local_54);
  if (iVar2 != 0) {
    FUN_004296c0(iVar2,0);
    cVar1 = FUN_00429730();
    if (cVar1 == '\0') {
      lua_createtable(param_1,0,9);
      lua_pushstring(param_1,&DAT_0099ce20);
      lua_pushvalue(param_1,1);
      lua_rawset(param_1,0xfffffffd);
      lua_pushstring(param_1,&DAT_0099ce24);
      lua_pushinteger(param_1,uStack_8);
      lua_rawset(param_1,0xfffffffd);
      if (iStack_28 != 0) {
        lua_pushstring(param_1,"fullpath");
        lua_pushlstring(param_1,iStack_28,uStack_24);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_48 != 0) {
        lua_pushstring(param_1,"resource");
        lua_pushlstring(param_1,iStack_48,uStack_44);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_40 != 0) {
        lua_pushstring(param_1,"username");
        lua_pushlstring(param_1,iStack_40,uStack_3c);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_38 != 0) {
        lua_pushstring(param_1,"password");
        lua_pushlstring(param_1,iStack_38,uStack_34);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_30 != 0) {
        lua_pushstring(param_1,"domain");
        lua_pushlstring(param_1,iStack_30,uStack_2c);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_20 != 0) {
        lua_pushstring(param_1,&DAT_0099ce64);
        lua_pushlstring(param_1,iStack_20,uStack_1c);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_18 != 0) {
        lua_pushstring(param_1,"query");
        lua_pushlstring(param_1,iStack_18,uStack_14);
        lua_rawset(param_1,0xfffffffd);
      }
      if (iStack_10 != 0) {
        lua_pushstring(param_1,"anchor");
        lua_pushlstring(param_1,iStack_10,uStack_c);
        lua_rawset(param_1,0xfffffffd);
      }
      return 1;
    }
    luaL_error(param_1,"Failed to parse URL.");
  }
  return 0;
}

