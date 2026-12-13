// rea decompile_all
// name: FUN_00430c40
// address: 0x430c40
// body: available
// range: 0x430c40-0x430db8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00430c40(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  int *piVar6;
  uint uVar7;
  undefined *puVar8;
  undefined4 unaff_EBP;
  undefined *puVar9;
  
  iVar1 = *(int *)(param_2 + 0xbc);
  piVar6 = *(int **)(param_2 + 0xac);
  if (*(int **)(param_2 + 0xac) != (int *)(param_2 + 0xac)) {
    do {
      iVar2 = piVar6[3];
      piVar3 = (int *)*piVar6;
      uVar7 = *(int *)(param_1 + 0x28) - iVar2;
      if (86399999 < uVar7) {
        uVar7 = iVar2 - *(int *)(param_1 + 0x28);
      }
      if ((uint)piVar6[4] <= uVar7) {
        if ((*(int *)(param_2 + 0x48) == 0) || (86399999 < (uint)(iVar2 - *(int *)(param_2 + 0x48)))
           ) {
          *(int *)(param_2 + 0x48) = iVar2;
        }
        if ((DAT_00b41ff8 != '\0') && (iVar2 = *(int *)(param_2 + 0x48), iVar2 != 0)) {
          iVar4 = *(int *)(param_1 + 0x28);
          puVar8 = (undefined *)(iVar4 - iVar2);
          if (puVar8 < &DAT_05265c00) {
            puVar9 = puVar8;
          }
          else {
            puVar9 = (undefined *)(iVar2 - iVar4);
          }
          if ((undefined *)0x1d4bf < puVar9) {
LAB_00430d5c:
            if ((_DAT_060288a8 & 1) == 0) {
              _DAT_060288a8 = _DAT_060288a8 | 1;
              DAT_060288a4 = (int *)FUN_00468360();
            }
            piVar6 = (int *)(**(code **)(*DAT_060288a4 + 0xc))("net_message_debug.log",0,0);
            (**(code **)(*piVar6 + 4))(piVar6,"*** enet_protocol_check_timeouts forcing disconnect")
            ;
            FUN_0042f520(unaff_EBP);
            return 1;
          }
          if ((uint)piVar6[5] <= (uint)piVar6[4]) {
            if (&DAT_05265c00 <= puVar8) {
              puVar8 = (undefined *)(iVar2 - iVar4);
            }
            if ((undefined *)0x9c3f < puVar8) goto LAB_00430d5c;
          }
        }
        if (piVar6[0x13] != 0) {
          *(int *)(param_2 + 0x9c) = *(int *)(param_2 + 0x9c) - (uint)*(ushort *)(piVar6 + 7);
        }
        *(int *)(param_2 + 0x54) = *(int *)(param_2 + 0x54) + 1;
        piVar6[4] = piVar6[4] * 2;
        *(int *)piVar6[1] = *piVar6;
        *(int *)(*piVar6 + 4) = piVar6[1];
        puVar5 = *(undefined4 **)(iVar1 + 4);
        piVar6[1] = (int)puVar5;
        *piVar6 = iVar1;
        *puVar5 = piVar6;
        *(int **)(iVar1 + 4) = piVar6;
        piVar6 = *(int **)(param_2 + 0xac);
        if ((piVar3 == piVar6) && (piVar6 != (int *)(param_2 + 0xac))) {
          *(int *)(param_2 + 0x44) = piVar3[4] + piVar3[3];
        }
      }
      piVar6 = piVar3;
    } while (piVar3 != (int *)(param_2 + 0xac));
  }
  return 0;
}

