// rea decompile_all
// name: FUN_0042f780
// address: 0x42f780
// body: available
// range: 0x42f780-0x42f8b9 inclusive
// range: 0x42f8c0-0x42fb5d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0042f780(int param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  undefined4 *puVar1;
  u_short *puVar2;
  void *_Src;
  u_short uVar3;
  u_long hostlong;
  uint uVar4;
  u_long uVar5;
  undefined2 *puVar6;
  undefined4 *puVar7;
  u_long uVar8;
  void *_Dst;
  uint uVar9;
  uint uVar10;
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
  u_short uStack_8;
  
  hostlong = ntohl(*(u_long *)((int)param_3 + 0xc));
  if (0xfe < hostlong - 1) {
    return 0;
  }
  uVar10 = *(uint *)(param_1 + 0x20);
  uVar9 = *(int *)(param_1 + 0x24) * 0x154 + uVar10;
  uVar4 = uVar10;
  if (uVar10 < uVar9) {
    do {
      if ((((*(int *)(uVar4 + 0x18) != 0) && (*(int *)(uVar4 + 0xc) == *(int *)(param_1 + 0x7cc)))
          && (*(short *)(uVar4 + 0x10) == *(short *)(param_1 + 2000))) &&
         (*(int *)(uVar4 + 8) == *(int *)((int)param_3 + 0x24))) {
        return 0;
      }
      uVar4 = uVar4 + 0x154;
    } while (uVar4 < *(int *)(param_1 + 0x24) * 0x154 + uVar10);
  }
  if (uVar9 <= uVar10) {
    return 0;
  }
  do {
    if (*(int *)(uVar10 + 0x18) == 0) break;
    uVar10 = uVar10 + 0x154;
  } while (uVar10 < (uint)(*(int *)(param_1 + 0x24) * 0x154 + *(int *)(param_1 + 0x20)));
  if (uVar9 <= uVar10) {
    return 0;
  }
  *(undefined4 *)(uVar10 + 0x18) = 2;
  *(undefined4 *)(uVar10 + 8) = *(undefined4 *)((int)param_3 + 0x24);
  *(undefined4 *)(uVar10 + 0xc) = *(undefined4 *)(param_1 + 0x7cc);
  *(undefined4 *)(uVar10 + 0x10) = *(undefined4 *)(param_1 + 2000);
  uVar3 = ntohs(*(u_short *)((int)param_3 + 4));
  *(u_short *)(uVar10 + 4) = uVar3;
  uVar5 = ntohl(*(u_long *)((int)param_3 + 0x10));
  *(u_long *)(uVar10 + 0x24) = uVar5;
  uVar5 = ntohl(*(u_long *)((int)param_3 + 0x14));
  *(u_long *)(uVar10 + 0x28) = uVar5;
  uVar5 = ntohl(*(u_long *)((int)param_3 + 0x18));
  *(u_long *)(uVar10 + 0x78) = uVar5;
  uVar5 = ntohl(*(u_long *)((int)param_3 + 0x1c));
  *(u_long *)(uVar10 + 0x70) = uVar5;
  uVar5 = ntohl(*(u_long *)((int)param_3 + 0x20));
  *(u_long *)(uVar10 + 0x74) = uVar5;
  puVar6 = (undefined2 *)(*DAT_00b48c88)(hostlong * 0x38);
  *(undefined2 **)(uVar10 + 0x1c) = puVar6;
  *(u_long *)(uVar10 + 0x20) = hostlong;
  if (puVar6 < puVar6 + hostlong * 0x1c) {
    puVar7 = (undefined4 *)(puVar6 + 0x1a);
    do {
      *puVar6 = 0;
      *(undefined2 *)((int)puVar7 + -0x32) = 0;
      *(undefined2 *)((int)puVar7 + -0xe) = 0;
      puVar1 = puVar7 + -3;
      puVar7[-2] = puVar1;
      *puVar1 = puVar1;
      puVar1 = puVar7 + -1;
      *puVar7 = puVar1;
      *puVar1 = puVar1;
      *(undefined2 *)(puVar7 + -0xc) = 0;
      *(undefined4 *)((int)puVar7 + -0x2e) = 0;
      *(undefined4 *)((int)puVar7 + -0x2a) = 0;
      *(undefined4 *)((int)puVar7 + -0x26) = 0;
      *(undefined4 *)((int)puVar7 + -0x22) = 0;
      *(undefined4 *)((int)puVar7 + -0x1e) = 0;
      *(undefined4 *)((int)puVar7 + -0x1a) = 0;
      *(undefined4 *)((int)puVar7 + -0x16) = 0;
      *(undefined4 *)((int)puVar7 + -0x12) = 0;
      puVar6 = puVar6 + 0x1c;
      puVar7 = puVar7 + 0xe;
    } while (puVar6 < (undefined2 *)(*(int *)(uVar10 + 0x1c) + hostlong * 0x38));
  }
  uVar3 = ntohs(*(u_short *)((int)param_3 + 6));
  if (uVar3 < 0x240) {
    uVar3 = 0x240;
  }
  else if (0x1000 < uVar3) {
    uVar3 = 0x1000;
  }
  *(u_short *)(uVar10 + 0x94) = uVar3;
  uVar4 = *(uint *)(param_1 + 0x10);
  if (uVar4 == 0) {
    if (*(int *)(uVar10 + 0x24) == 0) {
      *(undefined4 *)(uVar10 + 0x98) = 0x8000;
      goto LAB_0042f976;
    }
LAB_0042f961:
    uVar9 = *(uint *)(uVar10 + 0x24);
    if (uVar4 <= *(uint *)(uVar10 + 0x24)) {
LAB_0042f968:
      uVar4 = uVar9;
    }
  }
  else {
    uVar9 = *(uint *)(uVar10 + 0x24);
    if (uVar9 == 0) goto LAB_0042f961;
    if (uVar9 <= uVar4) goto LAB_0042f968;
  }
  *(uint *)(uVar10 + 0x98) = (uVar4 >> 0x10) << 0xc;
LAB_0042f976:
  if (*(uint *)(uVar10 + 0x98) < 0x1000) {
    *(undefined4 *)(uVar10 + 0x98) = 0x1000;
  }
  else if (0x8000 < *(uint *)(uVar10 + 0x98)) {
    *(undefined4 *)(uVar10 + 0x98) = 0x8000;
  }
  if (*(uint *)(param_1 + 0xc) == 0) {
    uVar5 = 0x8000;
  }
  else {
    uVar5 = (*(uint *)(param_1 + 0xc) >> 0x10) << 0xc;
  }
  uVar8 = ntohl(*(u_long *)((int)param_3 + 8));
  if (uVar8 < uVar5) {
    uVar5 = ntohl(*(u_long *)((int)param_3 + 8));
  }
  if (uVar5 < 0x1000) {
    uVar5 = 0x1000;
  }
  else if (0x8000 < uVar5) {
    uVar5 = 0x8000;
  }
  uStack_2c = 0x83;
  uStack_2b = 0xff;
  uStack_28 = htons(*(u_short *)(uVar10 + 6));
  uStack_26 = htons(*(u_short *)(uVar10 + 0x94));
  uStack_24 = htonl(uVar5);
  uStack_20 = htonl(hostlong);
  uStack_1c = htonl(*(u_long *)(param_1 + 0xc));
  uStack_18 = htonl(*(u_long *)(param_1 + 0x10));
  uStack_14 = htonl(*(u_long *)(uVar10 + 0x78));
  uStack_10 = htonl(*(u_long *)(uVar10 + 0x70));
  uStack_c = htonl(*(u_long *)(uVar10 + 0x74));
  puVar2 = (u_short *)((int)param_3 + 0x28);
  uStack_8 = 0;
  param_3 = (undefined4 *)0x0;
  uVar3 = ntohs(*puVar2);
  uVar4 = (uint)uVar3;
  if (uVar3 != 0) {
    _Src = (void *)*param_4;
    param_3 = (undefined4 *)(*DAT_00b48c88)(0x14);
    _Dst = (void *)(*DAT_00b48c88)(uVar4);
    param_3[2] = _Dst;
    if (_Dst == (void *)0x0) {
      (*DAT_00b48c8c)(param_3);
      param_3 = (undefined4 *)0x0;
    }
    else {
      if (_Src != (void *)0x0) {
        memcpy(_Dst,_Src,uVar4);
      }
      *param_3 = 0;
      param_3[1] = 1;
      param_3[3] = uVar4;
      param_3[4] = 0;
    }
  }
  *param_4 = *param_4 + uVar4;
  if (param_3 != (undefined4 *)0x0) {
    uStack_8 = htons(*(u_short *)(param_3 + 3));
  }
  FUN_0043e4f0(uVar10,&uStack_2c,0,0,0);
  *(undefined4 *)(param_1 + 0x1c) = 1;
  if (param_2 == (undefined4 *)0x0) {
    *(uint *)(uVar10 + 0x18) = 4 - (uint)(*(int *)(uVar10 + 0x18) != 1);
    return uVar10;
  }
  param_2[1] = uVar10;
  param_2[4] = param_3;
  *param_2 = 1;
  *(undefined4 *)(uVar10 + 0x18) = 5;
  return uVar10;
}

