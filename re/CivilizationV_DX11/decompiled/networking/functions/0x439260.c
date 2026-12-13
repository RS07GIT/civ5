// rea decompile_all
// name: FUN_00439260
// address: 0x439260
// body: available
// range: 0x439260-0x43943c inclusive
// range: 0x439440-0x439471 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004393fa) */
/* WARNING: Removing unreachable block (ram,0x00439400) */

void FUN_00439260(int *param_1,uint *param_2,int *param_3)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int in_ECX;
  uint uVar4;
  int *piVar5;
  ldiv_t lVar6;
  uint local_10 [3];
  
  lVar6 = ldiv((*param_2 ^ 0xdeadbeef) & 0x7fffffff,0x1f31d);
  uVar4 = lVar6.rem * 0x41a7 + lVar6.quot * -0xb14;
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 + 0x7fffffff;
  }
  uVar4 = *(uint *)(in_ECX + 0x20) & uVar4;
  if (*(uint *)(in_ECX + 0x24) <= uVar4) {
    uVar4 = uVar4 + (-1 - (*(uint *)(in_ECX + 0x20) >> 1));
  }
  iVar3 = uVar4 * 4;
  piVar5 = *(int **)(*(int *)(in_ECX + 0x14) + 4 + iVar3);
  local_10[0] = uVar4;
  if (piVar5 != *(int **)(*(int *)(in_ECX + 0x14) + iVar3)) {
    do {
      piVar5 = (int *)piVar5[1];
      if ((uint)piVar5[2] <= *param_2) {
        if (*param_2 <= (uint)piVar5[2]) {
          if (param_3 != *(int **)(in_ECX + 8)) {
            FUN_0042d810(local_10,param_3);
          }
          *param_1 = (int)piVar5;
          *(undefined1 *)(param_1 + 1) = 0;
          return;
        }
        piVar5 = (int *)*piVar5;
        break;
      }
    } while (piVar5 != *(int **)(iVar3 + *(int *)(in_ECX + 0x14)));
  }
  if (param_3 == *(int **)(in_ECX + 8)) {
    FUN_0043ac80(in_ECX + 4,piVar5,param_2);
    param_3 = (int *)piVar5[1];
  }
  else if (param_3 != *(int **)(in_ECX + 8)) {
    if ((piVar5 != param_3) && (piVar5 != (int *)*param_3)) {
      FUN_00432820(piVar5,param_3,(int *)*param_3);
      uVar4 = local_10[0];
    }
  }
  if (piVar5 == *(int **)(iVar3 + *(int *)(in_ECX + 0x14))) {
    do {
      *(int **)(iVar3 + *(int *)(in_ECX + 0x14)) = param_3;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      iVar3 = uVar4 * 4;
    } while (piVar5 == *(int **)(iVar3 + *(int *)(in_ECX + 0x14)));
  }
  fVar1 = (float)*(int *)(in_ECX + 0xc);
  uVar4 = *(uint *)(in_ECX + 0x24);
  if (*(int *)(in_ECX + 0xc) < 0) {
    fVar1 = fVar1 + 4.2949673e+09;
  }
  fVar2 = (float)(int)uVar4;
  if ((int)uVar4 < 0) {
    fVar2 = fVar2 + 4.2949673e+09;
  }
  if (*(float *)(in_ECX + 0x28) < fVar1 / fVar2) {
    iVar3 = 0;
    do {
      if (0x1ffffffe < uVar4) break;
      iVar3 = iVar3 + 1;
      uVar4 = uVar4 * 2;
    } while (iVar3 < 3);
    local_10[0] = *(uint *)(in_ECX + 8);
    if (*(int *)(in_ECX + 0x14) != *(int *)(in_ECX + 0x18)) {
      *(int *)(in_ECX + 0x18) = *(int *)(in_ECX + 0x14);
    }
    FUN_0048a590(in_ECX + 0x10,*(undefined4 *)(in_ECX + 0x14),uVar4 + 1);
    *(uint *)(in_ECX + 0x20) = uVar4 - 1;
    *(uint *)(in_ECX + 0x24) = uVar4;
    iVar3 = **(int **)(in_ECX + 8);
    if (iVar3 != **(int **)(in_ECX + 0x14)) {
      do {
        FUN_00439260(local_10,iVar3 + 8,iVar3);
        iVar3 = **(int **)(in_ECX + 8);
      } while (iVar3 != **(int **)(in_ECX + 0x14));
    }
  }
  *param_1 = (int)param_3;
  *(undefined1 *)(param_1 + 1) = 1;
  return;
}

