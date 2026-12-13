// rea decompile_all
// name: FUN_0042fbe0
// address: 0x42fbe0
// body: available
// range: 0x42fbe0-0x42fd09 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042fbe0(int param_1,int param_2,int param_3)

{
  uint *puVar1;
  u_short uVar2;
  uint *in_EAX;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if ((*(uint *)(param_2 + 0x20) <= (uint)*(byte *)(param_3 + 1)) ||
     ((*(int *)(param_2 + 0x18) != 5 && (*(int *)(param_2 + 0x18) != 6)))) {
    return 0xffffffff;
  }
  uVar2 = ntohs(*(u_short *)(param_3 + 6));
  *in_EAX = *in_EAX + (uint)uVar2;
  if ((uint)(*(int *)(param_1 + 0x17d4) + 0x7d4 + param_1) < *in_EAX) {
    return 0xffffffff;
  }
  uVar2 = ntohs(*(u_short *)(param_3 + 4));
  uVar5 = (uint)*(ushort *)(param_2 + 0xcc);
  uVar3 = (uint)uVar2;
  uVar6 = uVar2 & 0x3ff;
  if (uVar3 < uVar5) {
    uVar3 = uVar3 + 0x10000;
  }
  if (uVar3 < uVar5 + 0x8000) {
    if ((uVar3 & 0xffff) - uVar6 == uVar5) {
      if ((*(uint *)(param_2 + 0xd0 + (uVar6 >> 5) * 4) & 1 << ((byte)uVar2 & 0x1f)) != 0) {
        return 0;
      }
    }
    else {
      *(short *)(param_2 + 0xcc) = (short)uVar3 - (short)uVar6;
      memset((void *)(param_2 + 0xd0),0,0x80);
    }
    puVar1 = (uint *)(param_2 + 0xd0 + (uVar6 >> 5) * 4);
    *puVar1 = *puVar1 | 1 << ((byte)uVar2 & 0x1f);
    iVar4 = FUN_0043e830(param_3 + 8,2);
    if (iVar4 == 0) {
      return 0xffffffff;
    }
    FUN_0043e610(iVar4,0);
  }
  return 0;
}

