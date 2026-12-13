// rea decompile_all
// name: FUN_006c9060
// address: 0x6c9060
// body: available
// range: 0x6c9060-0x6c919e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c9060(int param_1,_GUID param_2)

{
  int iVar1;
  ulong *puVar2;
  _GUID local_20;
  undefined1 local_10 [16];
  
  local_20.Data2 = 0x9fa3;
  local_20.Data3 = 0x4696;
  local_20.Data4[0] = 0xb3;
  local_20.Data4[1] = 0xf4;
  local_20.Data4[2] = 'R';
  local_20.Data4[3] = 0xbd;
  local_20.Data1 = 0xd89ba82f;
  local_20.Data4[4] = 0xb1;
  local_20.Data4[5] = '\x01';
  local_20.Data4[6] = 0xcf;
  local_20.Data4[7] = 0xb2;
  iVar1 = FID_conflict_operator__(&param_2,&local_20);
  if (iVar1 == 0) {
    local_20.Data2 = 0xe001;
    local_20.Data3 = 0x42ef;
    local_20.Data4[0] = 0x9a;
    local_20.Data4[1] = 'B';
    local_20.Data4[2] = '\x03';
    local_20.Data4[3] = 0xa8;
    local_20.Data1 = 0xb044bced;
    local_20.Data4[4] = 0xb0;
    local_20.Data4[5] = 0x9c;
    local_20.Data4[6] = '\x13';
    local_20.Data4[7] = 'b';
    iVar1 = FID_conflict_operator__(&param_2,&local_20);
    if (iVar1 == 0) {
      local_20.Data2 = 0xbba4;
      local_20.Data3 = 0x4a4c;
      local_20.Data4[0] = 0x9b;
      local_20.Data4[1] = 0xbd;
      local_20.Data4[2] = 0xce;
      local_20.Data4[3] = 0xdf;
      local_20.Data1 = 0xb4f5594d;
      local_20.Data4[4] = 'L';
      local_20.Data4[5] = 0xd1;
      local_20.Data4[6] = '\x0f';
      local_20.Data4[7] = '-';
      iVar1 = FID_conflict_operator__(&param_2,&local_20);
      if (iVar1 == 0) {
        local_20.Data2 = 0x6d19;
        local_20.Data3 = 0x4584;
        local_20.Data4[0] = 0xa7;
        local_20.Data4[1] = 'A';
        local_20.Data4[2] = 'o';
        local_20.Data4[3] = 'd';
        local_20.Data1 = 0xf95cb893;
        local_20.Data4[4] = 0xb8;
        local_20.Data4[5] = 'U';
        local_20.Data4[6] = 199;
        local_20.Data4[7] = 0xe9;
        iVar1 = FID_conflict_operator__(&param_2,&local_20);
        if (iVar1 == 0) {
          puVar2 = (ulong *)FUN_006c8790(local_10);
          local_20.Data1 = *puVar2;
          local_20._4_4_ = puVar2[1];
          local_20.Data4._0_4_ = puVar2[2];
          local_20.Data4._4_4_ = puVar2[3];
          iVar1 = FID_conflict_operator__(&param_2,&local_20);
          if (iVar1 == 0) {
            return;
          }
        }
      }
    }
  }
  *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
  return;
}

