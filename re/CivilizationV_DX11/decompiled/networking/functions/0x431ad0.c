// rea decompile_all
// name: FUN_00431ad0
// address: 0x431ad0
// body: available
// range: 0x431ad0-0x431d3c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00431ad0(undefined4 *param_1,undefined4 param_2,int param_3,int param_4)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined3 unaff_ESI;
  undefined1 *puVar8;
  float10 fVar9;
  undefined4 unaff_retaddr;
  undefined1 auStack_5c [2];
  undefined1 auStack_5a [2];
  undefined4 local_58;
  int local_54 [5];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> abStack_40 [56];
  int iStack_8;
  int iStack_4;
  
  iVar5 = DAT_060273e8;
  local_58 = *param_1;
  FUN_00432770(local_54);
  if (((local_54[0] == *(int *)(iVar5 + 8)) ||
      (piVar1 = *(int **)(local_54[0] + 0xc), piVar1 == (int *)0x0)) ||
     (cVar2 = (**(code **)(*piVar1 + 0x150))(param_3), cVar2 == '\0')) {
    return -1;
  }
  if (param_3 == 0) {
    puVar8 = &DAT_00a13f97;
  }
  else {
    puVar8 = (undefined1 *)(param_3 + 4);
  }
  if (param_4 < 0) {
    FUN_004218f0(puVar8);
    param_4 = (**(code **)(*(int *)piVar1[4] + 0x18))(auStack_5c,param_1 == (undefined4 *)0x0);
    FUN_0040a6b0();
    if (param_4 == -1) {
      return -1;
    }
  }
  FUN_004218f0(puVar8);
  cVar2 = (**(code **)(*(int *)piVar1[4] + 0x14))(param_4,auStack_5c);
  FUN_0040a6b0();
  iVar5 = iStack_8;
  if (cVar2 == '\0') {
    return -1;
  }
  if ((iStack_4 == 0) &&
     (*(int *)(iStack_8 + 8) = param_4, (char)((uint3)unaff_ESI >> 0x10) != '\0')) {
    *(int *)(iStack_8 + 4) = param_4;
  }
  FUN_00431f90(param_4);
  iVar4 = param_4;
  uVar3 = (**(code **)(*piVar1 + 0x134))(param_4);
  cVar2 = FUN_0043ce10(uVar3,iVar4);
  if (cVar2 != '\0') {
    iStack_4 = 0;
  }
  iVar4 = GetSmallObjectAllocator(1);
  if ((iVar4 == 0) || (*(char *)(iVar4 + 0xb8) != '\0')) {
LAB_00431c39:
    puVar6 = malloc(0x20);
    if (puVar6 == (undefined4 *)0x0) goto LAB_00431c4e;
  }
  else {
    iVar5 = FUN_00467680();
    if ((iVar5 == 0) || (puVar6 = (undefined4 *)FUN_00467570(), puVar6 == (undefined4 *)0x0)) {
      iVar5 = iStack_8;
      goto LAB_00431c39;
    }
    iVar5 = iStack_8;
  }
  fVar9 = (float10)(**(code **)(*piVar1 + 0x144))();
  puVar6[1] = 0;
  *puVar6 = 0;
  puVar6[3] = 0;
  puVar6[2] = (float)fVar9;
  puVar6[4] = iStack_4;
  puVar6[5] = param_4;
  *(undefined1 *)(puVar6 + 6) = 0;
  *(undefined1 *)((int)puVar6 + 0x19) = 0;
  *(undefined1 *)((int)puVar6 + 0x1a) = 0;
  puVar6[7] = 2;
LAB_00431c4e:
  FUN_00429510(puVar6,unaff_retaddr);
  iVar4 = param_4;
  uVar3 = (**(code **)(*piVar1 + 0x134))(param_4);
  cVar2 = FUN_0043ce10(uVar3,iVar4);
  if (cVar2 == '\0') {
    puVar7 = (undefined4 *)FUN_0042f0a0();
    *puVar7 = puVar6;
  }
  puVar7 = (undefined4 *)FUN_0042f0a0();
  *puVar7 = puVar6;
  (**(code **)(*piVar1 + 0x168))(param_4,unaff_retaddr);
  (**(code **)(*(int *)piVar1[4] + 0x20))(param_4);
  if (*(int *)(iVar5 + 0x24) == *(int *)(iVar5 + 0xc)) {
    FUN_00427470();
    (**(code **)(*piVar1 + 0x4c))(auStack_5c + -0xc,1);
    *(undefined4 *)(iVar5 + 0xc) = 0;
    (**(code **)(*(int *)piVar1[4] + 0x10))();
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(abStack_40);
  }
  return param_4;
}

