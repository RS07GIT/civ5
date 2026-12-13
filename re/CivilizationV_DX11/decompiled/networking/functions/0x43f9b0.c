// rea decompile_all
// name: FUN_0043f9b0
// address: 0x43f9b0
// body: available
// range: 0x43f9b0-0x43fb4c inclusive
// range: 0x43fb50-0x43fd4a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0043fac9) */
/* WARNING: Removing unreachable block (ram,0x0043fad9) */
/* WARNING: Removing unreachable block (ram,0x0043fae2) */
/* WARNING: Removing unreachable block (ram,0x0043fae5) */
/* WARNING: Removing unreachable block (ram,0x0043fad5) */
/* WARNING: Removing unreachable block (ram,0x0043faf2) */
/* WARNING: Removing unreachable block (ram,0x0043fb02) */
/* WARNING: Removing unreachable block (ram,0x0043fb0d) */
/* WARNING: Removing unreachable block (ram,0x0043fb09) */
/* WARNING: Removing unreachable block (ram,0x0043fafd) */
/* WARNING: Removing unreachable block (ram,0x0043fb10) */
/* WARNING: Removing unreachable block (ram,0x0043fb20) */

void FUN_0043f9b0(undefined4 *param_1,int *param_2)

{
  char cVar1;
  void *_Memory;
  int *piVar2;
  undefined4 *puVar3;
  exception *peVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int *piVar10;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [64];
  
  if (*(char *)((int)param_2 + 0x1d) != '\0') {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>
              (local_40,"invalid map/set<T> iterator");
    peVar4 = (exception *)FUN_00406180(local_40);
    if (*(code **)_Raise_handler_exref != (code *)0x0) {
      (**(code **)_Raise_handler_exref)(peVar4);
    }
    (**(code **)(*(int *)peVar4 + 8))();
    std::_Throw(peVar4);
    FUN_004061a0();
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40);
  }
  FUN_0043ff20();
  piVar10 = (int *)*param_2;
  if (*(char *)((int)piVar10 + 0x1d) == '\0') {
    if (*(char *)(param_2[2] + 0x1d) == '\0') {
      piVar10 = (int *)param_2[2];
    }
  }
  else {
    piVar10 = (int *)param_2[2];
  }
  piVar8 = (int *)param_2[1];
  if (*(char *)((int)piVar10 + 0x1d) == '\0') {
    piVar10[1] = (int)piVar8;
  }
  if ((int *)DAT_060275f4[1] == param_2) {
    DAT_060275f4[1] = piVar10;
  }
  else if ((int *)*piVar8 == param_2) {
    *piVar8 = (int)piVar10;
  }
  else {
    piVar8[2] = (int)piVar10;
  }
  if ((int *)*DAT_060275f4 == param_2) {
    if (*(char *)((int)piVar10 + 0x1d) == '\0') {
      cVar1 = *(char *)(*piVar10 + 0x1d);
      piVar9 = (int *)*piVar10;
      piVar7 = piVar10;
      while (piVar2 = piVar9, cVar1 == '\0') {
        piVar9 = (int *)*piVar2;
        cVar1 = *(char *)((int)piVar9 + 0x1d);
        piVar7 = piVar2;
      }
    }
    else {
      piVar7 = piVar8;
    }
    *DAT_060275f4 = piVar7;
  }
  puVar3 = DAT_060275f4;
  if ((int *)DAT_060275f4[2] == param_2) {
    if (*(char *)((int)piVar10 + 0x1d) == '\0') {
      uVar5 = FUN_004400b0();
      puVar3[2] = uVar5;
    }
    else {
      DAT_060275f4[2] = piVar8;
    }
  }
  if ((char)param_2[7] == '\x01') {
    if (piVar10 != (int *)DAT_060275f4[1]) {
      do {
        piVar9 = piVar8;
        if ((char)piVar10[7] != '\x01') break;
        piVar8 = (int *)*piVar9;
        if (piVar10 == piVar8) {
          piVar8 = (int *)piVar9[2];
          if ((char)piVar8[7] == '\0') {
            *(undefined1 *)(piVar8 + 7) = 1;
            *(undefined1 *)(piVar9 + 7) = 0;
            FUN_0043fd90();
            piVar8 = (int *)piVar9[2];
          }
          if (*(char *)((int)piVar8 + 0x1d) == '\0') {
            if ((*(char *)(*piVar8 + 0x1c) == '\x01') && (*(char *)(piVar8[2] + 0x1c) == '\x01'))
            goto LAB_0043fbf5;
            if (*(char *)(piVar8[2] + 0x1c) == '\x01') {
              *(undefined1 *)(*piVar8 + 0x1c) = 1;
              *(undefined1 *)(piVar8 + 7) = 0;
              FUN_0043fde0();
              piVar8 = (int *)piVar9[2];
            }
            *(char *)(piVar8 + 7) = (char)piVar9[7];
            *(undefined1 *)(piVar9 + 7) = 1;
            *(undefined1 *)(piVar8[2] + 0x1c) = 1;
            FUN_0043fd90();
            break;
          }
        }
        else {
          if ((char)piVar8[7] == '\0') {
            *(undefined1 *)(piVar8 + 7) = 1;
            *(undefined1 *)(piVar9 + 7) = 0;
            FUN_0043fde0();
            piVar8 = (int *)*piVar9;
          }
          if (*(char *)((int)piVar8 + 0x1d) == '\0') {
            if ((*(char *)(piVar8[2] + 0x1c) != '\x01') || (*(char *)(*piVar8 + 0x1c) != '\x01')) {
              if (*(char *)(*piVar8 + 0x1c) == '\x01') {
                *(undefined1 *)(piVar8[2] + 0x1c) = 1;
                *(undefined1 *)(piVar8 + 7) = 0;
                FUN_0043fd90();
                piVar8 = (int *)*piVar9;
              }
              *(char *)(piVar8 + 7) = (char)piVar9[7];
              *(undefined1 *)(piVar9 + 7) = 1;
              *(undefined1 *)(*piVar8 + 0x1c) = 1;
              FUN_0043fde0();
              break;
            }
LAB_0043fbf5:
            *(undefined1 *)(piVar8 + 7) = 0;
          }
        }
        piVar8 = (int *)piVar9[1];
        piVar10 = piVar9;
      } while (piVar9 != (int *)DAT_060275f4[1]);
    }
    *(undefined1 *)(piVar10 + 7) = 1;
  }
  FUN_0043ba00(*(undefined4 *)param_2[5],(undefined4 *)param_2[5]);
  _Memory = (void *)param_2[5];
  iVar6 = GetSmallObjectAllocator(1);
  if (((iVar6 == 0) || (_Memory < *(void **)(iVar6 + 4))) ||
     ((void *)(*(int *)(iVar6 + 0x40) + (int)*(void **)(iVar6 + 4)) <= _Memory)) {
    free(_Memory);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(iVar6 + 0x28));
    LeaveCriticalSection((LPCRITICAL_SECTION)(iVar6 + 0x28));
    FUN_00467610(iVar6);
  }
  param_2[5] = 0;
  param_2[6] = 0;
  iVar6 = GetSmallObjectAllocator(1);
  if (((iVar6 == 0) || (param_2 < *(int **)(iVar6 + 4))) ||
     ((int *)(*(int *)(iVar6 + 0x40) + (int)*(int **)(iVar6 + 4)) <= param_2)) {
    free(param_2);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(iVar6 + 0x28));
    LeaveCriticalSection((LPCRITICAL_SECTION)(iVar6 + 0x28));
    FUN_00467610(iVar6);
  }
  if (DAT_060275f8 == 0) {
    *param_1 = param_2;
    return;
  }
  DAT_060275f8 = DAT_060275f8 + -1;
  *param_1 = param_2;
  return;
}

