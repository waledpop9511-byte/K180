#include "pch.h"
#include "AiMgr.h"

CAiMgr g_AiMgr;


CAiMgr::FN_CTACTICS_FN7 CAiMgr::s_pfnCTactics_FN7;

void CAiMgr::Initialize()
{
	s_pfnCTactics_FN7 = reinterpret_cast<FN_CTACTICS_FN7>(0x0053FDD0);
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCTactics_FN7, MyCTactics_Fn7);
	DetourTransactionCommit();
}

int __fastcall CAiMgr::MyCTactics_Fn7(void* pTactics, void* /* dummy edx */, int a2, int a3, int a4)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	//LOG_WRITE(LOG_WARNING, "ret = 0x%x, pTactics = 0x%x, a2 = 0x%x, a3 = 0x%x, a4 = 0x%x", dwRetAddr, pTactics, a2, a3, a4);
	return s_pfnCTactics_FN7(pTactics, a2, a3, a4);
}