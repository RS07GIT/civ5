#include "CvGameCoreDLLPCH.h"
#include "TurboNetBridge.h"

namespace
{
	typedef unsigned int (__cdecl *FnGetApiVersion)();
	typedef void (__cdecl *FnNotifyTurnStart)(int, int, int, const char*, int, int, int);
	typedef void (__cdecl *FnNotifyTurnEnd)(int, int, int, unsigned __int64);
	typedef void (__cdecl *FnRecordSubsystemTiming)(const char*, unsigned __int64, unsigned int);
	typedef void (__cdecl *FnNotifySyncState)(int, int, unsigned int, unsigned int, unsigned __int64);
	typedef void (__cdecl *FnLogEvent)(const char*, const char*);
	typedef void (__cdecl *FnHeartbeatTick)();

	bool g_bBridgeAttempted = false;
	bool g_bBridgeConnected = false;
	LARGE_INTEGER g_liPerfFreq = {0};

	FnNotifyTurnStart g_pfnTurnStart = NULL;
	FnNotifyTurnEnd g_pfnTurnEnd = NULL;
	FnRecordSubsystemTiming g_pfnRecordSub = NULL;
	FnNotifySyncState g_pfnSyncState = NULL;
	FnLogEvent g_pfnLogEvent = NULL;
	FnHeartbeatTick g_pfnHeartbeat = NULL;
}

void CTurboNetBridge::Init()
{
	if(g_bBridgeAttempted)
	{
		return;
	}
	g_bBridgeAttempted = true;
	QueryPerformanceFrequency(&g_liPerfFreq);

	HMODULE hProxy = GetModuleHandleA("msimg32.dll");
	if(!hProxy || !GetProcAddress(hProxy, "TurboNet_GetApiVersion"))
	{
		hProxy = GetModuleHandleA("version.dll");
	}
	if(!hProxy)
	{
		return;
	}

	FnGetApiVersion pfnVer = (FnGetApiVersion)GetProcAddress(hProxy, "TurboNet_GetApiVersion");
	if(!pfnVer || pfnVer() != 1)
	{
		return;
	}

	g_pfnTurnStart = (FnNotifyTurnStart)GetProcAddress(hProxy, "TurboNet_NotifyTurnStart");
	g_pfnTurnEnd = (FnNotifyTurnEnd)GetProcAddress(hProxy, "TurboNet_NotifyTurnEnd");
	g_pfnRecordSub = (FnRecordSubsystemTiming)GetProcAddress(hProxy, "TurboNet_RecordSubsystemTiming");
	g_pfnSyncState = (FnNotifySyncState)GetProcAddress(hProxy, "TurboNet_NotifySyncState");
	g_pfnLogEvent = (FnLogEvent)GetProcAddress(hProxy, "TurboNet_LogEvent");
	g_pfnHeartbeat = (FnHeartbeatTick)GetProcAddress(hProxy, "TurboNet_HeartbeatTick");
	g_bBridgeConnected = (g_pfnTurnStart != NULL && g_pfnTurnEnd != NULL && g_pfnRecordSub != NULL);

	if(g_bBridgeConnected && g_pfnLogEvent)
	{
		g_pfnLogEvent("CORE", "CvGameCore_Expansion2.dll (Civ5TurboNet Optimized) connected to proxy bridge v1");
	}
}

bool CTurboNetBridge::IsConnected()
{
	if(!g_bBridgeAttempted)
	{
		Init();
	}
	return g_bBridgeConnected;
}

unsigned __int64 CTurboNetBridge::NowMicros()
{
	if(g_liPerfFreq.QuadPart == 0)
	{
		QueryPerformanceFrequency(&g_liPerfFreq);
		if(g_liPerfFreq.QuadPart == 0)
		{
			return 0;
		}
	}
	LARGE_INTEGER liNow;
	QueryPerformanceCounter(&liNow);
	return (unsigned __int64)((liNow.QuadPart * 1000000ULL) / (unsigned __int64)g_liPerfFreq.QuadPart);
}

void CTurboNetBridge::NotifyTurnStart(int iTurn, int iPlayerId, bool bIsHuman, const char* szPlayerName, int iNumAlive, int iNumUnits, int iNumCities)
{
	if(IsConnected() && g_pfnTurnStart)
	{
		g_pfnTurnStart(iTurn, iPlayerId, bIsHuman ? 1 : 0, szPlayerName, iNumAlive, iNumUnits, iNumCities);
	}
}

void CTurboNetBridge::NotifyTurnEnd(int iTurn, int iPlayerId, bool bIsHuman, unsigned __int64 uiTotalUs)
{
	if(IsConnected() && g_pfnTurnEnd)
	{
		g_pfnTurnEnd(iTurn, iPlayerId, bIsHuman ? 1 : 0, uiTotalUs);
	}
}

void CTurboNetBridge::RecordSubsystemTiming(const char* szSubsystem, unsigned __int64 uiDurationUs, unsigned int uiCalls)
{
	if(g_bBridgeConnected && g_pfnRecordSub)
	{
		g_pfnRecordSub(szSubsystem, uiDurationUs, uiCalls);
	}
}

void CTurboNetBridge::NotifySyncState(int iTurn, int iPlayerId, unsigned int uiSorenSeed, unsigned int uiMapSeed, unsigned __int64 uiChecksum)
{
	if(IsConnected() && g_pfnSyncState)
	{
		g_pfnSyncState(iTurn, iPlayerId, uiSorenSeed, uiMapSeed, uiChecksum);
	}
}

void CTurboNetBridge::LogEvent(const char* szSubsystem, const char* szMessage)
{
	if(IsConnected() && g_pfnLogEvent)
	{
		g_pfnLogEvent(szSubsystem, szMessage);
	}
}

void CTurboNetBridge::HeartbeatTick()
{
	if(g_bBridgeConnected && g_pfnHeartbeat)
	{
		g_pfnHeartbeat();
	}
}
