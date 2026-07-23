#pragma once
#include "pch.h"

//Custom overlap (repeating) job manager
class COverlapJobMgr
{
private:
	static bool s_bIsRunning;
	static HANDLE s_hAutoActionsThread;

	static DWORD WINAPI AutoActionsThreadWorker(LPVOID lpParam);

public:
	static void Setup();

	static void Start();
	static void Shutdown();
};