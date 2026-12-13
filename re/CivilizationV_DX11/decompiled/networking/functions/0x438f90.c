// rea decompile_all
// name: FUN_00438f90
// address: 0x438f90
// body: available
// range: 0x438f90-0x4390ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00438f90(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 uVar6;
  undefined4 uVar7;
  int local_c;
  int local_8;
  int local_4;
  
  uVar6 = 0;
  local_c = param_2;
  FUN_00473bf0(&local_8);
  if ((local_8 != *(int *)(param_1 + 100)) &&
     (piVar1 = *(int **)(local_8 + 0xc), piVar1 != (int *)0x0)) {
    local_8 = param_2;
    local_4 = 0;
    FUN_00473bf0(&local_c);
    iVar2 = param_4;
    if (local_c == *(int *)(param_1 + 0x38)) {
      iVar5 = local_4;
    }
    else {
      iVar5 = *(int *)(local_c + 0xc);
    }
    if (iVar5 == 1) {
      cVar3 = (**(code **)(*piVar1 + 0x48))();
      iVar2 = param_4;
      uVar6 = 0;
      if (cVar3 != '\0') {
        if (param_4 != 0) {
          uVar4 = (**(code **)(*(int *)piVar1[5] + 0x10))();
          iVar5 = FUN_0047e160(uVar4);
          if (iVar2 != iVar5) {
            uVar6 = 0;
            goto LAB_004390a3;
          }
        }
        uVar6 = 1;
      }
    }
    else if (iVar5 == 2) {
      if (param_4 != 0) {
        iVar5 = piVar1[5];
        uVar7 = 0xffffffff;
        uVar4 = (**(code **)(*piVar1 + 0x1c))(0xffffffff);
        iVar5 = FUN_0047e030(iVar5,uVar4,uVar7);
        if (iVar2 != iVar5) {
          uVar6 = 0;
          (**(code **)(*piVar1 + 0x10))();
          goto LAB_004390a3;
        }
      }
      uVar6 = 1;
      (**(code **)(*piVar1 + 0x10))();
    }
  }
LAB_004390a3:
  iVar2 = DAT_060273e8;
  FUN_00432770(&param_4);
  if (((param_4 != *(int *)(iVar2 + 8)) && (*(int *)(param_4 + 0xc) != 0)) &&
     (piVar1 = *(int **)(*(int *)(param_4 + 0xc) + 0x10), piVar1 != (int *)0x0)) {
    (**(code **)(*piVar1 + 0x5c))(param_2,param_3,uVar6);
  }
  return uVar6;
}

