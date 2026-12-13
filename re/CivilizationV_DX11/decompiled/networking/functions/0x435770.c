// rea decompile_all
// name: FUN_00435770
// address: 0x435770
// body: available
// range: 0x435770-0x435899 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00435770(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  
  if (param_1 != param_2) {
    piVar5 = param_3 + 5;
    do {
      if (param_3 != (undefined4 *)0x0) {
        *param_3 = *param_1;
        piVar5[-4] = param_1[1];
        FUN_0040a570(param_1 + 2);
        FUN_0040a570(param_1 + 3);
        piVar1 = (int *)GetSmallObjectAllocator(1);
        if ((piVar1 == (int *)0x0) || ((char)piVar1[0x2e] != '\0')) {
LAB_0043581c:
          puVar4 = malloc(0x18);
          if (puVar4 != (undefined4 *)0x0) goto LAB_0043582b;
        }
        else {
          uVar3 = piVar1[0x24];
          uVar2 = 0x18;
          if (((uVar3 - 1 & 0x18) != 0) && (uVar2 = (~(uVar3 - 1) & 0x18) + uVar3, uVar2 < 2)) {
            uVar2 = 2;
          }
          uVar3 = uVar2 / uVar3 - 1;
          if ((((uint)piVar1[0x2d] <= uVar3) || (uVar3 * 0x40 + *piVar1 == 0)) ||
             (puVar4 = (undefined4 *)FUN_00467570(), puVar4 == (undefined4 *)0x0))
          goto LAB_0043581c;
LAB_0043582b:
          *puVar4 = 0;
        }
        if (puVar4 + 1 != (undefined4 *)0x0) {
          puVar4[1] = 0;
        }
        if (puVar4 + 2 != (undefined4 *)0x0) {
          puVar4[2] = 0;
        }
        *(undefined1 *)(puVar4 + 5) = 1;
        *(undefined1 *)((int)puVar4 + 0x15) = 0;
        *piVar5 = (int)puVar4;
        *(undefined1 *)((int)puVar4 + 0x15) = 1;
        *(int *)(*piVar5 + 4) = *piVar5;
        *(int *)*piVar5 = *piVar5;
        *(int *)(*piVar5 + 8) = *piVar5;
        piVar5[1] = 0;
        FUN_004342f0(param_1 + 4);
      }
      param_3 = param_3 + 7;
      param_1 = param_1 + 7;
      piVar5 = piVar5 + 7;
    } while (param_1 != param_2);
  }
  return;
}

