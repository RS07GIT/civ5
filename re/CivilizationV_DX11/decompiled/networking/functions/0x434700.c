// rea decompile_all
// name: FUN_00434700
// address: 0x434700
// body: available
// range: 0x434700-0x434a14 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0043480f) */
/* WARNING: Removing unreachable block (ram,0x00434820) */
/* WARNING: Removing unreachable block (ram,0x00434829) */
/* WARNING: Removing unreachable block (ram,0x0043482c) */
/* WARNING: Removing unreachable block (ram,0x0043481c) */
/* WARNING: Removing unreachable block (ram,0x00434839) */
/* WARNING: Removing unreachable block (ram,0x00434846) */
/* WARNING: Removing unreachable block (ram,0x00434851) */
/* WARNING: Removing unreachable block (ram,0x0043484d) */
/* WARNING: Removing unreachable block (ram,0x00434841) */
/* WARNING: Removing unreachable block (ram,0x00434854) */
/* WARNING: Removing unreachable block (ram,0x00434864) */

void FUN_00434700(undefined4 *param_1,int *param_2)

{
  undefined4 *puVar1;
  exception *peVar2;
  int *piVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int in_ECX;
  int *piVar7;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [64];
  
  if (*(char *)((int)param_2 + 0x15) != '\0') {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>
              (local_40,"invalid map/set<T> iterator");
    peVar2 = (exception *)FUN_00406180(local_40);
    if (*(code **)_Raise_handler_exref != (code *)0x0) {
      (**(code **)_Raise_handler_exref)(peVar2);
    }
    (**(code **)(*(int *)peVar2 + 8))();
    std::_Throw(peVar2);
    FUN_004061a0();
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40);
  }
  FUN_004345b0();
  piVar7 = (int *)*param_2;
  if (*(char *)((int)piVar7 + 0x15) == '\0') {
    if (*(char *)(param_2[2] + 0x15) == '\0') {
      piVar7 = (int *)param_2[2];
    }
  }
  else {
    piVar7 = (int *)param_2[2];
  }
  piVar5 = (int *)param_2[1];
  if (*(char *)((int)piVar7 + 0x15) == '\0') {
    piVar7[1] = (int)piVar5;
  }
  if (*(int **)(*(int *)(in_ECX + 4) + 4) == param_2) {
    *(int **)(*(int *)(in_ECX + 4) + 4) = piVar7;
  }
  else if ((int *)*piVar5 == param_2) {
    *piVar5 = (int)piVar7;
  }
  else {
    piVar5[2] = (int)piVar7;
  }
  puVar1 = *(undefined4 **)(in_ECX + 4);
  if ((int *)*puVar1 == param_2) {
    if (*(char *)((int)piVar7 + 0x15) == '\0') {
      piVar3 = (int *)FUN_00434d40(piVar7);
    }
    else {
      piVar3 = piVar5;
    }
    *puVar1 = piVar3;
  }
  iVar6 = *(int *)(in_ECX + 4);
  if (*(int **)(iVar6 + 8) == param_2) {
    if (*(char *)((int)piVar7 + 0x15) == '\0') {
      uVar4 = FUN_00434d20(piVar7);
      *(undefined4 *)(iVar6 + 8) = uVar4;
    }
    else {
      *(int **)(iVar6 + 8) = piVar5;
    }
  }
  if ((char)param_2[5] == '\x01') {
    if (piVar7 != *(int **)(*(int *)(in_ECX + 4) + 4)) {
      do {
        piVar3 = piVar5;
        if ((char)piVar7[5] != '\x01') break;
        piVar5 = (int *)*piVar3;
        if (piVar7 == piVar5) {
          piVar5 = (int *)piVar3[2];
          if ((char)piVar5[5] == '\0') {
            *(undefined1 *)(piVar5 + 5) = 1;
            *(undefined1 *)(piVar3 + 5) = 0;
            FUN_004350b0(piVar3);
            piVar5 = (int *)piVar3[2];
          }
          if (*(char *)((int)piVar5 + 0x15) == '\0') {
            if ((*(char *)(*piVar5 + 0x14) == '\x01') && (*(char *)(piVar5[2] + 0x14) == '\x01'))
            goto LAB_00434934;
            if (*(char *)(piVar5[2] + 0x14) == '\x01') {
              *(undefined1 *)(*piVar5 + 0x14) = 1;
              *(undefined1 *)(piVar5 + 5) = 0;
              FUN_00435100(piVar5);
              piVar5 = (int *)piVar3[2];
            }
            *(char *)(piVar5 + 5) = (char)piVar3[5];
            *(undefined1 *)(piVar3 + 5) = 1;
            *(undefined1 *)(piVar5[2] + 0x14) = 1;
            FUN_004350b0(piVar3);
            break;
          }
        }
        else {
          if ((char)piVar5[5] == '\0') {
            *(undefined1 *)(piVar5 + 5) = 1;
            *(undefined1 *)(piVar3 + 5) = 0;
            FUN_00435100(piVar3);
            piVar5 = (int *)*piVar3;
          }
          if (*(char *)((int)piVar5 + 0x15) == '\0') {
            if ((*(char *)(piVar5[2] + 0x14) != '\x01') || (*(char *)(*piVar5 + 0x14) != '\x01')) {
              if (*(char *)(*piVar5 + 0x14) == '\x01') {
                *(undefined1 *)(piVar5[2] + 0x14) = 1;
                *(undefined1 *)(piVar5 + 5) = 0;
                FUN_004350b0(piVar5);
                piVar5 = (int *)*piVar3;
              }
              *(char *)(piVar5 + 5) = (char)piVar3[5];
              *(undefined1 *)(piVar3 + 5) = 1;
              *(undefined1 *)(*piVar5 + 0x14) = 1;
              FUN_00435100(piVar3);
              break;
            }
LAB_00434934:
            *(undefined1 *)(piVar5 + 5) = 0;
          }
        }
        piVar5 = (int *)piVar3[1];
        piVar7 = piVar3;
      } while (piVar3 != *(int **)(*(int *)(in_ECX + 4) + 4));
    }
    *(undefined1 *)(piVar7 + 5) = 1;
  }
  FUN_00434040();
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
  if (*(int *)(in_ECX + 8) == 0) {
    *param_1 = param_2;
    return;
  }
  *(int *)(in_ECX + 8) = *(int *)(in_ECX + 8) + -1;
  *param_1 = param_2;
  return;
}

