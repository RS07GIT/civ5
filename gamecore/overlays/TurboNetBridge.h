#pragma once
// Civ5TurboNet C ABI Bridge for CvGameCore_Expansion2.dll
//
// Zero hard dependency on version.dll: resolves exports dynamically via
// GetModuleHandleA("version.dll") + GetProcAddress. If the proxy DLL is not
// loaded, all instrumentation calls compile to a single predictable branch.

#ifndef TURBONET_BRIDGE_H
#define TURBONET_BRIDGE_H

#include <windows.h>

class CTurboNetBridge
{
public:
	static void Init();
	static bool IsConnected();

	static void NotifyTurnStart(int iTurn, int iPlayerId, bool bIsHuman, const char* szPlayerName, int iNumAlive, int iNumUnits, int iNumCities);
	static void NotifyTurnEnd(int iTurn, int iPlayerId, bool bIsHuman, unsigned __int64 uiTotalUs);
	static void RecordSubsystemTiming(const char* szSubsystem, unsigned __int64 uiDurationUs, unsigned int uiCalls);
	static void NotifySyncState(int iTurn, int iPlayerId, unsigned int uiSorenSeed, unsigned int uiMapSeed, unsigned __int64 uiChecksum);
	static void LogEvent(const char* szSubsystem, const char* szMessage);
	static void HeartbeatTick();

	static unsigned __int64 NowMicros();
};

class CTurboNetScopeTimer
{
public:
	inline explicit CTurboNetScopeTimer(const char* szSubsystem)
		: m_szSubsystem(szSubsystem)
		, m_uiStartUs(0)
		, m_bActive(CTurboNetBridge::IsConnected())
	{
		if(m_bActive)
		{
			m_uiStartUs = CTurboNetBridge::NowMicros();
		}
	}

	inline ~CTurboNetScopeTimer()
	{
		if(m_bActive)
		{
			unsigned __int64 uiElapsed = CTurboNetBridge::NowMicros() - m_uiStartUs;
			CTurboNetBridge::RecordSubsystemTiming(m_szSubsystem, uiElapsed, 1);
		}
	}

private:
	const char* m_szSubsystem;
	unsigned __int64 m_uiStartUs;
	bool m_bActive;
};

#define TURBONET_SCOPE_TIMER(name) CTurboNetScopeTimer _turbonet_timer_##__LINE__(name)

#endif // TURBONET_BRIDGE_H
