// rea decompile_all
// name: FUN_0043daa0
// address: 0x43daa0
// body: available
// range: 0x43daa0-0x43db3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043daa0(void)

{
  undefined4 in_EAX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *unaff_ESI;
  
  unaff_ESI[3] = 0;
  unaff_ESI[4] = 0;
  unaff_ESI[1] = in_EAX;
  unaff_ESI[5] = 0;
  unaff_ESI[6] = 0x3e800000;
  *unaff_ESI = &PTR_FUN_00a196d8;
  *(undefined1 *)(unaff_ESI + 7) = 0;
  *(undefined1 *)((int)unaff_ESI + 0x1d) = 1;
  *(undefined1 *)((int)unaff_ESI + 0x1e) = 0;
  unaff_ESI[8] = 0;
  unaff_ESI[9] = 0;
  unaff_ESI[10] = 0;
  unaff_ESI[0xc] = 0;
  *(undefined1 *)(unaff_ESI + 0xd) = 0;
  unaff_ESI[0xb] = 1;
  iVar1 = GetSmallObjectAllocator(1);
  if ((iVar1 != 0) && (*(char *)(iVar1 + 0xb8) == '\0')) {
    iVar1 = FUN_00467680();
    if (iVar1 != 0) {
      puVar2 = (undefined4 *)FUN_00467570();
      if (puVar2 != (undefined4 *)0x0) goto LAB_0043db1f;
    }
  }
  puVar2 = malloc(8);
  if (puVar2 == (undefined4 *)0x0) {
    unaff_ESI[2] = 0;
    _DAT_00000004 = 0;
    return;
  }
LAB_0043db1f:
  puVar2[1] = 0;
  *puVar2 = &PTR_FUN_00a1a0ec;
  unaff_ESI[2] = puVar2;
  puVar2[1] = 0;
  return;
}

