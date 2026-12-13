// rea decompile_all
// name: FUN_006c8230
// address: 0x6c8230
// body: available
// range: 0x6c8230-0x6c8376 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_006c8230(int param_1,int param_2,int param_3)

{
  code *pcVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int *unaff_retaddr;
  
  if (DAT_02c62d88 == (code *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)(*DAT_02c62d88)();
  }
  iVar3 = (**(code **)(*piVar2 + 0x164))();
  if (param_3 < iVar3) {
    iVar3 = (**(code **)(*piVar2 + 0x1e0))(piVar2);
    iVar8 = *(int *)(iVar3 + param_3 * 4);
    iVar3 = (**(code **)(*piVar2 + 0x1e4))(piVar2);
    iVar3 = *(int *)(iVar3 + param_3 * 4);
    goto LAB_006c82de;
  }
  iVar8 = 0;
  iVar3 = 0;
  iVar4 = 0;
  if (0 < param_3) {
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 6;
      iVar4 = iVar3 + 1;
      iVar3 = iVar3 + iVar5;
      iVar8 = iVar8 + 1;
    } while (iVar3 < param_3);
  }
  iVar3 = (param_3 - iVar4) % iVar8;
  switch((param_3 - iVar4) / iVar8) {
  case 0:
    iVar8 = iVar8 - iVar3;
    iVar4 = iVar3;
    goto LAB_006c82dc;
  case 1:
    iVar3 = -iVar3;
    break;
  case 2:
    iVar4 = iVar8 - iVar3;
    iVar3 = -iVar8;
    iVar8 = iVar4;
    break;
  case 3:
    iVar4 = -iVar3;
    iVar3 = iVar3 - iVar8;
    iVar8 = iVar4;
    break;
  case 4:
    iVar8 = -iVar8;
    break;
  case 5:
    iVar4 = iVar3 - iVar8;
LAB_006c82dc:
    iVar3 = iVar8;
    iVar8 = iVar4;
    break;
  default:
    pcVar1 = *(code **)(*piVar2 + 4);
    *unaff_retaddr = 0;
    (*pcVar1)(piVar2);
    return unaff_retaddr;
  }
LAB_006c82de:
  if (param_2 < 0) {
    iVar4 = (param_2 + -1) - (param_2 + -1 >> 0x1f);
  }
  else {
    iVar4 = param_2;
  }
  iVar3 = iVar3 + param_2;
  if (iVar3 < 0) {
    iVar5 = (iVar3 + -1) - (iVar3 + -1 >> 0x1f);
  }
  else {
    iVar5 = iVar3;
  }
  if (DAT_02c62d88 == (code *)0x0) {
    piVar6 = (int *)0x0;
  }
  else {
    piVar6 = (int *)(*DAT_02c62d88)();
  }
  piVar7 = (int *)(**(code **)(*piVar6 + 0x28))(piVar6);
  (**(code **)(*piVar6 + 4))();
  iVar3 = (**(code **)(*piVar7 + 0x3c))
                    (piVar7,(iVar5 >> 1) + (iVar8 - (iVar4 >> 1)) + param_1,iVar3);
  *piVar2 = iVar3;
  (**(code **)(*piVar7 + 4))(piVar7);
  (**(code **)(*piVar6 + 4))(piVar6);
  return piVar2;
}

