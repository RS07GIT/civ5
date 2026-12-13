// rea decompile_all
// name: FUN_00430dc0
// address: 0x430dc0
// body: available
// range: 0x430dc0-0x430e0b inclusive
// range: 0x430e10-0x43108d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00430e5c) */
/* WARNING: Removing unreachable block (ram,0x00430e76) */

int FUN_00430dc0(uint *param_1)

{
  uint *puVar1;
  short *psVar2;
  uint uVar3;
  int *piVar4;
  undefined4 *puVar5;
  byte bVar6;
  byte bVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  int in_EDX;
  uint *puVar11;
  uint *puVar12;
  byte *pbVar13;
  ushort uVar14;
  int *piVar15;
  int *local_20;
  int *local_18;
  
  iVar9 = (int)param_1;
  local_20 = (int *)(*(int *)((int)param_1 + 0x5bc) * 0x2c + 0x3c + (int)param_1);
  puVar1 = (uint *)((int)param_1 + 0x7c8);
  puVar11 = (uint *)((int)param_1 + 0x5c0 + *puVar1 * 8);
  local_18 = *(int **)(in_EDX + 0xbc);
  puVar8 = puVar11;
  if (local_18 != (int *)(in_EDX + 0xbc)) {
    do {
      param_1 = puVar8 + 2;
      if ((uint)*(byte *)((int)local_18 + 0x21) < *(uint *)(in_EDX + 0x20)) {
        iVar10 = *(int *)(in_EDX + 0x1c) + (uint)*(byte *)((int)local_18 + 0x21) * 0x38;
      }
      else {
        iVar10 = 0;
      }
      uVar14 = *(ushort *)(local_18 + 2) >> 0xc;
      bVar7 = (byte)(*(ushort *)(local_18 + 2) >> 8);
      if ((((iVar10 != 0) && (*(short *)((int)local_18 + 0x1e) == 0)) &&
          ((*(ushort *)(local_18 + 2) & 0xfff) == 0)) &&
         ((0xfff < *(ushort *)(iVar10 + 6 + (uVar14 + 0xf & 0x8000000f) * 2) ||
          (bVar6 = bVar7 >> 4,
          ((uint)*(ushort *)(iVar10 + 4) & (0xff >> (-bVar6 & 0x1f) | 0xff << bVar6)) != 0))))
      break;
      uVar3 = *(uint *)(&DAT_00b41fc8 + (*(byte *)(local_18 + 8) & 0xf) * 4);
      if (((int *)(iVar9 + 0x5bcU) <= local_20) ||
         ((puVar1 <= param_1 || ((uint)*(ushort *)(in_EDX + 0x94) - *(int *)(iVar9 + 0x34) < uVar3))
         )) {
LAB_0043104e:
        *(undefined4 *)(iVar9 + 0x30) = 1;
        break;
      }
      if (local_18[0x13] != 0) {
        if (*(uint *)(in_EDX + 0x98) < (uint)*(ushort *)(local_18 + 7) + *(int *)(in_EDX + 0x9c))
        break;
        if ((ushort)(*(ushort *)(in_EDX + 0x94) - *(short *)(iVar9 + 0x34)) <
            (ushort)((short)uVar3 + *(ushort *)(local_18 + 7))) goto LAB_0043104e;
      }
      piVar4 = (int *)*local_18;
      if ((iVar10 != 0) && (*(short *)((int)local_18 + 0x1e) == 0)) {
        *(ushort *)(iVar10 + 4) = *(ushort *)(iVar10 + 4) | (ushort)(1 << (bVar7 >> 4));
        psVar2 = (short *)(iVar10 + 6 + (uint)uVar14 * 2);
        *psVar2 = *psVar2 + 1;
      }
      *(short *)((int)local_18 + 0x1e) = *(short *)((int)local_18 + 0x1e) + 1;
      if (local_18[4] == 0) {
        iVar10 = *(int *)(in_EDX + 0x8c) + *(int *)(in_EDX + 0x90) * 4;
        local_18[4] = iVar10;
        local_18[5] = iVar10 * 0x20;
      }
      piVar15 = (int *)(in_EDX + 0xac);
      if ((int *)*piVar15 == piVar15) {
        *(int *)(in_EDX + 0x44) = *(int *)(iVar9 + 0x28) + local_18[4];
      }
      *(int *)local_18[1] = *local_18;
      *(int *)(*local_18 + 4) = local_18[1];
      puVar5 = *(undefined4 **)(in_EDX + 0xb0);
      *local_18 = (int)piVar15;
      local_18[1] = (int)puVar5;
      *puVar5 = local_18;
      *(int **)(in_EDX + 0xb0) = local_18;
      local_18[3] = *(int *)(iVar9 + 0x28);
      *puVar11 = uVar3;
      puVar11[1] = (uint)local_20;
      *(int *)(iVar9 + 0x34) = *(int *)(iVar9 + 0x34) + uVar3;
      *(ushort *)(iVar9 + 0x38) = *(ushort *)(iVar9 + 0x38) | 0x8000;
      pbVar13 = (byte *)(local_18 + 8);
      piVar15 = local_20;
      for (iVar10 = 0xb; iVar10 != 0; iVar10 = iVar10 + -1) {
        *piVar15 = *(int *)pbVar13;
        pbVar13 = pbVar13 + 4;
        piVar15 = piVar15 + 1;
      }
      puVar12 = puVar11;
      if (local_18[0x13] != 0) {
        param_1 = puVar8 + 4;
        puVar12 = puVar11 + 2;
        puVar11[3] = *(int *)(local_18[0x13] + 8) + local_18[6];
        *puVar12 = (uint)*(ushort *)(local_18 + 7);
        *(int *)(iVar9 + 0x34) = *(int *)(iVar9 + 0x34) + (uint)*(ushort *)(local_18 + 7);
        *(int *)(in_EDX + 0x9c) = *(int *)(in_EDX + 0x9c) + (uint)*(ushort *)(local_18 + 7);
      }
      *(int *)(in_EDX + 0x50) = *(int *)(in_EDX + 0x50) + 1;
      local_20 = local_20 + 0xb;
      puVar11 = puVar12 + 2;
      local_18 = piVar4;
      puVar8 = param_1;
    } while (piVar4 != (int *)(in_EDX + 0xbc));
  }
  iVar10 = (int)local_20 + (-0x3c - iVar9);
  *puVar1 = (int)puVar11 + (-0x5c0 - iVar9) >> 3;
  *(int *)(iVar9 + 0x5bc) = iVar10 / 0x2c;
  return iVar10 * 0x2e8ba2e9;
}

