#pragma once
#include "pch.h"

class CMsgStreamBuffer;
class CMassiveMsg;

class CMainProcess
{
public:
	typedef void* (__thiscall* FN_MSG_HANDLER)(CMainProcess*, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg);

	static void Initialize();

private:
	//In this case, CAgentMainProcess
	//ServerFramework::CServerProcessBase::SetHandler -> 00401AC0 (vft)

	typedef int(__thiscall* FN_HANDLE_MSG)(
		CMainProcess*, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg
		);

	static FN_HANDLE_MSG s_pfnHandleMsg;

	static int __fastcall MyHandleMsg(
		CMainProcess* self, void* /* dummy edx */, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg
	);
};