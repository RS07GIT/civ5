// rea decompile_all
// name: FUN_0042f630
// address: 0x42f630
// body: available
// range: 0x42f630-0x42f773 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_0042f630(int param_1)

{
  int *piVar1;
  int iVar2;
  byte bVar3;
  int *piVar4;
  ushort uVar5;
  undefined4 in_ECX;
  byte in_DL;
  short sVar6;
  int *piVar7;
  
  uVar5 = (ushort)in_ECX;
  piVar7 = (int *)0x0;
  for (piVar1 = *(int **)(param_1 + 0xac);
      (piVar1 != (int *)(param_1 + 0xac) &&
      ((piVar7 = piVar1, *(ushort *)(piVar1 + 2) != uVar5 ||
       (*(byte *)((int)piVar1 + 0x21) != in_DL)))); piVar1 = (int *)*piVar1) {
  }
  if (piVar1 != (int *)(param_1 + 0xac)) {
LAB_0042f6a5:
    if ((uint)in_DL < *(uint *)(param_1 + 0x20)) {
      iVar2 = *(int *)(param_1 + 0x1c) + (uint)in_DL * 0x38;
      sVar6 = *(short *)(iVar2 + 6 + (uint)(uVar5 >> 0xc) * 2);
      if ((sVar6 != 0) &&
         (sVar6 = sVar6 + -1, *(short *)(iVar2 + 6 + (uint)(uVar5 >> 0xc) * 2) = sVar6, sVar6 == 0))
      {
        *(ushort *)(iVar2 + 4) =
             *(ushort *)(iVar2 + 4) & ~(ushort)(1 << ((byte)((uint)in_ECX >> 8) >> 4));
      }
    }
    bVar3 = *(byte *)(piVar7 + 8);
    *(int *)piVar7[1] = *piVar7;
    *(int *)(*piVar7 + 4) = piVar7[1];
    if (piVar7[0x13] != 0) {
      *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) - (uint)*(ushort *)(piVar7 + 7);
      *(int *)piVar7[0x13] = *(int *)piVar7[0x13] + -1;
      piVar1 = (int *)piVar7[0x13];
      if (*piVar1 == 0) {
        if ((code *)piVar1[4] != (code *)0x0) {
          (*(code *)piVar1[4])(piVar1);
        }
        if (((*(byte *)(piVar1 + 1) & 4) == 0) && (piVar1[2] != 0)) {
          (*DAT_00b48c8c)(piVar1[2]);
        }
        (*DAT_00b48c8c)(piVar1);
      }
    }
    (*DAT_00b48c8c)(piVar7);
    iVar2 = *(int *)(param_1 + 0xac);
    if (iVar2 != param_1 + 0xac) {
      *(int *)(param_1 + 0x44) = *(int *)(iVar2 + 0x10) + *(int *)(iVar2 + 0xc);
    }
    return bVar3 & 0xf;
  }
  piVar1 = (int *)(param_1 + 0xbc);
  piVar4 = *(int **)(param_1 + 0xbc);
  if (*(int **)(param_1 + 0xbc) != piVar1) {
    do {
      piVar7 = piVar4;
      if (*(short *)((int)piVar7 + 0x1e) == 0) {
        return 0;
      }
    } while (((*(ushort *)(piVar7 + 2) != uVar5) ||
             (piVar4 = piVar7, *(byte *)((int)piVar7 + 0x21) != in_DL)) &&
            (piVar4 = (int *)*piVar7, piVar4 != piVar1));
    if (piVar4 != piVar1) goto LAB_0042f6a5;
  }
  return 0;
}

