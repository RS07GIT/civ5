// rea decompile_all
// name: FUN_0043e450
// address: 0x43e450
// body: available
// range: 0x43e450-0x43e4e9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0043e450(int param_1,ushort param_2)

{
  ushort uVar1;
  undefined4 *puVar2;
  int *in_EAX;
  int *piVar3;
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  int *piVar7;
  
  if ((uint)*(byte *)((int)in_EAX + 1) < *(uint *)(param_1 + 0x20)) {
    uVar1 = *(ushort *)(*(int *)(param_1 + 0x1c) + (uint)*(byte *)((int)in_EAX + 1) * 0x38 + 0x26);
    uVar5 = *(ushort *)((int)in_EAX + 2) >> 0xc;
    uVar6 = uVar1 >> 0xc;
    if (*(ushort *)((int)in_EAX + 2) < uVar1) {
      uVar5 = uVar5 + 0x10;
    }
    if (((ushort)(uVar6 + 7) <= uVar5) && (uVar5 <= (ushort)(uVar6 + 8))) {
      return (int *)0x0;
    }
  }
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 8;
  piVar3 = (int *)(*DAT_00b48c88)(0x38);
  piVar3[2] = (uint)param_2;
  piVar7 = piVar3 + 3;
  for (iVar4 = 0xb; iVar4 != 0; iVar4 = iVar4 + -1) {
    *piVar7 = *in_EAX;
    in_EAX = in_EAX + 1;
    piVar7 = piVar7 + 1;
  }
  puVar2 = *(undefined4 **)(param_1 + 0xa8);
  piVar3[1] = (int)puVar2;
  *piVar3 = param_1 + 0xa4;
  *puVar2 = piVar3;
  *(int **)(param_1 + 0xa8) = piVar3;
  return piVar3;
}

