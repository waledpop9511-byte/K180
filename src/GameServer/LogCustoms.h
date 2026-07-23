#pragma once
#include "pch.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CMsgStreamBuffer;

struct SLogRecord
{
public:
	SYSTEMTIME time;
	int type;
	std::string msg;
};

class CLogCustoms
{
private:
	typedef void* (__thiscall* FN_SERVERAPP_ON_LOG_MSG)(void* pSelf, CMsgStreamBuffer* pMsg);
	static FN_SERVERAPP_ON_LOG_MSG s_pfnServerApp_OnLogMsg;
	static std::queue<SLogRecord> s_qLogMsgs;
	static CAutoCriticalSection* s_pACS;
	static HANDLE s_hLogWriterThread;

	static void* __fastcall MyServerApp_OnLogMsg(void* pSelf, void* /* dummy edx*/, CMsgStreamBuffer* pMsg);
	static DWORD WINAPI LogWriterWorker(LPVOID lpParam);

public:
	static void Setup();
	static DWORD WINAPI CallLogWriterThread(LPVOID lpParam);
};