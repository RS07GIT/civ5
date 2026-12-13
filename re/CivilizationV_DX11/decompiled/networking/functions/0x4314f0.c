// rea decompile_all
// name: FUN_004314f0
// address: 0x4314f0
// body: available
// range: 0x4314f0-0x431529 inclusive
// range: 0x431530-0x43164c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_004314f0(int *param_1,int param_2)

{
  int iVar1;
  size_t _Size;
  char cVar2;
  undefined4 *_Memory;
  undefined4 *local_14;
  undefined1 *local_10;
  undefined1 *local_c;
  
  local_10 = &DAT_060274c8;
  FUN_004218f0(&DAT_00a179bc);
  local_14 = *(undefined4 **)(param_2 + 4);
  if (local_14 != *(undefined4 **)(param_2 + 8)) {
    do {
      if (local_14 != *(undefined4 **)(param_2 + 4)) {
        iVar1 = *(int *)(*param_1 + -8);
        if (iVar1 < iVar1 + 2) {
          FUN_00460580(iVar1 + 2);
          *(undefined1 *)(*param_1 + *(int *)(*param_1 + -8)) = 0;
        }
        memmove((void *)(*param_1 + iVar1),&DAT_00a179c0,2);
      }
      FUN_0045f8c0(&local_10,&DAT_00a179c4,*local_14);
      _Size = *(size_t *)(local_10 + -8);
      iVar1 = *(int *)(*param_1 + -8);
      local_c = local_10;
      if (0 < (int)_Size) {
        if (iVar1 < (int)(iVar1 + _Size)) {
          FUN_00460580(iVar1 + _Size);
          *(undefined1 *)(*param_1 + *(int *)(*param_1 + -8)) = 0;
        }
        memmove((void *)(*param_1 + iVar1),local_c,_Size);
      }
      local_14 = local_14 + 1;
    } while (local_14 != *(undefined4 **)(param_2 + 8));
  }
  iVar1 = *(int *)(*param_1 + -8);
  if (iVar1 < iVar1 + 2) {
    FUN_00460580(iVar1 + 2);
    *(undefined1 *)(*param_1 + *(int *)(*param_1 + -8)) = 0;
  }
  memmove((void *)(*param_1 + iVar1),&DAT_00a179c8,2);
  _Memory = (undefined4 *)(local_10 + -0xc);
  if ((((_Memory != (undefined4 *)0x0) && (_Memory != &DAT_060274bc)) &&
      (*(short *)(local_10 + -2) == 0)) && (cVar2 = FSBADeallocate(_Memory), cVar2 == '\0')) {
    free(_Memory);
  }
  return param_1;
}

