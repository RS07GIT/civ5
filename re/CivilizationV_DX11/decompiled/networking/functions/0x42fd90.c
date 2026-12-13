// rea decompile_all
// name: FUN_0042fd90
// address: 0x42fd90
// body: available
// range: 0x42fd90-0x42ffe1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042fd90(int param_1,int param_2,undefined4 *param_3)

{
  uint *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  u_short uVar4;
  u_short uVar5;
  uint *in_EAX;
  u_long uVar6;
  u_long uVar7;
  u_long uVar8;
  u_long uVar9;
  int iVar10;
  ushort uVar11;
  int iVar12;
  ushort uVar13;
  uint uVar14;
  undefined4 *puVar15;
  undefined4 local_2c;
  u_short local_28;
  u_short local_26;
  u_long local_24;
  u_long local_20;
  u_long local_1c;
  u_long local_18;
  
  puVar3 = param_3;
  if ((*(uint *)(param_2 + 0x20) <= (uint)*(byte *)((int)param_3 + 1)) ||
     ((*(int *)(param_2 + 0x18) != 5 && (*(int *)(param_2 + 0x18) != 6)))) {
    return 0xffffffff;
  }
  uVar4 = ntohs(*(u_short *)((int)param_3 + 6));
  uVar2 = (uint)uVar4;
  *in_EAX = *in_EAX + uVar2;
  if (*in_EAX <= (uint)(*(int *)(param_1 + 0x17d4) + 0x7d4 + param_1)) {
    iVar12 = *(int *)(param_2 + 0x1c) + (uint)*(byte *)((int)param_3 + 1) * 0x38;
    uVar5 = ntohs(*(u_short *)(param_3 + 1));
    uVar11 = uVar5 >> 0xc;
    uVar13 = *(ushort *)(iVar12 + 0x26) >> 0xc;
    if (uVar5 < *(ushort *)(iVar12 + 0x26)) {
      uVar11 = uVar11 + 0x10;
    }
    if ((uVar11 < uVar13) || ((ushort)(uVar13 + 7) <= uVar11)) {
      return 0;
    }
    uVar6 = ntohl(param_3[3]);
    uVar7 = ntohl(param_3[2]);
    uVar8 = ntohl(param_3[5]);
    uVar9 = ntohl(param_3[4]);
    if (((uVar8 < uVar9) && (uVar8 + uVar2 <= uVar9)) && (uVar6 < uVar7)) {
      iVar10 = *(int *)(iVar12 + 0x2c);
      if (iVar10 != iVar12 + 0x28) {
        uVar11 = *(ushort *)(iVar12 + 0x26);
        do {
          uVar13 = *(ushort *)(iVar10 + 8);
          if (uVar5 < uVar11) {
            if (uVar11 <= uVar13) break;
LAB_0042fec7:
            if (uVar13 <= uVar5) {
              if (uVar5 <= *(ushort *)(iVar10 + 8)) {
                if ((*(byte *)(iVar10 + 0xc) & 0xf) != 8) {
                  return 0xffffffff;
                }
                if (uVar9 != *(u_long *)(*(int *)(iVar10 + 0x44) + 0xc)) {
                  return 0xffffffff;
                }
                if (uVar7 != *(u_long *)(iVar10 + 0x38)) {
                  return 0xffffffff;
                }
                goto LAB_0042ff48;
              }
              break;
            }
          }
          else if (uVar11 <= uVar13) goto LAB_0042fec7;
          iVar10 = *(int *)(iVar10 + 4);
        } while (iVar10 != iVar12 + 0x28);
      }
      puVar15 = &local_2c;
      for (iVar12 = 0xb; iVar12 != 0; iVar12 = iVar12 + -1) {
        *puVar15 = *param_3;
        param_3 = param_3 + 1;
        puVar15 = puVar15 + 1;
      }
      iVar12 = FUN_0043e830(0,1);
      if ((iVar12 != 0) &&
         (local_2c._2_2_ = uVar5, local_28 = uVar5, local_26 = uVar4, local_24 = uVar7,
         local_20 = uVar6, local_1c = uVar9, local_18 = uVar8, iVar10 = FUN_0043e610(iVar12,uVar7),
         iVar10 != 0)) {
LAB_0042ff48:
        puVar1 = (uint *)(*(int *)(iVar10 + 0x40) + (uVar6 >> 5) * 4);
        uVar14 = 1 << ((byte)uVar6 & 0x1f);
        if ((*puVar1 & uVar14) != 0) {
          return 0;
        }
        *(int *)(iVar10 + 0x3c) = *(int *)(iVar10 + 0x3c) + -1;
        *puVar1 = *puVar1 | uVar14;
        uVar14 = *(uint *)(*(int *)(iVar10 + 0x44) + 0xc);
        param_3 = (undefined4 *)uVar2;
        if (uVar14 < uVar8 + uVar2) {
          param_3 = (undefined4 *)(uVar14 - uVar8);
        }
        memcpy((void *)(*(int *)(*(int *)(iVar10 + 0x44) + 8) + uVar8),puVar3 + 6,(size_t)param_3);
        return 0;
      }
    }
  }
  return 0xffffffff;
}

