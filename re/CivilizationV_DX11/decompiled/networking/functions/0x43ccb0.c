// rea decompile_all
// name: FUN_0043ccb0
// address: 0x43ccb0
// body: available
// range: 0x43ccb0-0x43ce00 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043ccb0(int param_1,int param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  rsize_t _DstSize;
  char cVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int *local_1c;
  int local_14;
  undefined4 *puStack_10;
  undefined4 *puStack_c;
  
  piVar6 = DAT_060274f4;
  if (((DAT_060273d5 == '\0') || (DAT_060274f4 == (int *)0x0)) ||
     (cVar3 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar3 == '\0')) {
    local_1c = (int *)0x0;
  }
  else {
    local_1c = (int *)(**(code **)(*piVar6 + 0xc))("net_message_debug.log",0,0);
  }
  iVar4 = DAT_060273e8;
  piVar6 = (int *)0x0;
  FUN_00432770(&local_14);
  if (local_14 != *(int *)(iVar4 + 8)) {
    piVar6 = *(int **)(local_14 + 0xc);
  }
  iVar4 = (**(code **)(*piVar6 + 0x90))();
  if ((param_2 == iVar4) &&
     (piVar5 = (int *)**(int **)(param_1 + 8), piVar5 != *(int **)(param_1 + 8))) {
    do {
      if (local_1c != (int *)0x0) {
        (**(code **)(*local_1c + 4))
                  (local_1c,"Dropping net relayed player(%i) because the host dropped.",piVar5[2]);
      }
      (**(code **)(*piVar6 + 100))(piVar5[2]);
      piVar5 = (int *)*piVar5;
    } while (piVar5 != (int *)*(int *)(param_1 + 8));
  }
  FUN_0043d270(&puStack_10);
  for (puVar1 = puStack_10; puVar1 != puStack_c; puVar1 = (undefined4 *)*puVar1) {
  }
  FUN_0043d200(&puStack_10,puStack_10,puStack_c);
  piVar6 = (int *)**(int **)(param_1 + 8);
  if (piVar6 != *(int **)(param_1 + 8)) {
    do {
      piVar5 = (int *)piVar6[4];
      piVar2 = (int *)piVar6[5];
      if (piVar5 != piVar2) {
        do {
          if (*piVar5 == param_2) break;
          piVar5 = piVar5 + 1;
        } while (piVar5 != piVar2);
        if (piVar5 != piVar2) {
          iVar4 = (int)piVar2 - (int)(piVar5 + 1) >> 2;
          if (0 < iVar4) {
            _DstSize = iVar4 * 4;
            memmove_s(piVar5,_DstSize,piVar5 + 1,_DstSize);
          }
          piVar6[5] = piVar6[5] + -4;
        }
      }
      piVar6 = (int *)*piVar6;
    } while (piVar6 != (int *)*(int *)(param_1 + 8));
  }
  return;
}

