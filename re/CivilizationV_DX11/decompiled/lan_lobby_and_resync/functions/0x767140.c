// rea decompile_all
// name: FUN_00767140
// address: 0x767140
// body: available
// range: 0x767140-0x7672af inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00767140(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 auStack_44 [17];
  
  uVar2 = luaL_checklstring(param_1,1,0);
  uVar3 = luaL_checkinteger(param_1,2);
  auStack_44[0] = luaL_checklstring(param_1,3,0);
  (*(code *)&LAB_0061f47a_4)(0);
  cVar1 = FUN_0061f5b4(auStack_44,
                       "SELECT md5,EvaluatedPath FROM ModFiles where ModID = ? and Version = ? and Path = ? LIMIT 1"
                       ,0xffffffff);
  if (cVar1 != '\0') {
    uVar4 = 0xffffffff;
    (*(code *)&LAB_0061f6ac_2)(1,uVar2,0xffffffff,0);
    (*(code *)&LAB_0061f773_3)(2,uVar3);
    (*(code *)&LAB_0061f6ac_2)(3,uVar4,0xffffffff,0);
    cVar1 = (*(code *)&LAB_0061f591_1)();
    if (cVar1 != '\0') {
      lua_createtable(param_1,0,5);
      uVar2 = lua_gettop(param_1);
      lua_pushvalue(param_1,1);
      lua_setfield(param_1,uVar2,"ModID");
      lua_pushvalue(param_1,2);
      lua_setfield(param_1,uVar2,"Version");
      lua_pushvalue(param_1,3);
      lua_setfield(param_1,uVar2,&DAT_0099b23c);
      uVar3 = (*(code *)&LAB_0061fa95_3)(&DAT_0099b1cc);
      lua_pushstring(param_1,uVar3);
      lua_setfield(param_1,uVar2,&DAT_0099b244);
      uVar3 = (*(code *)&LAB_0061fa95_3)("EvaluatedPath");
      lua_pushstring(param_1,uVar3);
      lua_setfield(param_1,uVar2,"EvaluatedPath");
      (*(code *)&LAB_0061f4e3_1)();
      return 1;
    }
  }
  (*(code *)&LAB_0061f4e3_1)();
  return 0;
}

