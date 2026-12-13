// rea decompile_all
// name: FUN_00436f30
// address: 0x436f30
// body: available
// range: 0x436f30-0x4371da inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436f30(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  char cVar3;
  undefined4 *puVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int unaff_ESI;
  undefined1 auStack_4a [6];
  undefined **local_44;
  undefined1 uStack_40;
  undefined1 uStack_3f;
  undefined **local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  uint local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 uStack_c;
  
  if (param_1[2] == 0) {
    puVar4 = (undefined4 *)FUN_00436190(*param_1,param_1[1]);
    if (puVar4 != (undefined4 *)0x0) {
      local_44 = DAT_060274f4;
      if (DAT_060274f4 != (undefined **)0x0) {
        cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))();
        if (cVar3 != '\0') {
          iVar5 = (**(code **)(*local_44 + 0xc))("net_connection_debug.log",0,0);
          if (iVar5 != 0) {
            local_44 = (undefined **)FUN_00429a50();
            (**(code **)(*local_44 + 4))
                      (local_44,"STEAM: Authentication session with SteamID = %u:%u:%u successful",
                       puVar4[1],puVar4[2] & 0xfffff,(uint)puVar4[2] >> 0x14 & 0xf);
          }
        }
      }
      *(undefined1 *)(puVar4 + 5) = 1;
      uStack_c = param_1[2];
      local_24 = 0xffffffff;
      local_28 = 0xffffffff;
      local_20 = 0xffffffff;
      local_2c = 0x4bc;
      local_38 = (uint)local_38._2_2_ << 0x10;
      local_34 = 0;
      local_30 = 0;
      local_1c = 0;
      local_18 = 0;
      local_14 = 1;
      local_10 = 0;
      local_38 = CONCAT31(local_38._1_3_,1);
      local_3c = &PTR_LAB_00a19050;
      piVar6 = (int *)FUN_004358b0();
      (**(code **)(*piVar6 + 0x40))(&local_3c,*puVar4,1);
      uVar1 = *puVar4;
      FUN_004428d0(auStack_4a + -6);
      if (((unaff_ESI != DAT_06027600) && (iVar5 = *(int *)(unaff_ESI + 0x10), iVar5 != 0)) &&
         (*(int *)(iVar5 + 0x50) != 0)) {
        (**(code **)(**(int **)(iVar5 + 0x50) + 0xc))(uVar1,puVar4[3],puVar4[4]);
        return;
      }
    }
  }
  else {
    piVar6 = (int *)SteamGameServer();
    iVar5 = param_1[1];
    (**(code **)(*piVar6 + 0x78))(*param_1);
    puVar4 = (undefined4 *)FUN_00436190(*param_1,param_1[1]);
    ppuVar2 = DAT_060274f4;
    if (puVar4 != (undefined4 *)0x0) {
      if (DAT_060274f4 != (undefined **)0x0) {
        cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))();
        if (cVar3 != '\0') {
          iVar7 = (**(code **)(*ppuVar2 + 0xc))("net_connection_debug.log",0,0);
          if (iVar7 != 0) {
            piVar6 = (int *)FUN_00429a50();
            (**(code **)(*piVar6 + 4))
                      (piVar6,
                       "STEAM: Authentication session with SteamID = %u:%u:%u unsuccessful %u",
                       puVar4[1],puVar4[2] & 0xfffff,(uint)puVar4[2] >> 0x14 & 0xf,param_1[2]);
          }
        }
      }
      local_14 = param_1[2];
      local_2c = 0xffffffff;
      local_30 = 0xffffffff;
      local_28 = 0xffffffff;
      local_34 = 0x4bc;
      uStack_3f = 0;
      local_3c = (undefined **)0x0;
      local_38 = 0;
      local_24 = 0;
      local_20 = 0;
      local_1c = 1;
      local_18 = local_18 & 0xffffff00;
      uStack_40 = 1;
      local_44 = &PTR_LAB_00a19050;
      piVar6 = (int *)FUN_004358b0();
      (**(code **)(*piVar6 + 0x40))(&local_44,*puVar4,1);
      uVar1 = *puVar4;
      FUN_004428d0(auStack_4a + -0xe);
      if ((iVar5 != DAT_06027600) && (*(int *)(iVar5 + 0x10) != 0)) {
        FUN_00440f70(*(int *)(iVar5 + 0x10),uVar1,0);
      }
      FUN_004360e0(unaff_ESI,*param_1,param_1[1]);
    }
  }
  return;
}

