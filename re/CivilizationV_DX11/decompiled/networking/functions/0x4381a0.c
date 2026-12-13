// rea decompile_all
// name: FUN_004381a0
// address: 0x4381a0
// body: available
// range: 0x4381a0-0x4382bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004381a0(undefined4 *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  DWORD DVar5;
  int *piVar6;
  undefined1 local_38 [56];
  
  iVar4 = (int)param_1;
  iVar1 = *(int *)((int)param_1 + 0x44);
  DVar5 = timeGetTime();
  if (iVar1 + 0x28U < DVar5) {
    piVar6 = (int *)FUN_004382c0();
    piVar2 = *(int **)(iVar4 + 0x38);
    puVar3 = (undefined4 *)*piVar2;
    param_1 = puVar3;
    if ((puVar3 != (undefined4 *)0x0) && (piVar6 != (int *)0x0)) {
      FUN_004445d0();
      DVar5 = timeGetTime();
      *(DWORD *)(iVar4 + 0x44) = DVar5;
      FUN_00439610();
      if (puVar3[5] == 5) {
        FUN_00425090(puVar3[4],puVar3[3]);
      }
      else {
        if (puVar3[5] != 6) {
          FUN_004395d0(&param_1);
          return;
        }
        FUN_00425170(puVar3[4]);
      }
      (**(code **)(*piVar6 + 0x44))(local_38,*(undefined4 *)(iVar4 + 0x4c),1);
      (**(code **)(*(int *)piVar6[4] + 0x54))
                (puVar3[4],*(undefined4 *)(iVar4 + 0x4c),puVar3[5] == 5);
      (**(code **)*puVar3)(1);
      return;
    }
    if (piVar2 != (int *)0x0) {
      iVar1 = piVar2[2];
      *(int *)(iVar4 + 0x38) = iVar1;
      if (iVar1 != 0) {
        *(undefined4 *)(iVar1 + 4) = 0;
      }
      FUN_004399b0(piVar2);
      piVar2 = (int *)(iVar4 + 8);
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        *(undefined4 *)(iVar4 + 0x3c) = 0;
      }
    }
  }
  return;
}

