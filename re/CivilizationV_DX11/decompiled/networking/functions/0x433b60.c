// rea decompile_all
// name: FUN_00433b60
// address: 0x433b60
// body: available
// range: 0x433b60-0x433e39 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_00433b60(undefined4 param_1,int param_2,uint param_3)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  void *pvVar4;
  byte bVar5;
  int in_ECX;
  int *piVar6;
  undefined4 uVar7;
  undefined4 *_Memory;
  int local_78;
  undefined4 local_74;
  int local_70;
  int *piStack_6c;
  undefined **ppuStack_68;
  undefined1 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  void *pvStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  char cStack_44;
  undefined1 uStack_43;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  
  piVar1 = DAT_060274f4;
  piVar6 = (int *)0x0;
  bVar5 = 0;
  local_78 = 0;
  if ((DAT_060274f4 != (int *)0x0) && (cVar2 = (**(code **)(*DAT_060274f4 + 0x1c))(), cVar2 != '\0')
     ) {
    piVar6 = (int *)(**(code **)(*piVar1 + 0xc))("net_connection_debug.log",0,0);
  }
  iVar3 = DAT_060273e8;
  local_74 = *(undefined4 *)(in_ECX + 0xc);
  FUN_00432770(&local_70);
  if (local_70 != *(int *)(iVar3 + 8)) {
    piVar1 = *(int **)(local_70 + 0xc);
    if (piVar1 == (int *)0x0) {
      return 0;
    }
    uStack_64 = 1;
    uStack_60 = 1;
    uStack_5c = 0;
    uStack_58 = 0;
    ppuStack_68 = &PTR_LAB_00a1b438;
    pvStack_54 = (void *)0x0;
    uStack_50 = 0;
    uStack_4c = 0;
    uStack_48 = 0;
    cStack_44 = '\x01';
    uStack_43 = 0;
    uStack_40 = 2;
    uStack_3c = 0;
    piStack_6c = piVar1;
    cVar2 = (**(code **)(*piVar1 + 0xc4))();
    if (cVar2 == '\0') {
      if (param_3 == 4) {
        FUN_0047e320(4,param_2);
        FUN_004795d0(&local_78);
        FUN_0047e450();
      }
      else if (piVar6 != (int *)0x0) {
        (**(code **)(*piVar6 + 4))
                  (piVar6,
                   "FLANLobby::ConnectionAttempt, Invalid data passed on peer connection attempt.  Expecting data size %d, got %d"
                   ,4,param_3);
      }
      iVar3 = (**(code **)(*piVar1 + 0x140))();
      bVar5 = (local_78 != iVar3) - 1U & 2;
      if (bVar5 == 0) {
        if (piVar6 != (int *)0x0) {
          (**(code **)(*piVar6 + 4))
                    (piVar6,"FLANLobby::ConnectionAttempt, client session keys *do not* match");
        }
      }
      else if (piVar6 != (int *)0x0) {
        (**(code **)(*piVar6 + 4))(piVar6,"FLANLobby::ConnectionAttempt, client session keys match")
        ;
      }
    }
    else if (param_3 < 5) {
      if (piVar6 != (int *)0x0) {
        (**(code **)(*piVar6 + 4))
                  (piVar6,
                   "FLANLobby::ConnectionAttempt, unexpectedly small connection data, %d bytes",
                   param_3);
      }
    }
    else {
      uVar7 = 0;
      _Memory = (undefined4 *)0x0;
      if ((param_2 != 0) && (param_3 != 0)) {
        iVar3 = GetSmallObjectAllocator(1);
        if (((iVar3 == 0) ||
            (((*(char *)(iVar3 + 0xb8) != '\0' || (iVar3 = FUN_00467680(), iVar3 == 0)) ||
             (iVar3 = FUN_00467570(), iVar3 == 0)))) &&
           (pvVar4 = malloc(0x30), pvVar4 == (void *)0x0)) {
          uVar7 = 0;
        }
        else {
          uVar7 = FUN_0047e320(param_3,param_2);
        }
        iVar3 = GetSmallObjectAllocator(1);
        if ((((iVar3 == 0) || (*(char *)(iVar3 + 0xb8) != '\0')) ||
            ((iVar3 = FUN_00467680(), iVar3 == 0 ||
             (_Memory = (undefined4 *)FUN_00467570(), _Memory == (undefined4 *)0x0)))) &&
           (_Memory = malloc(0x44), _Memory == (undefined4 *)0x0)) {
          _Memory = (undefined4 *)0x0;
        }
        else {
          memset(_Memory + 1,0,0x40);
          *_Memory = 0xffffffff;
          FUN_0043bac0();
        }
      }
      cVar2 = (**(code **)(*piStack_6c + 0x30))(_Memory,uVar7,&ppuStack_68);
      if (cVar2 != '\0') {
        bVar5 = 2;
      }
      cVar2 = FSBADeallocate(_Memory);
      if (cVar2 == '\0') {
        free(_Memory);
      }
    }
    pvVar4 = pvStack_54;
    ppuStack_68 = &PTR_LAB_00a1b438;
    if ((cStack_44 != '\0') && (cVar2 = FSBADeallocate(pvStack_54), cVar2 == '\0')) {
      free(pvVar4);
    }
  }
  return bVar5;
}

