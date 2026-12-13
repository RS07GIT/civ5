// rea decompile_all
// name: FUN_004412f0
// address: 0x4412f0
// body: available
// range: 0x4412f0-0x441ab7 inclusive
// range: 0x441b6f-0x441cf0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004412f0(int param_1)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint *puVar7;
  undefined4 uVar8;
  int *piVar9;
  int iVar10;
  undefined4 uVar11;
  uint uVar12;
  LPCRITICAL_SECTION p_Var13;
  uint uStack_6c;
  uint uStack_68;
  int *piStack_64;
  uint uStack_60;
  uint uStack_5c;
  int *piStack_58;
  uint *puStack_54;
  uint uStack_50;
  int iStack_4c;
  LPCRITICAL_SECTION p_Stack_48;
  uint uStack_44;
  uint uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  uint *puStack_28;
  uint *puStack_24;
  int local_1c;
  uint *local_18;
  uint *puStack_14;
  int local_c;
  
  if (*(int *)(param_1 + 0x7c) == 2) {
    if (*(int **)(param_1 + 0x58) != (int *)0x0) {
      if (*(char *)(param_1 + 0x81) == '\0') {
        (**(code **)(**(int **)(param_1 + 0x58) + 4))();
      }
      piVar9 = DAT_060274f4;
      if ((DAT_060274f4 == (int *)0x0) ||
         (cVar2 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar2 == '\0')) {
        piStack_64 = (int *)0x0;
      }
      else {
        piStack_64 = (int *)(**(code **)(*piVar9 + 0xc))("net_connection_debug.log",0,0);
      }
      uStack_6c = 0;
      FUN_004499d0(*(undefined4 *)(param_1 + 0x58));
      if (puStack_28 != puStack_24) {
        puStack_54 = puStack_28 + 4;
        do {
          uVar12 = *puStack_54;
          uVar1 = puStack_54[1];
          uStack_44 = uVar12;
          uStack_40 = uVar1;
          cVar2 = FUN_00429470();
          puVar6 = puStack_54;
          if (cVar2 == '\0') {
            if (piStack_64 != (int *)0x0) {
              (**(code **)(*piStack_64 + 4))
                        (piStack_64,"ERROR: Packet received with an invalid SteamID: Size = 0x%X",
                         uStack_6c);
            }
          }
          else {
            piStack_58 = (int *)puStack_54[-3];
            uStack_6c = puStack_54[-2] - (int)piStack_58;
            uStack_60 = FUN_00441e10(*puStack_54,puStack_54[1]);
            p_Stack_48 = (LPCRITICAL_SECTION)(DAT_060273e8 + 0x88);
            uStack_50 = uStack_60;
            FUN_0043b770(&uStack_50);
            piVar9 = piStack_64;
            if (iStack_4c == p_Stack_48->LockCount) {
              iVar3 = 0;
            }
            else {
              iVar3 = *(int *)(iStack_4c + 0x10);
            }
            if (iVar3 == 0) {
              FUN_00449b40(*puVar6,puVar6[1]);
              piVar4 = piStack_58;
              piVar9 = piStack_64;
              if (uStack_6c < 8) {
                if (piStack_64 != (int *)0x0) {
                  iVar3 = SteamFriends();
                  if (iVar3 == 0) {
                    puVar5 = &DAT_00a13f97;
                  }
                  else {
                    piVar4 = (int *)SteamFriends();
                    puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                  }
                  (**(code **)(*piVar9 + 4))
                            (piVar9,
                             "ERROR: Connection packet received from (%s [%u:%u:%u]) was too small: Size = 0x%X"
                             ,puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                }
              }
              else {
                iVar3 = *piStack_58;
                iVar10 = piStack_58[1];
                if ((iVar3 == 0x434f4e4e) && (iVar10 == 0x46697265)) {
                  if (piStack_64 != (int *)0x0) {
                    iVar3 = SteamFriends();
                    if (iVar3 == 0) {
                      puVar5 = &DAT_00a13f97;
                    }
                    else {
                      piVar4 = (int *)SteamFriends();
                      puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                    }
                    (**(code **)(*piVar9 + 4))
                              (piVar9,
                               "Connection request received from (%s [%u:%u:%u]): Size = 0x%X",
                               puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                  }
                  piVar9 = (int *)0x0;
                  if ((LPCRITICAL_SECTION)(uStack_6c - 8) != (LPCRITICAL_SECTION)0x0) {
                    piVar9 = piStack_58 + 2;
                  }
                  uVar8 = 1;
                  p_Var13 = (LPCRITICAL_SECTION)(uStack_6c - 8);
                }
                else {
                  if ((iVar3 != 0x52504c59) || (iVar10 != 0x46697265)) {
                    if ((iVar3 == 0x52465553) && (iVar10 == 0x46697265)) {
                      if (piStack_64 != (int *)0x0) {
                        iVar3 = SteamFriends();
                        if (iVar3 == 0) {
                          puVar5 = &DAT_00a13f97;
                        }
                        else {
                          piVar4 = (int *)SteamFriends();
                          puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                        }
                        (**(code **)(*piVar9 + 4))
                                  (piVar9,
                                   "Connection refuse received from (%s [%u:%u:%u]): Size = 0x%X",
                                   puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                      }
                      FUN_00440f70(param_1,uStack_60,1);
                      FUN_00449bc0(uVar12,uVar1);
                    }
                    else if (piStack_64 != (int *)0x0) {
                      iVar3 = SteamFriends();
                      if (iVar3 == 0) {
                        puVar5 = &DAT_00a13f97;
                      }
                      else {
                        piVar4 = (int *)SteamFriends();
                        puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                      }
                      (**(code **)(*piVar9 + 4))
                                (piVar9,
                                 "ERROR: Unexpected connection packet received from (%s [%u:%u:%u]): Size = 0x%X"
                                 ,puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                    }
                    goto LAB_00441855;
                  }
                  p_Stack_48 = (LPCRITICAL_SECTION)(uStack_6c - 8);
                  piStack_58 = (int *)0x0;
                  if (p_Stack_48 != (LPCRITICAL_SECTION)0x0) {
                    piStack_58 = piVar4 + 2;
                  }
                  if (piStack_64 != (int *)0x0) {
                    iVar3 = SteamFriends();
                    if (iVar3 == 0) {
                      puVar5 = &DAT_00a13f97;
                    }
                    else {
                      piVar4 = (int *)SteamFriends();
                      puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                    }
                    (**(code **)(*piVar9 + 4))
                              (piVar9,
                               "Connection response received from (%s [%u:%u:%u]): Size = 0x%X",
                               puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                  }
                  uVar8 = 0;
                  piVar9 = piStack_58;
                  p_Var13 = p_Stack_48;
                }
                FUN_00441e90(uVar12,uVar1);
                FUN_00441f40(param_1,piVar9,p_Var13,uVar8);
              }
            }
            else if (uStack_6c < 8) {
LAB_00441583:
              if ((*(int *)(param_1 + 0x50) != 0) && (uStack_60 != 0)) {
                (**(code **)(**(int **)(param_1 + 0x50) + 0x14))(uStack_60,piStack_58,uStack_6c,1);
              }
            }
            else {
              iVar3 = *piStack_58;
              iVar10 = piStack_58[1];
              if ((iVar3 == 0x434f4e4e) && (iVar10 == 0x46697265)) {
                if (piStack_64 != (int *)0x0) {
                  iVar3 = SteamFriends();
                  if (iVar3 == 0) {
                    puVar5 = &DAT_00a13f97;
                  }
                  else {
                    piVar4 = (int *)SteamFriends();
                    puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                  }
                  (**(code **)(*piVar9 + 4))
                            (piVar9,
                             "Connection request received from (%s [%u:%u:%u]), but a connection already exists.  Closing old connection: Size = 0x%X"
                             ,puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                }
                FUN_00449a60(*(undefined4 *)(param_1 + 0x58),"SUFReriF",8,uVar12,uVar1);
                FUN_00440f70(param_1,uStack_60,1);
              }
              else if ((iVar3 == 0x52465553) && (iVar10 == 0x46697265)) {
                if (piStack_64 != (int *)0x0) {
                  iVar3 = SteamFriends();
                  if (iVar3 == 0) {
                    puVar5 = &DAT_00a13f97;
                  }
                  else {
                    piVar4 = (int *)SteamFriends();
                    puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                  }
                  (**(code **)(*piVar9 + 4))
                            (piVar9,
                             "Connection refuse received from (%s [%u:%u:%u]), but a connection already exists.  Closing old connection: Size = 0x%X"
                             ,puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf,uStack_6c);
                }
                FUN_00440f70(param_1,uStack_60,1);
              }
              else {
                if ((iVar3 != 0x52504c59) || (iVar10 != 0x46697265)) goto LAB_00441583;
                if (piStack_64 != (int *)0x0) {
                  iVar3 = SteamFriends();
                  if (iVar3 == 0) {
                    puVar5 = &DAT_00a13f97;
                  }
                  else {
                    piVar4 = (int *)SteamFriends();
                    puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(uVar12,uVar1);
                  }
                  (**(code **)(*piVar9 + 4))
                            (piVar9,
                             "Connection reply received from (%s [%u:%u:%u]), but a connection already exists."
                             ,puVar5,uVar12,uVar1 & 0xfffff,uVar1 >> 0x14 & 0xf);
                }
              }
            }
          }
LAB_00441855:
          puVar6 = puStack_54 + 6;
          puVar7 = puStack_54 + 2;
          puStack_54 = puVar6;
        } while (puVar7 != puStack_24);
      }
      FUN_00449c10(*(undefined4 *)(param_1 + 0x58),&local_1c);
      if ((((int)puStack_14 - (int)local_18 & 0xfffffff8U) != 0) &&
         (puStack_54 = local_18, local_18 != puStack_14)) {
        do {
          uVar12 = puStack_54[1];
          uVar1 = *puStack_54;
          uStack_60 = uVar1;
          uStack_5c = uVar12;
          uVar8 = FUN_00441e10(uVar1,uVar12);
          if (piStack_64 != (int *)0x0) {
            iVar3 = SteamFriends();
            if (iVar3 == 0) {
              puVar5 = &DAT_00a13f97;
            }
            else {
              piVar9 = (int *)SteamFriends();
              puVar5 = (undefined1 *)(**(code **)(*piVar9 + 0x1c))(uVar1,uVar12);
            }
            (**(code **)(*piStack_64 + 4))
                      (piStack_64,"Connection time out (%s [%u:%u:%u])",puVar5,uVar1,
                       uVar12 & 0xfffff,uVar12 >> 0x14 & 0xf);
          }
          FUN_00440f70(param_1,uVar8,1);
          iVar3 = *(int *)(param_1 + 0x58);
          uStack_68 = uStack_5c;
          p_Stack_48 = (LPCRITICAL_SECTION)(iVar3 + 0x74);
          uStack_6c = uStack_60;
          EnterCriticalSection(p_Stack_48);
          FUN_0044abd0(iVar3 + 0xb0,&uStack_44,&uStack_6c);
          FUN_0043ba00(uStack_44,uStack_40);
          FUN_0044b300(iVar3 + 0xbc,&uStack_3c,&uStack_6c);
          FUN_0044a700(uStack_3c,uStack_38);
          FUN_0044b300(iVar3 + 200,&uStack_34,&uStack_6c);
          FUN_0044a700(uStack_34,uStack_30);
          LeaveCriticalSection(p_Stack_48);
          if (*(char *)(param_1 + 0x80) == '\0') {
            piVar9 = (int *)SteamNetworking();
          }
          else {
            piVar9 = (int *)SteamGameServerNetworking();
          }
          if (piVar9 != (int *)0x0) {
            (**(code **)(*piVar9 + 0x10))(uStack_60,uStack_5c);
          }
          puStack_54 = puStack_54 + 2;
        } while (puStack_54 != puStack_14);
      }
      if ((local_18 != (uint *)0x0) && (cVar2 = FSBADeallocate(local_18), cVar2 == '\0')) {
        free(local_18);
      }
      if (puStack_28 != (uint *)0x0) {
        FUN_00444060(puStack_24,p_Stack_48);
        cVar2 = FSBADeallocate(puStack_28);
        if (cVar2 == '\0') {
          free(puStack_28);
        }
      }
    }
  }
  else if (*(int *)(param_1 + 0x54) != 0) {
    iVar10 = FUN_00431350(*(int *)(param_1 + 0x54),&local_1c);
    iVar3 = local_c;
    while (0 < iVar10) {
      if (local_18 == (uint *)0x0) {
        uVar12 = 0;
      }
      else {
        uVar12 = local_18[2];
      }
      local_c = iVar3;
      switch(local_1c) {
      case 1:
        if ((*(int *)(param_1 + 0x50) != 0) && (uVar12 != 0)) {
          uVar8 = 0;
          uVar11 = 0;
          if (iVar3 != 0) {
            uVar8 = *(undefined4 *)(iVar3 + 8);
            uVar11 = *(undefined4 *)(iVar3 + 0xc);
          }
          FUN_00441f40(param_1,uVar8,uVar11,1);
        }
        break;
      case 2:
        if ((*(int *)(param_1 + 0x50) != 0) && (uVar12 != 0)) {
          uVar8 = 0;
          uVar11 = 0;
          if (iVar3 != 0) {
            uVar8 = *(undefined4 *)(iVar3 + 8);
            uVar11 = *(undefined4 *)(iVar3 + 0xc);
          }
          FUN_00441f40(param_1,uVar8,uVar11,0);
        }
        break;
      case 3:
        if ((_DAT_06028934 & 1) == 0) {
          _DAT_06028934 = _DAT_06028934 | 1;
          piRam06028930 = (int *)FUN_00468360();
        }
        piVar9 = (int *)(**(code **)(*piRam06028930 + 0xc))("net_message_debug.log",0,0);
        (**(code **)(*piVar9 + 4))(piVar9,"*** ENET_EVENT_TYPE_DISCONNECT");
        FUN_00442040();
        break;
      case 4:
        func_0x00442000();
      }
      if (iVar3 != 0) {
        if (*(code **)(iVar3 + 0x10) != (code *)0x0) {
          (**(code **)(iVar3 + 0x10))(iVar3);
        }
        if (((*(byte *)(iVar3 + 4) & 4) == 0) && (*(int *)(iVar3 + 8) != 0)) {
          (*DAT_00b48c8c)(*(int *)(iVar3 + 8));
        }
        (*DAT_00b48c8c)(iVar3);
      }
      iVar10 = FUN_00431350(*(undefined4 *)(param_1 + 0x54),&local_1c);
      iVar3 = local_c;
    }
    if (local_1c == 3) {
      if ((_DAT_06028934 & 2) == 0) {
        _DAT_06028934 = _DAT_06028934 | 2;
        DAT_0602892c = (int *)FUN_00468360();
      }
      piVar9 = (int *)(**(code **)(*DAT_0602892c + 0xc))("net_message_debug.log",0,0);
      (**(code **)(*piVar9 + 4))(piVar9,"*** ENET_EVENT_TYPE_DISCONNECT");
      if (local_18 == (uint *)0x0) {
        uVar12 = 0;
      }
      else {
        uVar12 = local_18[2];
      }
      FUN_00440f70(param_1,uVar12,1);
    }
  }
  iVar3 = *(int *)(param_1 + 0x78);
  while (iVar3 != 0) {
    piVar9 = *(int **)(param_1 + 0x5c);
    uVar12 = *(uint *)(param_1 + 0x74) >> 2;
    if (piVar9 == (int *)0x0) {
      iVar3 = 0;
    }
    else {
      iVar3 = *piVar9;
    }
    if (*(uint *)(iVar3 + 0x14) <= uVar12) {
      if (piVar9 == (int *)0x0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *piVar9;
      }
      uVar12 = uVar12 - *(int *)(iVar3 + 0x14);
    }
    if (piVar9 == (int *)0x0) {
      iVar3 = 0;
    }
    else {
      iVar3 = *piVar9;
    }
    iVar3 = *(int *)(*(int *)(*(int *)(iVar3 + 0x10) + uVar12 * 4) +
                    (*(uint *)(param_1 + 0x74) & 3) * 4);
    if (*(int *)(param_1 + 0x78) != 0) {
      *(int *)(param_1 + 0x74) = *(int *)(param_1 + 0x74) + 1;
      if ((uint)(*(int *)(param_1 + 0x70) * 4) <= *(uint *)(param_1 + 0x74)) {
        *(undefined4 *)(param_1 + 0x74) = 0;
      }
      iVar10 = *(int *)(param_1 + 0x78) + -1;
      *(int *)(param_1 + 0x78) = iVar10;
      if (iVar10 == 0) {
        *(undefined4 *)(param_1 + 0x74) = 0;
      }
    }
    if (iVar3 != 0) {
      if (*(int *)(param_1 + 0x50) != 0) {
        (**(code **)(**(int **)(param_1 + 0x50) + 0x14))
                  (0,*(undefined4 *)(iVar3 + 8),*(undefined4 *)(iVar3 + 0xc),1);
      }
      if (*(code **)(iVar3 + 0x10) != (code *)0x0) {
        (**(code **)(iVar3 + 0x10))(iVar3);
      }
      if (((*(byte *)(iVar3 + 4) & 4) == 0) && (*(int *)(iVar3 + 8) != 0)) {
        (*DAT_00b48c8c)(*(int *)(iVar3 + 8));
      }
      (*DAT_00b48c8c)(iVar3);
    }
    iVar3 = *(int *)(param_1 + 0x78);
  }
  return;
}

