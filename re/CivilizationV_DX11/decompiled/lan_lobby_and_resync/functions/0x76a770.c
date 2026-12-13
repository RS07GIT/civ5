// rea decompile_all
// name: FUN_0076a770
// address: 0x76a770
// body: available
// range: 0x76a770-0x76ae2d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: 5b9e269e6b1b5342fb16db01edb3075de8b0d688d833ced8583a91441a584b92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; The Ghidra Program references PDB Civ5Win32Final Release Steam CEG D3D11.pdb (GUID 34664089-9897-457e-af99-929fcfe666e5, age (hex) 1, signature unknown, version RSDS); Ghidra reports load state unknown. Original names and types may be missing; an empty name search does not prove a procedure is absent. Use list_procedures and address-based analysis to inspect recovered functions. REA does not admit a caller-selected PDB companion.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0076a770(undefined4 param_1)

{
  lua_createtable(param_1,0,0);
  lua_pushcclosure(param_1,&LAB_00766ac0,0);
  lua_setfield(param_1,0xfffffffe,"DiscoverMods");
  lua_pushcclosure(param_1,&LAB_007664f0,0);
  lua_setfield(param_1,0xfffffffe,"UpdateModdingSystem");
  lua_pushcclosure(param_1,&LAB_00766ae0,0);
  lua_setfield(param_1,0xfffffffe,"GetModBrowserInstalledListings");
  lua_pushcclosure(param_1,FUN_0076a410,0);
  lua_setfield(param_1,0xfffffffe,"GetModBrowserDownloadingListings");
  lua_pushcclosure(param_1,&LAB_00766510,0);
  lua_setfield(param_1,0xfffffffe,"GetModsBrowserInstalledListingsState");
  lua_pushcclosure(param_1,FUN_00766db0,0);
  lua_setfield(param_1,0xfffffffe,"GetDownloadProgress");
  lua_pushcclosure(param_1,FUN_00766e30,0);
  lua_setfield(param_1,0xfffffffe,"GetInstalledModDetails");
  lua_pushcclosure(param_1,&LAB_00767840,0);
  lua_setfield(param_1,0xfffffffe,"HasPendingInstalls");
  lua_pushcclosure(param_1,&LAB_00767870,0);
  lua_setfield(param_1,0xfffffffe,"InstallMods");
  lua_pushcclosure(param_1,FUN_00767890,0);
  lua_setfield(param_1,0xfffffffe,"GetInstallProgress");
  lua_pushcclosure(param_1,FUN_00766f20,0);
  lua_setfield(param_1,0xfffffffe,"GetActivatedMods");
  lua_pushcclosure(param_1,FUN_00767520,0);
  lua_setfield(param_1,0xfffffffe,"GetInstalledMods");
  lua_pushcclosure(param_1,&LAB_00767740,0);
  lua_setfield(param_1,0xfffffffe,"GetLatestInstalledModVersion");
  lua_pushcclosure(param_1,&LAB_00767780,0);
  lua_setfield(param_1,0xfffffffe,"IsModInstalled");
  lua_pushcclosure(param_1,&LAB_00767800,0);
  lua_setfield(param_1,0xfffffffe,"GetInstalledFiraxisScenarios");
  lua_pushcclosure(param_1,FUN_00767030,0);
  lua_setfield(param_1,0xfffffffe,"GetActivatedModVersion");
  lua_pushcclosure(param_1,&LAB_007670e0,0);
  lua_setfield(param_1,0xfffffffe,"GetActivatedModEntryPoints");
  lua_pushcclosure(param_1,&LAB_00769e50,0);
  lua_setfield(param_1,0xfffffffe,"GetEnabledModsByActivationOrder");
  lua_pushcclosure(param_1,FUN_00767140,0);
  lua_setfield(param_1,0xfffffffe,"GetEvaluatedFilePath");
  lua_pushcclosure(param_1,&LAB_00768e10,0);
  lua_setfield(param_1,0xfffffffe,"GetModsRequiredToDisableMod");
  lua_pushcclosure(param_1,&LAB_006652a0,0);
  lua_setfield(param_1,0xfffffffe,"GetModsRequiredToEnableMod");
  lua_pushcclosure(param_1,&LAB_007672b0,0);
  lua_setfield(param_1,0xfffffffe,"GetModEntryPoints");
  lua_pushcclosure(param_1,FUN_00767340,0);
  lua_setfield(param_1,0xfffffffe,"GetModProperty");
  lua_pushcclosure(param_1,FUN_00767430,0);
  lua_setfield(param_1,0xfffffffe,"GetModProperties");
  lua_pushcclosure(param_1,FUN_0076a5c0,0);
  lua_setfield(param_1,0xfffffffe,"GetMapFiles");
  lua_pushcclosure(param_1,&LAB_007665b0,0);
  lua_setfield(param_1,0xfffffffe,"ActivateSpecificMod");
  lua_pushcclosure(param_1,&LAB_00766640,0);
  lua_setfield(param_1,0xfffffffe,"ActivateEnabledMods");
  lua_pushcclosure(param_1,&LAB_007666b0,0);
  lua_setfield(param_1,0xfffffffe,"DeactivateMods");
  lua_pushcclosure(param_1,FUN_007694b0,0);
  lua_setfield(param_1,0xfffffffe,"DeactivateDLC");
  lua_pushcclosure(param_1,FUN_007696c0,0);
  lua_setfield(param_1,0xfffffffe,"ActivateDLC");
  lua_pushcclosure(param_1,&LAB_00769520,0);
  lua_setfield(param_1,0xfffffffe,"ActivateAllowedDLC");
  lua_pushcclosure(param_1,&LAB_00768d20,0);
  lua_setfield(param_1,0xfffffffe,"ActivateModsAndDLCForReplay");
  lua_pushcclosure(param_1,&LAB_007666e0,0);
  lua_setfield(param_1,0xfffffffe,"PerformActions");
  lua_pushcclosure(param_1,&LAB_00766730,0);
  lua_setfield(param_1,0xfffffffe,"PostProcessModActions");
  lua_pushcclosure(param_1,&LAB_00769740,0);
  lua_setfield(param_1,0xfffffffe,"CanEnableMod");
  lua_pushcclosure(param_1,&LAB_00766750,0);
  lua_setfield(param_1,0xfffffffe,"EnableMod");
  lua_pushcclosure(param_1,&LAB_007667a0,0);
  lua_setfield(param_1,0xfffffffe,"DisableMod");
  lua_pushcclosure(param_1,&LAB_00767980,0);
  lua_setfield(param_1,0xfffffffe,"UpdateMod");
  lua_pushcclosure(param_1,FUN_007679c0,0);
  lua_setfield(param_1,0xfffffffe,"CanUnsubscribeMod");
  lua_pushcclosure(param_1,FUN_00767a10,0);
  lua_setfield(param_1,0xfffffffe,"CanDeleteMod");
  lua_pushcclosure(param_1,FUN_00767940,0);
  lua_setfield(param_1,0xfffffffe,"UnsubscribeMod");
  lua_pushcclosure(param_1,&LAB_00767a60,0);
  lua_setfield(param_1,0xfffffffe,"DeleteMod");
  lua_pushcclosure(param_1,&LAB_0076b3e0,0);
  lua_setfield(param_1,0xfffffffe,"OpenSaveData");
  lua_pushcclosure(param_1,FUN_0076b9f0,0);
  lua_setfield(param_1,0xfffffffe,"OpenUserData");
  lua_pushcclosure(param_1,FUN_007667f0,0);
  lua_setfield(param_1,0xfffffffe,"DeleteUserData");
  lua_pushcclosure(param_1,FUN_00766840,0);
  lua_setfield(param_1,0xfffffffe,"HasUserData");
  lua_pushcclosure(param_1,&LAB_007668c0,0);
  lua_setfield(param_1,0xfffffffe,"AllActivatedModsContainPropertyValue");
  lua_pushcclosure(param_1,&LAB_00766940,0);
  lua_setfield(param_1,0xfffffffe,"AnyActivatedModsContainPropertyValue");
  lua_pushcclosure(param_1,&LAB_00766990,0);
  lua_setfield(param_1,0xfffffffe,"AllEnabledModsContainPropertyValue");
  lua_pushcclosure(param_1,&LAB_00766a10,0);
  lua_setfield(param_1,0xfffffffe,"AnyEnabledModsContainPropertyValue");
  lua_pushcclosure(param_1,&LAB_00768350,0);
  lua_setfield(param_1,0xfffffffe,"GetCloudSaveRequirements");
  lua_pushcclosure(param_1,&LAB_007685e0,0);
  lua_setfield(param_1,0xfffffffe,"GetReplayRequirements");
  lua_pushcclosure(param_1,&LAB_00768890,0);
  lua_setfield(param_1,0xfffffffe,"GetSavedGameRequirements");
  lua_pushcclosure(param_1,&LAB_00767ab0,0);
  lua_setfield(param_1,0xfffffffe,"CanLoadCloudSave");
  lua_pushcclosure(param_1,&LAB_00768b40,0);
  lua_setfield(param_1,0xfffffffe,"CanLoadReplay");
  lua_pushcclosure(param_1,&LAB_00768c30,0);
  lua_setfield(param_1,0xfffffffe,"CanLoadSavedGame");
  lua_pushcclosure(param_1,&LAB_00767c20,0);
  lua_setfield(param_1,0xfffffffe,"GetDlcNameDescriptionKeys");
  lua_pushcclosure(param_1,FUN_00767d60,0);
  lua_setfield(param_1,0xfffffffe,"GetModAssociations");
  lua_pushcclosure(param_1,FUN_00767f20,0);
  lua_setfield(param_1,0xfffffffe,"GetDlcAssociations");
  lua_pushcclosure(param_1,FUN_007680b0,0);
  lua_setfield(param_1,0xfffffffe,"GetGameVersionAssociations");
  lua_pushcclosure(param_1,FUN_00768210,0);
  lua_setfield(param_1,0xfffffffe,"GetSystemProperty");
  lua_pushcclosure(param_1,FUN_007682c0,0);
  lua_setfield(param_1,0xfffffffe,"SetSystemProperty");
  lua_pushcclosure(param_1,&LAB_00766a60,0);
  lua_setfield(param_1,0xfffffffe,"PublishedFileIdsMatch");
  return 1;
}

