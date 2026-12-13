// rea decompile_all
// name: FUN_00439a10
// address: 0x439a10
// body: available
// range: 0x439a10-0x439b9d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439a10(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *in_ECX;
  undefined1 local_1;
  
  local_1 = (undefined1)((uint)in_ECX >> 0x18);
  *in_ECX = local_1;
  iVar1 = FUN_0045e0a0(0x10);
  if (iVar1 != 0) {
    *(int *)iVar1 = iVar1;
  }
  if ((int *)(iVar1 + 4) != (int *)0x0) {
    *(int *)(iVar1 + 4) = iVar1;
  }
  *(int *)(in_ECX + 8) = iVar1;
  *(undefined4 *)(in_ECX + 0xc) = 0;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  *(undefined4 *)(in_ECX + 0x18) = 0;
  *(undefined4 *)(in_ECX + 0x1c) = 0;
  *(undefined4 *)(in_ECX + 0x28) = 0x40800000;
  FUN_0043d3b0(8);
  in_ECX[0x2c] = local_1;
  iVar1 = FUN_0045e0a0(0x10);
  if (iVar1 != 0) {
    *(int *)iVar1 = iVar1;
  }
  if ((int *)(iVar1 + 4) != (int *)0x0) {
    *(int *)(iVar1 + 4) = iVar1;
  }
  *(int *)(in_ECX + 0x34) = iVar1;
  *(undefined4 *)(in_ECX + 0x38) = 0;
  *(undefined4 *)(in_ECX + 0x40) = 0;
  *(undefined4 *)(in_ECX + 0x44) = 0;
  *(undefined4 *)(in_ECX + 0x48) = 0;
  *(undefined4 *)(in_ECX + 0x54) = 0x40800000;
  FUN_0043d3b0(8);
  in_ECX[0x58] = local_1;
  iVar1 = FUN_0045e0a0(0x10);
  if (iVar1 != 0) {
    *(int *)iVar1 = iVar1;
  }
  if ((int *)(iVar1 + 4) != (int *)0x0) {
    *(int *)(iVar1 + 4) = iVar1;
  }
  *(int *)(in_ECX + 0x60) = iVar1;
  *(undefined4 *)(in_ECX + 100) = 0;
  *(undefined4 *)(in_ECX + 0x6c) = 0;
  *(undefined4 *)(in_ECX + 0x70) = 0;
  *(undefined4 *)(in_ECX + 0x74) = 0;
  *(undefined4 *)(in_ECX + 0x80) = 0x40800000;
  FUN_0043d3b0(8);
  *(undefined4 *)(in_ECX + 0x84) = 0;
  puVar2 = (undefined4 *)FUN_0045e0a0(0x18);
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = 0;
  }
  if (puVar2 + 1 != (undefined4 *)0x0) {
    puVar2[1] = 0;
  }
  if (puVar2 + 2 != (undefined4 *)0x0) {
    puVar2[2] = 0;
  }
  *(undefined1 *)(puVar2 + 5) = 1;
  *(undefined4 **)(in_ECX + 0x8c) = puVar2;
  *(undefined1 *)((int)puVar2 + 0x15) = 1;
  *(int *)(*(int *)(in_ECX + 0x8c) + 4) = *(int *)(in_ECX + 0x8c);
  *(undefined4 *)*(undefined4 *)(in_ECX + 0x8c) = *(undefined4 *)(in_ECX + 0x8c);
  *(int *)(*(int *)(in_ECX + 0x8c) + 8) = *(int *)(in_ECX + 0x8c);
  *(undefined4 *)(in_ECX + 0x90) = 0;
  *(undefined1 **)(in_ECX + 0x94) = &DAT_060274c8;
  *(undefined1 **)(in_ECX + 0x98) = &DAT_060274c8;
  *(undefined1 **)(in_ECX + 0x9c) = &DAT_060274c8;
  *(undefined1 **)(in_ECX + 0xa0) = &DAT_060274c8;
  *(undefined1 **)(in_ECX + 0xb8) = &DAT_060274c8;
  *(undefined1 **)(in_ECX + 0xbc) = &DAT_060274c8;
  *(undefined4 *)(in_ECX + 0xa4) = 0;
  *(undefined4 *)(in_ECX + 0xa8) = 0;
  *(undefined4 *)(in_ECX + 0xac) = 0;
  *(undefined4 *)(in_ECX + 0xb0) = 0;
  *(undefined4 *)(in_ECX + 0xb4) = 0;
  in_ECX[0xc4] = 0;
  FUN_0043e8d0();
  if (DAT_060273e4 == 0) {
    FUN_00425470();
  }
  FUN_0043a5f0(0);
  return;
}

