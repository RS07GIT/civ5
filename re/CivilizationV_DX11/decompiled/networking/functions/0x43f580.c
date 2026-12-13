// rea decompile_all
// name: FUN_0043f580
// address: 0x43f580
// body: available
// range: 0x43f580-0x43f830 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043f580(undefined4 *param_1,char param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  exception *peVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int *unaff_EDI;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_40 [64];
  
  if (0xffffffd < DAT_060275f8) {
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
  piVar6 = DAT_060275f4;
  piVar4 = (int *)FUN_0045e0a0(0x20);
  if (piVar4 != (int *)0x0) {
    piVar4[2] = (int)piVar6;
    *piVar4 = (int)piVar6;
    piVar4[1] = (int)unaff_EDI;
    piVar4[3] = *param_3;
    FUN_0043f840(param_3 + 1);
    *(undefined1 *)(piVar4 + 7) = 0;
    *(undefined1 *)((int)piVar4 + 0x1d) = 0;
  }
  DAT_060275f8 = DAT_060275f8 + 1;
  if (unaff_EDI == DAT_060275f4) {
    DAT_060275f4[1] = (int)piVar4;
    *DAT_060275f4 = (int)piVar4;
    DAT_060275f4[2] = (int)piVar4;
  }
  else if (param_2 == '\0') {
    unaff_EDI[2] = (int)piVar4;
    if (unaff_EDI == (int *)DAT_060275f4[2]) {
      DAT_060275f4[2] = (int)piVar4;
    }
  }
  else {
    *unaff_EDI = (int)piVar4;
    if (unaff_EDI == (int *)*DAT_060275f4) {
      *DAT_060275f4 = (int)piVar4;
    }
  }
  cVar1 = *(char *)(piVar4[1] + 0x1c);
  piVar6 = piVar4;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(DAT_060275f4[1] + 0x1c) = 1;
      *param_1 = piVar4;
      return;
    }
    piVar5 = piVar6 + 1;
    piVar7 = (int *)*piVar5;
    piVar2 = (int *)piVar7[1];
    if (piVar7 == (int *)*piVar2) {
      iVar8 = piVar2[2];
      if (*(char *)(iVar8 + 0x1c) != '\0') {
        if (piVar6 == (int *)piVar7[2]) {
          piVar6 = (int *)piVar7[2];
          piVar7[2] = *piVar6;
          if (*(char *)(*piVar6 + 0x1d) == '\0') {
            *(int **)(*piVar6 + 4) = piVar7;
          }
          piVar5 = piVar7 + 1;
          piVar6[1] = piVar7[1];
          if (piVar7 == (int *)DAT_060275f4[1]) {
            DAT_060275f4[1] = (int)piVar6;
          }
          else {
            piVar2 = (int *)*piVar5;
            if (piVar7 == (int *)*piVar2) {
              *piVar2 = (int)piVar6;
            }
            else {
              piVar2[2] = (int)piVar6;
            }
          }
          *piVar6 = (int)piVar7;
          *piVar5 = (int)piVar6;
          piVar6 = piVar7;
        }
        *(undefined1 *)(*piVar5 + 0x1c) = 1;
        *(undefined1 *)(*(int *)(*piVar5 + 4) + 0x1c) = 0;
        piVar5 = *(int **)(*piVar5 + 4);
        piVar7 = (int *)*piVar5;
        *piVar5 = piVar7[2];
        if (*(char *)(piVar7[2] + 0x1d) == '\0') {
          *(int **)(piVar7[2] + 4) = piVar5;
        }
        piVar7[1] = piVar5[1];
        if (piVar5 == (int *)DAT_060275f4[1]) {
          DAT_060275f4[1] = (int)piVar7;
          piVar7[2] = (int)piVar5;
        }
        else {
          piVar2 = (int *)piVar5[1];
          if (piVar5 == (int *)piVar2[2]) {
            piVar2[2] = (int)piVar7;
            piVar7[2] = (int)piVar5;
          }
          else {
            *piVar2 = (int)piVar7;
            piVar7[2] = (int)piVar5;
          }
        }
        goto LAB_0043f801;
      }
LAB_0043f755:
      *(undefined1 *)(piVar7 + 7) = 1;
      *(undefined1 *)(iVar8 + 0x1c) = 1;
      *(undefined1 *)(*(int *)(*piVar5 + 4) + 0x1c) = 0;
      piVar6 = *(int **)(*piVar5 + 4);
    }
    else {
      iVar8 = *piVar2;
      if (*(char *)(iVar8 + 0x1c) == '\0') goto LAB_0043f755;
      if (piVar6 == (int *)*piVar7) {
        iVar8 = *piVar7;
        *piVar7 = *(int *)(iVar8 + 8);
        if (*(char *)(*(int *)(iVar8 + 8) + 0x1d) == '\0') {
          *(int **)(*(int *)(iVar8 + 8) + 4) = piVar7;
        }
        piVar5 = piVar7 + 1;
        *(int *)(iVar8 + 4) = piVar7[1];
        if (piVar7 == (int *)DAT_060275f4[1]) {
          DAT_060275f4[1] = iVar8;
        }
        else {
          piVar6 = (int *)*piVar5;
          if (piVar7 == (int *)piVar6[2]) {
            piVar6[2] = iVar8;
          }
          else {
            *piVar6 = iVar8;
          }
        }
        *(int **)(iVar8 + 8) = piVar7;
        *piVar5 = iVar8;
        piVar6 = piVar7;
      }
      *(undefined1 *)(*piVar5 + 0x1c) = 1;
      *(undefined1 *)(*(int *)(*piVar5 + 4) + 0x1c) = 0;
      piVar5 = *(int **)(*piVar5 + 4);
      piVar7 = (int *)piVar5[2];
      piVar5[2] = *piVar7;
      if (*(char *)(*piVar7 + 0x1d) == '\0') {
        *(int **)(*piVar7 + 4) = piVar5;
      }
      piVar7[1] = piVar5[1];
      if (piVar5 == (int *)DAT_060275f4[1]) {
        DAT_060275f4[1] = (int)piVar7;
      }
      else {
        piVar2 = (int *)piVar5[1];
        if (piVar5 == (int *)*piVar2) {
          *piVar2 = (int)piVar7;
        }
        else {
          piVar2[2] = (int)piVar7;
        }
      }
      *piVar7 = (int)piVar5;
LAB_0043f801:
      piVar5[1] = (int)piVar7;
    }
    cVar1 = *(char *)(piVar6[1] + 0x1c);
  } while( true );
}

