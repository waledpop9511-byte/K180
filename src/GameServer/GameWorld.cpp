#include "pch.h"
#include "GameWorld.h"

#define FN_GET_GAME_WORLD_LAYER_OFFSET		0x005EC640
#define FN_CREATE_LAYER_OFFSET				0x005EB830

CGameWorld::FN_CREATE_LAYER CGameWorld::s_pfnCreateLayer;
CGameWorld::FN_CREATE_LAYER_2 CGameWorld::s_pfnCreateLayer_2;

//jump create layer 
//004712A6 | E9 8E000000              | JMP sr_gameserver.471339                              |

void CGameWorld::Initialize()
{
	s_pfnCreateLayer = reinterpret_cast<FN_CREATE_LAYER>(FN_CREATE_LAYER_OFFSET);
	s_pfnCreateLayer_2 = reinterpret_cast<FN_CREATE_LAYER_2>(0x005F28F0);


	char patch[5] = 
	{
		0xE9, 0x8E, 0x00, 0x00, 0x00
	};

	MEMUTIL_WRITE_POINTER(0x4712A6, &patch, 5);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCreateLayer, CGameWorld::MyCreateLayer);
	//DetourAttach(&(PVOID&)s_pfnCreateLayer_2, CGameWorld::MyCreateLayer_2);
	DetourTransactionCommit();
}

CGameWorldLayer* CGameWorld::GetLayer(WORD wLayerID)
{
	CGameWorldLayer* pResult = NULL;


	__asm movzx ecx, wLayerID;
	__asm mov eax, this;
	__asm push edx;
	__asm mov edx, FN_GET_GAME_WORLD_LAYER_OFFSET;
	__asm call edx;
	__asm pop edx;
	__asm mov pResult, eax;

	return pResult;
}

CGameWorldLayer* CGameWorld::GetLayersArray()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x10, CGameWorldLayer*);
}

//a6 can be 1 or 8 prolly res code
CGameWorldLayer* __fastcall CGameWorld::MyCreateLayer(CGameWorld* pSelf, void* /* dummy edx */, int nWorldID, DWORD nUnkOne_a5, int& a4, int& a5, BYTE& a6)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	printf("%s - pSelf = 0x%x, ret = 0x%x, a2 = 0x%x, a3 = %d, a4 = 0x%x, a5 = 0x%x, a6 = 0x%x\n", __FUNCTION__,
		pSelf, dwRetAddr, nWorldID, nUnkOne_a5, a4, a5, a6);


	int x = 0;
	BYTE y = 1;
	//int a4 = 0;

	//printf("Custom layer = 0x%x", s_pfnCreateLayer(pSelf, 1, 1, a4, x, y));



	return s_pfnCreateLayer(pSelf, nWorldID, nUnkOne_a5, a4, a5, a6);
}

void __fastcall CGameWorld::MyCreateLayer_2(void* pSelf, void* /* dummy edx */, int a2, int a3, WORD a4, int& a5, int a6)
{
	printf("%s - pSelf = 0x%x, a2 = %d (0x%x), a3 = %d (0x%x), a4 = %d (0x%x), a5 = %d (0x%x), a6 = %d (0x%x)\n",
		__FUNCTION__,
		pSelf, a2, a2, a3, a3, a4, a4, a5, a5, a6, a6);
	return s_pfnCreateLayer_2(pSelf, a2, a3, a4, a5, a6);

}


CGameWorldLayer* CGameWorld::CreateLayerTest(int nID)
{
	return NULL;

	int x = 0;
	BYTE y = 1;
	int a4 = 0x2850df16;

	CGameWorldLayer* pNewLayer = MyCreateLayer(this, NULL, nID, 1, a4, x, y);
	reinterpret_cast<void(__stdcall*)(CGameWorldLayer*)>(0x005F2A40)(pNewLayer);

	return pNewLayer;
	//return s_pfnCreateLayer(this, 1, 1, a4, x, y);
}