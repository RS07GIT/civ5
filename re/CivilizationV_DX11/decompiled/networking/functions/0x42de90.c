// rea decompile_all
// name: FUN_0042de90
// address: 0x42de90
// body: available
// range: 0x42de90-0x42deb9 inclusive
// range: 0x42dec0-0x42df6b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_0042de90(int param_1,uint param_2,int param_3,uint param_4,uint *param_5,uint *param_6)

{
  uint uVar1;
  char cVar2;
  
  *param_5 = 0;
  *param_6 = 0;
  uVar1 = *param_5;
  do {
    if (param_2 <= uVar1) {
      return 0;
    }
    cVar2 = *(char *)(*param_5 + param_1);
    *param_5 = *param_5 + 1;
    if (cVar2 == '%') {
      cVar2 = FUN_0042dcf0();
      if (cVar2 == '\0') {
        return 1;
      }
      if (param_4 <= *param_6) {
        return 2;
      }
      *(undefined1 *)(*param_6 + param_3) = 0;
      *param_6 = *param_6 + 1;
      *param_5 = *param_5 + 2;
    }
    else {
      if (cVar2 == '+') {
        if (param_4 <= *param_6) {
          return 2;
        }
        *(undefined1 *)(*param_6 + param_3) = 0x20;
      }
      else {
        if (((((cVar2 < 'A') || ('Z' < cVar2)) && ((cVar2 < 'a' || ('z' < cVar2)))) &&
            ((((cVar2 < '0' || ('9' < cVar2)) && (cVar2 != '-')) &&
             ((cVar2 != '_' && (cVar2 != '.')))))) && (cVar2 != '~')) {
          return 1;
        }
        if (param_4 <= *param_6) {
          return 2;
        }
        *(char *)(*param_6 + param_3) = cVar2;
      }
      *param_6 = *param_6 + 1;
    }
    uVar1 = *param_5;
  } while( true );
}

