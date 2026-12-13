// rea decompile_all
// name: FUN_00431350
// address: 0x431350
// body: available
// range: 0x431350-0x4314ea inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00431350(int param_1,undefined4 *param_2)

{
  int iVar1;
  DWORD DVar2;
  int iVar3;
  undefined *puVar4;
  
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[4] = 0;
    iVar1 = FUN_0042f390(param_1,param_2);
    if (iVar1 == -1) {
LAB_0043138b:
      perror("Error dispatching incoming packets");
      return 0xffffffff;
    }
    if (iVar1 == 1) {
      return 1;
    }
  }
  DVar2 = timeGetTime();
  iVar1 = DVar2 - _DAT_060273f8;
  *(int *)(param_1 + 0x28) = iVar1;
  do {
    puVar4 = (undefined *)(*(int *)(param_1 + 0x28) - *(int *)(param_1 + 0x14));
    if (&DAT_05265c00 <= puVar4) {
      puVar4 = (undefined *)(*(int *)(param_1 + 0x14) - *(int *)(param_1 + 0x28));
    }
    if ((undefined *)0x3e7 < puVar4) {
      FUN_004405a0(param_1);
    }
    iVar3 = FUN_00431090(param_2,1);
    if (iVar3 == -1) {
LAB_004314d4:
      perror("Error sending outgoing packets");
      return 0xffffffff;
    }
    if (iVar3 == 1) {
      return 1;
    }
    iVar3 = FUN_004307a0(param_2);
    if (iVar3 == -1) {
      perror("Error receiving incoming packets");
      *param_2 = 3;
      return 0xffffffff;
    }
    if (iVar3 == 1) {
      return 1;
    }
    iVar3 = FUN_00431090(param_2,1);
    if (iVar3 == -1) goto LAB_004314d4;
    if (iVar3 == 1) {
      return 1;
    }
    if (param_2 != (undefined4 *)0x0) {
      iVar3 = FUN_0042f390(param_1,param_2);
      if (iVar3 == -1) goto LAB_0043138b;
      if (iVar3 == 1) {
        return 1;
      }
    }
    DVar2 = timeGetTime();
    iVar3 = DVar2 - _DAT_060273f8;
    *(int *)(param_1 + 0x28) = iVar3;
    if ((undefined *)(iVar3 - iVar1) < &DAT_05265c00) {
      return 0;
    }
    iVar3 = FUN_0043ed20();
    if (iVar3 != 0) {
      return 0xffffffff;
    }
    DVar2 = timeGetTime();
    *(DWORD *)(param_1 + 0x28) = DVar2 - _DAT_060273f8;
  } while( true );
}

