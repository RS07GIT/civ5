// rea decompile_all
// name: FUN_00430360
// address: 0x430360
// body: available
// range: 0x430360-0x43048d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00430360(int param_1,undefined4 *param_2)

{
  u_short uVar1;
  ushort uVar2;
  u_long uVar3;
  uint uVar4;
  int unaff_ESI;
  int unaff_EDI;
  
  if (*(int *)(unaff_ESI + 0x18) != 1) {
    return 0;
  }
  uVar3 = ntohl(*(u_long *)(unaff_EDI + 0xc));
  if (uVar3 == *(u_long *)(unaff_ESI + 0x20)) {
    uVar3 = ntohl(*(u_long *)(unaff_EDI + 0x18));
    if (uVar3 == *(u_long *)(unaff_ESI + 0x78)) {
      uVar3 = ntohl(*(u_long *)(unaff_EDI + 0x1c));
      if (uVar3 == *(u_long *)(unaff_ESI + 0x70)) {
        uVar3 = ntohl(*(u_long *)(unaff_EDI + 0x20));
        if (uVar3 == *(u_long *)(unaff_ESI + 0x74)) {
          FUN_0042f630();
          uVar1 = ntohs(*(u_short *)(unaff_EDI + 4));
          *(u_short *)(unaff_ESI + 4) = uVar1;
          uVar2 = ntohs(*(u_short *)(unaff_EDI + 6));
          if (uVar2 < 0x240) {
            uVar2 = 0x240;
          }
          else if (0x1000 < uVar2) {
            uVar2 = 0x1000;
          }
          if (uVar2 < *(ushort *)(unaff_ESI + 0x94)) {
            *(ushort *)(unaff_ESI + 0x94) = uVar2;
          }
          uVar4 = ntohl(*(u_long *)(unaff_EDI + 8));
          if (uVar4 < 0x1000) {
            uVar4 = 0x1000;
          }
          else if (0x8000 < uVar4) {
            uVar4 = 0x8000;
          }
          if (uVar4 < *(uint *)(unaff_ESI + 0x98)) {
            *(uint *)(unaff_ESI + 0x98) = uVar4;
          }
          uVar3 = ntohl(*(u_long *)(unaff_EDI + 0x10));
          *(u_long *)(unaff_ESI + 0x24) = uVar3;
          uVar3 = ntohl(*(u_long *)(unaff_EDI + 0x14));
          *(u_long *)(unaff_ESI + 0x28) = uVar3;
          *(undefined4 *)(param_1 + 0x1c) = 1;
          if (param_2 == (undefined4 *)0x0) {
            *(uint *)(unaff_ESI + 0x18) = 4 - (uint)(*(int *)(unaff_ESI + 0x18) != 1);
            return 0;
          }
          *param_2 = 2;
          param_2[1] = unaff_ESI;
          param_2[4] = 0;
          *(undefined4 *)(unaff_ESI + 0x18) = 5;
          return 0;
        }
      }
    }
  }
  *(undefined4 *)(unaff_ESI + 0x18) = 9;
  return 0xffffffff;
}

