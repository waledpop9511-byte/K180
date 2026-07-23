#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;

class CItemCustoms
{
private:
	static CGObjPC* spLastMobKiller;

#if 1== 0
	typedef int(__thiscall* FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT)(IGObj* pSelf);
	typedef void(__thiscall* FN_CGOBJ_UPDATE_ITEM_STACK_COUNT)(IGObj* pSelf, int nNewCount);
	typedef BOOL(__thiscall* FN_CGOBJ_RELOAD_MAGAZINE)(IGObj* pSelf, double a2, double a3, double a4, CGObjPC* pPC);
	typedef LPVOID(__thiscall* FN_ADD_ITEM_EXT)(
		CGObjPC*, DWORD dwStorageType, LPCSTR lpszCodename, int nItemCount,
		DWORD& dwResultCode, BYTE /* 0 */, bool bRandomizeStats, //not sure actually
		DWORD /* 0, maybe slot */, BYTE btPlusValue, DWORD /* 0 */, DWORD /* 1 */, DWORD /* 0 */, DWORD /* 0 */);

	typedef double(__stdcall* FN_ITEM_GET_RAND_VARIANCE_PROB)();
	typedef int (__thiscall* FN_DROP_ITEM_AT_POS)(void* pSelf, int a2, int a3, int a4, __int16 a5, int a6, int a7, int a8, void* a9, int a10, __int16 a11, float a12, int a13, float a14, int a15, int a16);
	
	

	static FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT s_pfnCGObj_GetCurItemStackCount;
	static FN_CGOBJ_UPDATE_ITEM_STACK_COUNT s_pfnCGObj_UpdateCurItemStackCount;
	static FN_CGOBJ_RELOAD_MAGAZINE s_pfnCGObj_ReloadMagazine;
	static FN_ADD_ITEM_EXT s_pfnOrigCGObjPC_AddItem_EXT;
#endif
	typedef double(__stdcall* FN_ITEM_GET_RAND_VARIANCE_PROB)();
	typedef BOOL(__thiscall* FN_CGOBJ_IS_GOLD)(IGObj* pObj);
	typedef int(__thiscall* FN_CGOBJNPC_ON_DEAD_DROPITEMS)(IGObj* pDead, IGObj* pKiller);
	static FN_ITEM_GET_RAND_VARIANCE_PROB s_pfnOrigItemGetRandVarianceProb;
	
	//static FN_DROP_ITEM_AT_POS s_pfnDropItemAtPos;
	static FN_CGOBJ_IS_GOLD s_pfnCGObj_IsGold;
	static FN_CGOBJNPC_ON_DEAD_DROPITEMS s_pfnCGObjNPC_OnDead_DropItems;
#if 1 == 0
	static int __fastcall MyDropItemAtPos(void* pSelf, void* /* dummy edx */, int a2, int a3, int a4, __int16 a5, int a6, int a7, int a8, void* a9, int a10, __int16 a11, float a12, int a13, float a14, int a15, int a16);
	
	static int __fastcall MyCGObj_GetCurItemStackCount(IGObj* pSelf, void* /* dummy edx */);
	static void __fastcall MyCGObj_UpdateItemStackCount(IGObj* pSelf, void* /* dummy edx */, int nNewCount);
	static BOOL __fastcall MyCGObj_ReloadMagazine(IGObj* pSelf, void* /* dummy edx*/, double a2, double a3, double a4, CGObjPC* pPC);

	static LPVOID __fastcall MyCGObjPC_AddItem_EXT(
		CGObjPC*, void* /* dummy edx */, DWORD dwStorageType, LPCSTR lpszCodename, int nItemCount,
		DWORD& dwResultCode, BYTE /* 0 */, bool bRandomizeStats, //not sure actually
		DWORD /* 0, maybe slot */, BYTE btPlusValue, DWORD /* 0 */, DWORD /* 1 */, DWORD /* 0 */, DWORD /* 0 */);
#endif

	static BOOL __fastcall MyCGObj_IsGold(IGObj* pObj, void* /* dummy edx */);
	static int __fastcall MyCGObjNPC_OnDead_DropItems(IGObj* pDead, void* /* dummy edx */, IGObj* pKiller);

public:
	static void Setup();
	static void ApplyAmmoConsumptionDisablePatch();
	static void ApplyUseItemExtHook();

	static void SetupItemRandVariance();
};