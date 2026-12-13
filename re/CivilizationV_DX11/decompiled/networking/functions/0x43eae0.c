// rea decompile_all
// name: FUN_0043eae0
// address: 0x43eae0
// body: available
// range: 0x43eae0-0x43eb93 inclusive
// range: 0x43eba0-0x43ed12 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0043eae0(SOCKET param_1,int *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  u_short uVar3;
  int iVar4;
  int iVar5;
  int local_23c;
  uint local_234 [3];
  int local_228;
  undefined4 local_224;
  sockaddr local_220;
  undefined1 local_210 [2];
  u_short uStack_20e;
  undefined2 local_20c;
  undefined2 uStack_20a;
  char local_200 [512];
  
  local_234[0] = 0;
  local_224 = 0x10;
  iVar4 = WSARecvFrom(param_1,param_3,1,local_234 + 2,local_234,
                      -(uint)(param_2 != (int *)0x0) & (uint)local_210,
                      -(uint)(param_2 != (int *)0x0) & (uint)&local_224,0,0);
  if (iVar4 != -1) {
    if ((local_234[0] & 0x8000) != 0) {
      return 0xffffffff;
    }
    if (param_2 != (int *)0x0) {
      *param_2 = CONCAT22(uStack_20a,local_20c);
      uVar3 = ntohs(uStack_20e);
      *(u_short *)(param_2 + 1) = uVar3;
    }
    if ((DAT_00b41c8f != '\0') && (param_2 != (int *)0x0)) {
      FUN_0043edf0();
      FUN_0043f010();
    }
    return local_234[2];
  }
  iVar4 = WSAGetLastError();
  if (iVar4 != 0x2733) {
    if (iVar4 != 0x2746) {
      return 0xffffffff;
    }
    if (CONCAT22(uStack_20a,local_20c) != 0) {
      *param_2 = CONCAT22(uStack_20a,local_20c);
      uVar3 = ntohs(uStack_20e);
      *(u_short *)(param_2 + 1) = uVar3;
      return 0xffffffff;
    }
    local_23c = 0;
    iVar4 = FUN_0043edf0();
    if (*(int *)(iVar4 + 8) != 0) {
      iVar1 = **(int **)(iVar4 + 4);
      do {
        if (iVar1 == *(int *)(iVar4 + 4)) {
          return 0;
        }
        iVar2 = *(int *)(iVar1 + 0xc);
        local_23c = local_23c + 1;
        local_220.sa_family = 2;
        uVar3 = (u_short)*(undefined4 *)(iVar1 + 0x10);
        local_220.sa_data._0_2_ = htons(uVar3);
        local_220.sa_data._2_4_ = iVar2;
        sendto(param_1,(char *)0x0,0,0,&local_220,0x10);
        local_234[1] = 0x10;
        WSASetLastError(0);
        iVar5 = recvfrom(param_1,local_200,0x200,0,&local_220,(int *)(local_234 + 1));
        if (iVar5 < 1) {
          local_228 = WSAGetLastError();
          WSASetLastError(0);
          if (local_228 == 0x2733) {
            _sleep(0xfa);
          }
          else {
            if (local_228 == 0x2746) {
              *param_2 = iVar2;
              *(u_short *)(param_2 + 1) = uVar3;
              FUN_0043f010();
              return 0xffffffff;
            }
            FUN_0043f960();
          }
        }
        else {
          FUN_0043f960();
        }
      } while (local_23c < 0x14);
    }
  }
  return 0;
}

