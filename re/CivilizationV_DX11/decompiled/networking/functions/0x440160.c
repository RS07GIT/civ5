// rea decompile_all
// name: FUN_00440160
// address: 0x440160
// body: available
// range: 0x440160-0x4402e6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_00440160(void)

{
  int *piVar1;
  int *in_EAX;
  int *piVar2;
  void *_Dst;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  piVar2 = (int *)(*DAT_00b48c88)(0x17d8);
  _Dst = (void *)(*DAT_00b48c88)(0x2a80);
  piVar2[8] = (int)_Dst;
  memset(_Dst,0,0x2a80);
  iVar3 = FUN_0043e940();
  *piVar2 = iVar3;
  if (iVar3 == -1) {
    if (piVar2[8] != 0) {
      (*DAT_00b48c8c)(piVar2[8]);
    }
    (*DAT_00b48c8c)(piVar2);
    return (int *)0x0;
  }
  FUN_0043e9c0(1);
  FUN_0043e9c0(1);
  FUN_0043e9c0(0x40000);
  FUN_0043e9c0(0x40000);
  if (in_EAX != (int *)0x0) {
    iVar3 = in_EAX[1];
    piVar2[1] = *in_EAX;
    piVar2[2] = iVar3;
  }
  piVar5 = (int *)piVar2[8];
  piVar2[3] = 0;
  piVar2[4] = 0;
  piVar2[5] = 0;
  piVar2[7] = 0;
  piVar2[6] = 0x578;
  piVar2[9] = 0x20;
  piVar2[0xb] = (int)piVar5;
  piVar2[0x16f] = 0;
  piVar2[0x1f2] = 0;
  piVar2[499] = 0;
  *(undefined2 *)(piVar2 + 500) = 0;
  piVar2[0x5f5] = 0;
  if (piVar5 < piVar5 + 0xaa0) {
    piVar4 = piVar5 + 0x2c;
    do {
      *piVar5 = (int)piVar2;
      iVar3 = piVar2[8];
      piVar4[-0x27] = 0;
      *(short *)((int)piVar4 + -0xaa) = (short)(((int)piVar5 - iVar3) / 0x154);
      piVar1 = piVar4 + -3;
      *piVar1 = (int)piVar1;
      piVar4[-2] = (int)piVar1;
      piVar1 = piVar4 + -1;
      *piVar1 = (int)piVar1;
      *piVar4 = (int)piVar1;
      piVar1 = piVar4 + 1;
      *piVar1 = (int)piVar1;
      piVar4[2] = (int)piVar1;
      piVar1 = piVar4 + 3;
      *piVar1 = (int)piVar1;
      piVar4[4] = (int)piVar1;
      piVar1 = piVar4 + 5;
      *piVar1 = (int)piVar1;
      piVar4[6] = (int)piVar1;
      FUN_0043e250();
      piVar5 = piVar5 + 0x55;
      piVar4 = piVar4 + 0x55;
    } while (piVar5 < (int *)(piVar2[9] * 0x154 + piVar2[8]));
  }
  return piVar2;
}

