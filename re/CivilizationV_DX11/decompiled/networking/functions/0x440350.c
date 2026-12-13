// rea decompile_all
// name: FUN_00440350
// address: 0x440350
// body: available
// range: 0x440350-0x44040c inclusive
// range: 0x440410-0x440598 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00440350(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *in_ECX;
  undefined2 *puVar6;
  uint uVar7;
  undefined1 uStack_2c;
  undefined1 uStack_2b;
  u_short uStack_28;
  u_short uStack_26;
  u_long uStack_24;
  u_long uStack_20;
  u_long uStack_1c;
  u_long uStack_18;
  u_long uStack_14;
  u_long uStack_10;
  u_long uStack_c;
  undefined4 uStack_8;
  u_short uStack_4;
  
  uVar7 = *(uint *)(param_1 + 0x20);
  uVar3 = *(int *)(param_1 + 0x24) * 0x154 + uVar7;
  if (uVar7 < uVar3) {
    do {
      if (*(int *)(uVar7 + 0x18) == 0) break;
      uVar7 = uVar7 + 0x154;
    } while (uVar7 < uVar3);
    if (uVar7 < uVar3) {
      uVar4 = *in_ECX;
      uVar2 = in_ECX[1];
      *(undefined4 *)(uVar7 + 0x18) = 1;
      *(undefined4 *)(uVar7 + 0xc) = uVar4;
      *(undefined4 *)(uVar7 + 0x10) = uVar2;
      uVar4 = (*DAT_00b48c88)(0x38);
      *(undefined4 *)(uVar7 + 0x1c) = uVar4;
      *(undefined4 *)(uVar7 + 0x20) = 1;
      uVar4 = (*DAT_00b48c94)();
      *(undefined4 *)(uVar7 + 8) = uVar4;
      if (*(uint *)(param_1 + 0x10) == 0) {
        *(undefined4 *)(uVar7 + 0x98) = 0x8000;
      }
      else {
        *(uint *)(uVar7 + 0x98) = (*(uint *)(param_1 + 0x10) >> 0x10) << 0xc;
      }
      if (*(uint *)(uVar7 + 0x98) < 0x1000) {
        *(undefined4 *)(uVar7 + 0x98) = 0x1000;
      }
      else if (0x8000 < *(uint *)(uVar7 + 0x98)) {
        *(undefined4 *)(uVar7 + 0x98) = 0x8000;
      }
      puVar6 = *(undefined2 **)(uVar7 + 0x1c);
      if (puVar6 < puVar6 + 0x1c) {
        puVar5 = (undefined4 *)(puVar6 + 0x1a);
        do {
          *puVar6 = 0;
          *(undefined2 *)((int)puVar5 + -0x32) = 0;
          *(undefined2 *)((int)puVar5 + -0xe) = 0;
          puVar1 = puVar5 + -3;
          puVar5[-2] = puVar1;
          *puVar1 = puVar1;
          puVar1 = puVar5 + -1;
          *puVar5 = puVar1;
          *puVar1 = puVar1;
          *(undefined2 *)(puVar5 + -0xc) = 0;
          *(undefined4 *)((int)puVar5 + -0x2e) = 0;
          *(undefined4 *)((int)puVar5 + -0x2a) = 0;
          *(undefined4 *)((int)puVar5 + -0x26) = 0;
          *(undefined4 *)((int)puVar5 + -0x22) = 0;
          *(undefined4 *)((int)puVar5 + -0x1e) = 0;
          *(undefined4 *)((int)puVar5 + -0x1a) = 0;
          *(undefined4 *)((int)puVar5 + -0x16) = 0;
          *(undefined4 *)((int)puVar5 + -0x12) = 0;
          puVar6 = puVar6 + 0x1c;
          puVar5 = puVar5 + 0xe;
        } while (puVar6 < (undefined2 *)(*(int *)(uVar7 + 0x1c) + 0x38));
      }
      uStack_2c = 0x82;
      uStack_2b = 0xff;
      uStack_28 = htons(*(u_short *)(uVar7 + 6));
      uStack_26 = htons(*(u_short *)(uVar7 + 0x94));
      uStack_24 = htonl(*(u_long *)(uVar7 + 0x98));
      uStack_20 = htonl(1);
      uStack_1c = htonl(*(u_long *)(param_1 + 0xc));
      uStack_18 = htonl(*(u_long *)(param_1 + 0x10));
      uStack_14 = htonl(*(u_long *)(uVar7 + 0x78));
      uStack_10 = htonl(*(u_long *)(uVar7 + 0x70));
      uStack_c = htonl(*(u_long *)(uVar7 + 0x74));
      uStack_8 = *(undefined4 *)(uVar7 + 8);
      uStack_4 = 0;
      if (param_2 == 0) {
        FUN_0043e4f0(uVar7,&uStack_2c,0,0,0);
        return uVar7;
      }
      if (*(uint *)(param_2 + 0xc) <= *(ushort *)(uVar7 + 0x94) - 0x34) {
        *(undefined4 *)(param_2 + 4) = 1;
        uStack_4 = htons(*(u_short *)(param_2 + 0xc));
        FUN_0043e4f0(uVar7,&uStack_2c,param_2,0,*(undefined2 *)(param_2 + 0xc));
        return uVar7;
      }
      if (*(code **)(param_2 + 0x10) != (code *)0x0) {
        (**(code **)(param_2 + 0x10))(param_2);
      }
      if (((*(byte *)(param_2 + 4) & 4) == 0) && (*(int *)(param_2 + 8) != 0)) {
        (*DAT_00b48c8c)(*(int *)(param_2 + 8));
      }
      (*DAT_00b48c8c)(param_2);
      FUN_0043e4f0(uVar7,&uStack_2c,0,0,0);
      return uVar7;
    }
  }
  return 0;
}

