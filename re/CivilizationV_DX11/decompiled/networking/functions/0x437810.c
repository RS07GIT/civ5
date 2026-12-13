// rea decompile_all
// name: FUN_00437810
// address: 0x437810
// body: available
// range: 0x437810-0x437d8e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00437810(int param_1,int param_2,uint param_3)

{
  char cVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  undefined1 *puVar5;
  int *piVar6;
  int in_ECX;
  uint unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *_Memory;
  int iVar7;
  int *piVar8;
  int *local_8c;
  undefined4 uStack_88;
  uint uStack_84;
  uint local_80;
  int local_7c;
  int iStack_78;
  int iStack_74;
  undefined **local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  void *local_5c;
  undefined4 local_58;
  int local_54;
  undefined4 local_50;
  char local_4c;
  undefined1 local_4b;
  undefined4 local_48;
  undefined4 uStack_44;
  int iStack_3c;
  int iStack_34;
  int iStack_2c;
  int iStack_24;
  undefined1 auStack_10 [12];
  
  iVar2 = DAT_060273e8;
  local_7c = *(int *)(in_ECX + 0xc);
  local_80 = 0;
  FUN_00432770(&local_8c);
  piVar8 = DAT_060274f4;
  if (local_8c != *(int **)(iVar2 + 8)) {
    piVar6 = (int *)local_8c[3];
    _Memory = (undefined4 *)0x0;
    if (piVar6 != (int *)0x0) {
      local_7c = 0;
      if ((DAT_060274f4 == (int *)0x0) ||
         (cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar1 == '\0')) {
        local_8c = (int *)0x0;
      }
      else {
        local_8c = (int *)(**(code **)(*piVar8 + 0xc))("net_connection_debug.log",0,0);
      }
      piVar8 = local_8c;
      local_6c = 1;
      local_68 = 1;
      local_64 = 0;
      local_60 = 0;
      local_70 = &PTR_LAB_00a1b438;
      local_5c = (void *)0x0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_4c = '\x01';
      local_4b = 0;
      local_48 = 2;
      uStack_44 = 0;
      cVar1 = (**(code **)(*piVar6 + 0xc4))();
      if (cVar1 == '\0') {
        if (param_3 == 4) {
          FUN_0047e320(4,param_2);
          FUN_004795d0(&local_7c);
          FUN_0047e450();
        }
        else if (piVar8 != (int *)0x0) {
          (**(code **)(*piVar8 + 4))
                    (piVar8,
                     "FNetLobbySteamBase::ConnectionAttempt, Invalid data passed on peer connection attempt.  Expecting data size %d, got %d"
                     ,4,param_3);
        }
        iVar2 = (**(code **)(*piVar6 + 0x140))();
        local_80 = (local_7c != iVar2) - 1 & 2;
        if (local_80 == 0) {
          if (piVar8 != (int *)0x0) {
            (**(code **)(*piVar8 + 4))
                      (piVar8,
                       "FNetLobbySteamBase::ConnectionAttempt, client session keys *do not* match");
          }
        }
        else if (piVar8 != (int *)0x0) {
          (**(code **)(*piVar8 + 4))
                    (piVar8,"FNetLobbySteamBase::ConnectionAttempt, client session keys match");
        }
      }
      else if (param_3 < 5) {
        if (piVar8 != (int *)0x0) {
          (**(code **)(*piVar8 + 4))
                    (piVar8,
                     "FNetLobbySteamBase::ConnectionAttempt, unexpectedly small connection data, %d bytes"
                     ,param_3);
        }
      }
      else {
        uStack_88 = 0;
        if ((param_2 != 0) && (param_3 != 0)) {
          iVar2 = GetSmallObjectAllocator(1);
          if (((iVar2 == 0) ||
              (((*(char *)(iVar2 + 0xb8) != '\0' || (iVar2 = FUN_00467680(), iVar2 == 0)) ||
               (iVar2 = FUN_00467570(), iVar2 == 0)))) &&
             (pvVar3 = malloc(0x30), pvVar3 == (void *)0x0)) {
            uStack_88 = 0;
          }
          else {
            uStack_88 = FUN_0047e320(param_3,param_2);
          }
          FUN_004293c0(&iStack_78);
          piVar4 = (int *)FUN_0043c9c0();
          if (piVar4 != (int *)0x0) {
            iVar2 = 0;
            iVar7 = 0;
            if ((piVar4[2] == 2) || (piVar4[2] == 3)) {
              piVar4 = (int *)(**(code **)(*piVar4 + 0xec))(auStack_10);
              iVar2 = *piVar4;
              iVar7 = piVar4[1];
            }
            if ((iVar2 != iStack_78) || (iVar7 != iStack_74)) {
              if (piVar8 != (int *)0x0) {
                (**(code **)(*piVar8 + 4))
                          (piVar8,
                           "FNetLobbySteamBase::ConnectionAttempt, client is not in the same lobby as the host"
                          );
              }
              FUN_0047e450();
              return 0;
            }
          }
          iVar2 = GetSmallObjectAllocator(1);
          if (((((iVar2 == 0) || (*(char *)(iVar2 + 0xb8) != '\0')) ||
               (iVar2 = FUN_00467680(), iVar2 == 0)) ||
              (_Memory = (undefined4 *)FUN_00467570(), _Memory == (undefined4 *)0x0)) &&
             (_Memory = malloc(0x44), _Memory == (undefined4 *)0x0)) {
            _Memory = (undefined4 *)0x0;
          }
          else {
            memset(_Memory + 1,0,0x40);
            *_Memory = 0xffffffff;
            FUN_0043bac0();
          }
        }
        cVar1 = (**(code **)(*piVar6 + 0x30))(_Memory,uStack_88,&local_70);
        if (cVar1 != '\0') {
          local_80 = 2;
        }
        cVar1 = FSBADeallocate(_Memory);
        if (cVar1 == '\0') {
          free(_Memory);
        }
      }
      cVar1 = (**(code **)(*piVar6 + 200))();
      if (cVar1 == '\0') {
        iVar2 = SteamNetworking();
      }
      else {
        iVar2 = SteamGameServerNetworking();
      }
      if ((iVar2 != 0) && (param_1 != 0)) {
        (**(code **)(*piVar6 + 0x11c))(&uStack_88,param_1);
        cVar1 = FUN_00429470();
        if (cVar1 != '\0') {
          FUN_0047e410();
          iStack_74 = 0x46697265;
          if (local_80 == 2) {
            iStack_78 = 0x52504c59;
            FUN_00478fe0(&iStack_78);
            FUN_0047e510(local_54 - (int)local_5c,local_5c);
            piVar8 = (int *)0x1;
            (**(code **)(*piVar6 + 0x50))(param_1,iStack_2c,iStack_24 - iStack_2c);
            if (piVar8 != (int *)0x0) {
              iVar2 = SteamFriends();
              if (iVar2 == 0) {
                puVar5 = &DAT_00a13f97;
              }
              else {
                piVar4 = (int *)SteamFriends();
                puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(unaff_EDI,unaff_ESI);
              }
              (**(code **)(*piVar8 + 4))
                        (piVar8,"Connection response sent to (%s [%u:%u:%u]): Size = 0x%X",puVar5,
                         unaff_EDI,unaff_ESI & 0xfffff,unaff_ESI >> 0x14 & 0xf,iStack_34 - iStack_3c
                        );
            }
            cVar1 = (**(code **)(*piVar6 + 200))();
            if (((cVar1 != '\0') && (iVar2 = FUN_0043c9c0(), iVar2 != 0)) &&
               (*(int *)(iVar2 + 8) == 3)) {
              local_80 = FUN_00436960(iVar2,param_1,param_2,param_3);
            }
          }
          else {
            iStack_78 = 0x52465553;
            FUN_00478fe0(&iStack_78);
            FUN_0047e510(local_54 - (int)local_5c,local_5c);
            (**(code **)(*piVar6 + 0x50))(param_1,iStack_2c,iStack_24 - iStack_2c,1);
            piVar8 = local_8c;
            if (local_8c != (int *)0x0) {
              iVar2 = SteamFriends();
              if (iVar2 == 0) {
                puVar5 = &DAT_00a13f97;
              }
              else {
                piVar6 = (int *)SteamFriends();
                puVar5 = (undefined1 *)(**(code **)(*piVar6 + 0x1c))(uStack_88,uStack_84);
              }
              (**(code **)(*piVar8 + 4))
                        (piVar8,"Connection refused sent to (%s [%u:%u:%u]): Size = 0x%X",puVar5,
                         uStack_88,uStack_84 & 0xfffff,uStack_84 >> 0x14 & 0xf,iStack_24 - iStack_2c
                        );
            }
          }
          FUN_0047e450();
        }
      }
      pvVar3 = local_5c;
      local_70 = &PTR_LAB_00a1b438;
      if ((local_4c != '\0') && (cVar1 = FSBADeallocate(local_5c), cVar1 == '\0')) {
        free(pvVar3);
      }
    }
  }
  return local_80;
}

