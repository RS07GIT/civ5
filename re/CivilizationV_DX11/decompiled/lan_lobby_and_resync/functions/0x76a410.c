// rea decompile_all
// name: FUN_0076a410
// address: 0x76a410
// body: available
// range: 0x76a410-0x76a5bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0076a410(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *unaff_ESI;
  undefined4 *unaff_EDI;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined1 auStack_50 [4];
  int iStack_4c;
  int aiStack_48 [18];
  
  lua_createtable(param_1,0,0);
  FUN_00413e50(auStack_50);
  iVar3 = aiStack_48[0] - iStack_4c >> 0x1f;
  if ((aiStack_48[0] - iStack_4c) / 0x18 + iVar3 != iVar3) {
    (**(code **)(**(int **)(DAT_00b49338 + 0x1460) + 0x33c))(0x4c);
    (*(code *)&LAB_0061f47a_4)(0);
    FUN_0061f5b4(aiStack_48,
                 "SELECT Title from SteamWorkshopSubscribedFiles where PublishedFileId = ?",
                 0xffffffff);
    if (unaff_EDI != unaff_ESI) {
      iVar3 = 1;
      puVar4 = unaff_EDI + 2;
      do {
        if (*(char *)(puVar4 + -2) != '\0') {
          lua_createtable(param_1,0,0);
          (*(code *)&LAB_0061f6fd_1)(1,*puVar4,puVar4[1]);
          (*(code *)&LAB_0061f591_1)();
          uVar5 = 0;
          uVar1 = (*(code *)&LAB_0061f564_6)(0);
          lua_pushstring(param_1,uVar1);
          lua_setfield(param_1,0xfffffffe,"DisplayName");
          puVar2 = (undefined4 *)lua_newuserdata(param_1,8);
          *puVar2 = *puVar4;
          puVar2[1] = puVar4[1];
          lua_setfield(param_1,0xfffffffe,"PublishedFileId");
          puVar2 = (undefined4 *)lua_newuserdata(param_1,8);
          *puVar2 = puVar4[2];
          puVar2[1] = puVar4[3];
          lua_setfield(param_1,0xfffffffe,"DownloadHandle");
          lua_pushstring(param_1,"Downloading");
          lua_setfield(param_1,0xfffffffe,"State");
          FUN_0061f618(uVar5);
          lua_rawseti(param_1,0xfffffffe,iVar3);
          iVar3 = iVar3 + 1;
        }
        puVar2 = puVar4 + 4;
        puVar4 = puVar4 + 6;
      } while (puVar2 != unaff_ESI);
    }
    (*(code *)&LAB_0061f4e3_1)();
  }
  if (iStack_4c != 0) {
    FUN_0045e060(iStack_4c);
  }
  return 1;
}

