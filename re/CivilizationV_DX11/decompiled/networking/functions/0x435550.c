// rea decompile_all
// name: FUN_00435550
// address: 0x435550
// body: available
// range: 0x435550-0x435653 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00435550(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined1 *puVar2;
  size_t sVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  
  puVar5 = param_1;
  if (param_1 != param_2) {
    do {
      *puVar5 = *param_3;
      puVar5[1] = param_3[1];
      puVar2 = (undefined1 *)param_3[2];
      sVar3 = *(size_t *)(puVar2 + -8);
      if (-1 < (int)sVar3) {
        puVar4 = (undefined1 *)puVar5[2];
        piVar1 = puVar5 + 2;
        if (puVar2 != puVar4) {
          if ((sVar3 == 0) || (puVar2 == (undefined1 *)0x0)) {
            if (*(int *)(puVar4 + -8) != 0) {
              *puVar4 = 0;
              *(undefined4 *)(*piVar1 + -8) = 0;
            }
          }
          else {
            FUN_00460580(sVar3);
            memmove((void *)*piVar1,puVar2,sVar3);
            *(undefined1 *)(*piVar1 + *(int *)(*piVar1 + -8)) = 0;
          }
        }
      }
      puVar2 = (undefined1 *)param_3[3];
      sVar3 = *(size_t *)(puVar2 + -8);
      if (-1 < (int)sVar3) {
        puVar4 = (undefined1 *)puVar5[3];
        piVar1 = puVar5 + 3;
        if (puVar2 != puVar4) {
          if ((sVar3 == 0) || (puVar2 == (undefined1 *)0x0)) {
            if (*(int *)(puVar4 + -8) != 0) {
              *puVar4 = 0;
              *(undefined4 *)(*piVar1 + -8) = 0;
            }
          }
          else {
            FUN_00460580(sVar3);
            memmove((void *)*piVar1,puVar2,sVar3);
            *(undefined1 *)(*piVar1 + *(int *)(*piVar1 + -8)) = 0;
          }
        }
      }
      if (puVar5 + 4 != param_3 + 4) {
        FUN_00434220(&param_1,*(undefined4 *)puVar5[5],(undefined4 *)puVar5[5]);
        FUN_004342f0(param_3 + 4);
      }
      puVar5 = puVar5 + 7;
    } while (puVar5 != param_2);
  }
  return;
}

