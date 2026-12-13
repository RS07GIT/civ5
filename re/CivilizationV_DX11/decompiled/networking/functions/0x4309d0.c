// rea decompile_all
// name: FUN_004309d0
// address: 0x4309d0
// body: available
// range: 0x4309d0-0x430a26 inclusive
// range: 0x430a30-0x430c34 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: Ghidra Listing reports a terminal call at 0x430c2c to 0x43e3c0 FUN_0043e3c0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004309d0(int param_1,int param_2)

{
  uint uVar1;
  int *piVar2;
  undefined4 *puVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  uint *puVar7;
  int *piVar8;
  int *piVar9;
  int *local_18;
  uint *local_14;
  int *local_10;
  
  local_18 = (int *)(*(int *)(param_1 + 0x5bc) * 0x2c + 0x3c + param_1);
  puVar7 = (uint *)(param_1 + 0x5c0 + *(int *)(param_1 + 0x7c8) * 8);
  if (*(int **)(param_2 + 0xc4) != (int *)(param_2 + 0xc4)) {
    local_14 = puVar7 + 2;
    local_10 = *(int **)(param_2 + 0xc4);
    while( true ) {
      uVar1 = *(uint *)(&DAT_00b41fc8 + (*(byte *)(local_10 + 8) & 0xf) * 4);
      if ((((int *)(param_1 + 0x5bcU) <= local_18) || ((uint *)(param_1 + 0x7c8U) <= local_14)) ||
         (uVar4 = (uint)*(ushort *)(param_2 + 0x94) - *(int *)(param_1 + 0x34), uVar4 < uVar1))
      break;
      piVar5 = local_10 + 0x13;
      if ((local_10[0x13] != 0) && (uVar4 < *(int *)(local_10[0x13] + 0xc) + uVar1)) break;
      piVar2 = (int *)*local_10;
      if ((*piVar5 == 0) ||
         (uVar4 = *(int *)(param_2 + 0x68) + 7U & 0x1f, *(uint *)(param_2 + 0x68) = uVar4,
         uVar4 <= *(uint *)(param_2 + 0x60))) {
        *puVar7 = uVar1;
        puVar7[1] = (uint)local_18;
        *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + uVar1;
        piVar8 = local_10 + 8;
        piVar9 = local_18;
        for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
          *piVar9 = *piVar8;
          piVar8 = piVar8 + 1;
          piVar9 = piVar9 + 1;
        }
        *(int *)local_10[1] = *local_10;
        *(int *)(*local_10 + 4) = local_10[1];
        if (*piVar5 == 0) {
          (*DAT_00b48c8c)(local_10);
        }
        else {
          local_14 = local_14 + 2;
          puVar7[3] = *(uint *)(*piVar5 + 8);
          uVar1 = *(uint *)(*piVar5 + 0xc);
          puVar7 = puVar7 + 2;
          *puVar7 = uVar1;
          *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + uVar1;
          puVar3 = *(undefined4 **)(param_2 + 0xb8);
          local_10[1] = (int)puVar3;
          *local_10 = param_2 + 0xb4;
          *puVar3 = local_10;
          *(int **)(param_2 + 0xb8) = local_10;
        }
        local_18 = local_18 + 0xb;
        puVar7 = puVar7 + 2;
        local_14 = local_14 + 2;
      }
      else {
        *(int *)*piVar5 = *(int *)*piVar5 + -1;
        piVar5 = (int *)*piVar5;
        if (*piVar5 == 0) {
          if ((code *)piVar5[4] != (code *)0x0) {
            (*(code *)piVar5[4])(piVar5);
          }
          if (((*(byte *)(piVar5 + 1) & 4) == 0) && (piVar5[2] != 0)) {
            (*DAT_00b48c8c)(piVar5[2]);
          }
          (*DAT_00b48c8c)(piVar5);
        }
        *(int *)local_10[1] = *local_10;
        *(int *)(*local_10 + 4) = local_10[1];
        (*DAT_00b48c8c)(local_10);
      }
      if (piVar2 == (int *)(param_2 + 0xc4)) goto LAB_00430bc3;
      local_10 = piVar2;
    }
    *(undefined4 *)(param_1 + 0x30) = 1;
  }
LAB_00430bc3:
  *(int *)(param_1 + 0x5bc) = ((int)local_18 + (-0x3c - param_1)) / 0x2c;
  *(uint *)(param_1 + 0x7c8U) = (int)puVar7 + (-0x5c0 - param_1) >> 3;
  if ((((*(int *)(param_2 + 0x18) == 6) && (*(int **)(param_2 + 0xbc) == (int *)(param_2 + 0xbc)))
      && (*(int **)(param_2 + 0xc4) == (int *)(param_2 + 0xc4))) &&
     (*(int **)(param_2 + 0xac) == (int *)(param_2 + 0xac))) {
    FUN_0043e3c0();
    return;
  }
  return;
}

