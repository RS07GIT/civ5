// rea decompile_all
// name: FUN_00431700
// address: 0x431700
// body: available
// range: 0x431700-0x431941 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00431780) */
/* WARNING: Removing unreachable block (ram,0x004317d3) */

void FUN_00431700(void)

{
  void *pvVar1;
  void *_Memory;
  char cVar2;
  int in_EAX;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)**(int **)(in_EAX + 0x20);
  if (piVar4 != *(int **)(in_EAX + 0x20)) {
    do {
      pvVar1 = (void *)piVar4[3];
      if (pvVar1 != (void *)0x0) {
        _Memory = *(void **)((int)pvVar1 + 0xc);
        cVar2 = FSBADeallocate(_Memory);
        if (cVar2 == '\0') {
          free(_Memory);
        }
        *(undefined4 *)((int)pvVar1 + 0xc) = 0;
        cVar2 = FSBADeallocate(pvVar1);
        if (cVar2 == '\0') {
          free(pvVar1);
        }
      }
      piVar4[3] = 0;
      piVar4 = (int *)*piVar4;
    } while (piVar4 != (int *)*(int *)(in_EAX + 0x20));
  }
  FUN_004391c0(in_EAX + 0x1c);
  if (*(int *)(in_EAX + 0x2c) != *(int *)(in_EAX + 0x30)) {
    *(int *)(in_EAX + 0x30) = *(int *)(in_EAX + 0x2c);
  }
  FUN_0048a590(in_EAX + 0x28,*(undefined4 *)(in_EAX + 0x2c),9);
  *(undefined4 *)(in_EAX + 0x38) = 7;
  *(undefined4 *)(in_EAX + 0x3c) = 8;
  FUN_004391c0(in_EAX + 0x48);
  if (*(int *)(in_EAX + 0x58) != *(int *)(in_EAX + 0x5c)) {
    *(int *)(in_EAX + 0x5c) = *(int *)(in_EAX + 0x58);
  }
  FUN_0048a590(in_EAX + 0x54,*(undefined4 *)(in_EAX + 0x58),9);
  *(undefined4 *)(in_EAX + 0x68) = 8;
  *(undefined4 *)(in_EAX + 100) = 7;
  pvVar1 = *(void **)(in_EAX + 0x58);
  if ((pvVar1 != (void *)0x0) && (cVar2 = FSBADeallocate(pvVar1), cVar2 == '\0')) {
    free(pvVar1);
  }
  *(undefined4 *)(in_EAX + 0x58) = 0;
  *(undefined4 *)(in_EAX + 0x5c) = 0;
  *(undefined4 *)(in_EAX + 0x60) = 0;
  FUN_004391c0(in_EAX + 0x48);
  pvVar1 = *(void **)(in_EAX + 0x4c);
  iVar3 = GetSmallObjectAllocator(1);
  if (((iVar3 == 0) || (pvVar1 < *(void **)(iVar3 + 4))) ||
     ((void *)(*(int *)(iVar3 + 0x40) + (int)*(void **)(iVar3 + 4)) <= pvVar1)) {
    free(pvVar1);
  }
  else {
    EnterCriticalSection((LPCRITICAL_SECTION)(iVar3 + 0x28));
    LeaveCriticalSection((LPCRITICAL_SECTION)(iVar3 + 0x28));
    FUN_00467610(iVar3);
  }
  *(undefined4 *)(in_EAX + 0x4c) = 0;
  pvVar1 = *(void **)(in_EAX + 0x2c);
  if ((pvVar1 != (void *)0x0) && (cVar2 = FSBADeallocate(pvVar1), cVar2 == '\0')) {
    free(pvVar1);
  }
  *(undefined4 *)(in_EAX + 0x2c) = 0;
  *(undefined4 *)(in_EAX + 0x30) = 0;
  *(undefined4 *)(in_EAX + 0x34) = 0;
  FUN_004391c0(in_EAX + 0x1c);
  pvVar1 = *(void **)(in_EAX + 0x20);
  iVar3 = GetSmallObjectAllocator(1);
  if (((iVar3 == 0) || (pvVar1 < *(void **)(iVar3 + 4))) ||
     ((void *)(*(int *)(iVar3 + 0x40) + (int)*(void **)(iVar3 + 4)) <= pvVar1)) {
    free(pvVar1);
    *(undefined4 *)(in_EAX + 0x20) = 0;
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(iVar3 + 0x28));
  LeaveCriticalSection((LPCRITICAL_SECTION)(iVar3 + 0x28));
  FUN_00467610(iVar3);
  *(undefined4 *)(in_EAX + 0x20) = 0;
  return;
}

