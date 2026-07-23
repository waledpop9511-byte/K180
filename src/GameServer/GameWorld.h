#pragma once
#include "pch.h"

class CGameWorldLayer;

class CGameWorld
{
private:
	typedef CGameWorldLayer* (__thiscall* FN_CREATE_LAYER)(CGameWorld* pSelf, int nWorldID, DWORD nUnkOne_a5, int& a4, int& a5, BYTE& a6);
	typedef void(__thiscall* FN_CREATE_LAYER_2)(void* pSelf, int a2, int a3, WORD a4, int& a5, int a6);
	static FN_CREATE_LAYER s_pfnCreateLayer;
	static FN_CREATE_LAYER_2 s_pfnCreateLayer_2;

	static CGameWorldLayer* __fastcall MyCreateLayer(CGameWorld* pSelf, void* /* dummy edx */, int nWorldID, DWORD nUnkOne_a5, int& a4, int &a5, BYTE& a6);
	static void __fastcall MyCreateLayer_2(void* pSelf, void* /* dummy edx */, int a2, int a3, WORD a4, int& a5, int a6);

public:
	static void Initialize();
	CGameWorldLayer* GetLayer(WORD wLayerID);
	CGameWorldLayer* GetLayersArray();
	CGameWorldLayer* CreateLayerTest(int nID);
};