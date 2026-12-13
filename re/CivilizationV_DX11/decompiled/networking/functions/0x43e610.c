// rea decompile_all
// name: FUN_0043e610
// address: 0x43e610
// body: available
// range: 0x43e610-0x43e81e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0043e610(int *param_1,int param_2)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  size_t _Size;
  u_short uVar3;
  byte *in_EAX;
  int *piVar4;
  void *_Dst;
  ushort uVar5;
  int in_ECX;
  int iVar6;
  ushort uVar7;
  int *piVar8;
  ushort uVar9;
  int *piVar10;
  
  uVar9 = 0;
  iVar6 = *(int *)(in_ECX + 0x1c) + (uint)in_EAX[1] * 0x38;
  uVar3 = 0;
  if (*(int *)(in_ECX + 0x18) == 6) goto switchD_0043e68a_default;
  if ((*in_EAX & 0xf) != 9) {
    uVar9 = *(ushort *)(in_EAX + 2);
    uVar5 = uVar9 >> 0xc;
    uVar7 = *(ushort *)(iVar6 + 0x26) >> 0xc;
    if (uVar9 < *(ushort *)(iVar6 + 0x26)) {
      uVar5 = uVar5 + 0x10;
    }
    if ((uVar5 < uVar7) || ((ushort)(uVar7 + 7) <= uVar5)) goto switchD_0043e68a_default;
  }
  switch(*in_EAX & 0xf) {
  case 6:
  case 8:
    uVar5 = *(ushort *)(iVar6 + 0x26);
    if (uVar9 != uVar5) {
      for (piVar8 = *(int **)(iVar6 + 0x2c); piVar8 != (int *)(iVar6 + 0x28);
          piVar8 = (int *)piVar8[1]) {
        uVar7 = *(ushort *)(piVar8 + 2);
        if (uVar9 < uVar5) {
          if (uVar5 <= uVar7) break;
LAB_0043e6c8:
          if (uVar7 <= uVar9) {
            if (uVar9 <= *(ushort *)(piVar8 + 2)) goto switchD_0043e68a_default;
            break;
          }
        }
        else if (uVar5 <= uVar7) goto LAB_0043e6c8;
      }
      break;
    }
  default:
switchD_0043e68a_default:
    if ((param_1 != (int *)0x0) && (*param_1 == 0)) {
      if ((code *)param_1[4] != (code *)0x0) {
        (*(code *)param_1[4])(param_1);
      }
      if (((*(byte *)(param_1 + 1) & 4) == 0) && (param_1[2] != 0)) {
        (*DAT_00b48c8c)(param_1[2]);
      }
      (*DAT_00b48c8c)(param_1);
    }
    return (int *)0x0;
  case 7:
    uVar3 = ntohs(*(u_short *)(in_EAX + 4));
    for (piVar8 = *(int **)(iVar6 + 0x34); piVar8 != (int *)(iVar6 + 0x30);
        piVar8 = (int *)piVar8[1]) {
      if ((*(byte *)(piVar8 + 3) & 0xf) == 7) {
        uVar5 = *(ushort *)(iVar6 + 0x26);
        uVar7 = *(ushort *)(piVar8 + 2);
        if (uVar9 < uVar5) {
          if (uVar5 <= uVar7) break;
        }
        else if (uVar7 < uVar5) goto LAB_0043e77f;
        if (uVar7 < uVar9) break;
        if ((uVar7 <= uVar9) && (*(ushort *)((int)piVar8 + 10) <= uVar3)) {
          if (uVar3 <= *(ushort *)((int)piVar8 + 10)) goto switchD_0043e68a_default;
          break;
        }
      }
LAB_0043e77f:
    }
    break;
  case 9:
    piVar8 = (int *)(iVar6 + 0x30);
  }
  piVar4 = (int *)(*DAT_00b48c88)(0x48);
  uVar1 = *(undefined2 *)(in_EAX + 2);
  *(u_short *)((int)piVar4 + 10) = uVar3;
  *(undefined2 *)(piVar4 + 2) = uVar1;
  piVar10 = piVar4 + 3;
  for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
    *piVar10 = *(int *)in_EAX;
    in_EAX = in_EAX + 4;
    piVar10 = piVar10 + 1;
  }
  piVar4[0xe] = param_2;
  piVar4[0xf] = param_2;
  piVar4[0x11] = (int)param_1;
  piVar4[0x10] = 0;
  if (param_2 != 0) {
    _Size = (param_2 + 0x1fU >> 5) * 4;
    _Dst = (void *)(*DAT_00b48c88)(_Size);
    piVar4[0x10] = (int)_Dst;
    memset(_Dst,0,_Size);
  }
  if (param_1 != (int *)0x0) {
    *param_1 = *param_1 + 1;
  }
  iVar6 = *piVar8;
  puVar2 = *(undefined4 **)(iVar6 + 4);
  *piVar4 = iVar6;
  piVar4[1] = (int)puVar2;
  *puVar2 = piVar4;
  *(int **)(iVar6 + 4) = piVar4;
  return piVar4;
}

