// rea decompile_all
// name: FUN_006c8390
// address: 0x6c8390
// body: available
// range: 0x6c8390-0x6c84dc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_006c8390(void)

{
  char cVar1;
  char cVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int unaff_EBX;
  uint uVar11;
  int unaff_ESI;
  char cStack_1d;
  undefined4 uStack_1c;
  int iStack_8;
  int iStack_4;
  
  if (DAT_02c62d88 == (code *)0x0) {
    piVar3 = (int *)0x0;
  }
  else {
    piVar3 = (int *)(*DAT_02c62d88)();
  }
  piVar4 = (int *)(**(code **)(*piVar3 + 0x28))();
  (**(code **)(*piVar3 + 4))();
  uVar5 = (**(code **)(*piVar4 + 0x28))(piVar4);
  uVar6 = (**(code **)(*piVar4 + 0x2c))(piVar4);
  cVar1 = (**(code **)(*piVar4 + 0x30))(piVar4);
  uStack_1c = CONCAT13(cVar1,(int3)piVar3);
  cVar2 = (**(code **)(*piVar4 + 0x34))(piVar4);
  iVar9 = unaff_EBX - unaff_ESI;
  if (cVar1 != '\0') {
    if ((int)(uVar5 >> 1) < iVar9) {
      iVar9 = iVar9 - uVar5;
    }
    else if (iVar9 < (int)-(uVar5 >> 1)) {
      iVar9 = iVar9 + uVar5;
    }
  }
  uVar10 = iStack_8 - uVar5;
  if (cVar2 == '\0') {
LAB_006c842b:
    uVar11 = uVar10;
  }
  else {
    if ((int)(uVar6 >> 1) < (int)uVar10) {
      uVar10 = uVar10 - uVar6;
      goto LAB_006c842b;
    }
    uVar11 = uVar10 + uVar6;
    if ((int)-(uVar6 >> 1) <= (int)uVar10) goto LAB_006c842b;
  }
  iVar7 = (uVar11 ^ (int)uVar11 >> 0x1f) - ((int)uVar11 >> 0x1f);
  if ((int)uVar5 < 0) {
    uVar6 = (uVar5 - 1) - ((int)(uVar5 - 1) >> 0x1f);
  }
  else {
    uVar6 = uVar5;
  }
  iVar8 = uVar11 + uVar5;
  if (iVar8 < 0) {
    iVar8 = (iVar8 + -1) - (iVar8 + -1 >> 0x1f);
  }
  uVar5 = (iVar9 - (iVar8 >> 1)) + ((int)uVar6 >> 1);
  cStack_1d = (char)((uint)piVar3 >> 0x18);
  if (cStack_1d != '\0') {
    if ((int)(uStack_1c >> 1) < (int)uVar5) {
      uVar6 = uVar5 - uStack_1c;
      goto LAB_006c8487;
    }
    uVar6 = uVar5 + uStack_1c;
    if ((int)uVar5 < (int)-(uStack_1c >> 1)) goto LAB_006c8487;
  }
  uVar6 = uVar5;
LAB_006c8487:
  iVar9 = (uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f);
  if (-1 < (int)uVar5 == -1 < (int)uVar11) {
    (**(code **)(*piVar4 + 4))(piVar4);
    return iVar9 + iVar7;
  }
  piVar3 = (int *)((int)register0x00000010 + -0xc);
  if (iVar7 <= iVar9) {
    piVar3 = (int *)((int)register0x00000010 + -0x14);
  }
  iVar9 = *piVar3;
  (**(code **)(*piVar4 + 4))(piVar4);
  return iVar9;
}

