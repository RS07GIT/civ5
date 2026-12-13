// rea decompile_all
// name: FUN_0042e520
// address: 0x42e520
// body: available
// range: 0x42e520-0x42e6f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042e520(int param_1,u_short param_2)

{
  bool bVar1;
  u_short uVar2;
  int iVar3;
  undefined4 uVar4;
  int *in_ECX;
  uint uVar5;
  uint uVar6;
  int iVar7;
  u_long uStack_12c;
  sockaddr sStack_128;
  timeval tStack_118;
  fd_set fStack_110;
  
  (**(code **)(*in_ECX + 0xc))();
  if (in_ECX[2] == 1) {
    if (in_ECX[6] != 0) {
      *(byte *)(in_ECX + 3) = *(byte *)(in_ECX + 3) & 0xfb;
      uStack_12c = 1;
      ioctlsocket(in_ECX[1],-0x7ffb9982,&uStack_12c);
    }
    uVar5 = *(uint *)(param_1 + 8);
    iVar7 = 0;
    uVar6 = 0;
    bVar1 = false;
    if (uVar5 != 0) {
      uStack_12c = 0;
      do {
        sStack_128.sa_data[6] = '\0';
        sStack_128.sa_data[7] = '\0';
        sStack_128.sa_data[8] = '\0';
        sStack_128.sa_data[9] = '\0';
        sStack_128.sa_data[10] = '\0';
        sStack_128.sa_data[0xb] = '\0';
        sStack_128.sa_data[0xc] = '\0';
        sStack_128.sa_data[0xd] = '\0';
        sStack_128.sa_family = 2;
        sStack_128.sa_data[0] = '\0';
        sStack_128.sa_data[1] = '\0';
        iVar7 = *(int *)(param_1 + 4);
        if (iVar7 == 0) {
          sStack_128.sa_data[2] = '\0';
          sStack_128.sa_data[3] = '\0';
          sStack_128.sa_data[4] = '\0';
          sStack_128.sa_data[5] = '\0';
        }
        else if (uVar6 < uVar5) {
          sStack_128.sa_data._2_4_ = *(undefined4 *)(uStack_12c + 4 + iVar7);
        }
        else {
          sStack_128.sa_data._2_4_ = *(undefined4 *)(iVar7 + 4);
        }
        uVar2 = htons(param_2);
        sStack_128.sa_data[0] = (char)uVar2;
        sStack_128.sa_data[1] = (char)(uVar2 >> 8);
        iVar7 = connect(in_ECX[1],&sStack_128,0x10);
        if (iVar7 != -1) {
          if (iVar7 != 0) goto LAB_0042e66a;
LAB_0042e684:
          bVar1 = true;
          break;
        }
        iVar3 = WSAGetLastError();
        if (iVar3 == 0x2748) goto LAB_0042e684;
        if (((iVar3 == 0x2734) || (iVar3 == 0x2733)) || (iVar3 == 0x2735)) {
          tStack_118.tv_sec = (uint)in_ECX[6] / 1000;
          fStack_110.fd_array[0] = in_ECX[1];
          fStack_110.fd_count = 1;
          tStack_118.tv_usec = ((uint)in_ECX[6] % 1000) * 1000;
          iVar7 = select(fStack_110.fd_array[0] + 1,(fd_set *)0x0,&fStack_110,(fd_set *)0x0,
                         &tStack_118);
          if ((0 < iVar7) && (iVar3 = __WSAFDIsSet(in_ECX[1],&fStack_110), iVar3 != 0))
          goto LAB_0042e684;
        }
LAB_0042e66a:
        uVar5 = *(uint *)(param_1 + 8);
        uStack_12c = uStack_12c + 0x10;
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar5);
    }
    *(byte *)(in_ECX + 3) = *(byte *)(in_ECX + 3) | 4;
    uStack_12c = 0;
    ioctlsocket(in_ECX[1],-0x7ffb9982,&uStack_12c);
    if (bVar1) {
      in_ECX[2] = 3;
      return 0;
    }
    if ((-1 < iVar7) || (iVar7 = WSAGetLastError(), iVar7 == 0x2734)) {
      return 0xc;
    }
    FUN_0042e090();
  }
  uVar4 = FUN_0042e390();
  return uVar4;
}

