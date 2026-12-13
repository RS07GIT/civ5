// rea decompile_all
// name: FUN_00431da0
// address: 0x431da0
// body: available
// range: 0x431da0-0x431f87 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431da0(int *param_1,int param_2)

{
  int *piVar1;
  void *_Memory;
  void *_Memory_00;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int local_3c;
  int local_38 [11];
  int iStack_c;
  int aiStack_8 [2];
  
  iVar3 = DAT_060273e8;
  local_3c = *param_1;
  FUN_00432770(local_38);
  if ((local_38[0] != *(int *)(iVar3 + 8)) &&
     (piVar1 = *(int **)(local_38[0] + 0xc), piVar1 != (int *)0x0)) {
    local_38[0] = param_2;
    FUN_00432770(&local_3c);
    if ((local_3c != param_1[8]) && (_Memory = *(void **)(local_3c + 0xc), _Memory != (void *)0x0))
    {
      if (param_1[4] != 0) {
        param_1[4] = 0;
      }
      (**(code **)(*(int *)piVar1[4] + 0x30))(param_2);
      (**(code **)(*piVar1 + 0x154))(*(undefined4 *)((int)_Memory + 0xc));
      (**(code **)(*piVar1 + 0x16c))(param_2,*(undefined4 *)((int)_Memory + 0xc));
      iVar3 = FUN_004294d0();
      if (iVar3 == 0) {
        iVar3 = iStack_c;
      }
      else {
        iVar3 = *piVar1;
        uVar4 = FUN_00422650(local_38 + -4);
        (**(code **)(iVar3 + 0x15c))(uVar4);
        FUN_0040a6b0();
        iVar3 = *piVar1;
        uVar4 = FUN_00422650(local_38 + -5);
        (**(code **)(iVar3 + 0x15c))(uVar4);
        FUN_0040a6b0();
        FUN_004326b0(local_38 + -4);
        iVar3 = iStack_c;
      }
      iVar5 = (**(code **)(*piVar1 + 0x128))();
      if (iVar5 != 0) {
        iVar5 = aiStack_8[0];
        uVar4 = (**(code **)(*piVar1 + 0x128))(aiStack_8[0]);
        FUN_00438b00(uVar4,iVar5);
      }
      iVar5 = (**(code **)(*piVar1 + 0x134))();
      if (iVar5 != 0) {
        iVar5 = aiStack_8[0];
        uVar4 = (**(code **)(*piVar1 + 0x134))(aiStack_8[0]);
        FUN_0043ccb0(uVar4,iVar5);
      }
      _Memory_00 = *(void **)((int)_Memory + 0xc);
      cVar2 = FSBADeallocate(_Memory_00);
      if (cVar2 == '\0') {
        free(_Memory_00);
      }
      *(undefined4 *)((int)_Memory + 0xc) = 0;
      cVar2 = FSBADeallocate(_Memory);
      if (cVar2 == '\0') {
        free(_Memory);
      }
      FUN_004326b0(aiStack_8);
      if ((aiStack_8[0] == *(int *)(iVar3 + 4)) && (*(int *)(iVar3 + 0x10) == 0)) {
        uVar4 = FUN_00427e10(*(undefined4 *)(iVar3 + 8));
        (**(code **)(*piVar1 + 0x4c))(uVar4,1);
      }
    }
  }
  return;
}

