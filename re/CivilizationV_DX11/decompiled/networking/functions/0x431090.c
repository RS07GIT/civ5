// rea decompile_all
// name: FUN_00431090
// address: 0x431090
// body: available
// range: 0x431090-0x431325 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00431090(undefined4 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  undefined4 *unaff_EDI;
  int local_38;
  u_short local_34;
  u_short local_32;
  undefined1 local_30;
  undefined1 local_2f;
  
  unaff_EDI[0xc] = 1;
  do {
    uVar6 = unaff_EDI[8];
    unaff_EDI[0xc] = 0;
    if (uVar6 < unaff_EDI[9] * 0x154 + uVar6) {
      piVar7 = (int *)(uVar6 + 0xa4);
      do {
        if ((piVar7[-0x23] != 0) && (piVar7[-0x23] != 9)) {
          *(undefined2 *)(unaff_EDI + 0xe) = 0;
          unaff_EDI[0x16f] = 0;
          unaff_EDI[0x1f2] = 1;
          unaff_EDI[0xd] = 8;
          if ((int *)*piVar7 != piVar7) {
            FUN_00430850();
          }
          if ((((param_2 != 0) && ((int *)piVar7[2] != piVar7 + 2)) &&
              ((undefined *)(unaff_EDI[10] - piVar7[-0x18]) < &DAT_05265c00)) &&
             (iVar2 = FUN_00430c40(), iVar2 == 1)) {
            return 1;
          }
          if ((int *)piVar7[6] == piVar7 + 6) {
            if ((int *)piVar7[2] == piVar7 + 2) {
              puVar4 = (undefined *)(unaff_EDI[10] - piVar7[-0x19]);
              if (&DAT_05265c00 <= puVar4) {
                puVar4 = (undefined *)(piVar7[-0x19] - unaff_EDI[10]);
              }
              if (((undefined *)0x1f3 < puVar4) &&
                 (3 < (uint)*(ushort *)(piVar7 + -4) - unaff_EDI[0xd])) {
                if (piVar7[-0x23] == 5) {
                  local_30 = 0x85;
                  local_2f = 0xff;
                  FUN_0043e4f0(uVar6,&local_30,0,0,0);
                }
                goto LAB_00431199;
              }
            }
          }
          else {
LAB_00431199:
            FUN_00430dc0();
          }
          if ((int *)piVar7[8] != piVar7 + 8) {
            FUN_004309d0();
          }
          if (unaff_EDI[0x16f] != 0) {
            iVar2 = piVar7[-0x16];
            if (iVar2 == 0) {
              piVar7[-0x16] = unaff_EDI[10];
            }
            else {
              puVar4 = (undefined *)(unaff_EDI[10] - iVar2);
              if (&DAT_05265c00 <= puVar4) {
                puVar4 = (undefined *)(iVar2 - unaff_EDI[10]);
              }
              if (((undefined *)0x270f < puVar4) && (piVar7[-0x15] != 0)) {
                uVar3 = (uint)(piVar7[-0x14] << 0x10) / (uint)piVar7[-0x15];
                iVar2 = piVar7[-0x12] - ((uint)piVar7[-0x12] >> 2);
                uVar1 = piVar7[-0x13];
                piVar7[-0x12] = iVar2;
                if (uVar3 < uVar1) {
                  iVar5 = uVar1 - (uVar1 - uVar3 >> 3);
                  piVar7[-0x13] = iVar5;
                  piVar7[-0x12] = (iVar5 - uVar3 >> 2) + iVar2;
                }
                else {
                  iVar5 = uVar1 + (uVar3 - uVar1 >> 3);
                  piVar7[-0x13] = iVar5;
                  piVar7[-0x12] = (uVar3 - iVar5 >> 2) + iVar2;
                }
                piVar7[-0x16] = unaff_EDI[10];
                piVar7[-0x15] = 0;
                piVar7[-0x14] = 0;
              }
            }
            local_38 = piVar7[-0x27];
            local_34 = htons(*(ushort *)(piVar7 + -0x28) | *(ushort *)(unaff_EDI + 0xe));
            unaff_EDI[0x171] = &local_38;
            if ((*(ushort *)(unaff_EDI + 0xe) & 0x8000) == 0) {
              unaff_EDI[0x170] = 6;
            }
            else {
              local_32 = htons(*(u_short *)(unaff_EDI + 10));
              unaff_EDI[0x170] = 8;
            }
            piVar7[-0x1a] = unaff_EDI[10];
            iVar2 = FUN_0043ea40(*unaff_EDI,unaff_EDI + 0x170,unaff_EDI[0x1f2]);
            FUN_0042f5b0(uVar6);
            if (iVar2 < 0) {
              return 0xffffffff;
            }
          }
        }
        uVar6 = uVar6 + 0x154;
        piVar7 = piVar7 + 0x55;
      } while (uVar6 < (uint)(unaff_EDI[9] * 0x154 + unaff_EDI[8]));
    }
    if (unaff_EDI[0xc] == 0) {
      return 0;
    }
  } while( true );
}

