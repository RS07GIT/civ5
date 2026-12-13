// rea decompile_all
// name: FUN_006c8560
// address: 0x6c8560
// body: available
// range: 0x6c8560-0x6c86c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c8560(void)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *unaff_ESI;
  int iVar5;
  undefined1 auStack_6 [6];
  
  if (DAT_02c62d88 != (code *)0x0) {
    piVar1 = (int *)(*DAT_02c62d88)();
    piVar2 = (int *)(**(code **)(*piVar1 + 0x20))(piVar1);
    (**(code **)(*piVar1 + 4))(piVar1);
    piVar1 = (int *)0x0;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x118))(piVar2);
      if (DAT_02c62d88 == (code *)0x0) {
        piVar1 = (int *)0x0;
      }
      else {
        piVar1 = (int *)(*DAT_02c62d88)();
      }
      piVar3 = (int *)(**(code **)(*piVar1 + 0x28))(piVar1);
      (**(code **)(*piVar1 + 4))(piVar1);
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 0xc))(piVar3);
      }
      iVar5 = 0;
      do {
        piVar4 = (int *)FUN_006c7fd0(auStack_6 + -6,iVar5);
        piVar1 = (int *)*piVar4;
        *piVar4 = 0;
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 4))(piVar2);
        }
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 0x14))(piVar1);
          (**(code **)(*piVar1 + 4))(piVar1);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x40);
      iVar5 = 0;
      do {
        if (DAT_02c62d88 == (code *)0x0) {
          piVar1 = (int *)0x0;
        }
        else {
          piVar1 = (int *)(*DAT_02c62d88)();
        }
        piVar2 = (int *)(**(code **)(*piVar1 + 0x2c))(piVar1,iVar5);
        (**(code **)(*piVar1 + 4))(piVar1);
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 0x3c))(piVar2);
          (**(code **)(*piVar2 + 4))(piVar2);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x40);
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 4))(piVar3);
      }
      piVar1 = unaff_ESI;
    }
    if (DAT_02c62d88 == (code *)0x0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2 = (int *)(*DAT_02c62d88)();
    }
    piVar3 = (int *)(**(code **)(*piVar2 + 0x10))(piVar2);
    (**(code **)(*piVar2 + 4))(piVar2);
    (**(code **)(*piVar3 + 0x10))(piVar3);
    (**(code **)(*piVar3 + 8))(piVar3);
    (**(code **)(*piVar3 + 0x18))(piVar3);
    (**(code **)(*piVar3 + 0xc))(piVar3);
    (**(code **)(*piVar3 + 4))(piVar3);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 4))(piVar1);
    }
  }
  return;
}

