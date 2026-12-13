// rea decompile_all
// name: FUN_00440d50
// address: 0x440d50
// body: available
// range: 0x440d50-0x440e7e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_00440d50(int param_1,undefined4 *param_2,void *param_3,undefined4 param_4,uint param_5)

{
  size_t _Size;
  char cVar1;
  size_t in_EAX;
  undefined4 *_Memory;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  
  if ((*(int *)(param_1 + 0x7c) == 2) && (*(int *)(param_1 + 0x58) != 0)) {
    cVar1 = FUN_00429470();
    if (cVar1 != '\0') {
      _Size = in_EAX + 8;
      _Memory = malloc(_Size);
      if (_Memory != (undefined4 *)0x0) {
        *_Memory = 0x434f4e4e;
        _Memory[1] = 0x46697265;
        if ((param_3 != (void *)0x0) && (in_EAX != 0)) {
          memcpy(_Memory + 2,param_3,in_EAX);
        }
        FUN_00449a60(*(undefined4 *)(param_1 + 0x58),_Memory,_Size,param_4,param_5);
        FUN_00449b40(param_4,param_5);
        piVar2 = (int *)FUN_00429a50();
        if (piVar2 != (int *)0x0) {
          iVar3 = SteamFriends();
          if (iVar3 == 0) {
            puVar5 = &DAT_00a13f97;
          }
          else {
            piVar4 = (int *)SteamFriends();
            puVar5 = (undefined1 *)(**(code **)(*piVar4 + 0x1c))(param_4,param_5);
          }
          (**(code **)(*piVar2 + 4))
                    (piVar2,"Connection request sent to (%s [%u:%u:%u]): Size = 0x%X",puVar5,param_4
                     ,param_5 & 0xfffff,param_5 >> 0x14 & 0xf,_Size);
        }
        free(_Memory);
        uVar6 = FUN_00441e90(param_4,param_5);
        *param_2 = uVar6;
        FUN_004422d0(uVar6,param_1);
        return 1;
      }
    }
  }
  return 0;
}

