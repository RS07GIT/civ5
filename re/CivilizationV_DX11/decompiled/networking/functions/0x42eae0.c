// rea decompile_all
// name: FUN_0042eae0
// address: 0x42eae0
// body: available
// range: 0x42eae0-0x42eba7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_0042eae0(void)

{
  int *piVar1;
  void *_Memory;
  char cVar2;
  int iVar3;
  int in_ECX;
  uint uVar4;
  
  if (*(int *)(in_ECX + 0x38) != 0) {
    while( true ) {
      piVar1 = *(int **)(in_ECX + 0x1c);
      uVar4 = *(uint *)(in_ECX + 0x34);
      if (piVar1 == (int *)0x0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *piVar1;
      }
      if (*(uint *)(iVar3 + 0x14) <= uVar4) {
        if (piVar1 == (int *)0x0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *piVar1;
        }
        uVar4 = uVar4 - *(int *)(iVar3 + 0x14);
      }
      if (piVar1 == (int *)0x0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *piVar1;
      }
      iVar3 = *(int *)(*(int *)(iVar3 + 0x10) + uVar4 * 4);
      uVar4 = FUN_0042ec10(*(undefined4 *)(iVar3 + 4),*(undefined4 *)(iVar3 + 8));
      *(uint *)(in_ECX + 0x3c) = uVar4;
      if (uVar4 < *(uint *)(iVar3 + 8)) break;
      if (*(int *)(in_ECX + 0x38) == 0) goto LAB_0042eb9a;
      _Memory = (void *)**(undefined4 **)(*(int *)(in_ECX + 0x2c) + *(int *)(in_ECX + 0x34) * 4);
      if ((_Memory != (void *)0x0) && (cVar2 = FSBADeallocate(_Memory), cVar2 == '\0')) {
        free(_Memory);
      }
      *(int *)(in_ECX + 0x34) = *(int *)(in_ECX + 0x34) + 1;
      if (*(uint *)(in_ECX + 0x30) <= *(uint *)(in_ECX + 0x34)) {
        *(undefined4 *)(in_ECX + 0x34) = 0;
      }
      piVar1 = (int *)(in_ECX + 0x38);
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        *(undefined4 *)(in_ECX + 0x34) = 0;
      }
      if (*(int *)(in_ECX + 0x38) == 0) {
        return *(int *)(in_ECX + 0x38) == 0;
      }
    }
    *(int *)(iVar3 + 4) = *(int *)(iVar3 + 4) + uVar4;
    *(int *)(iVar3 + 8) = *(int *)(iVar3 + 8) - uVar4;
  }
LAB_0042eb9a:
  return *(int *)(in_ECX + 0x38) == 0;
}

