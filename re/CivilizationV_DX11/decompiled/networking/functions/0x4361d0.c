// rea decompile_all
// name: FUN_004361d0
// address: 0x4361d0
// body: available
// range: 0x4361d0-0x436357 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004361d0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 *in_ECX;
  
  in_ECX[1] = param_1;
  in_ECX[5] = param_2;
  in_ECX[2] = param_3;
  in_ECX[3] = 0xffffffff;
  *(undefined1 *)(in_ECX + 4) = 1;
  *in_ECX = &PTR_FUN_00a19068;
  *(undefined1 *)(in_ECX + 7) = 0;
  in_ECX[8] = 0;
  in_ECX[6] = &PTR_LAB_00a1917c;
  in_ECX[9] = in_ECX;
  in_ECX[10] = FUN_004369e0;
  FUN_00437630();
  *(undefined1 *)(in_ECX + 0xc) = 0;
  in_ECX[0xd] = 0;
  in_ECX[0xb] = &PTR_LAB_00a19170;
  in_ECX[0xe] = in_ECX;
  in_ECX[0xf] = FUN_00436c30;
  FUN_00437670();
  *(undefined1 *)(in_ECX + 0x11) = 0;
  in_ECX[0x12] = 0;
  in_ECX[0x10] = &PTR_LAB_00a19170;
  in_ECX[0x13] = in_ECX;
  in_ECX[0x14] = &LAB_00436bb0;
  FUN_004376b0();
  *(undefined1 *)(in_ECX + 0x16) = 0;
  in_ECX[0x17] = 0;
  in_ECX[0x15] = &PTR_LAB_00a1917c;
  in_ECX[0x18] = in_ECX;
  in_ECX[0x19] = FUN_00436ac0;
  FUN_004376f0();
  *(undefined1 *)(in_ECX + 0x1b) = 0;
  in_ECX[0x1c] = 0;
  in_ECX[0x1a] = &PTR_LAB_00a19188;
  in_ECX[0x1d] = in_ECX;
  in_ECX[0x1e] = FUN_00436f30;
  FUN_00437730();
  *(undefined1 *)(in_ECX + 0x1f) = 0;
  in_ECX[0x20] = 0;
  in_ECX[0x21] = 0;
  in_ECX[0x22] = 0;
  in_ECX[0x23] = 0;
  in_ECX[0x25] = &DAT_060274c8;
  in_ECX[0x26] = &DAT_060274c8;
  in_ECX[0x27] = &DAT_060274c8;
  in_ECX[0x28] = &DAT_060274c8;
  in_ECX[0x29] = 0;
  in_ECX[0x2a] = 0xffffffff;
  in_ECX[0x2b] = &DAT_060274c8;
  in_ECX[0x2c] = &DAT_060274c8;
  *(undefined1 *)(in_ECX + 0x2d) = 0;
  *(undefined1 *)((int)in_ECX + 0xb5) = 0;
  FUN_00433e40();
  iVar1 = FUN_0045e0a0(0xc);
  if (iVar1 != 0) {
    *(int *)iVar1 = iVar1;
  }
  if ((int *)(iVar1 + 4) != (int *)0x0) {
    *(int *)(iVar1 + 4) = iVar1;
  }
  in_ECX[0x32] = iVar1;
  in_ECX[0x33] = 0;
  return;
}

