// rea decompile_all
// name: FUN_00767520
// address: 0x767520
// body: available
// range: 0x767520-0x767732 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00767520(undefined4 param_1)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  char *pcVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  int unaff_EBX;
  int iVar7;
  int iVar8;
  int unaff_EBP;
  undefined1 *puVar9;
  undefined4 uVar10;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> abStack_72 [6];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> abStack_6c [40];
  undefined1 auStack_44 [68];
  
  lua_pushstring(param_1,&DAT_0099b434);
  lua_gettop(param_1);
  lua_pushstring(param_1,"Enabled");
  lua_pushstring(param_1,"Version");
  lua_createtable(param_1,0,0);
  lua_gettop(param_1);
  (*(code *)&LAB_0061f47a_4)(0);
  uVar10 = 0xffffffff;
  puVar9 = auStack_44;
  cVar1 = FUN_0061f5b4(puVar9,
                       "SELECT ModID,  Mods.Version, Name, Value, Mods.Enabled from ModProperties natural join Mods where Mods.Installed = 1 order by ModID, Mods.Version"
                       ,0xffffffff);
  if (cVar1 != '\0') {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>(abStack_6c);
    cVar1 = (*(code *)&LAB_0061f591_1)();
    if (cVar1 != '\0') {
      iVar7 = 1;
      do {
        pcVar4 = (char *)(*(code *)&LAB_0061f564_6)(0);
        puVar5 = (undefined1 *)(*(code *)&LAB_0061f686_4)(1);
        (*(code *)&LAB_0061f564_6)(2);
        uVar6 = (*(code *)&LAB_0061f564_6)(3);
        bVar2 = std::operator!=<char,std::char_traits<char>,std::allocator<char>_>
                          (abStack_72 + -10,pcVar4);
        if ((bVar2) || (puVar9 != puVar5)) {
          iVar8 = iVar7 + 1;
          iVar7 = iVar8;
          lua_createtable(param_1,0,3);
          lua_pushvalue(param_1,0xffffffff);
          lua_rawseti(param_1,unaff_EBP,iVar8);
          iVar8 = unaff_EBX;
          lua_pushvalue(param_1,unaff_EBX);
          lua_pushstring(param_1,pcVar4);
          lua_rawset(param_1,0xfffffffd);
          lua_pushvalue(param_1,unaff_EBX + 2);
          lua_pushinteger(param_1,puVar5);
          lua_rawset(param_1,0xfffffffd);
          uVar3 = (*(code *)&LAB_0061fbae_2)(4);
          lua_pushvalue(param_1,unaff_EBP + 1);
          lua_pushboolean(param_1,uVar3);
          lua_rawset(param_1,0xfffffffd);
          std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::operator=
                    (abStack_72 + -10,pcVar4);
        }
        else {
          lua_rawgeti(param_1,unaff_EBP,iVar7);
          iVar8 = unaff_EBX;
          puVar5 = puVar9;
        }
        lua_pushstring(param_1,uVar10);
        lua_pushstring(param_1,uVar6);
        lua_rawset(param_1,0xfffffffd);
        lua_settop(param_1,0xfffffffe);
        cVar1 = (*(code *)&LAB_0061f591_1)();
        unaff_EBX = iVar8;
        puVar9 = puVar5;
      } while (cVar1 != '\0');
    }
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(abStack_6c);
  }
  (*(code *)&LAB_0061f4e3_1)();
  return 1;
}

