#include "pch.h"
#include "RegionManagerBody.h"

typedef int (__thiscall* FN_FUNC_0x2C)(CRegionManagerBody* pSelf, void* a1, void* a2);
FN_FUNC_0x2C pfnFunc0x2f;



#if 1 == 0
int __fastcall MyOnFunc0x2C(CRegionManagerBody* pSelf, void* /* dummy edx */, SPosInfoForObjSpawn* pPos, void* a2)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();



	MessageBoxA(0, 0, 0, 0);

	int res = pfnFunc0x2f(pSelf, a1, a2);

	LOG_WRITE(LOG_WARNING, "%s after - res = 0x%x, pSelf = 0x%x, a1 = 0x%x (%d), a2 = 0x%x (%d)\n",
		__FUNCTION__, res, pSelf, a1, a1, a2, a2
	);
	MessageBoxA(0, 0, 0, 0);

	return res;
}
#endif

void CRegionManagerBody::Setup()
{
	pfnFunc0x2f = reinterpret_cast<FN_FUNC_0x2C>(0x098B1D0);

	/*
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnFunc0x2f, MyOnFunc0x2C);
	DetourTransactionCommit();
	*/
}

BOOL CRegionManagerBody::MakeNavCellFromPos(RMB_SPosInfoForObjSpawn* pPos)
{
	return pfnFunc0x2f(g_pCRegionManagerBody, pPos, NULL);
}