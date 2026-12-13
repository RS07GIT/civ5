// rea decompile_all
// name: FUN_00440900
// address: 0x440900
// body: available
// range: 0x440900-0x4409eb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00440900(undefined4 param_1)

{
  undefined4 *in_EAX;
  int *piVar1;
  
  *(undefined1 *)(in_EAX + 1) = 0;
  in_EAX[2] = 0;
  *in_EAX = &PTR_LAB_00a19b58;
  in_EAX[3] = in_EAX;
  in_EAX[4] = &LAB_004420c0;
  FUN_00442d90();
  *(undefined1 *)(in_EAX + 6) = 0;
  in_EAX[7] = 0;
  in_EAX[5] = &PTR_LAB_00a19b4c;
  in_EAX[8] = in_EAX;
  in_EAX[9] = FUN_004421a0;
  FUN_00442dd0();
  *(undefined1 *)(in_EAX + 0xb) = 0;
  in_EAX[0xc] = 0;
  in_EAX[10] = &PTR_LAB_00a19b58;
  in_EAX[0xd] = in_EAX;
  in_EAX[0xe] = &DAT_00442190;
  FUN_00442e10();
  *(undefined1 *)(in_EAX + 0x10) = 0;
  in_EAX[0x11] = 0;
  in_EAX[0xf] = &PTR_LAB_00a19b4c;
  in_EAX[0x12] = in_EAX;
  in_EAX[0x13] = &LAB_004422c0;
  FUN_00442e50();
  in_EAX[0x14] = param_1;
  in_EAX[0x15] = 0;
  in_EAX[0x16] = 0;
  piVar1 = (int *)FUN_0045e0a0(4);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)(in_EAX + 0x17);
  }
  in_EAX[0x17] = piVar1;
  in_EAX[0x1b] = 0;
  in_EAX[0x1c] = 0;
  in_EAX[0x1d] = 0;
  in_EAX[0x1e] = 0;
  in_EAX[0x1f] = 0;
  *(undefined1 *)(in_EAX + 0x20) = 0;
  *(undefined1 *)((int)in_EAX + 0x81) = 1;
  return;
}

