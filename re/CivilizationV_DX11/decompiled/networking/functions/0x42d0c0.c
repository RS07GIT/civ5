// rea decompile_all
// name: FUN_0042d0c0
// address: 0x42d0c0
// body: available
// range: 0x42d0c0-0x42d1dc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042d0c0(int param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  void *pvVar5;
  int in_ECX;
  
  piVar3 = DAT_060274f4;
  if (DAT_060274f4 != (int *)0x0) {
    cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
    if (cVar1 != '\0') {
      iVar2 = (**(code **)(*piVar3 + 0xc))("net_connection_debug.log",0,0);
      piVar3 = DAT_060274f4;
      if (iVar2 != 0) {
        if (DAT_060274f4 == (int *)0x0) {
LAB_0042d126:
          piVar3 = (int *)0x0;
        }
        else {
          cVar1 = (**(code **)(*DAT_060274f4 + 0x1c))();
          if (cVar1 == '\0') goto LAB_0042d126;
          piVar3 = (int *)(**(code **)(*piVar3 + 0xc))("net_connection_debug.log",0,0);
        }
        uVar4 = FUN_0042dc70(*(undefined4 *)(param_1 + 4));
        (**(code **)(*piVar3 + 4))
                  (piVar3,"STEAM: Server Ping Responded, Connection IP Address: %s",uVar4);
      }
    }
  }
  iVar2 = GetSmallObjectAllocator(1);
  if ((iVar2 == 0) || (*(char *)(iVar2 + 0xb8) != '\0')) {
LAB_0042d17f:
    pvVar5 = malloc(0x50);
    if (pvVar5 == (void *)0x0) {
      uVar4 = 0;
      goto LAB_0042d1a1;
    }
  }
  else {
    iVar2 = FUN_00467680();
    if (iVar2 == 0) goto LAB_0042d17f;
    iVar2 = FUN_00467570();
    if (iVar2 == 0) goto LAB_0042d17f;
  }
  uVar4 = FUN_00429c70();
LAB_0042d1a1:
  (**(code **)(**(int **)(in_ECX + 8) + 0x100))(0,uVar4);
  (**(code **)(**(int **)(*(int *)(in_ECX + 8) + 0x14) + 0x48))
            (*(undefined4 *)(param_1 + 0x16c),*(undefined4 *)(param_1 + 0x170));
  *(undefined4 *)(in_ECX + 0x10) = 0;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  return;
}

