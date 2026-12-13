// rea decompile_all
// name: FUN_0043b460
// address: 0x43b460
// body: available
// range: 0x43b460-0x43b76f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0043b575) */
/* WARNING: Removing unreachable block (ram,0x0043b585) */
/* WARNING: Removing unreachable block (ram,0x0043b58e) */
/* WARNING: Removing unreachable block (ram,0x0043b591) */
/* WARNING: Removing unreachable block (ram,0x0043b581) */
/* WARNING: Removing unreachable block (ram,0x0043b59e) */
/* WARNING: Removing unreachable block (ram,0x0043b5af) */
/* WARNING: Removing unreachable block (ram,0x0043b5ba) */
/* WARNING: Removing unreachable block (ram,0x0043b5b6) */
/* WARNING: Removing unreachable block (ram,0x0043b5aa) */
/* WARNING: Removing unreachable block (ram,0x0043b5bd) */
/* WARNING: Removing unreachable block (ram,0x0043b5d1) */

void FUN_0043b460(int param_1,undefined4 *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  exception *peVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [64];
  
  if (*(char *)((int)param_3 + 0x15) != '\0') {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>
              (local_40,"invalid map/set<T> iterator");
    peVar3 = (exception *)FUN_00406180(local_40);
    if (*(code **)_Raise_handler_exref != (code *)0x0) {
      (**(code **)_Raise_handler_exref)(peVar3);
    }
    (**(code **)(*(int *)peVar3 + 8))();
    std::_Throw(peVar3);
    FUN_004061a0();
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40);
  }
  FUN_0043f960();
  piVar9 = (int *)*param_3;
  if (*(char *)((int)piVar9 + 0x15) == '\0') {
    if (*(char *)(param_3[2] + 0x15) == '\0') {
      piVar9 = (int *)param_3[2];
    }
  }
  else {
    piVar9 = (int *)param_3[2];
  }
  piVar7 = (int *)param_3[1];
  if (*(char *)((int)piVar9 + 0x15) == '\0') {
    piVar9[1] = (int)piVar7;
  }
  if (*(int **)(*(int *)(param_1 + 4) + 4) == param_3) {
    *(int **)(*(int *)(param_1 + 4) + 4) = piVar9;
  }
  else if ((int *)*piVar7 == param_3) {
    *piVar7 = (int)piVar9;
  }
  else {
    piVar7[2] = (int)piVar9;
  }
  if ((int *)**(undefined4 **)(param_1 + 4) == param_3) {
    if (*(char *)((int)piVar9 + 0x15) == '\0') {
      cVar1 = *(char *)(*piVar9 + 0x15);
      piVar8 = (int *)*piVar9;
      piVar6 = piVar9;
      while (piVar2 = piVar8, cVar1 == '\0') {
        piVar8 = (int *)*piVar2;
        cVar1 = *(char *)((int)piVar8 + 0x15);
        piVar6 = piVar2;
      }
    }
    else {
      piVar6 = piVar7;
    }
    **(undefined4 **)(param_1 + 4) = piVar6;
  }
  iVar5 = *(int *)(param_1 + 4);
  if (*(int **)(iVar5 + 8) == param_3) {
    if (*(char *)((int)piVar9 + 0x15) == '\0') {
      uVar4 = FUN_0044b5d0();
      *(undefined4 *)(iVar5 + 8) = uVar4;
    }
    else {
      *(int **)(iVar5 + 8) = piVar7;
    }
  }
  if ((char)param_3[5] == '\x01') {
    if (piVar9 != *(int **)(*(int *)(param_1 + 4) + 4)) {
      do {
        piVar8 = piVar7;
        if ((char)piVar9[5] != '\x01') break;
        piVar7 = (int *)*piVar8;
        if (piVar9 == piVar7) {
          piVar7 = (int *)piVar8[2];
          if ((char)piVar7[5] == '\0') {
            *(undefined1 *)(piVar7 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_0043b8f0(param_1);
            piVar7 = (int *)piVar8[2];
          }
          if (*(char *)((int)piVar7 + 0x15) == '\0') {
            if ((*(char *)(*piVar7 + 0x14) == '\x01') && (*(char *)(piVar7[2] + 0x14) == '\x01'))
            goto LAB_0043b695;
            if (*(char *)(piVar7[2] + 0x14) == '\x01') {
              *(undefined1 *)(*piVar7 + 0x14) = 1;
              *(undefined1 *)(piVar7 + 5) = 0;
              FUN_00482460(param_1);
              piVar7 = (int *)piVar8[2];
            }
            *(char *)(piVar7 + 5) = (char)piVar8[5];
            *(undefined1 *)(piVar8 + 5) = 1;
            *(undefined1 *)(piVar7[2] + 0x14) = 1;
            FUN_0043b8f0(param_1);
            break;
          }
        }
        else {
          if ((char)piVar7[5] == '\0') {
            *(undefined1 *)(piVar7 + 5) = 1;
            *(undefined1 *)(piVar8 + 5) = 0;
            FUN_00482460(param_1);
            piVar7 = (int *)*piVar8;
          }
          if (*(char *)((int)piVar7 + 0x15) == '\0') {
            if ((*(char *)(piVar7[2] + 0x14) != '\x01') || (*(char *)(*piVar7 + 0x14) != '\x01')) {
              if (*(char *)(*piVar7 + 0x14) == '\x01') {
                *(undefined1 *)(piVar7[2] + 0x14) = 1;
                *(undefined1 *)(piVar7 + 5) = 0;
                FUN_0043b8f0(param_1);
                piVar7 = (int *)*piVar8;
              }
              *(char *)(piVar7 + 5) = (char)piVar8[5];
              *(undefined1 *)(piVar8 + 5) = 1;
              *(undefined1 *)(*piVar7 + 0x14) = 1;
              FUN_00482460(param_1);
              break;
            }
LAB_0043b695:
            *(undefined1 *)(piVar7 + 5) = 0;
          }
        }
        piVar7 = (int *)piVar8[1];
        piVar9 = piVar8;
      } while (piVar8 != *(int **)(*(int *)(param_1 + 4) + 4));
    }
    *(undefined1 *)(piVar9 + 5) = 1;
  }
  iVar5 = GetSmallObjectAllocator(1);
  if (((iVar5 == 0) || (param_3 < *(int **)(iVar5 + 4))) ||
     ((int *)(*(int *)(iVar5 + 0x40) + (int)*(int **)(iVar5 + 4)) <= param_3)) {
    free(param_3);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(iVar5 + 0x28));
    LeaveCriticalSection((LPCRITICAL_SECTION)(iVar5 + 0x28));
    FUN_00467610(iVar5);
  }
  if (*(int *)(param_1 + 8) == 0) {
    *param_2 = param_3;
    return;
  }
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
  *param_2 = param_3;
  return;
}

