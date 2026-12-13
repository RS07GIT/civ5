// rea decompile_all
// name: FUN_0042edd0
// address: 0x42edd0
// body: available
// range: 0x42edd0-0x42ef60 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042edd0(void)

{
  void *pvVar1;
  rsize_t _DstSize;
  char cVar2;
  uint uVar3;
  undefined4 *_Dst;
  int iVar4;
  int iVar5;
  int unaff_ESI;
  undefined4 *puVar6;
  uint local_c;
  
  local_c = 1;
  if (*(int *)(unaff_ESI + 0x14) == 0x15555555) {
    FUN_0042ef70();
  }
  uVar3 = *(uint *)(unaff_ESI + 0x14) >> 1;
  if (uVar3 < 8) {
    uVar3 = 8;
LAB_0042ee07:
    if (*(uint *)(unaff_ESI + 0x14) <= 0x15555555 - uVar3) {
      local_c = uVar3;
    }
  }
  else if (1 < uVar3) goto LAB_0042ee07;
  uVar3 = *(uint *)(unaff_ESI + 0x18);
  _Dst = (undefined4 *)FUN_00489600();
  iVar5 = uVar3 * 4;
  pvVar1 = (void *)(*(int *)(unaff_ESI + 0x10) + iVar5);
  iVar4 = (*(int *)(unaff_ESI + 0x14) * 4 - (int)pvVar1) + *(int *)(unaff_ESI + 0x10) >> 2;
  puVar6 = _Dst + uVar3 + iVar4;
  if (iVar4 != 0) {
    memmove_s(_Dst + uVar3,iVar4 * 4,pvVar1,iVar4 * 4);
  }
  if (local_c < uVar3) {
    iVar4 = (int)(local_c * 4) >> 2;
    if (iVar4 != 0) {
      _DstSize = iVar4 * 4;
      memmove_s(puVar6,_DstSize,*(void **)(unaff_ESI + 0x10),_DstSize);
    }
    pvVar1 = (void *)(*(int *)(unaff_ESI + 0x10) + local_c * 4);
    iVar5 = (*(int *)(unaff_ESI + 0x10) - (int)pvVar1) + iVar5 >> 2;
    puVar6 = _Dst + iVar5;
    if (iVar5 != 0) {
      memmove_s(_Dst,iVar5 * 4,pvVar1,iVar5 * 4);
    }
    if (local_c == 0) goto LAB_0042ef16;
    uVar3 = local_c;
  }
  else {
    iVar5 = iVar5 >> 2;
    if (iVar5 != 0) {
      memmove_s(puVar6,iVar5 * 4,*(void **)(unaff_ESI + 0x10),iVar5 * 4);
    }
    iVar4 = local_c - uVar3;
    if (iVar4 != 0) {
      puVar6 = puVar6 + iVar5;
      for (; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = 0;
        puVar6 = puVar6 + 1;
      }
    }
    if (uVar3 == 0) goto LAB_0042ef16;
    puVar6 = _Dst;
  }
  for (; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
LAB_0042ef16:
  pvVar1 = *(void **)(unaff_ESI + 0x10);
  if (pvVar1 == (void *)0x0) {
    *(int *)(unaff_ESI + 0x14) = *(int *)(unaff_ESI + 0x14) + local_c;
    *(undefined4 **)(unaff_ESI + 0x10) = _Dst;
    return;
  }
  cVar2 = FSBADeallocate(pvVar1);
  if (cVar2 == '\0') {
    free(pvVar1);
    *(int *)(unaff_ESI + 0x14) = *(int *)(unaff_ESI + 0x14) + local_c;
    *(undefined4 **)(unaff_ESI + 0x10) = _Dst;
    return;
  }
  *(int *)(unaff_ESI + 0x14) = *(int *)(unaff_ESI + 0x14) + local_c;
  *(undefined4 **)(unaff_ESI + 0x10) = _Dst;
  return;
}

