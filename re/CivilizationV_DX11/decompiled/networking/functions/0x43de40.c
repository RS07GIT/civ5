// rea decompile_all
// name: FUN_0043de40
// address: 0x43de40
// body: available
// range: 0x43de40-0x43dfcb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0043de40(int param_1)

{
  short *psVar1;
  u_short uVar2;
  u_long uVar3;
  uint uVar4;
  short sVar5;
  u_long hostlong;
  u_long netlong;
  int unaff_ESI;
  uint uVar6;
  undefined1 local_2c;
  undefined1 local_2b;
  u_short local_28;
  u_short local_26;
  u_long local_24;
  u_long local_20;
  u_long local_1c;
  u_long local_18;
  
  psVar1 = *(short **)(param_1 + 0x1c);
  if ((*(int *)(param_1 + 0x18) != 5) || (*(int *)(param_1 + 0x20) == 0)) {
    return 0;
  }
  uVar6 = *(ushort *)(param_1 + 0x94) - 0x20;
  if (uVar6 < *(uint *)(unaff_ESI + 0xc)) {
    uVar2 = htons(*psVar1 + 1);
    uVar3 = htonl((*(int *)(unaff_ESI + 0xc) + -1 + uVar6) / uVar6);
    hostlong = 0;
    netlong = 0;
    *(uint *)(unaff_ESI + 4) = *(uint *)(unaff_ESI + 4) & 0xfffffffd | 1;
    if (*(int *)(unaff_ESI + 0xc) != 0) {
      do {
        uVar4 = *(int *)(unaff_ESI + 0xc) - netlong;
        if (uVar4 < uVar6) {
          uVar6 = uVar4;
        }
        local_2c = 0x88;
        local_2b = 0;
        local_28 = uVar2;
        local_26 = htons((u_short)uVar6);
        local_24 = uVar3;
        local_20 = htonl(hostlong);
        local_1c = htonl(*(u_long *)(unaff_ESI + 0xc));
        local_18 = ntohl(netlong);
        FUN_0043e4f0(param_1,&local_2c);
        netlong = netlong + uVar6;
        hostlong = hostlong + 1;
      } while (netlong < *(uint *)(unaff_ESI + 0xc));
    }
    return 1;
  }
  local_2b = 0;
  if (((*(uint *)(unaff_ESI + 4) & 3) == 0) && (psVar1[1] == -1)) {
    *(uint *)(unaff_ESI + 4) = *(uint *)(unaff_ESI + 4) | 1;
  }
  if ((*(uint *)(unaff_ESI + 4) & 1) == 0) {
    if ((*(uint *)(unaff_ESI + 4) & 2) == 0) {
      sVar5 = psVar1[1];
      local_2c = 7;
    }
    else {
      sVar5 = *(short *)(param_1 + 0xce);
      local_2c = 0x49;
    }
    local_28 = htons(sVar5 + 1);
    local_26 = htons(*(u_short *)(unaff_ESI + 0xc));
  }
  else {
    local_2c = 0x86;
    local_28 = htons(*(u_short *)(unaff_ESI + 0xc));
  }
  FUN_0043e4f0(param_1,&local_2c);
  return 1;
}

