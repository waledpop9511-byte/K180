#pragma once
#include "pch.h"
#include "IGObj.h"

class CGObjMob;
class CGItem;

#define __MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP	std::map<std::string, int>
#define __MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP_IT	__MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP::iterator

class CMobCustoms
{
private:
	typedef BOOL(__thiscall* FN_CGOBJMOB_CREATE_INVENTORY)(CGObjMob* pMob, void* pRefObj);
	typedef IGObj* (__thiscall* FN_CGAMEWORLD_CREATEOBJ)(void* pSelf, int a2, int a3, int a4, int a5, int a6, int a7, float a8, char a9, int a10, float a11);
	typedef BOOL(__thiscall* FN_CGOBJ_CAN_DROP_THIS_ITEM)(IGObj* pMonster, IGObj* pKiller, CGItem* pItem);

	static __MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP s_mapMobNameMaxDrops;
	static FN_CGAMEWORLD_CREATEOBJ s_pfnCGameWorld_CreateObject;
	static FN_CGOBJ_CAN_DROP_THIS_ITEM s_pfnCGObj_CanDropThisItem;



	//Returns -1 if this mob drop count does not need to be changed.
	static int GetMaxDropsForMobCodeName(std::string strCodeName);
	static BOOL __fastcall MyCGObjMob_CreateInventory(CGObjMob* pMob, void* /* dummy edx */, void* pRefObj);
	static IGObj* __fastcall MyCGameWorld_CreateObject(void* pSelf, void* /* dummy edx */, int a2, int a3, int a4, int a5, int a6, int a7, float a8, char a9, int a10, float a11);

	static BOOL __fastcall MyCGObj_CanDropThisItem(IGObj* pMonster, void* /* dummy edx */, IGObj* pKiller, CGItem* pItem);

public:
	static FN_CGOBJMOB_CREATE_INVENTORY s_pfnCGObjMob_CreateInventory;

	static void Setup();
	static void SetupMobMaxDropsHook();

	static void SetMobMaxDrops(std::string codename, int nMaxDrops);

	//Returns new drop count value.
	static int __stdcall MyGetMobDropCount(CGObjMob* pMob, int nOrigDropCount);
};