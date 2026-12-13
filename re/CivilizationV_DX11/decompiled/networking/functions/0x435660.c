// rea decompile_all
// name: FUN_00435660
// address: 0x435660
// body: available
// range: 0x435660-0x43576c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_00435660(int param_1,int param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  size_t sVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  
  puVar8 = param_3;
  while (puVar6 = puVar8, param_1 != param_2) {
    iVar7 = param_2 + -0x1c;
    puVar8 = puVar6 + -7;
    *puVar8 = *(undefined4 *)(param_2 + -0x1c);
    puVar6[-6] = *(undefined4 *)(param_2 + -0x18);
    puVar3 = *(undefined1 **)(param_2 + -0x14);
    sVar4 = *(size_t *)(puVar3 + -8);
    if (-1 < (int)sVar4) {
      puVar5 = (undefined1 *)puVar6[-5];
      piVar1 = puVar6 + -5;
      if (puVar3 != puVar5) {
        if ((sVar4 == 0) || (puVar3 == (undefined1 *)0x0)) {
          if (*(int *)(puVar5 + -8) != 0) {
            *puVar5 = 0;
            *(undefined4 *)(*piVar1 + -8) = 0;
          }
        }
        else {
          FUN_00460580(sVar4);
          memmove((void *)*piVar1,puVar3,sVar4);
          *(undefined1 *)(*piVar1 + *(int *)(*piVar1 + -8)) = 0;
        }
      }
    }
    puVar3 = *(undefined1 **)(param_2 + -0x10);
    sVar4 = *(size_t *)(puVar3 + -8);
    if (-1 < (int)sVar4) {
      puVar5 = (undefined1 *)puVar6[-4];
      piVar1 = puVar6 + -4;
      if (puVar3 != puVar5) {
        if ((sVar4 == 0) || (puVar3 == (undefined1 *)0x0)) {
          if (*(int *)(puVar5 + -8) != 0) {
            *puVar5 = 0;
            *(undefined4 *)(*piVar1 + -8) = 0;
          }
        }
        else {
          FUN_00460580(sVar4);
          memmove((void *)*piVar1,puVar3,sVar4);
          *(undefined1 *)(*piVar1 + *(int *)(*piVar1 + -8)) = 0;
        }
      }
    }
    puVar2 = (undefined4 *)(param_2 + -0xc);
    param_2 = iVar7;
    if (puVar6 + -3 != puVar2) {
      FUN_00434220(&param_3,*(undefined4 *)puVar6[-2],(undefined4 *)puVar6[-2]);
      FUN_004342f0(puVar2);
    }
  }
  return puVar6;
}

