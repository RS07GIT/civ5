// rea decompile_all
// name: FUN_0043edf0
// address: 0x43edf0
// body: available
// range: 0x43edf0-0x43ef1a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_0043edf0(void)

{
  int iVar1;
  char cVar2;
  uint *in_EAX;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 *puVar6;
  undefined1 local_28 [8];
  undefined1 local_20 [4];
  undefined4 *local_1c;
  undefined4 local_18;
  uint local_14;
  undefined4 *local_c;
  undefined4 local_8;
  
  puVar6 = DAT_060275f4;
  if (*(char *)((int)DAT_060275f4[1] + 0x1d) == '\0') {
    puVar3 = (undefined4 *)DAT_060275f4[1];
    do {
      if ((uint)puVar3[3] < *in_EAX) {
        puVar4 = (undefined4 *)puVar3[2];
      }
      else {
        puVar4 = (undefined4 *)*puVar3;
        puVar6 = puVar3;
      }
      puVar3 = puVar4;
    } while (*(char *)((int)puVar4 + 0x1d) == '\0');
  }
  if ((puVar6 != DAT_060275f4) && ((uint)puVar6[3] <= *in_EAX)) {
    return puVar6 + 4;
  }
  local_1c = (undefined4 *)FUN_0045e0a0(0x18);
  if (local_1c != (undefined4 *)0x0) {
    *local_1c = 0;
  }
  if (local_1c + 1 != (undefined4 *)0x0) {
    local_1c[1] = 0;
  }
  if (local_1c + 2 != (undefined4 *)0x0) {
    local_1c[2] = 0;
  }
  *(undefined1 *)(local_1c + 5) = 1;
  *(undefined1 *)((int)local_1c + 0x15) = 1;
  local_1c[1] = local_1c;
  *local_1c = local_1c;
  local_1c[2] = local_1c;
  local_14 = *in_EAX;
  local_18 = 0;
  FUN_0043f840(local_20);
  piVar5 = (int *)FUN_0043f060(local_28,puVar6);
  iVar1 = *piVar5;
  FUN_0043ba00(*local_c,local_c);
  cVar2 = FSBADeallocate(local_c);
  if (cVar2 == '\0') {
    free(local_c);
  }
  local_c = (undefined4 *)0x0;
  local_8 = 0;
  FUN_0043ba00(*local_1c,local_1c);
  puVar6 = local_1c;
  cVar2 = FSBADeallocate(local_1c);
  if (cVar2 == '\0') {
    free(puVar6);
  }
  return (undefined4 *)(iVar1 + 0x10);
}

