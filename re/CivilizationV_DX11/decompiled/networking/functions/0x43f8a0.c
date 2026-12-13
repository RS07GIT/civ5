// rea decompile_all
// name: FUN_0043f8a0
// address: 0x43f8a0
// body: available
// range: 0x43f8a0-0x43f956 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0043f8a0(int param_1,int *param_2,uint *param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  puVar3 = *(undefined4 **)(param_1 + 4);
  puVar5 = puVar3;
  if (*(char *)((int)puVar3[1] + 0x15) == '\0') {
    uVar1 = *param_3;
    puVar2 = puVar3;
    puVar4 = (undefined4 *)puVar3[1];
    do {
      puVar3 = puVar4;
      if (((uint)puVar3[3] < uVar1) ||
         (((uint)puVar3[3] <= uVar1 && (*(ushort *)(puVar3 + 4) < (ushort)param_3[1])))) {
        puVar4 = (undefined4 *)puVar3[2];
        puVar3 = puVar2;
      }
      else {
        if ((*(char *)((int)puVar5 + 0x15) != '\0') &&
           ((uVar1 < (uint)puVar3[3] ||
            ((uVar1 <= (uint)puVar3[3] && ((ushort)param_3[1] < *(ushort *)(puVar3 + 4))))))) {
          puVar5 = puVar3;
        }
        puVar4 = (undefined4 *)*puVar3;
      }
      puVar2 = puVar3;
    } while (*(char *)((int)puVar4 + 0x15) == '\0');
  }
  if (*(char *)((int)puVar5 + 0x15) == '\0') {
    puVar4 = (undefined4 *)*puVar5;
  }
  else {
    puVar4 = *(undefined4 **)(*(int *)(param_1 + 4) + 4);
  }
  if (*(char *)((int)puVar4 + 0x15) == '\0') {
    do {
      if ((*param_3 < (uint)puVar4[3]) ||
         ((*param_3 <= (uint)puVar4[3] && ((ushort)param_3[1] < *(ushort *)(puVar4 + 4))))) {
        puVar2 = (undefined4 *)*puVar4;
        puVar5 = puVar4;
      }
      else {
        puVar2 = (undefined4 *)puVar4[2];
      }
      puVar4 = puVar2;
    } while (*(char *)((int)puVar2 + 0x15) == '\0');
  }
  *param_2 = (int)puVar3;
  param_2[1] = (int)puVar5;
  return param_2;
}

