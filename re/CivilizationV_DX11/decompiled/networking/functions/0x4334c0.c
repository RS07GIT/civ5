// rea decompile_all
// name: FUN_004334c0
// address: 0x4334c0
// body: available
// range: 0x4334c0-0x433603 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004334c0(undefined4 param_1,undefined4 param_2)

{
  code *pcVar1;
  u_short uVar2;
  SOCKET SVar3;
  int iVar4;
  int *in_ECX;
  u_short hostshort;
  int local_24 [2];
  int local_1c;
  sockaddr sStack_18;
  
  iVar4 = DAT_060273e8;
  local_1c = 0;
  FUN_00432770(local_24);
  if (local_24[0] == *(int *)(iVar4 + 8)) {
    iVar4 = local_1c;
  }
  else {
    iVar4 = *(int *)(local_24[0] + 0xc);
  }
  in_ECX[0xe] = 10;
  if (iVar4 != 0) {
    (**(code **)(*in_ECX + 0x44))();
    if (in_ECX[10] != 0xffffffff) {
      closesocket(in_ECX[10]);
      in_ECX[10] = -1;
      FUN_00432900();
      in_ECX[0x16] = -1;
    }
    SVar3 = socket(2,2,0x11);
    in_ECX[10] = SVar3;
    if (SVar3 != 0xffffffff) {
      sStack_18.sa_data[6] = '\0';
      sStack_18.sa_data[7] = '\0';
      sStack_18.sa_data[8] = '\0';
      sStack_18.sa_data[9] = '\0';
      sStack_18.sa_data[10] = '\0';
      sStack_18.sa_data[0xb] = '\0';
      sStack_18.sa_data[0xc] = '\0';
      sStack_18.sa_data[0xd] = '\0';
      sStack_18.sa_family = 2;
      sStack_18.sa_data[0] = '\0';
      sStack_18.sa_data[1] = '\0';
      sStack_18.sa_data[2] = '\0';
      sStack_18.sa_data[3] = '\0';
      sStack_18.sa_data[4] = '\0';
      sStack_18.sa_data[5] = '\0';
      hostshort = 0xf5b4;
      do {
        uVar2 = htons(hostshort);
        sStack_18.sa_data[0] = (char)uVar2;
        sStack_18.sa_data[1] = (char)(uVar2 >> 8);
        iVar4 = bind(in_ECX[10],&sStack_18,0x10);
        if (iVar4 == 0) {
          FUN_00432900();
          pcVar1 = *(code **)(*in_ECX + 0x60);
          in_ECX[0x16] = -1;
          (*pcVar1)(param_2);
          FUN_00422d30(param_1);
          in_ECX[0xe] = 1;
          return 2;
        }
        hostshort = hostshort + 1;
      } while (hostshort < 63000);
      closesocket(in_ECX[10]);
      in_ECX[10] = -1;
    }
  }
  return 4;
}

