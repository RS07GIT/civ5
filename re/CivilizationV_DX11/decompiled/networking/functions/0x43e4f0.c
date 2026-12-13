// rea decompile_all
// name: FUN_0043e4f0
// address: 0x43e4f0
// body: available
// range: 0x43e4f0-0x43e60e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0043e4f0(int param_1,byte *param_2,int *param_3,int param_4,ushort param_5)

{
  short *psVar1;
  short sVar2;
  u_short uVar3;
  int *piVar4;
  int iVar5;
  byte *pbVar6;
  int *piVar7;
  
  psVar1 = (short *)(*(int *)(param_1 + 0x1c) + (uint)param_2[1] * 0x38);
  *(int *)(param_1 + 0x38) =
       *(int *)(param_1 + 0x38) + *(int *)(&DAT_00b41fc8 + (*param_2 & 0xf) * 4) + (uint)param_5;
  piVar4 = (int *)(*DAT_00b48c88)(0x50);
  if (param_2[1] == 0xff) {
    *(short *)(param_1 + 0xa0) = *(short *)(param_1 + 0xa0) + 1;
    *(undefined2 *)(piVar4 + 2) = *(undefined2 *)(param_1 + 0xa0);
    sVar2 = 0;
  }
  else {
    if ((char)*param_2 < '\0') {
      *psVar1 = *psVar1 + 1;
      psVar1[1] = 0;
      *(short *)(piVar4 + 2) = *psVar1;
      *(undefined2 *)((int)piVar4 + 10) = 0;
      goto LAB_0043e599;
    }
    if ((*param_2 & 0x40) != 0) {
      *(short *)(param_1 + 0xce) = *(short *)(param_1 + 0xce) + 1;
      *(undefined2 *)(piVar4 + 2) = 0;
      *(undefined2 *)((int)piVar4 + 10) = 0;
      goto LAB_0043e599;
    }
    psVar1[1] = psVar1[1] + 1;
    *(short *)(piVar4 + 2) = *psVar1;
    sVar2 = psVar1[1];
  }
  *(short *)((int)piVar4 + 10) = sVar2;
LAB_0043e599:
  *(undefined2 *)((int)piVar4 + 0x1e) = 0;
  piVar4[6] = param_4;
  uVar3 = *(u_short *)(piVar4 + 2);
  piVar4[0x13] = (int)param_3;
  piVar4[3] = 0;
  piVar4[4] = 0;
  piVar4[5] = 0;
  *(ushort *)(piVar4 + 7) = param_5;
  pbVar6 = param_2;
  piVar7 = piVar4 + 8;
  for (iVar5 = 0xb; iVar5 != 0; iVar5 = iVar5 + -1) {
    *piVar7 = *(int *)pbVar6;
    pbVar6 = pbVar6 + 4;
    piVar7 = piVar7 + 1;
  }
  uVar3 = htons(uVar3);
  *(u_short *)((int)piVar4 + 0x22) = uVar3;
  if (param_3 != (int *)0x0) {
    *param_3 = *param_3 + 1;
  }
  iVar5 = param_1 + 0xbc;
  if ((*param_2 & 0x80) == 0) {
    iVar5 = param_1 + 0xc4;
  }
  piVar7 = *(int **)(iVar5 + 4);
  *piVar4 = iVar5;
  piVar4[1] = (int)piVar7;
  *piVar7 = (int)piVar4;
  *(int **)(iVar5 + 4) = piVar4;
  return piVar4;
}

