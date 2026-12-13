// rea decompile_all
// name: FUN_00441090
// address: 0x441090
// body: available
// range: 0x441090-0x4410d9 inclusive
// range: 0x4410e0-0x44127c inclusive
// range: 0x441280-0x4412ef inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00441090(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  uint uVar11;
  int *piStack_1c;
  int aiStack_18 [2];
  undefined1 auStack_10 [4];
  undefined1 local_c [4];
  undefined4 uStack_8;
  uint uStack_4;
  
  iVar4 = (int)param_1;
  if (*(int *)((int)param_1 + 0x7c) == 2) {
    if (*(char *)((int)param_1 + 0x80) == '\0') {
      iVar4 = SteamNetworking();
    }
    else {
      iVar4 = SteamGameServerNetworking();
    }
    if (iVar4 != 0) {
      piStack_1c = (int *)*DAT_06027600;
      piVar5 = DAT_06027600;
      if (piStack_1c != DAT_06027600) {
        do {
          if ((int *)piStack_1c[4] == param_1) {
            iVar4 = piStack_1c[3];
            if (iVar4 != 0) {
              FUN_00441ef0(iVar4);
              uVar11 = uStack_4;
              uVar2 = uStack_8;
              if (*(int *)((int)param_1 + 0x58) != 0) {
                FUN_00449bc0(uStack_8,uStack_4);
              }
              cVar3 = FUN_00429470();
              piVar5 = DAT_060274f4;
              if (cVar3 != '\0') {
                if (((DAT_060274f4 != (int *)0x0) &&
                    (cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar3 != '\0')) &&
                   (piVar5 = (int *)(**(code **)(*piVar5 + 0xc))("net_connection_debug.log",0,0),
                   piVar5 != (int *)0x0)) {
                  iVar6 = SteamFriends();
                  if (iVar6 == 0) {
                    puVar8 = &DAT_00a13f97;
                  }
                  else {
                    piVar7 = (int *)SteamFriends();
                    puVar8 = (undefined1 *)(**(code **)(*piVar7 + 0x1c))(uVar2,uVar11);
                  }
                  (**(code **)(*piVar5 + 4))
                            (piVar5,"Connection closed with (%s [%u:%u:%u])",puVar8,uVar2,
                             uVar11 & 0xfffff,uVar11 >> 0x14 & 0xf);
                }
                if (*(int *)((int)param_1 + 0x50) != 0) {
                  (**(code **)(**(int **)((int)param_1 + 0x50) + 0x18))(iVar4);
                }
                FUN_0043b310(DAT_060273e8 + 0x88,iVar4);
              }
              aiStack_18[0] = iVar4;
              if (*(int *)((int)param_1 + 0x7c) == 2) {
                piVar5 = (int *)FUN_00442d20(aiStack_18);
                if (*piVar5 != DAT_0602760c) {
                  FUN_004429c0(auStack_10,*piVar5);
                }
              }
            }
            puVar9 = (undefined4 *)FUN_004425b0(local_c,piStack_1c);
            piStack_1c = (int *)*puVar9;
            piVar5 = DAT_06027600;
          }
          else {
            FUN_0043f960();
          }
        } while (piStack_1c != piVar5);
      }
      FUN_00442ce0();
      return;
    }
  }
  else if ((*(int *)((int)param_1 + 0x54) != 0) &&
          (param_1 = (int *)*DAT_06027600, piVar5 = DAT_06027600, param_1 != DAT_06027600)) {
    do {
      if (param_1[4] == iVar4) {
        iVar6 = param_1[3];
        if (((iVar6 != 0) && (iVar1 = *(int *)(iVar4 + 0x54), iVar1 != 0)) &&
           (iVar10 = *(int *)(iVar1 + 0x20), iVar10 != 0)) {
          uVar11 = 0;
          if (*(uint *)(iVar1 + 0x24) != 0) {
            do {
              if (*(int *)(iVar10 + 8) == iVar6) {
                FUN_0043e340();
                if (*(int *)(iVar4 + 0x50) != 0) {
                  (**(code **)(**(int **)(iVar4 + 0x50) + 0x18))(iVar6);
                }
                FUN_0043b310(DAT_060273e8 + 0x88,iVar6);
                break;
              }
              uVar11 = uVar11 + 1;
              iVar10 = iVar10 + 0x154;
            } while (uVar11 < *(uint *)(iVar1 + 0x24));
          }
        }
        puVar9 = (undefined4 *)FUN_004425b0(local_c,param_1);
        param_1 = (int *)*puVar9;
        piVar5 = DAT_06027600;
      }
      else {
        FUN_0043f960();
      }
    } while (param_1 != piVar5);
  }
  return;
}

