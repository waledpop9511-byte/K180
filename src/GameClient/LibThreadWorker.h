#pragma once
#include "pch.h"

class CAutoCriticalSection;

class CLibThreadWorker
{
	static HANDLE s_hThread;

	static wchar_t* s_pwszCurBottomCoundownMsg;
	static int s_nCurBottomCountdownMsgRemainSec;
	static bool s_bHasBottomCooldownMsg;
	static int s_nMsElapsedBeforeSec;
	static int s_nLastTick;
	static CRITICAL_SECTION s_cs;

public:
	static void Start();
	static void ShowBottomCountdownMsg(wchar_t* pwszMsg, int nTimeSecs);
	static void ResetBottomCooldownMsg();
	static void OnGameTick();
	static bool IsCustomBottomMsgShowing();
};