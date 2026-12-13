// rea decompile_all
// name: FUN_00765d50
// address: 0x765d50
// body: available
// range: 0x765d50-0x765d6c inclusive
// range: 0x765d70-0x765eac inclusive
// range: 0x765eb0-0x765ef5 inclusive
// range: 0x765f00-0x765f7b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00765d50(char *param_1)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  uint uVar9;
  int iVar10;
  int unaff_EDI;
  undefined4 uVar11;
  int iVar12;
  undefined4 uStack_414;
  int *piStack_410;
  
  if (param_1 != (char *)0x0) {
    pcVar4 = param_1;
    do {
      cVar3 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar3 != '\0');
    if (pcVar4 != param_1 + 1) {
      iVar5 = FUN_0045e0a0(0x240,1,".\\App\\LuaSupport\\cvLuaMemTrackerLibrary.cpp",0x128,2,0);
      if (iVar5 == 0) {
        piVar6 = (int *)0x0;
      }
      else {
        piVar6 = (int *)FUN_0045a220(param_1,2,0,0);
      }
      cVar3 = (**(code **)(*piVar6 + 0x28))();
      if (cVar3 != '\0') {
        uStack_414 = FStringA_GetStringInitData();
        uStack_414 = uStack_414 + 0xc;
        FUN_00435220(&uStack_414);
        piStack_410 = (int *)*DAT_02c62ea0;
        if (piStack_410 != DAT_02c62ea0) {
          do {
            FUN_0045f8c0(&uStack_414,"Alc: %08x, cstk 0x%08x, pl 0, tag %d\r\n",piStack_410[3],
                         piStack_410[4],piStack_410[5]);
            (**(code **)(*piVar6 + 0x4c))(uStack_414,*(undefined4 *)(uStack_414 + -8));
            FUN_008648e0();
          } while (piStack_410 != DAT_02c62ea0);
        }
        piVar8 = (int *)*DAT_02c62e94;
        if (piVar8 != DAT_02c62e94) {
          do {
            FUN_0045f8c0(&uStack_414,"CallStackID: 0x%08x\r\n",piVar8[3]);
            (**(code **)(*piVar6 + 0x4c))(uStack_414,*(undefined4 *)(uStack_414 + -8));
            (**(code **)(*piVar6 + 0x4c))(piVar8[5],*(undefined4 *)(piVar8[5] + -8));
            if (*(char *)((int)piVar8 + 0x19) == '\0') {
              piVar1 = (int *)piVar8[2];
              if (*(char *)((int)piVar1 + 0x19) == '\0') {
                cVar3 = *(char *)(*piVar1 + 0x19);
                piVar8 = piVar1;
                piVar1 = (int *)*piVar1;
                while (cVar3 == '\0') {
                  cVar3 = *(char *)(*piVar1 + 0x19);
                  piVar8 = piVar1;
                  piVar1 = (int *)*piVar1;
                }
              }
              else {
                cVar3 = *(char *)(piVar8[1] + 0x19);
                piVar2 = (int *)piVar8[1];
                piVar1 = piVar8;
                while ((piVar8 = piVar2, cVar3 == '\0' && (piVar1 == (int *)piVar8[2]))) {
                  cVar3 = *(char *)(piVar8[1] + 0x19);
                  piVar2 = (int *)piVar8[1];
                  piVar1 = piVar8;
                }
              }
            }
          } while (piVar8 != DAT_02c62e94);
        }
        FUN_0045f8c0(&uStack_414,"Pool: 0 Lua\r\n");
        iVar5 = *(int *)(uStack_414 + -8);
        iVar12 = uStack_414;
        (**(code **)(*piVar6 + 0x4c))(uStack_414);
        uVar9 = 0;
        do {
          FUN_0045f8c0((int)register0x00000010 + -0x41c,"PoolTag: %d %s\r\n",
                       *(undefined4 *)((int)&DAT_00b2529c + uVar9),
                       *(undefined4 *)((int)&PTR_s_Quad_Surface_00b252a0 + uVar9));
          (**(code **)(*piVar6 + 0x4c))(unaff_EDI,*(undefined4 *)(unaff_EDI + -8));
          uVar9 = uVar9 + 8;
        } while (uVar9 < 0x28);
        uVar11 = 1;
        (**(code **)*piVar6)(1);
        iVar10 = iVar5 + -0xc;
        if (((iVar10 != 0) && (iVar7 = FStringA_GetStringInitData(), iVar10 != iVar7)) &&
           (*(short *)(iVar5 + -2) == 0)) {
          FUN_0045e060(iVar10);
        }
        FStringA_GetStringInitData(uVar11,iVar12,0);
      }
    }
  }
  return;
}

