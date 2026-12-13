-------------------------------------------------
-- Multiplayer Game Setup Screen
-------------------------------------------------
include( "IconSupport" );
include( "UniqueBonuses" );
include( "InstanceManager" );

-------------------------------------------------
-- The common Game Options handler code is in
-- MPGameOptions, which is used by the StagingRoom
-- as well as this UI
-------------------------------------------------

include( "MPGameOptions" );

-------------------------------------------------
-- Civ5TurboNet: Host Preset & Major Civs Slot Count
-------------------------------------------------
local g_TurboNetTargetMajorCivs = nil;
local g_TurboNetPresetActive = false;

function UpdateTurboNetMajorCivsDisplay()
	if Controls.MajorCivsLabel == nil or Controls.MajorCivsSlider == nil then
		return;
	end
	local maxMajor = TurboNet_GetMaxMajorCivs();
	local worldInfo = GameInfo.Worlds[ PreGame.GetWorldSize() ];
	local fallback = (worldInfo and worldInfo.DefaultPlayers) or 8;
	if g_TurboNetTargetMajorCivs == nil then
		g_TurboNetTargetMajorCivs = fallback;
	end
	if g_TurboNetTargetMajorCivs < 2 then g_TurboNetTargetMajorCivs = 2; end
	if g_TurboNetTargetMajorCivs > maxMajor then g_TurboNetTargetMajorCivs = maxMajor; end

	Controls.MajorCivsLabel:SetText("Major Civs: " .. tostring(g_TurboNetTargetMajorCivs));
	local span = math.max(1, maxMajor - 2);
	Controls.MajorCivsSlider:SetValue((g_TurboNetTargetMajorCivs - 2) / span);
end

function OnMajorCivsSlider(fValue)
	local maxMajor = TurboNet_GetMaxMajorCivs();
	local span = math.max(1, maxMajor - 2);
	local wanted = math.floor((fValue * span) + 2.5);
	if wanted < 2 then wanted = 2; end
	if wanted > maxMajor then wanted = maxMajor; end
	g_TurboNetTargetMajorCivs = wanted;
	Controls.MajorCivsLabel:SetText("Major Civs: " .. tostring(wanted));
end
if Controls.MajorCivsSlider ~= nil then
	Controls.MajorCivsSlider:RegisterSliderCallback(OnMajorCivsSlider);
end

function ApplyTurboNetPresetSetup()
	local preset = TurboNet_GetHostPreset();
	TurboNet_SelectMapByFileName(preset.map_file);
	PreGame.SetNumMinorCivs(preset.city_states);
	g_TurboNetTargetMajorCivs = preset.total_major_slots;
	g_TurboNetPresetActive = true;

	PopulateMapSizePulldown();
	RefreshDropDownOptions();
	RefreshGameOptions();
	UpdateDisplay();
	UpdateTurboNetMajorCivsDisplay();
end

function UpdateTurboNetPresetButton()
	if Controls.TurboNetPresetButton == nil or Controls.TurboNetPresetLabel == nil then
		return;
	end
	local preset = TurboNet_GetHostPreset();
	if preset.preset_name == "earth2x-43" then
		Controls.TurboNetPresetLabel:SetText("2x Earth (" .. tostring(preset.total_major_slots) .. " Civs)");
	else
		Controls.TurboNetPresetLabel:SetText("Preset (" .. tostring(preset.total_major_slots) .. " Civs)");
	end
	local tt = string.format(
		"Civ5TurboNet Quick Preset (%s): %d Major Civs (%d AI, %d open for friends), %d City-States, Map: %s. Click to apply now and auto-fill AI in the Staging Room.",
		preset.preset_name,
		preset.total_major_slots,
		preset.ai_slots,
		preset.open_human_slots,
		preset.city_states,
		(preset.map_file ~= "" and preset.map_file) or "Current"
	);
	Controls.TurboNetPresetButton:SetToolTipString(tt);
end

if Controls.TurboNetPresetButton ~= nil then
	Controls.TurboNetPresetButton:RegisterCallback(Mouse.eLClick, ApplyTurboNetPresetSetup);
end

-------------------------------------------------
-------------------------------------------------
function ShowHideExitButton()
	local bShow = Network.IsDedicatedServer();
	Controls.ExitButton:SetHide( not bShow );
end

-------------------------------------------------
-------------------------------------------------
function OnExitGame()
	Events.UserRequestClose();
end
Controls.ExitButton:RegisterCallback( Mouse.eLClick, OnExitGame );

-------------------------------------------------
-------------------------------------------------
function ShowHideBackButton()
	local bShow = not Network.IsDedicatedServer();
	Controls.BackButton:SetHide( not bShow );
end

-------------------------------------------------
-------------------------------------------------
function OnBack()
	if (not Network.IsDedicatedServer()) then
		if (not PreGame.IsHotSeatGame() ) then
			if PreGame.IsInternetGame() then
				Matchmaking.RefreshInternetGameList();
			else
				Matchmaking.RefreshLANGameList();
			end
		end
	end
	UIManager:DequeuePopup( ContextPtr );
end
Controls.BackButton:RegisterCallback( Mouse.eLClick, OnBack );


-------------------------------------------------
-------------------------------------------------
function OnStart()
	PreGame.SetPersistSettings(false); -- Do not save these settings out for the "Play Now" option.
	
	if( bIsModding and IsWBMap(PreGame.GetMapScript()) ) then
		PreGame.SetRandomMapScript(false);
		PreGame.SetLoadWBScenario(PreGame.GetLoadWBScenario());
	else
		PreGame.SetLoadWBScenario(false);
	end
    
	PreGame.SetLoadFileName( "" );
	PreGame.ResetSlots();

	local strGameName = Controls.NameBox:GetText();

	local worldInfo = GameInfo.Worlds[ PreGame.GetWorldSize() ];
	local maxMajor = TurboNet_GetMaxMajorCivs();
	local numSlots = g_TurboNetTargetMajorCivs or (worldInfo and worldInfo.DefaultPlayers) or 8;
	if numSlots < 2 then numSlots = 2; end
	if numSlots > maxMajor then numSlots = maxMajor; end

	-- Persist host auto-fill intent for StagingRoom
	local preset = TurboNet_GetHostPreset();
	local store = TurboNet_OpenHostStore();
	if store ~= nil then
		local openSlots = preset.open_human_slots;
		if openSlots > numSlots - 1 then openSlots = numSlots - 1; end
		local aiSlots = numSlots - 1 - openSlots;
		if g_TurboNetPresetActive or preset.auto_apply then
			aiSlots = math.min(preset.ai_slots, numSlots - 1 - openSlots);
		end
		store.SetValue("PendingTotalSlots", numSlots);
		store.SetValue("PendingAiSlots", aiSlots);
		store.SetValue("PendingOpenSlots", openSlots);
		store.SetValue("PendingCityStates", PreGame.GetNumMinorCivs());
		store.SetValue("PendingAutoFill", (g_TurboNetPresetActive or preset.auto_apply) and 1 or 0);
	end

	if (Network.IsDedicatedServer()) then
		PreGame.SetGameOption("GAMEOPTION_PITBOSS", true);
		local bResult, bPending = Matchmaking.HostServerGame( strGameName, numSlots, false );
	else	
		if (PreGame.IsInternetGame()) then			
			local bResult, bPending = Matchmaking.HostInternetGame( strGameName, numSlots );
		else
			if (PreGame.IsHotSeatGame()) then
				local bResult, bPending = Matchmaking.HostHotSeatGame( strGameName, numSlots );
			else
				local bResult, bPending = Matchmaking.HostLANGame( strGameName, numSlots );
			end
		end
	end
end
Controls.LaunchButton:RegisterCallback( Mouse.eLClick, OnStart );

-------------------------------------------------
-------------------------------------------------
function OnDefaultButton() 
	ResetMultiplayerOptions();
	g_TurboNetPresetActive = false;
	local worldInfo = GameInfo.Worlds[ PreGame.GetWorldSize() ];
	g_TurboNetTargetMajorCivs = (worldInfo and worldInfo.DefaultPlayers) or 8;
	
	-- Uncheck Everything
	RefreshGameOptions();
	RefreshDropDownOptions();

	UpdateDisplay();
	UpdateTurboNetMajorCivsDisplay();
end
Controls.DefaultButton:RegisterCallback( Mouse.eLClick, OnDefaultButton );

-------------------------------------------------
-------------------------------------------------
function OnLoadGame()
    UIManager:QueuePopup( Controls.MPLoadGameScreen, PopupPriority.MPLoadGameScreen );
end
Controls.LoadGameButton:RegisterCallback( Mouse.eLClick, OnLoadGame );


-------------------------------------------------
-------------------------------------------------
function OnPrivateGame()

	local bChecked = Controls.PrivateGameCheckbox:IsChecked();
	PreGame.SetPrivateGame( bChecked );

end
Controls.PrivateGameCheckbox:RegisterCallback( Mouse.eLClick, OnPrivateGame );


-------------------------------------------------
--UpdateDisplay()
-- This method refreshes UI elements based on PreGame Data.
-- This function should only read from PreGame and not set items.
-- The one exception is the hack for ensuring all Civs are valid.
-------------------------------------------------
function UpdateDisplay()

	UpdateGameOptionsDisplay(true);
	ShowHideExitButton();
	ShowHideBackButton();

	-- Update private game checkbox
	Controls.PrivateGameCheckbox:SetHide( not PreGame.IsInternetGame() );
	Controls.PrivateGameCheckbox:SetCheck( PreGame.IsPrivateGame() );
	
	Controls.GameNameBox:SetHide( PreGame.IsHotSeatGame() );
	Controls.GameNameDivider:SetHide( PreGame.IsHotSeatGame() );
	
	if(PreGame.GetLoadWBScenario()) then
		Controls.LaunchButton:LocalizeAndSetText( "TXT_KEY_HOST_SCENARIO" );
	else
		Controls.LaunchButton:LocalizeAndSetText( "TXT_KEY_HOST_GAME" );
	end	
end

----------------------------------------------------------------        
----------------------------------------------------------------        
function ShowHideHandler( isHide, bInit )
	-- Check to make sure we are not launching, this menu can briefly get unhidden as the game launches
	if not Matchmaking.IsLaunchingGame() and not isHide then 
		bIsModding = (ContextPtr:LookUpControl("../.."):GetID() == "ModMultiplayerSelectScreen");
		if(bIsModding) then
			Controls.TitleLabel:LocalizeAndSetText( "TXT_KEY_MOD_MP_GAME_SETUP_HEADER" );
			Controls.ModsButton:SetHide( false );
		else
			Controls.TitleLabel:LocalizeAndSetText( "TXT_KEY_MULTIPLAYER_GAME_SETUP_HEADER" );
			Controls.ModsButton:SetHide( true );
		end
		
		SetInLobby( false );
		
		if PreGame.GetLoadFileName() == "" then
			-- Default these to their state in the options manager
			PreGame.SetQuickCombat( OptionsManager.GetMultiplayerQuickCombatEnabled() );
			PreGame.SetQuickMovement( OptionsManager.GetMultiplayerQuickMovementEnabled() );		
			if (Network.IsDedicatedServer()) then
				PreGame.SetGameOption("GAMEOPTION_PITBOSS", true);
			end
		end
		
		PopulateMapSizePulldown();

		RefreshMapScripts();	
		PreGame.SetRandomMapScript(false);	-- Random map scripts is not supported in multiplayer
		UpdateTurboNetPresetButton();

		local preset = TurboNet_GetHostPreset();
		if preset.auto_apply and PreGame.GetLoadFileName() == "" then
			ApplyTurboNetPresetSetup();
		else
			g_TurboNetPresetActive = false;
			local worldInfo = GameInfo.Worlds[ PreGame.GetWorldSize() ];
			g_TurboNetTargetMajorCivs = (worldInfo and worldInfo.DefaultPlayers) or 8;
			UpdateDisplay();
			UpdateTurboNetMajorCivsDisplay();
		end	
	end
end
ContextPtr:SetShowHideHandler( ShowHideHandler );


----------------------------------------------------------------        
-- Input processing
----------------------------------------------------------------        
function InputHandler( uiMsg, wParam, lParam )
	if uiMsg == KeyEvents.KeyDown then
        if wParam == Keys.VK_ESCAPE then
			OnBack();
            return true;
		end
	end
end
ContextPtr:SetInputHandler( InputHandler );

-----------------------------------------------------------------
-- Adjust for resolution
-----------------------------------------------------------------
function AdjustScreenSize()
    local _, screenY = UIManager:GetScreenSizeVal();
    
    local TOP_COMPENSATION = 52 + ((screenY - 768) * 0.3 );
    local BOTTOM_COMPENSATION = 222;
    if (PreGame.IsHotSeatGame()) then
	    Controls.OptionsScrollPanel:SetOffsetVal( 40, 44 );
	    BOTTOM_COMPENSATION = 160;
	end
    local SIZE = screenY - (TOP_COMPENSATION + BOTTOM_COMPENSATION);

    Controls.MainGrid:SetSizeY( screenY - TOP_COMPENSATION );
    Controls.OptionsScrollPanel:SetSizeY( SIZE );
    Controls.OptionsScrollPanel:CalculateInternalSize();
end


-------------------------------------------------
-------------------------------------------------
function OnUpdateUI( type )
    if( type == SystemUpdateUIType.ScreenResize ) then
        AdjustScreenSize();
    end
end
Events.SystemUpdateUI.Add( OnUpdateUI );

AdjustScreenSize();