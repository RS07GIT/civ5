// rea decompile_all
// name: FUN_0043dc80
// address: 0x43dc80
// body: available
// range: 0x43dc80-0x43dd2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0043dc80(int param_1)

{
  uint uVar1;
  undefined4 *puVar2;
  uint *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int local_8 [2];
  
  iVar5 = DAT_060273e8;
  piVar7 = (int *)0x0;
  FUN_00432770(local_8);
  if (local_8[0] != *(int *)(iVar5 + 8)) {
    piVar7 = *(int **)(local_8[0] + 0xc);
  }
  iVar5 = FUN_00448fa0(0);
  if (((iVar5 == 0) && (piVar7 != (int *)0x0)) && (cVar4 = FUN_0043dd30(), cVar4 != '\0')) {
    uVar1 = *(uint *)(param_1 + 0x24);
    iVar6 = (**(code **)(*piVar7 + 0x124))();
    puVar2 = (undefined4 *)**(undefined4 **)(iVar6 + 0x20);
    while( true ) {
      if (puVar2 == *(undefined4 **)(iVar6 + 0x20)) {
        iVar5 = FUN_00448fa0(*(undefined4 *)(param_1 + 0x24));
        *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x24);
        return iVar5;
      }
      puVar3 = (uint *)puVar2[3];
      if (((puVar3 != (uint *)0x0) && (*(char *)((int)puVar3 + 0x19) != '\0')) && (*puVar3 < uVar1))
      break;
      puVar2 = (undefined4 *)*puVar2;
    }
  }
  return iVar5;
}

