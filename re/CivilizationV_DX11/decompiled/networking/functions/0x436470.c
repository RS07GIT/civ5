// rea decompile_all
// name: FUN_00436470
// address: 0x436470
// body: available
// range: 0x436470-0x4365d2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436470(void)

{
  void *_Memory;
  char cVar1;
  undefined4 *in_ECX;
  undefined4 *puVar2;
  undefined1 local_c [8];
  
  *in_ECX = &PTR_FUN_00a19068;
  FUN_004372a0();
  FUN_00435ea0(in_ECX + 0x31);
  FUN_00434220(local_c,*(undefined4 *)in_ECX[0x2f],(undefined4 *)in_ECX[0x2f]);
  _Memory = (void *)in_ECX[0x2f];
  cVar1 = FSBADeallocate(_Memory);
  if (cVar1 == '\0') {
    free(_Memory);
  }
  in_ECX[0x2f] = 0;
  in_ECX[0x30] = 0;
  puVar2 = (undefined4 *)(in_ECX[0x2c] + -0xc);
  if (((puVar2 != (undefined4 *)0x0) && (puVar2 != &DAT_060274bc)) &&
     (*(short *)(in_ECX[0x2c] + -2) == 0)) {
    cVar1 = FSBADeallocate(puVar2);
    if (cVar1 == '\0') {
      free(puVar2);
    }
  }
  in_ECX[0x2c] = &DAT_060274c8;
  puVar2 = (undefined4 *)(in_ECX[0x2b] + -0xc);
  if (((puVar2 != (undefined4 *)0x0) && (puVar2 != &DAT_060274bc)) &&
     (*(short *)(in_ECX[0x2b] + -2) == 0)) {
    cVar1 = FSBADeallocate(puVar2);
    if (cVar1 == '\0') {
      free(puVar2);
    }
  }
  in_ECX[0x2b] = &DAT_060274c8;
  FUN_00436390();
  in_ECX[0x1a] = &PTR_LAB_00a19188;
  if ((*(byte *)(in_ECX + 0x1b) & 1) != 0) {
    SteamAPI_UnregisterCallback(in_ECX + 0x1a);
  }
  in_ECX[0x15] = &PTR_LAB_00a1917c;
  if ((*(byte *)(in_ECX + 0x16) & 1) != 0) {
    SteamAPI_UnregisterCallback(in_ECX + 0x15);
  }
  in_ECX[0x10] = &PTR_LAB_00a19170;
  if ((*(byte *)(in_ECX + 0x11) & 1) != 0) {
    SteamAPI_UnregisterCallback(in_ECX + 0x10);
  }
  in_ECX[0xb] = &PTR_LAB_00a19170;
  if ((*(byte *)(in_ECX + 0xc) & 1) != 0) {
    SteamAPI_UnregisterCallback(in_ECX + 0xb);
  }
  in_ECX[6] = &PTR_LAB_00a1917c;
  if ((*(byte *)(in_ECX + 7) & 1) != 0) {
    SteamAPI_UnregisterCallback(in_ECX + 6);
  }
  *in_ECX = &PTR_purecall_00a18ae0;
  if ((undefined4 *)in_ECX[5] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)in_ECX[5])(1);
  }
  return;
}

