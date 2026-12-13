// rea decompile_all
// name: FUN_0043bea0
// address: 0x43bea0
// body: available
// range: 0x43bea0-0x43beb7 inclusive
// range: 0x43bec0-0x43bf53 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bea0(void)

{
  void *pvVar1;
  rsize_t _DstSize;
  char cVar2;
  uint uVar3;
  int iVar4;
  int unaff_ESI;
  int *piVar5;
  
  uVar3 = *(int *)(unaff_ESI + 0xc) - *(int *)(unaff_ESI + 8);
  while ((uVar3 & 0xfffffffc) != 0) {
    if ((*(int *)(unaff_ESI + 0xc) - *(int *)(unaff_ESI + 8) & 0xfffffffcU) != 0) {
      piVar5 = (int *)0x0;
      if ((*(int *)(unaff_ESI + 0xc) - *(int *)(unaff_ESI + 8) & 0xfffffffcU) != 0) {
        piVar5 = (int *)**(undefined4 **)(unaff_ESI + 8);
      }
      pvVar1 = (void *)((int)*(void **)(unaff_ESI + 8) + 4);
      iVar4 = *(int *)(unaff_ESI + 0xc) - (int)pvVar1 >> 2;
      if (0 < iVar4) {
        _DstSize = iVar4 * 4;
        memmove_s(*(void **)(unaff_ESI + 8),_DstSize,pvVar1,_DstSize);
      }
      *(int *)(unaff_ESI + 0xc) = *(int *)(unaff_ESI + 0xc) + -4;
      (**(code **)(*piVar5 + 0xc))();
      (**(code **)*piVar5)(1);
    }
    uVar3 = *(int *)(unaff_ESI + 0xc) - *(int *)(unaff_ESI + 8);
  }
  pvVar1 = *(void **)(unaff_ESI + 8);
  if ((pvVar1 != (void *)0x0) && (cVar2 = FSBADeallocate(pvVar1), cVar2 == '\0')) {
    free(pvVar1);
  }
  *(undefined4 *)(unaff_ESI + 8) = 0;
  *(undefined4 *)(unaff_ESI + 0xc) = 0;
  *(undefined4 *)(unaff_ESI + 0x10) = 0;
  return;
}

