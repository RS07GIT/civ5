// rea decompile_all
// name: FUN_00431950
// address: 0x431950
// body: available
// range: 0x431950-0x431ac5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431950(int param_1)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  float10 fVar7;
  int local_3c;
  int local_38;
  undefined1 auStack_34 [52];
  
  iVar6 = DAT_060273e8;
  FUN_00432770();
  if ((local_3c != *(int *)(iVar6 + 8)) &&
     (piVar2 = *(int **)(local_3c + 0xc), piVar2 != (int *)0x0)) {
    iVar6 = 0;
    do {
      FUN_00432770();
      if ((local_38 != *(int *)(param_1 + 0x20)) && (iVar3 = *(int *)(local_38 + 0xc), iVar3 != 0))
      {
        if (0.0 < *(float *)(param_1 + 0x14)) {
          cVar4 = FUN_00432580(param_1,iVar6);
          if (cVar4 == '\0') {
            cVar4 = FUN_00432250();
            fVar1 = *(float *)(iVar3 + 8);
            if (cVar4 == '\0') {
              fVar7 = (float10)(**(code **)(*piVar2 + 0x144))();
              FUN_00422eb0(1,"Player %d not checked in for %f seconds - dropping connection!",iVar6,
                           (double)(fVar7 - (float10)fVar1));
              FUN_00427ac0();
              (**(code **)(*piVar2 + 0x4c))(auStack_34);
            }
            else {
              fVar7 = (float10)(**(code **)(*piVar2 + 0x144))();
              FUN_00422eb0(1,"Player %d not checked in for %f seconds - booting!",iVar6,
                           (double)(fVar7 - (float10)fVar1));
              FUN_00432060(iVar6,3);
            }
          }
        }
        iVar5 = (**(code **)(*piVar2 + 0xcc))();
        if (iVar5 != 2) {
          fVar1 = *(float *)(iVar3 + 4);
          fVar7 = (float10)(**(code **)(*piVar2 + 0x144))();
          if ((float10)5.0 < fVar7 - (float10)fVar1) {
            FUN_004249c0();
            (**(code **)(*piVar2 + 0x44))(auStack_34,iVar6);
          }
        }
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0x40);
  }
  return;
}

