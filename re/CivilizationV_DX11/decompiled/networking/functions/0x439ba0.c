// rea decompile_all
// name: FUN_00439ba0
// address: 0x439ba0
// body: available
// range: 0x439ba0-0x43a3be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00439ca7) */
/* WARNING: Removing unreachable block (ram,0x00439c54) */
/* WARNING: Removing unreachable block (ram,0x00439cf5) */

void FUN_00439ba0(void)

{
  LPCRITICAL_SECTION p_Var1;
  int *piVar2;
  void *pvVar3;
  uint uVar4;
  char cVar5;
  int *piVar6;
  undefined4 uVar7;
  int iVar8;
  int in_ECX;
  uint uVar9;
  undefined4 *puVar10;
  
  piVar6 = (int *)**(int **)(in_ECX + 8);
  if (piVar6 != *(int **)(in_ECX + 8)) {
    do {
      if ((undefined4 *)piVar6[3] != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)piVar6[3])(1);
      }
      piVar6[3] = 0;
      piVar6 = (int *)*piVar6;
    } while (piVar6 != (int *)*(int *)(in_ECX + 8));
  }
  piVar6 = (int *)**(int **)(in_ECX + 0x34);
  if (piVar6 != *(int **)(in_ECX + 0x34)) {
    do {
      piVar2 = (int *)piVar6[3];
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 0xc))();
        (**(code **)*piVar2)(1);
      }
      piVar6 = (int *)*piVar6;
    } while (piVar6 != (int *)*(int *)(in_ECX + 0x34));
  }
  piVar6 = (int *)**(int **)(in_ECX + 0x60);
  if (piVar6 != *(int **)(in_ECX + 0x60)) {
    do {
      piVar2 = (int *)piVar6[3];
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 0x10))();
        (**(code **)*piVar2)(1);
      }
      piVar6 = (int *)*piVar6;
    } while (piVar6 != (int *)*(int *)(in_ECX + 0x60));
  }
  FUN_004391c0(in_ECX + 4);
  if (*(int *)(in_ECX + 0x14) != *(int *)(in_ECX + 0x18)) {
    *(int *)(in_ECX + 0x18) = *(int *)(in_ECX + 0x14);
  }
  FUN_0048a590(in_ECX + 0x10,*(undefined4 *)(in_ECX + 0x14),9);
  *(undefined4 *)(in_ECX + 0x20) = 7;
  *(undefined4 *)(in_ECX + 0x24) = 8;
  FUN_004391c0(in_ECX + 0x30);
  if (*(int *)(in_ECX + 0x40) != *(int *)(in_ECX + 0x44)) {
    *(int *)(in_ECX + 0x44) = *(int *)(in_ECX + 0x40);
  }
  FUN_0048a590(in_ECX + 0x3c,*(undefined4 *)(in_ECX + 0x40),9);
  *(undefined4 *)(in_ECX + 0x4c) = 7;
  *(undefined4 *)(in_ECX + 0x50) = 8;
  FUN_004391c0(in_ECX + 0x5c);
  if (*(int *)(in_ECX + 0x6c) != *(int *)(in_ECX + 0x70)) {
    *(int *)(in_ECX + 0x70) = *(int *)(in_ECX + 0x6c);
  }
  FUN_0048a590(in_ECX + 0x68,*(undefined4 *)(in_ECX + 0x6c),9);
  *(undefined4 *)(in_ECX + 0x78) = 7;
  *(undefined4 *)(in_ECX + 0x7c) = 8;
  if (DAT_060273e4 != (undefined4 *)0x0) {
    (**(code **)*DAT_060273e4)(1);
    DAT_060273e4 = (undefined4 *)0x0;
  }
  timeEndPeriod(1);
  WSACleanup();
  pvVar3 = *(void **)(in_ECX + 0x84);
  piVar6 = (int *)GetSmallObjectAllocator(1);
  if (((piVar6 == (int *)0x0) || (pvVar3 < (void *)piVar6[1])) ||
     ((void *)(piVar6[0x10] + piVar6[1]) <= pvVar3)) {
    free(pvVar3);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
    uVar9 = (uint)*(ushort *)
                   (piVar6[2] + ((int)pvVar3 - piVar6[1] >> ((byte)piVar6[0x1c] & 0x1f)) * 2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
    if (uVar9 == 0) {
      uVar9 = 1;
    }
    uVar4 = piVar6[0x24];
    if ((uVar9 & uVar4 - 1) != 0) {
      uVar9 = (~(uVar4 - 1) & uVar9) + uVar4;
    }
    if (uVar9 < 2) {
      uVar9 = 2;
    }
    iVar8 = (uVar9 / uVar4) * 0x40 + -0x40 + *piVar6;
    p_Var1 = (LPCRITICAL_SECTION)(iVar8 + 0x24);
    EnterCriticalSection(p_Var1);
    uVar7 = FUN_00467300();
    *(undefined4 *)(iVar8 + 0x18) = uVar7;
    FUN_00467370();
    LeaveCriticalSection(p_Var1);
  }
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0xbc) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0xbc) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0xbc) = &DAT_060274c8;
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0xb8) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0xb8) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0xb8) = &DAT_060274c8;
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0xa0) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0xa0) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0xa0) = &DAT_060274c8;
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0x9c) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0x9c) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0x9c) = &DAT_060274c8;
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0x98) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0x98) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0x98) = &DAT_060274c8;
  puVar10 = (undefined4 *)(*(int *)(in_ECX + 0x94) + -0xc);
  if (((puVar10 != (undefined4 *)0x0) && (puVar10 != &DAT_060274bc)) &&
     (*(short *)(*(int *)(in_ECX + 0x94) + -2) == 0)) {
    iVar8 = GetSmallObjectAllocator(1);
    if (((iVar8 == 0) || (puVar10 < *(undefined4 **)(iVar8 + 4))) ||
       ((undefined4 *)(*(int *)(iVar8 + 0x40) + (int)*(undefined4 **)(iVar8 + 4)) <= puVar10)) {
      free(puVar10);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      LeaveCriticalSection((LPCRITICAL_SECTION)(iVar8 + 0x28));
      FUN_00467610(iVar8);
    }
  }
  *(undefined1 **)(in_ECX + 0x94) = &DAT_060274c8;
  FUN_0043b090();
  pvVar3 = *(void **)(in_ECX + 0x6c);
  if (pvVar3 != (void *)0x0) {
    piVar6 = (int *)GetSmallObjectAllocator(1);
    if (((piVar6 == (int *)0x0) || (pvVar3 < (void *)piVar6[1])) ||
       ((void *)(piVar6[0x10] + piVar6[1]) <= pvVar3)) {
      free(pvVar3);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
      uVar9 = (uint)*(ushort *)
                     (piVar6[2] + ((int)pvVar3 - piVar6[1] >> ((byte)piVar6[0x1c] & 0x1f)) * 2);
      LeaveCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
      if (uVar9 == 0) {
        uVar9 = 1;
      }
      uVar4 = piVar6[0x24];
      if ((uVar4 - 1 & uVar9) != 0) {
        uVar9 = (~(uVar4 - 1) & uVar9) + uVar4;
      }
      if (uVar9 < 2) {
        uVar9 = 2;
      }
      iVar8 = (uVar9 / uVar4) * 0x40 + -0x40 + *piVar6;
      p_Var1 = (LPCRITICAL_SECTION)(iVar8 + 0x24);
      EnterCriticalSection(p_Var1);
      uVar7 = FUN_00467300();
      *(undefined4 *)(iVar8 + 0x18) = uVar7;
      FUN_00467370();
      LeaveCriticalSection(p_Var1);
    }
  }
  *(undefined4 *)(in_ECX + 0x6c) = 0;
  *(undefined4 *)(in_ECX + 0x70) = 0;
  *(undefined4 *)(in_ECX + 0x74) = 0;
  FUN_004391c0(in_ECX + 0x5c);
  pvVar3 = *(void **)(in_ECX + 0x60);
  piVar6 = (int *)GetSmallObjectAllocator(1);
  if (((piVar6 == (int *)0x0) || (pvVar3 < (void *)piVar6[1])) ||
     ((void *)(piVar6[0x10] + piVar6[1]) <= pvVar3)) {
    free(pvVar3);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
    uVar9 = (uint)*(ushort *)
                   (piVar6[2] + ((int)pvVar3 - piVar6[1] >> ((byte)piVar6[0x1c] & 0x1f)) * 2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
    if (uVar9 == 0) {
      uVar9 = 1;
    }
    uVar4 = piVar6[0x24];
    if ((uVar4 - 1 & uVar9) != 0) {
      uVar9 = (~(uVar4 - 1) & uVar9) + uVar4;
    }
    if (uVar9 < 2) {
      uVar9 = 2;
    }
    iVar8 = (uVar9 / uVar4) * 0x40 + -0x40 + *piVar6;
    p_Var1 = (LPCRITICAL_SECTION)(iVar8 + 0x24);
    EnterCriticalSection(p_Var1);
    uVar7 = FUN_00467300();
    *(undefined4 *)(iVar8 + 0x18) = uVar7;
    FUN_00467370();
    LeaveCriticalSection(p_Var1);
  }
  *(undefined4 *)(in_ECX + 0x60) = 0;
  pvVar3 = *(void **)(in_ECX + 0x40);
  if (pvVar3 != (void *)0x0) {
    piVar6 = (int *)GetSmallObjectAllocator(1);
    if (((piVar6 == (int *)0x0) || (pvVar3 < (void *)piVar6[1])) ||
       ((void *)(piVar6[0x10] + piVar6[1]) <= pvVar3)) {
      free(pvVar3);
    }
    else {
      EnterCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
      uVar9 = (uint)*(ushort *)
                     (piVar6[2] + ((int)pvVar3 - piVar6[1] >> ((byte)piVar6[0x1c] & 0x1f)) * 2);
      LeaveCriticalSection((LPCRITICAL_SECTION)(piVar6 + 10));
      if (uVar9 == 0) {
        uVar9 = 1;
      }
      uVar4 = piVar6[0x24];
      if ((uVar4 - 1 & uVar9) != 0) {
        uVar9 = (~(uVar4 - 1) & uVar9) + uVar4;
      }
      if (uVar9 < 2) {
        uVar9 = 2;
      }
      iVar8 = (uVar9 / uVar4) * 0x40 + -0x40 + *piVar6;
      p_Var1 = (LPCRITICAL_SECTION)(iVar8 + 0x24);
      EnterCriticalSection(p_Var1);
      uVar7 = FUN_00467300();
      *(undefined4 *)(iVar8 + 0x18) = uVar7;
      FUN_00467370();
      LeaveCriticalSection(p_Var1);
    }
  }
  *(undefined4 *)(in_ECX + 0x40) = 0;
  *(undefined4 *)(in_ECX + 0x44) = 0;
  *(undefined4 *)(in_ECX + 0x48) = 0;
  FUN_004391c0(in_ECX + 0x30);
  pvVar3 = *(void **)(in_ECX + 0x34);
  cVar5 = FSBADeallocate(pvVar3);
  if (cVar5 == '\0') {
    free(pvVar3);
  }
  *(undefined4 *)(in_ECX + 0x34) = 0;
  FUN_0043a8c0();
  return;
}

