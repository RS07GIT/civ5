// rea decompile_all
// name: FUN_00434a80
// address: 0x434a80
// body: available
// range: 0x434a80-0x434cbd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00434a80(int param_1,undefined4 *param_2,char param_3,undefined4 param_4)

{
  char cVar1;
  int *piVar2;
  undefined4 *in_EAX;
  exception *peVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [64];
  
  if (0x1ffffffd < *(uint *)(param_1 + 8)) {
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40,"map/set<T> too long");
    peVar3 = (exception *)FUN_00401bf0(local_40);
    if (*(code **)_Raise_handler_exref != (code *)0x0) {
      (**(code **)_Raise_handler_exref)(peVar3);
    }
    (**(code **)(*(int *)peVar3 + 8))();
    std::_Throw(peVar3);
    FUN_00401c10();
    std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
    ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(local_40);
  }
  piVar4 = (int *)FUN_00435160(*(undefined4 *)(param_1 + 4),in_EAX,*(undefined4 *)(param_1 + 4),
                               param_4,0);
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  if (in_EAX == *(undefined4 **)(param_1 + 4)) {
    (*(undefined4 **)(param_1 + 4))[1] = piVar4;
    **(undefined4 **)(param_1 + 4) = piVar4;
    iVar5 = *(int *)(param_1 + 4);
  }
  else {
    if (param_3 != '\0') {
      *in_EAX = piVar4;
      if (in_EAX == (undefined4 *)**(int **)(param_1 + 4)) {
        **(int **)(param_1 + 4) = (int)piVar4;
      }
      goto LAB_00434b3f;
    }
    in_EAX[2] = piVar4;
    iVar5 = *(int *)(param_1 + 4);
    if (in_EAX != *(undefined4 **)(iVar5 + 8)) goto LAB_00434b3f;
  }
  *(int **)(iVar5 + 8) = piVar4;
LAB_00434b3f:
  cVar1 = *(char *)(piVar4[1] + 0x14);
  piVar8 = piVar4;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + 4) + 0x14) = 1;
      *param_2 = piVar4;
      return;
    }
    piVar6 = piVar8 + 1;
    piVar7 = (int *)*piVar6;
    piVar2 = (int *)piVar7[1];
    if (piVar7 == (int *)*piVar2) {
      iVar5 = piVar2[2];
      if (*(char *)(iVar5 + 0x14) == '\0') {
        *(undefined1 *)(piVar7 + 5) = 1;
        *(undefined1 *)(iVar5 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar6 + 4) + 0x14) = 0;
        piVar8 = *(int **)(*piVar6 + 4);
      }
      else {
        if (piVar8 == (int *)piVar7[2]) {
          piVar8 = (int *)piVar7[2];
          piVar7[2] = *piVar8;
          if (*(char *)(*piVar8 + 0x15) == '\0') {
            *(int **)(*piVar8 + 4) = piVar7;
          }
          piVar6 = piVar7 + 1;
          piVar8[1] = piVar7[1];
          if (piVar7 == *(int **)(*(int *)(param_1 + 4) + 4)) {
            *(int **)(*(int *)(param_1 + 4) + 4) = piVar8;
          }
          else {
            piVar2 = (int *)*piVar6;
            if (piVar7 == (int *)*piVar2) {
              *piVar2 = (int)piVar8;
            }
            else {
              piVar2[2] = (int)piVar8;
            }
          }
          *piVar8 = (int)piVar7;
          *piVar6 = (int)piVar8;
          piVar8 = piVar7;
        }
        *(undefined1 *)(*piVar6 + 0x14) = 1;
        *(undefined1 *)(*(int *)(*piVar6 + 4) + 0x14) = 0;
        piVar6 = *(int **)(*piVar6 + 4);
        piVar7 = (int *)*piVar6;
        *piVar6 = piVar7[2];
        if (*(char *)(piVar7[2] + 0x15) == '\0') {
          *(int **)(piVar7[2] + 4) = piVar6;
        }
        piVar7[1] = piVar6[1];
        if (piVar6 == *(int **)(*(int *)(param_1 + 4) + 4)) {
          *(int **)(*(int *)(param_1 + 4) + 4) = piVar7;
          piVar7[2] = (int)piVar6;
        }
        else {
          piVar2 = (int *)piVar6[1];
          if (piVar6 == (int *)piVar2[2]) {
            piVar2[2] = (int)piVar7;
            piVar7[2] = (int)piVar6;
          }
          else {
            *piVar2 = (int)piVar7;
            piVar7[2] = (int)piVar6;
          }
        }
LAB_00434c92:
        piVar6[1] = (int)piVar7;
      }
    }
    else {
      iVar5 = *piVar2;
      if (*(char *)(iVar5 + 0x14) != '\0') {
        if (piVar8 == (int *)*piVar7) {
          FUN_00435100(piVar7);
          piVar8 = piVar7;
        }
        *(undefined1 *)(piVar8[1] + 0x14) = 1;
        *(undefined1 *)(*(int *)(piVar8[1] + 4) + 0x14) = 0;
        piVar6 = *(int **)(piVar8[1] + 4);
        piVar7 = (int *)piVar6[2];
        piVar6[2] = *piVar7;
        if (*(char *)(*piVar7 + 0x15) == '\0') {
          *(int **)(*piVar7 + 4) = piVar6;
        }
        piVar7[1] = piVar6[1];
        if (piVar6 == *(int **)(*(int *)(param_1 + 4) + 4)) {
          *(int **)(*(int *)(param_1 + 4) + 4) = piVar7;
        }
        else {
          piVar2 = (int *)piVar6[1];
          if (piVar6 == (int *)*piVar2) {
            *piVar2 = (int)piVar7;
          }
          else {
            piVar2[2] = (int)piVar7;
          }
        }
        *piVar7 = (int)piVar6;
        goto LAB_00434c92;
      }
      *(undefined1 *)(piVar7 + 5) = 1;
      *(undefined1 *)(iVar5 + 0x14) = 1;
      *(undefined1 *)(*(int *)(*piVar6 + 4) + 0x14) = 0;
      piVar8 = *(int **)(*piVar6 + 4);
    }
    cVar1 = *(char *)(piVar8[1] + 0x14);
  } while( true );
}

