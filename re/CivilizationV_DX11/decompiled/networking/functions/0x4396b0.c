// rea decompile_all
// name: FUN_004396b0
// address: 0x4396b0
// body: available
// range: 0x4396b0-0x4397e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: Ghidra Listing reports a terminal call at 0x439734 to 0x88a09e MSVCR90.DLL::_CxxThrowException (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004396dd) */

undefined4 * FUN_004396b0(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  puVar1 = param_1;
  *param_1 = &PTR_FUN_00a193d0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 2));
  iVar2 = GetSmallObjectAllocator(1);
  if ((((iVar2 == 0) || (*(char *)(iVar2 + 0xb8) != '\0')) || (iVar2 = FUN_00467680(), iVar2 == 0))
     || (pvVar3 = (void *)FUN_00467570(), pvVar3 == (void *)0x0)) {
    pvVar3 = malloc(0x40);
  }
  puVar1[1] = pvVar3;
  if (pvVar3 == (void *)0x0) {
    param_1 = (undefined4 *)0xffffffff;
                    /* WARNING: Subroutine does not return */
    _CxxThrowException(&param_1,(ThrowInfo *)&DAT_00a1d2c0);
  }
  uVar7 = 0;
  do {
    piVar4 = (int *)GetSmallObjectAllocator(1);
    if ((piVar4 == (int *)0x0) || ((char)piVar4[0x2e] != '\0')) {
LAB_004397a1:
      pvVar3 = malloc(0xc);
    }
    else {
      uVar6 = piVar4[0x24];
      uVar5 = 0xc;
      if (((uVar6 - 1 & 0xc) != 0) && (uVar5 = (~(uVar6 - 1) & 0xc) + uVar6, uVar5 < 2)) {
        uVar5 = 2;
      }
      uVar6 = uVar5 / uVar6 - 1;
      if ((((uint)piVar4[0x2d] <= uVar6) || (uVar6 * 0x40 + *piVar4 == 0)) ||
         (pvVar3 = (void *)FUN_00467570(), pvVar3 == (void *)0x0)) goto LAB_004397a1;
    }
    *(void **)(puVar1[1] + uVar7) = pvVar3;
    *(undefined1 *)(puVar1[1] + 4 + uVar7) = 1;
    uVar7 = uVar7 + 8;
    if (0x3f < uVar7) {
      puVar1[8] = 8;
      *(undefined1 *)(puVar1 + 9) = 1;
      *(undefined1 *)((int)puVar1 + 0x25) = 0;
      puVar1[10] = 0;
      return puVar1;
    }
  } while( true );
}

