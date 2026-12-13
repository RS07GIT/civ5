// rea decompile_all
// name: FUN_0042e2c0
// address: 0x42e2c0
// body: available
// range: 0x42e2c0-0x42e38e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_0042e2c0(int param_1,uint param_2,int *param_3)

{
  int iVar1;
  int in_ECX;
  timeval *timeout;
  fd_set *readfds;
  fd_set *writefds;
  fd_set *exceptfds;
  timeval local_110;
  fd_set local_108;
  
  timeout = &local_110;
  if (param_2 == 0xffffffff) {
    timeout = (timeval *)0x0;
  }
  else {
    local_110.tv_sec = param_2 / 1000;
    local_110.tv_usec = (param_2 % 1000) * 1000;
  }
  local_108.fd_array[0] = *(SOCKET *)(in_ECX + 4);
  iVar1 = -1;
  local_108.fd_count = 1;
  if (param_1 == 0) {
    exceptfds = (fd_set *)0x0;
    writefds = (fd_set *)0x0;
    readfds = &local_108;
  }
  else if (param_1 == 1) {
    exceptfds = (fd_set *)0x0;
    writefds = &local_108;
    readfds = (fd_set *)0x0;
  }
  else {
    if (param_1 != 2) goto LAB_0042e352;
    exceptfds = &local_108;
    writefds = (fd_set *)0x0;
    readfds = (fd_set *)0x0;
  }
  iVar1 = select(local_108.fd_array[0] + 1,readfds,writefds,exceptfds,timeout);
LAB_0042e352:
  if (param_3 != (int *)0x0) {
    *param_3 = iVar1;
  }
  if (iVar1 < 1) {
    return false;
  }
  iVar1 = __WSAFDIsSet(*(SOCKET *)(in_ECX + 4),&local_108);
  return iVar1 != 0;
}

