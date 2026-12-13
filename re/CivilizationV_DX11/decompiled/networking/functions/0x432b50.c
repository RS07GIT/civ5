// rea decompile_all
// name: FUN_00432b50
// address: 0x432b50
// body: available
// range: 0x432b50-0x433471 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432b50(void)

{
  size_t _Size;
  undefined1 *puVar1;
  int iVar2;
  undefined1 *_Src;
  char cVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  char *pcVar9;
  undefined4 uVar10;
  DWORD DVar11;
  int *in_ECX;
  undefined4 *puVar12;
  undefined1 *local_cb4;
  undefined1 *local_cb0;
  undefined1 *local_cac;
  int iStack_ca8;
  int *local_ca4;
  undefined **local_ca0;
  undefined1 uStack_c9c;
  undefined4 uStack_c98;
  int iStack_c94;
  int iStack_c90;
  int *piStack_c8c;
  undefined1 *puStack_c88;
  undefined1 *puStack_c84;
  undefined1 *puStack_c80;
  char cStack_c7c;
  undefined1 uStack_c7b;
  undefined4 uStack_c78;
  undefined4 uStack_c74;
  timeval local_c70;
  int local_c68 [3];
  undefined4 uStack_c5c;
  undefined4 uStack_c58;
  undefined1 *puStack_c54;
  undefined1 *apuStack_c50 [2];
  undefined4 *puStack_c48;
  undefined4 uStack_c44;
  sockaddr local_c40;
  undefined1 auStack_c30 [4];
  _struct_1227 _Stack_c2c;
  char acStack_c28 [8];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> abStack_c20 [28];
  undefined1 auStack_c04 [36];
  fd_set local_be0;
  undefined4 uStack_ad8;
  undefined4 uStack_ad4;
  undefined2 uStack_ad0;
  undefined2 uStack_ace;
  undefined1 auStack_acc [260];
  int local_9c8;
  int local_9c4;
  undefined1 auStack_9c0 [1448];
  undefined4 uStack_418;
  undefined4 uStack_414;
  undefined2 uStack_410;
  undefined2 uStack_40e;
  undefined1 auStack_40c [1032];
  
  iVar4 = DAT_060273e8;
  local_cb4 = (undefined1 *)in_ECX[3];
  local_ca4 = in_ECX;
  FUN_00432770(&local_cb0);
  piVar8 = local_ca4;
  if (((local_cb0 != *(undefined1 **)(iVar4 + 8)) &&
      (piVar5 = *(int **)(local_cb0 + 0xc), piVar5 != (int *)0x0)) && (local_ca4[10] != 0xffffffff))
  {
    local_be0.fd_count = 1;
    local_c70.tv_sec = 0;
    local_c70.tv_usec = 0;
    local_be0.fd_array[0] = local_ca4[10];
    iVar4 = select(0x40,&local_be0,(fd_set *)0x0,(fd_set *)0x0,&local_c70);
    if ((0 < iVar4) && (iVar4 = __WSAFDIsSet(piVar8[10],&local_be0), iVar4 != 0)) {
      local_c40.sa_family = 0;
      local_c40.sa_data[0] = '\0';
      local_c40.sa_data[1] = '\0';
      local_c40.sa_data[2] = '\0';
      local_c40.sa_data[3] = '\0';
      local_c40.sa_data[4] = '\0';
      local_c40.sa_data[5] = '\0';
      local_c40.sa_data[6] = '\0';
      local_c40.sa_data[7] = '\0';
      local_c40.sa_data[8] = '\0';
      local_c40.sa_data[9] = '\0';
      local_c40.sa_data[10] = '\0';
      local_c40.sa_data[0xb] = '\0';
      local_c40.sa_data[0xc] = '\0';
      local_c40.sa_data[0xd] = '\0';
      memset(&local_9c8,0,0x5aa);
      local_cac = (undefined1 *)0x10;
      iVar4 = recvfrom(piVar8[10],(char *)&local_9c8,0x5aa,0,&local_c40,(int *)&local_cac);
      if ((iVar4 - 8U < 0x5a2) && ((local_9c8 == 0x52455100 && (local_9c4 == 0x46697265)))) {
        FUN_0047e2c0(0x5aa,0,1);
        local_c68[0] = 0x52504c59;
        local_c68[1] = 0x46697265;
        FUN_00478fe0(local_c68);
        local_cb4 = (undefined1 *)(**(code **)(*piVar5 + 0x88))();
        FUN_00478f20(&local_cb4);
        local_cb4 = (undefined1 *)(**(code **)(*piVar8 + 100))();
        FUN_00478f20(&local_cb4);
        local_cb4 = *(undefined1 **)(piVar8[0x11] + -8);
        FUN_00478f20(&local_cb4);
        if (0 < (int)local_cb4) {
          (*(code *)local_ca0[2])(local_cb4,piVar8[0x11]);
        }
        local_cb4 = (undefined1 *)piVar8[0x15];
        FUN_00478f20(&local_cb4);
        iStack_ca8 = *(int *)piVar8[0x14];
        if ((int *)iStack_ca8 != (int *)piVar8[0x14]) {
          do {
            iVar4 = iStack_ca8;
            local_cb4 = *(undefined1 **)(*(int *)(iStack_ca8 + 0xc) + -8);
            FUN_00478f20(&local_cb4);
            if (0 < (int)local_cb4) {
              (*(code *)local_ca0[2])(local_cb4,*(undefined4 *)(iVar4 + 0xc));
            }
            local_cb0 = *(undefined1 **)(*(int *)(iVar4 + 0x10) + -8);
            FUN_00478f20(&local_cb0);
            if (0 < (int)local_cb0) {
              (*(code *)local_ca0[2])(local_cb0,*(undefined4 *)(iVar4 + 0x10));
            }
            FUN_004345b0();
          } while (iStack_ca8 != piVar8[0x14]);
        }
        sendto(piVar8[10],(char *)piStack_c8c,iStack_c90,0,&local_c40,(int)local_cac);
        piVar5 = piStack_c8c;
        local_ca0 = &PTR_LAB_00a1b438;
        if ((cStack_c7c != '\0') && (cVar3 = FSBADeallocate(piStack_c8c), cVar3 == '\0')) {
          free(piVar5);
        }
      }
    }
  }
  if (piVar8[0xb] == 0xffffffff) goto LAB_0043344b;
  local_be0.fd_count = 1;
  local_c40.sa_family = 0;
  local_c40.sa_data[0] = '\0';
  local_c40.sa_data[1] = '\0';
  local_c40.sa_data[2] = '\0';
  local_c40.sa_data[3] = '\0';
  local_c40.sa_data[4] = '\0';
  local_c40.sa_data[5] = '\0';
  local_be0.fd_array[0] = piVar8[0xb];
  iVar4 = select(0x40,&local_be0,(fd_set *)0x0,(fd_set *)0x0,(timeval *)&local_c40);
  if ((0 < iVar4) && (iVar4 = __WSAFDIsSet(piVar8[0xb],&local_be0), iVar4 != 0)) {
    auStack_c30._0_2_ = 0;
    auStack_c30[2] = '\0';
    auStack_c30[3] = '\0';
    _Stack_c2c.s_b1 = '\0';
    _Stack_c2c.s_b2 = '\0';
    _Stack_c2c.s_b3 = '\0';
    _Stack_c2c.s_b4 = '\0';
    acStack_c28[0] = '\0';
    acStack_c28[1] = '\0';
    acStack_c28[2] = '\0';
    acStack_c28[3] = '\0';
    acStack_c28[4] = '\0';
    acStack_c28[5] = '\0';
    acStack_c28[6] = '\0';
    acStack_c28[7] = '\0';
    memset(&local_9c8,0,0x5aa);
    local_c68[0] = 0x10;
    iVar4 = recvfrom(piVar8[0xb],(char *)&local_9c8,0x5aa,0,(sockaddr *)auStack_c30,local_c68);
    if ((iVar4 - 8U < 0x5a2) && ((local_9c8 == 0x52504c59 && (local_9c4 == 0x46697265)))) {
      uStack_c9c = 1;
      uStack_c98 = 1;
      iStack_c94 = 0;
      iStack_c90 = 0;
      local_ca0 = &PTR_LAB_00a1b438;
      piStack_c8c = (int *)0x0;
      puStack_c88 = (undefined1 *)0x0;
      puStack_c84 = (undefined1 *)0x0;
      puStack_c80 = (undefined1 *)0x0;
      cStack_c7c = 0;
      uStack_c7b = 0;
      uStack_c78 = 2;
      uStack_c74 = 0;
      FUN_0047e720();
      piStack_c8c = &local_9c8;
      iStack_c94 = iStack_c94 + 8;
      iStack_c90 = iStack_c90 + 8;
      puStack_c88 = auStack_9c0;
      puStack_c84 = auStack_acc + iVar4 + 0x104;
      cStack_c7c = '\0';
      puStack_c80 = puStack_c84;
      if (puStack_c84 < puStack_c88) {
        std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
        basic_string<char,std::char_traits<char>,std::allocator<char>_>
                  (abStack_c20,"FMemoryStream Skip went past end of stream");
        FUN_00406220(abStack_c20);
        std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
        ~basic_string<char,std::char_traits<char>,std::allocator<char>_>(abStack_c20);
        (*(code *)local_ca0[0xf])(auStack_c04);
        FUN_00406280();
      }
      uStack_c5c = 0;
      uStack_c58 = 0;
      puStack_c54 = &DAT_060274c8;
      apuStack_c50[0] = &DAT_060274c8;
      piVar5 = (int *)GetSmallObjectAllocator(1);
      if ((piVar5 == (int *)0x0) || ((char)piVar5[0x2e] != '\0')) {
LAB_00433086:
        puStack_c48 = malloc(0x18);
        if (puStack_c48 != (undefined4 *)0x0) goto LAB_00433095;
      }
      else {
        uVar7 = piVar5[0x24];
        uVar6 = 0x18;
        if (((uVar7 - 1 & 0x18) != 0) && (uVar6 = (~(uVar7 - 1) & 0x18) + uVar7, uVar6 < 2)) {
          uVar6 = 2;
        }
        uVar7 = uVar6 / uVar7 - 1;
        if (((uint)piVar5[0x2d] <= uVar7) || (uVar7 * 0x40 + *piVar5 == 0)) goto LAB_00433086;
        puStack_c48 = (undefined4 *)FUN_004671a0();
        if (puStack_c48 == (undefined4 *)0x0) {
          DAT_06027a44 = 1;
          goto LAB_00433086;
        }
LAB_00433095:
        *puStack_c48 = 0;
      }
      if (puStack_c48 + 1 != (undefined4 *)0x0) {
        puStack_c48[1] = 0;
      }
      if (puStack_c48 + 2 != (undefined4 *)0x0) {
        puStack_c48[2] = 0;
      }
      *(undefined1 *)(puStack_c48 + 5) = 1;
      *(undefined1 *)((int)puStack_c48 + 0x15) = 1;
      puStack_c48[1] = puStack_c48;
      *puStack_c48 = puStack_c48;
      puStack_c48[2] = puStack_c48;
      uStack_c44 = 0;
      FUN_004795d0(&uStack_c5c);
      FUN_004795d0(&uStack_c58);
      FUN_00478c70();
      FUN_004795d0(&iStack_ca8);
      if (iStack_ca8 != 0) {
        do {
          iStack_ca8 = iStack_ca8 + -1;
          uStack_ad0 = 0;
          local_cb0 = &DAT_060274c8;
          uStack_ace = 1;
          uStack_ad8 = 0x100;
          uStack_ad4 = 0;
          auStack_acc[0] = 0;
          FUN_0040a6b0();
          local_cb0 = auStack_acc;
          uStack_410 = 0;
          local_cac = &DAT_060274c8;
          uStack_40e = 1;
          uStack_418 = 0x400;
          uStack_414 = 0;
          auStack_40c[0] = 0;
          FUN_0040a6b0();
          local_cac = auStack_40c;
          FUN_00478c70();
          FUN_00478c70();
          piVar8 = (int *)FUN_00433e90(&local_cb0);
          _Src = local_cac;
          _Size = *(size_t *)(local_cac + -8);
          if ((-1 < (int)_Size) && (puVar1 = (undefined1 *)*piVar8, local_cac != puVar1)) {
            if (_Size == 0) {
              if (*(int *)(puVar1 + -8) != 0) {
                *puVar1 = 0;
                *(undefined4 *)(*piVar8 + -8) = 0;
              }
            }
            else {
              if (*(int *)(puVar1 + -0xc) < (int)_Size) {
                FUN_00460530();
              }
              *(size_t *)(*piVar8 + -8) = _Size;
              *(undefined1 *)(_Size + *piVar8) = 0;
              memmove((void *)*piVar8,_Src,_Size);
              *(undefined1 *)(*piVar8 + *(int *)(*piVar8 + -8)) = 0;
            }
          }
          puVar12 = (undefined4 *)(local_cac + -0xc);
          if (((puVar12 != (undefined4 *)0x0) && (puVar12 != &DAT_060274bc)) &&
             (*(short *)(local_cac + -2) == 0)) {
            iVar4 = GetSmallObjectAllocator(1);
            if (((iVar4 == 0) || (puVar12 < *(undefined4 **)(iVar4 + 4))) ||
               ((undefined4 *)((int)*(undefined4 **)(iVar4 + 4) + *(int *)(iVar4 + 0x40)) <= puVar12
               )) {
              free(puVar12);
            }
            else {
              EnterCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
              local_c70.tv_sec =
                   (long)*(ushort *)
                          (*(int *)(iVar4 + 8) +
                          ((int)puVar12 - *(int *)(iVar4 + 4) >>
                          ((byte)*(undefined4 *)(iVar4 + 0x70) & 0x1f)) * 2);
              LeaveCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
              FUN_00467610(iVar4);
            }
          }
          puVar12 = (undefined4 *)(local_cb0 + -0xc);
          local_cac = &DAT_060274c8;
          if (((puVar12 != (undefined4 *)0x0) && (puVar12 != &DAT_060274bc)) &&
             (*(short *)(local_cb0 + -2) == 0)) {
            iVar4 = GetSmallObjectAllocator(1);
            if (((iVar4 == 0) || (puVar12 < *(undefined4 **)(iVar4 + 4))) ||
               ((undefined4 *)((int)*(undefined4 **)(iVar4 + 4) + *(int *)(iVar4 + 0x40)) <= puVar12
               )) {
              free(puVar12);
            }
            else {
              EnterCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
              local_c70.tv_sec =
                   (long)*(ushort *)
                          (*(int *)(iVar4 + 8) +
                          ((int)puVar12 - *(int *)(iVar4 + 4) >>
                          ((byte)*(undefined4 *)(iVar4 + 0x70) & 0x1f)) * 2);
              LeaveCriticalSection((LPCRITICAL_SECTION)(iVar4 + 0x28));
              FUN_00467610(iVar4);
            }
          }
        } while (iStack_ca8 != 0);
        piVar8 = local_ca4;
      }
      iStack_ca8 = iStack_ca8 + -1;
      pcVar9 = inet_ntoa((in_addr)_Stack_c2c);
      FUN_004218f0(pcVar9);
      FUN_0045f8c0(apuStack_c50,"%s:%d",local_cb4,0xf268);
      FUN_00433fa0(&uStack_c5c);
      if ((int *)piVar8[5] != (int *)0x0) {
        iVar4 = *(int *)piVar8[5];
        iVar2 = piVar8[1];
        uVar10 = (**(code **)(*local_ca4 + 0x78))((piVar8[8] - piVar8[7]) / 0x1c + -1,0);
        (**(code **)(iVar4 + 0xc))(iVar2,3,uVar10);
        piVar8 = local_ca4;
      }
      puVar12 = (undefined4 *)(local_cb4 + -0xc);
      if (((puVar12 != (undefined4 *)0x0) && (puVar12 != &DAT_060274bc)) &&
         ((*(short *)(local_cb4 + -2) == 0 && (cVar3 = FSBADeallocate(puVar12), cVar3 == '\0')))) {
        free(puVar12);
      }
      local_cb4 = &DAT_060274c8;
      FUN_00432a10();
      piVar5 = piStack_c8c;
      local_ca0 = &PTR_LAB_00a1b438;
      if ((cStack_c7c != '\0') && (cVar3 = FSBADeallocate(piStack_c8c), cVar3 == '\0')) {
        free(piVar5);
      }
    }
  }
  DVar11 = GetTickCount();
  if ((uint)piVar8[0xd] < DVar11 - piVar8[0xc]) {
    (**(code **)(*piVar8 + 0x44))();
  }
LAB_0043344b:
  if (piVar8[0xe] != 0) {
    if ((int *)piVar8[5] != (int *)0x0) {
      (**(code **)(*(int *)piVar8[5] + 8))(piVar8[1],2,piVar8[0xe]);
    }
    piVar8[0xe] = 0;
  }
  return;
}

