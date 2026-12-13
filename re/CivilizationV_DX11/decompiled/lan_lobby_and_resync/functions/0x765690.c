// rea decompile_all
// name: FUN_00765690
// address: 0x765690
// body: available
// range: 0x765690-0x7659b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00765690(undefined4 param_1)

{
  lua_createtable(param_1,0,0);
  lua_pushcclosure(param_1,&LAB_00764260,0);
  lua_setfield(param_1,0xfffffffe,"InitInternetLobby");
  lua_pushcclosure(param_1,&LAB_00764290,0);
  lua_setfield(param_1,0xfffffffe,"InitLanLobby");
  lua_pushcclosure(param_1,&LAB_007642c0,0);
  lua_setfield(param_1,0xfffffffe,"RefreshLANGameList");
  lua_pushcclosure(param_1,&LAB_00764750,0);
  lua_setfield(param_1,0xfffffffe,"RefreshInternetGameList");
  lua_pushcclosure(param_1,&LAB_007655c0,0);
  lua_setfield(param_1,0xfffffffe,"GetMultiplayerGameList");
  lua_pushcclosure(param_1,&LAB_00765630,0);
  lua_setfield(param_1,0xfffffffe,"GetMultiplayerServerEntry");
  lua_pushcclosure(param_1,&LAB_00764350,0);
  lua_setfield(param_1,0xfffffffe,"GetMultiplayerGameCount");
  lua_pushcclosure(param_1,&LAB_00764500,0);
  lua_setfield(param_1,0xfffffffe,"SetMultiplayerGameListType");
  lua_pushcclosure(param_1,&LAB_007644c0,0);
  lua_setfield(param_1,0xfffffffe,"GetMultiplayerGameListType");
  lua_pushcclosure(param_1,&LAB_007642f0,0);
  lua_setfield(param_1,0xfffffffe,"IsRefreshingGameList");
  lua_pushcclosure(param_1,&LAB_00764330,0);
  lua_setfield(param_1,0xfffffffe,"StopRefreshingGameList");
  lua_pushcclosure(param_1,&LAB_007647e0,0);
  lua_setfield(param_1,0xfffffffe,"HostLANGame");
  lua_pushcclosure(param_1,&LAB_00764880,0);
  lua_setfield(param_1,0xfffffffe,"HostInternetGame");
  lua_pushcclosure(param_1,&LAB_00764540,0);
  lua_setfield(param_1,0xfffffffe,"HostHotSeatGame");
  lua_pushcclosure(param_1,FUN_00764960,0);
  lua_setfield(param_1,0xfffffffe,"HostServerGame");
  lua_pushcclosure(param_1,&LAB_00764e60,0);
  lua_setfield(param_1,0xfffffffe,"JoinIPAddress");
  lua_pushcclosure(param_1,&LAB_007645d0,0);
  lua_setfield(param_1,0xfffffffe,"JoinMultiplayerGame");
  lua_pushcclosure(param_1,&LAB_00764a60,0);
  lua_setfield(param_1,0xfffffffe,"LeaveMultiplayerGame");
  lua_pushcclosure(param_1,&LAB_00764380,0);
  lua_setfield(param_1,0xfffffffe,"LaunchMultiplayerGame");
  lua_pushcclosure(param_1,&LAB_00764470,0);
  lua_setfield(param_1,0xfffffffe,"IsLaunchingGame");
  lua_pushcclosure(param_1,&LAB_00764ae0,0);
  lua_setfield(param_1,0xfffffffe,"GetPlayerList");
  lua_pushcclosure(param_1,&LAB_00764390,0);
  lua_setfield(param_1,0xfffffffe,"GetPlayerCount");
  lua_pushcclosure(param_1,FUN_00764d90,0);
  lua_setfield(param_1,0xfffffffe,"GetCurrentGameName");
  lua_pushcclosure(param_1,FUN_00764640,0);
  lua_setfield(param_1,0xfffffffe,"GetFriendList");
  lua_pushcclosure(param_1,&LAB_007643c0,0);
  lua_setfield(param_1,0xfffffffe,"IsHost");
  lua_pushcclosure(param_1,&LAB_007643f0,0);
  lua_setfield(param_1,0xfffffffe,"GetHostID");
  lua_pushcclosure(param_1,&LAB_00764420,0);
  lua_setfield(param_1,0xfffffffe,"GetLocalID");
  lua_pushcclosure(param_1,&LAB_00764ea0,0);
  lua_setfield(param_1,0xfffffffe,"SetMultiplayerResumeGame");
  lua_pushcclosure(param_1,&LAB_00764450,0);
  lua_setfield(param_1,0xfffffffe,"KickPlayer");
  return 1;
}

