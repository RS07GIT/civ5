// rea decompile_all
// name: FUN_0043c540
// address: 0x43c540
// body: available
// range: 0x43c540-0x43c5f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_0043c540(int *param_1)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 uVar3;
  char cVar4;
  char cVar5;
  uint uVar6;
  char cVar7;
  int iVar8;
  int unaff_EDI;
  undefined4 local_8;
  
  cVar7 = '\0';
  cVar5 = '\0';
  iVar8 = 8;
  if (unaff_EDI != 0) {
    uVar1 = *(undefined4 *)(unaff_EDI + 0x10);
    uVar6 = *(uint *)(unaff_EDI + 0x14);
    cVar4 = FUN_00429470();
    cVar5 = cVar7;
    if (((cVar4 != '\0') &&
        ((((uVar6 = uVar6 >> 0x14 & 0xf, uVar6 == 1 || (uVar6 == 9)) || (uVar6 == 3)) ||
         (uVar6 == 4)))) && (piVar2 = (int *)*param_1, piVar2 != (int *)0x0)) {
      uVar3 = *(undefined4 *)(unaff_EDI + 0x3c);
      local_8 = CONCAT31((int3)((uint)uVar1 >> 8),*(undefined1 *)(unaff_EDI + 0x24));
      param_1 = (int *)0xffffffff;
      cVar5 = (**(code **)(*piVar2 + 0xec))
                        (*(undefined4 *)(unaff_EDI + 0x10),*(undefined4 *)(unaff_EDI + 0x14),local_8
                         ,*(undefined4 *)(unaff_EDI + 0x30),*(undefined4 *)(unaff_EDI + 0x34),
                         &param_1,*(undefined4 *)(unaff_EDI + 0x38));
      *(undefined4 *)(unaff_EDI + 0x20) = uVar3;
      iVar8 = (-(uint)(cVar5 != '\0') & 0xfffffffa) + 8;
    }
    *(int *)(unaff_EDI + 0x28) = iVar8;
  }
  return cVar5;
}

