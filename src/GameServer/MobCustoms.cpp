#include "pch.h"
#include "MobCustoms.h"
#include "IGObj.h"
#include "RefDataManager.h"
#include "MyDropMgr.h"

__MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP CMobCustoms::s_mapMobNameMaxDrops;
CMobCustoms::FN_CGOBJMOB_CREATE_INVENTORY CMobCustoms::s_pfnCGObjMob_CreateInventory;
CMobCustoms::FN_CGAMEWORLD_CREATEOBJ CMobCustoms::s_pfnCGameWorld_CreateObject;
CMobCustoms::FN_CGOBJ_CAN_DROP_THIS_ITEM CMobCustoms::s_pfnCGObj_CanDropThisItem;

//fld1
//fstpdword ptr ss :[esp+0x10], st(0)
//CGObjMob on EBX, remember to take care of stack & registers, possible corruption
#define __MOB_DROP_MAX_COUNT_HOOK_INSTALL_OFFSET		0x004C1384
#define __MOB_DROP_MAX_COUNT_HOOK_JUMPBACK_OFFSET		0x004C138A
#define MOB_CREATE_INVENTORY_FN_OFFSET					0x004C12B0
#define GAMEWORLD_CREATE_OBJ_FN_OFFSET					0x005EB9A0
#define MOB_CREATE_INVENTORY_RET_ADDR					0x004A6F83
#define DROP_RATE_FLT_VALUE_OFFSET						0x00C82520

#define MOB_MAX_DROPS_DEFAULT_VALUE						9

//ptr last time passed to createinventory of CGObjMob..
static void* pLastCreateInvRefPtr = NULL;
//put here to prevent hooked fn fkin up FPU data..
static SCustomExpRateRegionsDbRecord stRegionExpRateRecord;

static CRITICAL_SECTION stCreateInvCS;

__declspec(naked) void IL_MySetMobMaxDropCount()
{
	//Emulate the original code
	__asm fld1;
	__asm fstp dword ptr ss : [esp + 0x10] ;

	//The old drop count
	__asm push esi;
	__asm push ebx;
	__asm call CMobCustoms::MyGetMobDropCount;
	//Update drop count depending on MyGetMobDropCount fn res.
	__asm mov esi, eax;

	__asm mov eax, __MOB_DROP_MAX_COUNT_HOOK_JUMPBACK_OFFSET;
	__asm jmp eax;
}

BOOL __fastcall CMobCustoms::MyCGObj_CanDropThisItem(IGObj* pMonster, void* /* dummy edx */, IGObj* pKiller, CGItem* pItem)
{
	#define MAX_LVL_DIFF_PATCH_OFFSET (0x004C188D + 2) //cmp ecx, 6

	LOG_WRITE(LOG_WARNING, "%s entered, first = %s, second = %s, item = %s",
		__FUNCTION__,
		pMonster->GetCodeName(), pKiller->GetCodeName(), ((IGObj*)pItem)->GetCodeName());

	if(strcmp(pMonster->GetCodeName(), "MOB_CH_MANGNYANG") == 0)
		MEMUTIL_WRITE_VALUE(BYTE, MAX_LVL_DIFF_PATCH_OFFSET, 100);

	BOOL res = s_pfnCGObj_CanDropThisItem(pMonster, pKiller, pItem);
	//restore to original
	MEMUTIL_WRITE_VALUE(BYTE, MAX_LVL_DIFF_PATCH_OFFSET, 6);
	return res;
}

void CMobCustoms::Setup()
{
	s_pfnCGObjMob_CreateInventory = reinterpret_cast<FN_CGOBJMOB_CREATE_INVENTORY>(
		MOB_CREATE_INVENTORY_FN_OFFSET
		);

	s_pfnCGameWorld_CreateObject = reinterpret_cast<FN_CGAMEWORLD_CREATEOBJ>(
		GAMEWORLD_CREATE_OBJ_FN_OFFSET
		);

	s_pfnCGObj_CanDropThisItem = reinterpret_cast<FN_CGOBJ_CAN_DROP_THIS_ITEM>(0x004C1840);
		

	//InitializeCriticalSection(&stCreateInvCS);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjMob_CreateInventory, CMobCustoms::MyCGObjMob_CreateInventory);
	//DetourAttach(&(PVOID&)s_pfnCGameWorld_CreateObject, CMobCustoms::MyCGameWorld_CreateObject);
	DetourAttach(&(PVOID&)s_pfnCGObj_CanDropThisItem, CMobCustoms::MyCGObj_CanDropThisItem);
	DetourTransactionCommit();

	LOG_WRITE(LOG_NORMAL, "CMobCustoms initialized");
}



BOOL __fastcall CMobCustoms::MyCGObjMob_CreateInventory(CGObjMob* pMob, void* /* dummy edx */, void* pRefObj)
{
#ifdef __MYCGOBJMOB_CREATE_INVENTORY_BEFORE_05_12_2022__
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	//We do it on our own, on MyCGameWorld_CreateObject hook..
	if (dwRetAddr == MOB_CREATE_INVENTORY_RET_ADDR)
	{
		//This one will be used on call by MyCGameWorld_CreateObject
		pLastCreateInvRefPtr = pRefObj;
		return TRUE;
	}

	//only unhandled..
	return s_pfnCGObjMob_CreateInventory(pMob, pRefObj);
#endif


	BOOL bResult = FALSE;

	try
	{
		IGObj* pObject = (IGObj*)pMob;

		bool bReassign = false;

		if (pObject->GetRefObjID() == 1933)
		{
			g_DropRefDataContainer->ResetMap(E_REF_ITEM_DROP_TABLE::REF_DROP_GOLD);
			bReassign = true;
		}
		
		bResult = s_pfnCGObjMob_CreateInventory(pMob, pRefObj);

		if (bReassign)
		g_DropRefDataContainer->ReassignMap(E_REF_ITEM_DROP_TABLE::REF_DROP_GOLD);
	}

	catch (...)
	{
		LOG_WRITE(LOG_WARNING, "%s - exception caught, pMob = 0x%x, CodeName = %s, pRefObj = 0x%x",
			__FUNCTION__, pMob, ((IGObj*)pMob)->GetCodeName(), pRefObj
		);
		bResult = TRUE; //make it work anyway
	}

	return bResult;
}


//not creating inv ? o_o

void __cdecl MyCreateObjEx(IGObj* pObj)
{
	EnterCriticalSection(&stCreateInvCS);

	SPosInfo stPosInfo;
	pObj->GetPosInfo(stPosInfo);

	//Record must be outside this fn, because corrupting FPU data if put here..
	ZeroMemory(&stRegionExpRateRecord, sizeof(SCustomExpRateRegionsDbRecord));
	bool bHasCustomRate = CRefDataManager::TryGetCustomExpRateInThisRegion(stPosInfo.wRegionID, stRegionExpRateRecord);

	if (bHasCustomRate)
	{
		//printf("will change rate...");

		float fOrigDropRate = MEMUTIL_READ_BY_PTR_OFFSET(DROP_RATE_FLT_VALUE_OFFSET, 0x00, float);

		//Only set custom for this particular call.
		MEMUTIL_WRITE_VALUE(float, DROP_RATE_FLT_VALUE_OFFSET, stRegionExpRateRecord.fDropRate);

		CMobCustoms::s_pfnCGObjMob_CreateInventory(reinterpret_cast<CGObjMob*>(pObj), pLastCreateInvRefPtr);

		MEMUTIL_WRITE_VALUE(float, DROP_RATE_FLT_VALUE_OFFSET, fOrigDropRate);
	}
	else
	{
		CMobCustoms::s_pfnCGObjMob_CreateInventory(reinterpret_cast<CGObjMob*>(pObj), pLastCreateInvRefPtr);
	}

	LeaveCriticalSection(&stCreateInvCS);
}

#pragma optimize( "", off )
IGObj* __fastcall CMobCustoms::MyCGameWorld_CreateObject(void* pSelf, void* /* dummy edx */, int a2, int a3, int a4, int a5, int a6, int a7, float a8, char a9, int a10, float a11)
{
	//a4 = pRefObjChar
	//a9 = pAI

	//Not PC usually
	class CRefObj;
	CRefObj* pRefObj = (CRefObj*)a4;
	class CAI;

	if (pRefObj != NULL)
	{
		int nRefObjID = MEMUTIL_READ_BY_PTR_OFFSET(pRefObj, 0x08, int);
		if (nRefObjID == 14963)
		{
			CAI* pAI = (CAI*)a6;
			LOG_WRITE(LOG_WARNING, "Spawning mob %d, pAI = 0x%x, altering", nRefObjID, pAI);

			pAI = NULL;

		}
	}

	IGObj* pRes = s_pfnCGameWorld_CreateObject(pSelf, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
	return pRes;
}
#pragma optimize( "", on ) 

void CMobCustoms::SetMobMaxDrops(std::string codename, int nMaxDrops)
{
	s_mapMobNameMaxDrops.insert(std::make_pair(codename, nMaxDrops));
	LOG_WRITE(LOG_NORMAL, "%s - Setting max drops for %s to %d", __FUNCTION__, codename.c_str(), nMaxDrops);

}

void CMobCustoms::SetupMobMaxDropsHook()
{
	CMemoryUtility::Nop(__MOB_DROP_MAX_COUNT_HOOK_INSTALL_OFFSET, 6);
	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LONG_JUMP,
		(uintptr_t)(__MOB_DROP_MAX_COUNT_HOOK_INSTALL_OFFSET), (uintptr_t)(IL_MySetMobMaxDropCount)
	);

}
int CMobCustoms::GetMaxDropsForMobCodeName(std::string strCodeName) 
{
	int res = -1;

	__MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP_IT itCur = s_mapMobNameMaxDrops.begin();
	__MOB_CUSTOMS_MOB_NAME_MAX_DROPS_MAP_IT itEnd = s_mapMobNameMaxDrops.end();

	while (itCur != itEnd)
	{
		if (strcmp(strCodeName.c_str(), itCur->first.c_str()) == 0)
		{
			res = itCur->second;
			LOG_WRITE(LOG_NORMAL, "MaxDrops applied for %s = %d", strCodeName.c_str(), itCur->second);
			break;
		}
		++itCur;
	}

	return res;
}


int __stdcall CMobCustoms::MyGetMobDropCount(CGObjMob* pMob, int nOrigDropCount)
{
	IGObj* pObj = (IGObj*)(pMob);

	int nNewDropCount = CMobCustoms::GetMaxDropsForMobCodeName(pObj->GetCodeName());
	return (nNewDropCount == -1) ? nOrigDropCount : nNewDropCount;
}