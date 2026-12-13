// rea decompile_all
// name: FUN_00765080
// address: 0x765080
// body: available
// range: 0x765080-0x7655b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00765080(int **param_1)

{
  char *pcVar1;
  int *piVar2;
  int *in_EAX;
  undefined4 *puVar3;
  int iVar4;
  int **ppiVar5;
  undefined1 *puVar6;
  int **ppiVar7;
  undefined4 *puVar8;
  char *pcVar9;
  undefined1 *puVar10;
  int ***pppiVar11;
  char **ppcVar12;
  int unaff_ESI;
  char *pcVar13;
  undefined1 *puVar14;
  undefined4 *puVar15;
  int **ppiStack_68;
  int **ppiStack_64;
  char *pcStack_60;
  undefined4 uStack_5c;
  char *pcStack_54;
  int **ppiStack_50;
  undefined4 uStack_4c;
  int **ppiStack_48;
  int **ppiStack_44;
  int *piStack_40;
  undefined4 uStack_3c;
  undefined1 auStack_28 [4];
  char acStack_24 [4];
  int iStack_20;
  int aiStack_18 [6];
  
  if (-1 < (int)param_1) {
    uStack_3c = (int **)0x0;
    piStack_40 = (int *)0x0;
    ppiStack_48 = (undefined4 **)0x7650a1;
    lua_createtable();
    uStack_3c = param_1;
    piStack_40 = aiStack_18;
    ppiStack_44 = (int **)0x7650b3;
    puVar3 = (undefined4 *)(**(code **)(*in_EAX + 0x7c))();
    ppiStack_44 = (int **)*puVar3;
    uStack_4c = (char *)0x7650bc;
    lua_pushstring();
    aiStack_18[0] = iStack_20 + -0xc;
    if (aiStack_18[0] != 0) {
      ppiStack_44 = (int **)0x7650d3;
      iVar4 = FStringA_GetStringInitData();
      if ((aiStack_18[0] != iVar4) && (*(short *)(aiStack_18[0] + 10) == 0)) {
        ppiStack_44 = (int **)aiStack_18[0];
        ppiStack_48 = (undefined4 **)0x7650e7;
        FUN_0045e060();
      }
    }
    iStack_20 = 0;
    ppiStack_44 = (int **)0x7650f3;
    FStringA_GetStringInitData();
    ppiStack_44 = (int **)0x999f5c;
    ppiStack_48 = (undefined4 **)0xfffffffe;
    ppiStack_50 = (int **)0x765100;
    lua_setfield();
    ppiStack_44 = param_1;
    ppiStack_48 = (undefined4 **)0x765110;
    ppiStack_48 = (int **)(**(code **)(*in_EAX + 0x88))();
    ppiStack_50 = (int **)0x765117;
    lua_pushinteger();
    ppiStack_50 = (int **)0x999f68;
    pcStack_54 = (char *)0xfffffffe;
    uStack_5c = (int **)0x765124;
    lua_setfield();
    ppiStack_48 = param_1;
    uStack_4c = (char *)0x765134;
    uStack_4c = (char *)(**(code **)(*in_EAX + 0x8c))();
    pcStack_54 = (char *)0x76513b;
    lua_pushinteger();
    pcStack_54 = "maxPlayers";
    pcStack_60 = (char *)0x765148;
    lua_setfield();
    uStack_4c = "Members";
    ppiStack_50 = (int **)0x765159;
    FUN_004218f0();
    uStack_4c = auStack_28;
    ppiStack_50 = param_1;
    pcStack_54 = acStack_24;
    (**(code **)(*in_EAX + 0x9c))();
    if (unaff_ESI != 0xc) {
      iVar4 = FStringA_GetStringInitData();
      if ((unaff_ESI + -0xc != iVar4) && (*(short *)(unaff_ESI + -2) == 0)) {
        uStack_5c = (int **)0x765198;
        FUN_0045e060();
      }
    }
    FStringA_GetStringInitData();
    pcStack_60 = (char *)0x7651af;
    lua_pushstring();
    pcStack_60 = "Players";
    ppiStack_64 = (int **)0xfffffffe;
    lua_setfield();
    lua_pushinteger();
    lua_setfield();
    uStack_5c = (int **)0x7651e1;
    FUN_004218f0();
    uStack_5c = param_1;
    pcStack_60 = auStack_28 + -0x10;
    ppiStack_64 = (int **)0x7651f8;
    (**(code **)(*in_EAX + 0x9c))();
    piVar2 = piStack_40;
    ppiVar7 = (int **)(piStack_40 + -3);
    if (ppiVar7 != (int **)0x0) {
      ppiStack_64 = (int **)0x76520c;
      ppiVar5 = (int **)FStringA_GetStringInitData();
      if ((ppiVar7 != ppiVar5) && (*(short *)((int)piVar2 + -2) == 0)) {
        ppiStack_68 = (undefined4 **)0x765220;
        ppiStack_64 = ppiVar7;
        FUN_0045e060();
      }
    }
    piStack_40 = (int *)0x0;
    ppiStack_64 = (int **)0x76522c;
    FStringA_GetStringInitData();
    ppiStack_64 = ppiStack_44;
    lua_pushstring();
    lua_setfield();
    ppiStack_64 = (int **)0x999fac;
    ppiStack_68 = (undefined4 **)0x765255;
    FUN_004218f0();
    ppiStack_64 = &piStack_40;
    ppiStack_68 = param_1;
    (**(code **)(*in_EAX + 0x9c))();
    ppiStack_44 = (int **)(uStack_4c + -0xc);
    if (ppiStack_44 != (int **)0x0) {
      puVar6 = (undefined1 *)FStringA_GetStringInitData();
      if ((ppiStack_44 != (int **)puVar6) && (*(short *)((int)ppiStack_44 + 10) == 0)) {
        FUN_0045e060(ppiStack_44);
      }
    }
    uStack_4c = (char *)0x0;
    FStringA_GetStringInitData();
    lua_pushstring();
    lua_setfield();
    FUN_004218f0("WorldSizeTranslated");
    puVar3 = &uStack_4c;
    (**(code **)(*in_EAX + 0x9c))();
    ppiStack_50 = &piStack_40;
    if (ppiStack_50 != (int **)0x0) {
      ppiVar7 = (int **)FStringA_GetStringInitData();
      if ((ppiStack_50 != ppiVar7) && (*(short *)((int)ppiStack_50 + 10) == 0)) {
        FUN_0045e060(ppiStack_50);
      }
    }
    FStringA_GetStringInitData();
    lua_pushstring();
    lua_setfield();
    FUN_004218f0("dlc_hosted");
    puVar6 = auStack_28 + -0x30;
    (**(code **)(*in_EAX + 0x9c))(&ppiStack_68);
    uStack_5c = ppiStack_64 + -3;
    if (uStack_5c != (int **)0x0) {
      ppiVar7 = (int **)FStringA_GetStringInitData();
      if ((uStack_5c != ppiVar7) && (*(short *)((int)uStack_5c + 10) == 0)) {
        FUN_0045e060(uStack_5c);
      }
    }
    ppiStack_64 = (int **)0x0;
    FStringA_GetStringInitData();
    lua_pushstring();
    lua_setfield();
    FUN_004218f0("dlc_required");
    (**(code **)(*in_EAX + 0x9c))(&ppiStack_48,param_1,&ppiStack_64);
    puVar15 = puVar3 + -3;
    if (puVar15 != (undefined4 *)0x0) {
      puVar8 = (undefined4 *)FStringA_GetStringInitData();
      if ((puVar15 != puVar8) && (*(short *)((int)puVar3 + -2) == 0)) {
        FUN_0045e060(puVar15);
      }
    }
    FStringA_GetStringInitData();
    lua_pushstring();
    lua_setfield();
    FUN_006237d0();
    FUN_006238a0(&pcStack_54,&ppiStack_64);
    FUN_006239f0(&ppiStack_64,0);
    lua_pushinteger();
    lua_setfield();
    lua_pushstring();
    lua_setfield();
    lua_rawseti();
    FUN_00495980();
    pcVar1 = pcStack_54;
    pcVar13 = pcStack_54 + -0xc;
    if (pcVar13 != (char *)0x0) {
      pcVar9 = (char *)FStringA_GetStringInitData();
      if ((pcVar13 != pcVar9) && (*(short *)(pcVar1 + -2) == 0)) {
        FUN_0045e060(pcVar13);
      }
    }
    pcStack_54 = (char *)0x0;
    iVar4 = FStringA_GetStringInitData();
    pcStack_54 = (char *)(iVar4 + 0xc);
    ppiVar7 = param_1 + -3;
    if (ppiVar7 != (int **)0x0) {
      ppiVar5 = (int **)FStringA_GetStringInitData();
      if ((ppiVar7 != ppiVar5) && (*(short *)((int)param_1 + -2) == 0)) {
        FUN_0045e060(ppiVar7);
      }
    }
    FStringA_GetStringInitData();
    puVar14 = puVar6 + -0xc;
    if (puVar14 != (undefined1 *)0x0) {
      puVar10 = (undefined1 *)FStringA_GetStringInitData();
      if ((puVar14 != puVar10) && (*(short *)(puVar6 + -2) == 0)) {
        FUN_0045e060(puVar14);
      }
    }
    FStringA_GetStringInitData();
    if (&ppiStack_64 != (int ***)0x0) {
      pppiVar11 = (int ***)FStringA_GetStringInitData();
      if ((&ppiStack_64 != pppiVar11) && (uStack_5c._2_2_ == 0)) {
        FUN_0045e060(&ppiStack_64);
      }
    }
    FStringA_GetStringInitData();
    ppiVar7 = param_1 + -3;
    if (ppiVar7 != (int **)0x0) {
      ppiVar5 = (int **)FStringA_GetStringInitData();
      if ((ppiVar7 != ppiVar5) && (*(short *)((int)param_1 + -2) == 0)) {
        FUN_0045e060(ppiVar7);
      }
    }
    FStringA_GetStringInitData();
    if (&pcStack_54 != (char **)0x0) {
      ppcVar12 = (char **)FStringA_GetStringInitData();
      if ((&pcStack_54 != ppcVar12) && (uStack_4c._2_2_ == 0)) {
        FUN_0045e060(&pcStack_54);
      }
    }
    FStringA_GetStringInitData();
  }
  return;
}

