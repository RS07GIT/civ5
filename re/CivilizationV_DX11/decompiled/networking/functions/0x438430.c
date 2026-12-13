// rea decompile_all
// name: FUN_00438430
// address: 0x438430
// body: available
// range: 0x438430-0x43893e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00438488) */
/* WARNING: Removing unreachable block (ram,0x00438553) */
/* WARNING: Removing unreachable block (ram,0x00438561) */
/* WARNING: Removing unreachable block (ram,0x004384fd) */
/* WARNING: Removing unreachable block (ram,0x00438500) */
/* WARNING: Removing unreachable block (ram,0x0043850e) */

void FUN_00438430(void)

{
  LPCRITICAL_SECTION p_Var1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 *in_ECX;
  uint uVar7;
  
  *in_ECX = &PTR_FUN_00a193d4;
  piVar5 = *(int **)in_ECX[3];
  if (piVar5 != (int *)in_ECX[3]) {
    do {
      if ((undefined4 *)piVar5[3] != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)piVar5[3])(1);
      }
      piVar5[3] = 0;
      piVar5 = (int *)*piVar5;
    } while (piVar5 != (int *)in_ECX[3]);
  }
  FUN_004391c0(in_ECX + 2);
  if (in_ECX[6] != in_ECX[7]) {
    in_ECX[7] = in_ECX[6];
  }
  FUN_0048a590(in_ECX + 5,in_ECX[6],9);
  in_ECX[9] = 7;
  in_ECX[10] = 8;
  piVar5 = *(int **)in_ECX[0x19];
  if (piVar5 != (int *)in_ECX[0x19]) {
    do {
      if ((undefined4 *)piVar5[3] != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)piVar5[3])(1);
      }
      piVar5[3] = 0;
      piVar5 = (int *)*piVar5;
    } while (piVar5 != (int *)in_ECX[0x19]);
  }
  FUN_004391c0(in_ECX + 0x18);
  if (in_ECX[0x1c] != in_ECX[0x1d]) {
    in_ECX[0x1d] = in_ECX[0x1c];
  }
  FUN_0048a590(in_ECX + 0x1b,in_ECX[0x1c],9);
  in_ECX[0x1f] = 7;
  in_ECX[0x20] = 8;
  FUN_004391c0(in_ECX + 0xd);
  if (in_ECX[0x11] != in_ECX[0x12]) {
    in_ECX[0x12] = in_ECX[0x11];
  }
  FUN_0048a590(in_ECX + 0x10,in_ECX[0x11],9);
  in_ECX[0x14] = 7;
  in_ECX[0x15] = 8;
  pvVar2 = (void *)in_ECX[0x1c];
  if (pvVar2 != (void *)0x0) {
    iVar4 = GetSmallObjectAllocator(1);
    if (((iVar4 == 0) || (pvVar2 < *(void **)(iVar4 + 4))) ||
       ((void *)(*(int *)(iVar4 + 0x40) + (int)*(void **)(iVar4 + 4)) <= pvVar2)) {
      free(pvVar2);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      FUN_00467610(iVar4);
    }
  }
  in_ECX[0x1c] = 0;
  in_ECX[0x1d] = 0;
  in_ECX[0x1e] = 0;
  FUN_004391c0(in_ECX + 0x18);
  pvVar2 = (void *)in_ECX[0x19];
  piVar5 = (int *)GetSmallObjectAllocator(1);
  if (((piVar5 == (int *)0x0) || (pvVar2 < (void *)piVar5[1])) ||
     ((void *)(piVar5[0x10] + piVar5[1]) <= pvVar2)) {
    free(pvVar2);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
    uVar7 = (uint)*(ushort *)
                   (piVar5[2] + ((int)pvVar2 - piVar5[1] >> ((byte)piVar5[0x1c] & 0x1f)) * 2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
    if (uVar7 == 0) {
      uVar7 = 1;
    }
    uVar3 = piVar5[0x24];
    if ((uVar7 & uVar3 - 1) != 0) {
      uVar7 = (~(uVar3 - 1) & uVar7) + uVar3;
    }
    if (uVar7 < 2) {
      uVar7 = 2;
    }
    iVar4 = (uVar7 / uVar3) * 0x40 + -0x40 + *piVar5;
    p_Var1 = (LPCRITICAL_SECTION)(iVar4 + 0x24);
    EnterCriticalSection(p_Var1);
    uVar6 = FUN_00467300();
    *(undefined4 *)(iVar4 + 0x18) = uVar6;
    FUN_00467370();
    LeaveCriticalSection(p_Var1);
  }
  in_ECX[0x19] = 0;
  pvVar2 = (void *)in_ECX[0x11];
  if (pvVar2 != (void *)0x0) {
    iVar4 = GetSmallObjectAllocator(1);
    if (((iVar4 == 0) || (pvVar2 < *(void **)(iVar4 + 4))) ||
       ((void *)(*(int *)(iVar4 + 0x40) + (int)*(void **)(iVar4 + 4)) <= pvVar2)) {
      free(pvVar2);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      FUN_00467610(iVar4);
    }
  }
  in_ECX[0x11] = 0;
  in_ECX[0x12] = 0;
  in_ECX[0x13] = 0;
  FUN_004391c0(in_ECX + 0xd);
  pvVar2 = (void *)in_ECX[0xe];
  piVar5 = (int *)GetSmallObjectAllocator(1);
  if (((piVar5 == (int *)0x0) || (pvVar2 < (void *)piVar5[1])) ||
     ((void *)(piVar5[0x10] + piVar5[1]) <= pvVar2)) {
    free(pvVar2);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
    uVar7 = (uint)*(ushort *)
                   (piVar5[2] + ((int)pvVar2 - piVar5[1] >> ((byte)piVar5[0x1c] & 0x1f)) * 2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
    if (uVar7 == 0) {
      uVar7 = 1;
    }
    uVar3 = piVar5[0x24];
    if ((uVar7 & uVar3 - 1) != 0) {
      uVar7 = (~(uVar3 - 1) & uVar7) + uVar3;
    }
    if (uVar7 < 2) {
      uVar7 = 2;
    }
    iVar4 = (uVar7 / uVar3) * 0x40 + -0x40 + *piVar5;
    p_Var1 = (LPCRITICAL_SECTION)(iVar4 + 0x24);
    EnterCriticalSection(p_Var1);
    uVar6 = FUN_00467300();
    *(undefined4 *)(iVar4 + 0x18) = uVar6;
    FUN_00467370();
    LeaveCriticalSection(p_Var1);
  }
  in_ECX[0xe] = 0;
  pvVar2 = (void *)in_ECX[6];
  if (pvVar2 != (void *)0x0) {
    iVar4 = GetSmallObjectAllocator(1);
    if (((iVar4 == 0) || (pvVar2 < *(void **)(iVar4 + 4))) ||
       ((void *)(*(int *)(iVar4 + 0x40) + (int)*(void **)(iVar4 + 4)) <= pvVar2)) {
      free(pvVar2);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
      FUN_00467610(iVar4);
    }
  }
  in_ECX[6] = 0;
  in_ECX[7] = 0;
  in_ECX[8] = 0;
  FUN_004391c0(in_ECX + 2);
  pvVar2 = (void *)in_ECX[3];
  piVar5 = (int *)GetSmallObjectAllocator(1);
  if (((piVar5 == (int *)0x0) || (pvVar2 < (void *)piVar5[1])) ||
     ((void *)(piVar5[0x10] + piVar5[1]) <= pvVar2)) {
    free(pvVar2);
    in_ECX[3] = 0;
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
  uVar7 = (uint)*(ushort *)
                 (piVar5[2] + ((int)pvVar2 - piVar5[1] >> ((byte)piVar5[0x1c] & 0x1f)) * 2);
  LeaveCriticalSection((LPCRITICAL_SECTION)(piVar5 + 10));
  if (uVar7 == 0) {
    uVar7 = 1;
  }
  uVar3 = piVar5[0x24];
  if ((uVar7 & uVar3 - 1) != 0) {
    uVar7 = (~(uVar3 - 1) & uVar7) + uVar3;
  }
  if (uVar7 < 2) {
    uVar7 = 2;
  }
  iVar4 = (uVar7 / uVar3) * 0x40 + -0x40 + *piVar5;
  p_Var1 = (LPCRITICAL_SECTION)(iVar4 + 0x24);
  EnterCriticalSection(p_Var1);
  uVar6 = FUN_00467300();
  *(undefined4 *)(iVar4 + 0x18) = uVar6;
  FUN_00467370();
  LeaveCriticalSection(p_Var1);
  in_ECX[3] = 0;
  return;
}

