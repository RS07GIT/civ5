// rea decompile_all
// name: FUN_00430850
// address: 0x430850
// body: available
// range: 0x430850-0x430895 inclusive
// range: 0x4308a0-0x4309ce inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00430850(int param_1,int param_2)

{
  int *piVar1;
  u_short uVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  
  puVar6 = (undefined1 *)(*(int *)(param_1 + 0x5bc) * 0x2c + 0x3c + param_1);
  piVar5 = *(int **)(param_2 + 0xa4);
  piVar4 = (int *)(param_1 + 0x5c0 + *(int *)(param_1 + 0x7c8) * 8);
  if (piVar5 != (int *)(param_2 + 0xa4)) {
    do {
      if ((((undefined1 *)(param_1 + 0x5bc) <= puVar6) || ((int *)(param_1 + 0x7c8) <= piVar4)) ||
         ((uint)*(ushort *)(param_2 + 0x94) - *(int *)(param_1 + 0x34) < 8)) {
        *(undefined4 *)(param_1 + 0x30) = 1;
        break;
      }
      piVar1 = (int *)*piVar5;
      piVar4[1] = (int)puVar6;
      *piVar4 = 8;
      *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + 8;
      *puVar6 = 1;
      puVar6[1] = *(undefined1 *)((int)piVar5 + 0xd);
      uVar2 = htons(*(u_short *)((int)piVar5 + 0xe));
      *(u_short *)(puVar6 + 4) = uVar2;
      uVar2 = htons(*(u_short *)(piVar5 + 2));
      *(u_short *)(puVar6 + 6) = uVar2;
      if ((*(byte *)(piVar5 + 3) & 0xf) == 4) {
        if ((_DAT_06028888 & 1) == 0) {
          _DAT_06028888 = _DAT_06028888 | 1;
          DAT_06028884 = (int *)FUN_00468360();
        }
        piVar3 = (int *)(**(code **)(*DAT_06028884 + 0xc))("net_message_debug.log",0,0);
        (**(code **)(*piVar3 + 4))(piVar3,"*** ENET_PROTOCOL_COMMAND_DISCONNECT");
        *(undefined4 *)(param_2 + 0x18) = 9;
      }
      *(int *)piVar5[1] = *piVar5;
      *(int *)(*piVar5 + 4) = piVar5[1];
      (*DAT_00b48c8c)(piVar5);
      puVar6 = puVar6 + 0x2c;
      piVar4 = piVar4 + 2;
      piVar5 = piVar1;
    } while (piVar1 != (int *)(param_2 + 0xa4));
  }
  *(int *)(param_1 + 0x7c8) = (int)piVar4 + (-0x5c0 - param_1) >> 3;
  *(int *)(param_1 + 0x5bc) = (int)(puVar6 + (-0x3c - param_1)) / 0x2c;
  return;
}

