// rea decompile_all
// name: FUN_00430490
// address: 0x430490
// body: available
// range: 0x430490-0x43056a inclusive
// range: 0x430570-0x430772 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00430490(u_long *param_1,int *param_2)

{
  int iVar1;
  byte bVar2;
  u_short uVar3;
  uint uVar4;
  int iVar5;
  u_long uVar6;
  u_long *puVar7;
  int iVar8;
  u_long *puVar9;
  ushort local_4;
  
  iVar1 = (int)param_1;
  if (*(uint *)((int)param_1 + 0x17d4) < 8) {
    return 0;
  }
  uVar3 = ntohs(*(u_short *)((int)param_1 + 0x7d8));
  uVar4 = uVar3 & 0x7fff;
  local_4 = uVar3 & 0x8000;
  if ((short)uVar4 == 0x7fff) {
    iVar8 = 0;
  }
  else {
    if (*(uint *)(iVar1 + 0x24) <= uVar4) {
      return 0;
    }
    iVar8 = uVar4 * 0x154 + *(int *)(iVar1 + 0x20);
    if (*(int *)(iVar8 + 0x18) == 0) {
      return 0;
    }
    if (*(int *)(iVar8 + 0x18) == 9) {
      return 0;
    }
    if ((*(int *)(iVar1 + 0x7cc) != *(int *)(iVar8 + 0xc)) && (*(int *)(iVar8 + 0xc) != -1)) {
      return 0;
    }
    if (*(int *)(iVar1 + 0x7d4) != *(int *)(iVar8 + 8)) {
      return 0;
    }
    *(int *)(iVar8 + 0xc) = *(int *)(iVar1 + 0x7cc);
    *(undefined2 *)(iVar8 + 0x10) = *(undefined2 *)(iVar1 + 2000);
    *(int *)(iVar8 + 0x34) = *(int *)(iVar8 + 0x34) + *(int *)(iVar1 + 0x17d4);
  }
  puVar7 = (u_long *)(*(int *)(iVar1 + 0x17d4) + 0x7d4 + iVar1);
  puVar9 = (u_long *)((uint)((uVar3 & 0x8000) != 0) * 2 + 0x7da + iVar1);
  if (puVar9 < puVar7) {
    while (((((puVar9 + 1 <= puVar7 && (bVar2 = (byte)*puVar9 & 0xf, bVar2 < 0xc)) &&
             (*(int *)(&DAT_00b41fc8 + (uint)bVar2 * 4) != 0)) &&
            (param_1 = (u_long *)(*(int *)(&DAT_00b41fc8 + (uint)bVar2 * 4) + (int)puVar9),
            param_1 <= puVar7)) && ((iVar8 != 0 || (bVar2 == 2))))) {
      uVar3 = ntohs(*(u_short *)((int)puVar9 + 2));
      *(u_short *)((int)puVar9 + 2) = uVar3;
      switch((byte)*puVar9 & 0xf) {
      case 1:
        iVar5 = FUN_00430100(iVar1,param_2,iVar8,puVar9);
        break;
      case 2:
        iVar8 = FUN_0042f780(iVar1,param_2,puVar9,&param_1);
        if (iVar8 != 0) goto LAB_004306f6;
        goto switchD_004305d6_default;
      case 3:
        iVar5 = FUN_00430360(iVar1,param_2);
        break;
      case 4:
        iVar5 = FUN_00430070(iVar1);
        break;
      case 5:
        goto switchD_004305d6_caseD_5;
      case 6:
        iVar5 = FUN_0042fb60(iVar1,iVar8,&param_1);
        break;
      case 7:
        iVar5 = FUN_0042fd10(iVar1,iVar8,&param_1);
        break;
      case 8:
        iVar5 = FUN_0042fd90(iVar1,iVar8,puVar9);
        break;
      case 9:
        iVar5 = FUN_0042fbe0(iVar1,iVar8,puVar9);
        break;
      case 10:
        iVar5 = FUN_0042fff0(iVar1);
        break;
      case 0xb:
        uVar6 = ntohl(puVar9[1]);
        *(u_long *)(iVar8 + 0x78) = uVar6;
        uVar6 = ntohl(puVar9[2]);
        *(u_long *)(iVar8 + 0x70) = uVar6;
        uVar6 = ntohl(puVar9[3]);
        *(u_long *)(iVar8 + 0x74) = uVar6;
        goto switchD_004305d6_caseD_5;
      default:
        goto switchD_004305d6_default;
      }
      if (iVar5 != 0) break;
switchD_004305d6_caseD_5:
      if (iVar8 != 0) {
LAB_004306f6:
        if ((*puVar9 & 0x80) != 0) {
          if (local_4 == 0) break;
          uVar3 = ntohs(*(u_short *)(iVar1 + 0x7da));
          iVar5 = *(int *)(iVar8 + 0x18);
          if (((iVar5 != 2) && (iVar5 != 7)) && ((iVar5 != 8 || ((*puVar9 & 0xf) == 4)))) {
            FUN_0043e450(iVar8,uVar3);
          }
        }
      }
      puVar7 = (u_long *)(*(int *)(iVar1 + 0x17d4) + 0x7d4 + iVar1);
      if (puVar7 <= param_1) break;
      puVar9 = param_1;
    }
  }
switchD_004305d6_default:
  if ((param_2 == (int *)0x0) || (*param_2 == 0)) {
    return 0;
  }
  return 1;
}

