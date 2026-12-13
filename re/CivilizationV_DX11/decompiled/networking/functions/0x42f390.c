// rea decompile_all
// name: FUN_0042f390
// address: 0x42f390
// body: available
// range: 0x42f390-0x42f516 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0042f390(int param_1,undefined4 *param_2)

{
  int iVar1;
  int *piVar2;
  int unaff_EBP;
  uint uVar3;
  uint uVar4;
  
  uVar3 = *(uint *)(param_1 + 0x2c);
  do {
    uVar3 = uVar3 + 0x154;
    if (*(int *)(param_1 + 0x24) * 0x154 + *(uint *)(param_1 + 0x20) <= uVar3) {
      uVar3 = *(uint *)(param_1 + 0x20);
    }
    iVar1 = *(int *)(uVar3 + 0x18);
    if (2 < iVar1) {
      if (iVar1 < 5) {
        param_2[1] = uVar3;
        *(undefined4 *)(uVar3 + 0x18) = 5;
        *param_2 = 1;
        return 1;
      }
      if (iVar1 == 9) {
        if ((_DAT_06028898 & 1) == 0) {
          _DAT_06028898 = _DAT_06028898 | 1;
          DAT_06028894 = (int *)FUN_00468360();
        }
        piVar2 = (int *)(**(code **)(*DAT_06028894 + 0xc))("net_message_debug.log",0,0);
        (**(code **)(*piVar2 + 4))(piVar2,"*** ENET_PEER_STATE_ZOMBIE : start disconnect");
        *(undefined4 *)(unaff_EBP + 0x1c) = 1;
        param_2[3] = *(undefined4 *)(uVar3 + 8);
        *param_2 = 3;
        param_2[1] = uVar3;
        FUN_0043e250();
        *(uint *)(unaff_EBP + 0x2c) = uVar3;
        return 1;
      }
    }
    if ((iVar1 == 5) &&
       (uVar4 = *(uint *)(uVar3 + 0x1c), uVar4 < uVar4 + *(int *)(uVar3 + 0x20) * 0x38)) {
      piVar2 = (int *)(uVar4 + 0x30);
      do {
        if (((int *)piVar2[-2] != piVar2 + -2) || ((int *)*piVar2 != piVar2)) {
          iVar1 = FUN_0043dfd0();
          param_2[4] = iVar1;
          if (iVar1 != 0) {
            iVar1 = *(int *)(uVar3 + 0x1c);
            param_2[1] = uVar3;
            *(uint *)(param_1 + 0x2c) = uVar3;
            *param_2 = 4;
            *(char *)(param_2 + 2) = (char)((int)(uVar4 - iVar1) / 0x38);
            return 1;
          }
        }
        uVar4 = uVar4 + 0x38;
        piVar2 = piVar2 + 0xe;
      } while (uVar4 < (uint)(*(int *)(uVar3 + 0x1c) + *(int *)(uVar3 + 0x20) * 0x38));
    }
  } while (uVar3 != *(uint *)(param_1 + 0x2c));
  return 0;
}

