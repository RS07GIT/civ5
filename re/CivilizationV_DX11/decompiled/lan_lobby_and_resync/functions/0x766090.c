// rea decompile_all
// name: FUN_00766090
// address: 0x766090
// body: available
// range: 0x766090-0x766249 inclusive
// range: 0x766250-0x7663ad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x007661d0) */
/* WARNING: Removing unreachable block (ram,0x007661e1) */
/* WARNING: Removing unreachable block (ram,0x007661ea) */
/* WARNING: Removing unreachable block (ram,0x007661ed) */
/* WARNING: Removing unreachable block (ram,0x007661dd) */
/* WARNING: Removing unreachable block (ram,0x007661fa) */
/* WARNING: Removing unreachable block (ram,0x00766207) */
/* WARNING: Removing unreachable block (ram,0x00766212) */
/* WARNING: Removing unreachable block (ram,0x0076620e) */
/* WARNING: Removing unreachable block (ram,0x00766202) */
/* WARNING: Removing unreachable block (ram,0x00766215) */
/* WARNING: Removing unreachable block (ram,0x00766225) */

void FUN_00766090(undefined4 *param_1,int *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int in_ECX;
  int iVar7;
  int *piVar8;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [28];
  undefined **local_24;
  char *local_20;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_1c [28];
  
  if (*(char *)((int)param_2 + 0x19) != '\0') {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>
              (local_40,"invalid map/set<T> iterator");
    local_20 = "unknown";
    local_24 = std::logic_error::vftable;
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>
              (local_1c,(basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                         *)local_40);
    local_24 = std::out_of_range::vftable;
    if (*(int *)_Raise_handler_exref != 0) {
      (**(code **)_Raise_handler_exref)(&local_24);
    }
    (*(code *)local_24[2])();
    std::_Throw((exception *)&local_24);
    local_24 = std::logic_error::vftable;
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_1c);
    local_24 = stdext::exception::vftable;
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40);
  }
  FUN_008648e0();
  piVar8 = (int *)*param_2;
  if (*(char *)((int)piVar8 + 0x19) == '\0') {
    if (*(char *)(param_2[2] + 0x19) == '\0') {
      piVar8 = (int *)param_2[2];
    }
  }
  else {
    piVar8 = (int *)param_2[2];
  }
  piVar4 = (int *)param_2[1];
  if (*(char *)((int)piVar8 + 0x19) == '\0') {
    piVar8[1] = (int)piVar4;
  }
  if (*(int **)(*(int *)(in_ECX + 4) + 4) == param_2) {
    *(int **)(*(int *)(in_ECX + 4) + 4) = piVar8;
  }
  else if ((int *)*piVar4 == param_2) {
    *piVar4 = (int)piVar8;
  }
  else {
    piVar4[2] = (int)piVar8;
  }
  puVar1 = *(undefined4 **)(in_ECX + 4);
  if ((int *)*puVar1 == param_2) {
    if (*(char *)((int)piVar8 + 0x19) == '\0') {
      piVar2 = (int *)FUN_00674750(piVar8);
    }
    else {
      piVar2 = piVar4;
    }
    *puVar1 = piVar2;
  }
  iVar6 = *(int *)(in_ECX + 4);
  if (*(int **)(iVar6 + 8) == param_2) {
    if (*(char *)((int)piVar8 + 0x19) == '\0') {
      uVar3 = FUN_00765ad0(piVar8);
      *(undefined4 *)(iVar6 + 8) = uVar3;
    }
    else {
      *(int **)(iVar6 + 8) = piVar4;
    }
  }
  if ((char)param_2[6] == '\x01') {
    if (piVar8 != *(int **)(*(int *)(in_ECX + 4) + 4)) {
      do {
        piVar2 = piVar4;
        if ((char)piVar8[6] != '\x01') break;
        piVar4 = (int *)*piVar2;
        if (piVar8 == piVar4) {
          piVar4 = (int *)piVar2[2];
          if ((char)piVar4[6] == '\0') {
            *(undefined1 *)(piVar4 + 6) = 1;
            *(undefined1 *)(piVar2 + 6) = 0;
            FUN_00765af0(piVar2);
            piVar4 = (int *)piVar2[2];
          }
          if (*(char *)((int)piVar4 + 0x19) == '\0') {
            if ((*(char *)(*piVar4 + 0x18) == '\x01') && (*(char *)(piVar4[2] + 0x18) == '\x01'))
            goto LAB_007662f4;
            if (*(char *)(piVar4[2] + 0x18) == '\x01') {
              *(undefined1 *)(*piVar4 + 0x18) = 1;
              *(undefined1 *)(piVar4 + 6) = 0;
              FUN_005e8710(piVar4);
              piVar4 = (int *)piVar2[2];
            }
            *(char *)(piVar4 + 6) = (char)piVar2[6];
            *(undefined1 *)(piVar2 + 6) = 1;
            *(undefined1 *)(piVar4[2] + 0x18) = 1;
            FUN_00765af0(piVar2);
            break;
          }
        }
        else {
          if ((char)piVar4[6] == '\0') {
            *(undefined1 *)(piVar4 + 6) = 1;
            *(undefined1 *)(piVar2 + 6) = 0;
            FUN_005e8710(piVar2);
            piVar4 = (int *)*piVar2;
          }
          if (*(char *)((int)piVar4 + 0x19) == '\0') {
            if ((*(char *)(piVar4[2] + 0x18) != '\x01') || (*(char *)(*piVar4 + 0x18) != '\x01')) {
              if (*(char *)(*piVar4 + 0x18) == '\x01') {
                *(undefined1 *)(piVar4[2] + 0x18) = 1;
                *(undefined1 *)(piVar4 + 6) = 0;
                FUN_00765af0(piVar4);
                piVar4 = (int *)*piVar2;
              }
              *(char *)(piVar4 + 6) = (char)piVar2[6];
              *(undefined1 *)(piVar2 + 6) = 1;
              *(undefined1 *)(*piVar4 + 0x18) = 1;
              FUN_005e8710(piVar2);
              break;
            }
LAB_007662f4:
            *(undefined1 *)(piVar4 + 6) = 0;
          }
        }
        piVar4 = (int *)piVar2[1];
        piVar8 = piVar2;
      } while (piVar2 != *(int **)(*(int *)(in_ECX + 4) + 4));
    }
    *(undefined1 *)(piVar8 + 6) = 1;
  }
  iVar6 = param_2[5];
  iVar7 = iVar6 + -0xc;
  if (((iVar7 != 0) && (iVar5 = FStringA_GetStringInitData(), iVar7 != iVar5)) &&
     (*(short *)(iVar6 + -2) == 0)) {
    FUN_0045e060(iVar7);
  }
  param_2[5] = 0;
  iVar6 = FStringA_GetStringInitData();
  param_2[5] = iVar6 + 0xc;
  FUN_0045e060(param_2);
  if (*(int *)(in_ECX + 8) == 0) {
    *param_1 = param_2;
    return;
  }
  *(int *)(in_ECX + 8) = *(int *)(in_ECX + 8) + -1;
  *param_1 = param_2;
  return;
}

