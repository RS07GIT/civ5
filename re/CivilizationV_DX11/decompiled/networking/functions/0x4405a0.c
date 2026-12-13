// rea decompile_all
// name: FUN_004405a0
// address: 0x4405a0
// body: available
// range: 0x4405a0-0x440666 inclusive
// range: 0x440670-0x4408f9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004405a0(int param_1)

{
  bool bVar1;
  DWORD DVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  u_long hostlong;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_38;
  uint local_34;
  undefined1 local_2c;
  undefined1 local_2b;
  u_long local_28;
  u_long local_24;
  
  DVar2 = timeGetTime();
  iVar3 = DVar2 - _DAT_060273f8;
  local_34 = 0;
  uVar4 = iVar3 - *(int *)(param_1 + 0x14);
  uVar8 = 0;
  local_38 = 0;
  if ((999 < uVar4) &&
     (uVar5 = *(uint *)(param_1 + 0x20), uVar5 < *(int *)(param_1 + 0x24) * 0x154 + uVar5)) {
    uVar6 = *(int *)(param_1 + 0x24) * 0x154 + uVar5;
    uVar7 = 0;
    do {
      if ((*(int *)(uVar5 + 0x18) == 5) || (*(int *)(uVar5 + 0x18) == 6)) {
        uVar7 = uVar7 + 1;
        uVar8 = uVar8 + *(int *)(uVar5 + 0x38);
      }
      uVar5 = uVar5 + 0x154;
    } while (uVar5 < uVar6);
    if (uVar7 != 0) {
      bVar1 = true;
      if (*(int *)(param_1 + 0x10) == 0) {
        local_48 = 0xffffffff;
      }
      else {
        local_48 = (*(int *)(param_1 + 0x10) * uVar4) / 1000;
      }
      if (uVar7 != 0) {
        uVar5 = local_48;
        local_44 = uVar8;
        local_40 = uVar7;
        do {
          if (!bVar1) {
            if ((local_40 != 0) &&
               (uVar8 = *(uint *)(param_1 + 0x20), uVar8 < *(int *)(param_1 + 0x24) * 0x154 + uVar8)
               ) {
              do {
                if (((*(int *)(uVar8 + 0x18) == 5) || (*(int *)(uVar8 + 0x18) == 6)) &&
                   ((*(int *)(uVar8 + 0x30) != iVar3 &&
                    (*(uint *)(uVar8 + 100) = local_34, local_34 < *(uint *)(uVar8 + 0x60))))) {
                  *(uint *)(uVar8 + 0x60) = local_34;
                }
                uVar8 = uVar8 + 0x154;
              } while (uVar8 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
            }
            break;
          }
          bVar1 = false;
          if (uVar8 < uVar5) {
            local_34 = 0x20;
          }
          else {
            local_34 = (uVar5 << 5) / uVar8;
          }
          uVar6 = *(uint *)(param_1 + 0x20);
          if (uVar6 < *(int *)(param_1 + 0x24) * 0x154 + uVar6) {
            do {
              if ((((*(int *)(uVar6 + 0x18) == 5) || (*(int *)(uVar6 + 0x18) == 6)) &&
                  (*(int *)(uVar6 + 0x24) != 0)) && (*(int *)(uVar6 + 0x30) != iVar3)) {
                uVar8 = (*(int *)(uVar6 + 0x24) * uVar4) / 1000;
                if (uVar8 < *(uint *)(uVar6 + 0x38) * local_34 >> 5) {
                  uVar5 = (uVar8 << 5) / *(uint *)(uVar6 + 0x38);
                  *(uint *)(uVar6 + 100) = uVar5;
                  if (uVar5 == 0) {
                    *(undefined4 *)(uVar6 + 100) = 1;
                  }
                  if (*(uint *)(uVar6 + 100) < *(uint *)(uVar6 + 0x60)) {
                    *(uint *)(uVar6 + 0x60) = *(uint *)(uVar6 + 100);
                  }
                  local_48 = local_48 - uVar8;
                  bVar1 = true;
                  local_40 = local_40 - 1;
                  local_44 = local_44 - uVar8;
                  *(int *)(uVar6 + 0x30) = iVar3;
                }
              }
              uVar6 = uVar6 + 0x154;
            } while (uVar6 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
            uVar5 = local_48;
            uVar8 = local_44;
          }
        } while (local_40 != 0);
      }
      if (*(int *)(param_1 + 0x1c) != 0) {
        uVar8 = *(uint *)(param_1 + 0xc);
        *(undefined4 *)(param_1 + 0x1c) = 0;
        bVar1 = true;
        if (uVar8 == 0) {
          local_38 = 0;
        }
        else {
          while ((uVar7 != 0 && (bVar1))) {
            local_38 = uVar8 / uVar7;
            bVar1 = false;
            uVar4 = *(uint *)(param_1 + 0x20);
            if (uVar4 < *(int *)(param_1 + 0x24) * 0x154 + uVar4) {
              do {
                if ((((*(int *)(uVar4 + 0x18) == 5) || (*(int *)(uVar4 + 0x18) == 6)) &&
                    (*(int *)(uVar4 + 0x2c) != iVar3)) &&
                   ((uVar5 = *(uint *)(uVar4 + 0x28), uVar5 == 0 || (uVar5 < local_38)))) {
                  uVar7 = uVar7 - 1;
                  *(int *)(uVar4 + 0x2c) = iVar3;
                  bVar1 = true;
                  uVar8 = uVar8 - uVar5;
                }
                uVar4 = uVar4 + 0x154;
              } while (uVar4 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
            }
          }
        }
        uVar8 = *(uint *)(param_1 + 0x20);
        if (uVar8 < *(int *)(param_1 + 0x24) * 0x154 + uVar8) {
          do {
            if ((*(int *)(uVar8 + 0x18) == 5) || (*(int *)(uVar8 + 0x18) == 6)) {
              local_2c = 0x8a;
              local_2b = 0xff;
              local_24 = htonl(*(u_long *)(param_1 + 0x10));
              if (*(int *)(uVar8 + 0x2c) == iVar3) {
                hostlong = *(u_long *)(uVar8 + 0x28);
              }
              else {
                hostlong = local_38;
              }
              local_28 = htonl(hostlong);
              FUN_0043e4f0(uVar8,&local_2c,0,0,0);
            }
            uVar8 = uVar8 + 0x154;
          } while (uVar8 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
        }
      }
      uVar8 = *(uint *)(param_1 + 0x20);
      *(int *)(param_1 + 0x14) = iVar3;
      if (uVar8 < *(int *)(param_1 + 0x24) * 0x154 + uVar8) {
        do {
          *(undefined4 *)(uVar8 + 0x34) = 0;
          *(undefined4 *)(uVar8 + 0x38) = 0;
          uVar8 = uVar8 + 0x154;
        } while (uVar8 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
      }
    }
  }
  return;
}

