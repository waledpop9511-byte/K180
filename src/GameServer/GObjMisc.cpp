#include "pch.h"
#include "GObjMisc.h"
#include "GObjPC.h"
#include "GObjPC_COSManager.h"
#include "ObjMgr.h"
#include "ConfigMgr.h"
#include "MsgStreamBuffer.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "GStorage.h"

CGObjMisc::FN_CGOBJCOS_DROP_ALL_ITEMS CGObjMisc::s_pfnCGObjCOS_DropAllItems;
CGObjMisc::FN_CGOBJCOS_IHAVETRADEITEM CGObjMisc::s_pfnCGObjCOS_IHaveTradeItem;
CGObjMisc::FN_CGOBJPC_TIMER_SEC_TICK CGObjMisc::s_pfnCGObjPC_TimerSecTick;
CGObjMisc::FN_CGOBJCHAR_CHANGEMOTIONSTATE CGObjMisc::s_pfnCGObjChar_ChangeMotionState;
CGObjMisc::FN_CGOBJ_UPDATE_STUN CGObjMisc::s_pfnCGObj_UpdateStun;
CGObjMisc::FN_CGOBJ_ONDEAD_DROP_RANDOM_ITEMS CGObjMisc::s_pfnCGObj_DropRandomItems;

#define FN_CGOBJCOS_DROP_ALL_ITEMS_OFFSET			0x004C3F60
#define FN_CGOBJCOS_IHAVETRADEITEM_OFFSET			0x004D27C0
#define FN_CGOBJPC_TIMER_SEC_TICK_OFFSET			0x0052AA90
#define FORCE_DROP_ITEMS_ON_LOGOUT_INNER_CALL_ADDR	0x004FBE20
#define FN_CGOBJCHAR_CHANGEMOTIONSTATE_OFFSET		0x004A9D00
#define FN_CGOBJ_UPDATESTUN_OFFSET					0x004A4EC0
#define FN_CGOBJ_DROP_RANDOM_ITEMS_OFFSET			0x004C3F60

void CGObjMisc::Setup()
{
	s_pfnCGObjCOS_DropAllItems = reinterpret_cast<FN_CGOBJCOS_DROP_ALL_ITEMS>(
		FN_CGOBJCOS_DROP_ALL_ITEMS_OFFSET
		);

	s_pfnCGObjCOS_IHaveTradeItem = reinterpret_cast<FN_CGOBJCOS_IHAVETRADEITEM>(
		FN_CGOBJCOS_IHAVETRADEITEM_OFFSET
		);

	s_pfnCGObjPC_TimerSecTick = reinterpret_cast<FN_CGOBJPC_TIMER_SEC_TICK>(
		FN_CGOBJPC_TIMER_SEC_TICK_OFFSET
		);

	s_pfnCGObjChar_ChangeMotionState = reinterpret_cast<FN_CGOBJCHAR_CHANGEMOTIONSTATE>(
		FN_CGOBJCHAR_CHANGEMOTIONSTATE_OFFSET
		);

	s_pfnCGObj_UpdateStun = reinterpret_cast<FN_CGOBJ_UPDATE_STUN>(
		FN_CGOBJ_UPDATESTUN_OFFSET
		);

	s_pfnCGObj_DropRandomItems = reinterpret_cast<FN_CGOBJ_ONDEAD_DROP_RANDOM_ITEMS>(
		FN_CGOBJ_DROP_RANDOM_ITEMS_OFFSET
		);

	DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnCGObjPC_TimerSecTick, MyCGObjPC_TimerSecTick);
	//NOTE: Uncomment for motion state change related stuff (like knockdown stun cancel)
	//DetourAttach(&(PVOID&)s_pfnCGObjChar_ChangeMotionState, MyCGObjChar_ChangeMotionState);
	//DetourAttach(&(PVOID&)s_pfnCGObj_UpdateStun, MyCGObj_UpdateStun);

	//10.10.2022
	//DetourAttach(&(PVOID&)s_pfnCGObj_DropRandomItems, CGObjMisc::MyCGObj_OnDead_DropRandomItems);
	DetourTransactionCommit();
}

int __fastcall CGObjMisc::MyCGObj_OnDead_DropRandomItems(IGObj* pSelf, void* /* dummy edx */, IGObj* pKiller)
{
	//This is working, enable when needed.
	
	if (pSelf->IsMonster())
	{
		__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST lstExtraItems;
		CRefDataManager::GetExtraDropItemsForMob(lstExtraItems, pSelf->GetRefObjID());

		__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST_IT itExtraItem = lstExtraItems.begin();

		for (; itExtraItem != lstExtraItems.end(); itExtraItem++)
		{
			SExtraItemDropOnDeathDbRecord stRecord = *itExtraItem;
			pSelf->ForceDropItem(stRecord.szItemCodeName, stRecord.nCount, 0, NULL, 0, 0, NULL, 0);
		}

		return s_pfnCGObj_DropRandomItems(pSelf, pKiller);
	}


	CGObjPC* pKillerPC = NULL;

	if (pKiller->IsPC())
		pKillerPC = (CGObjPC*)pKiller;
	pKillerPC = (CGObjPC*)pKiller->GetOwner();

	if (pKillerPC == NULL)
		return s_pfnCGObj_DropRandomItems(pSelf, pKiller);


	SPosInfo stPosInfo;
	pKillerPC->GetPosInfo(stPosInfo);

	//Record must be outside this fn, because corrupting FPU data if put here..
	SCustomExpRateRegionsDbRecord stRegionRateRecord;
	ZeroMemory(&stRegionRateRecord, sizeof(SCustomExpRateRegionsDbRecord));

	bool bHasCustomRate = CRefDataManager::TryGetCustomExpRateInThisRegion(stPosInfo.wRegionID, stRegionRateRecord);

	bool bZeroDrops = false;
	if (bHasCustomRate)
	{
		if (stRegionRateRecord.fDropRate == 0 || stRegionRateRecord.fDropRate <= 0.01f)
			bZeroDrops = true;

		if (pSelf->IsMonster() && (pKiller->IsPC() || pKiller->IsCOS()))
		{
			if (bZeroDrops)
			{
				MEMUTIL_WRITE_BY_PTR_OFFSET(pSelf, 0x1C30, int, 0);
				return s_pfnCGObj_DropRandomItems(pSelf, pKiller);
			}
		}
	}


	bool bIsChina = pKillerPC->GetRefObjID() < 2000;

	if (!bIsChina && pSelf->IsMonster() && (pKiller->IsPC() || pKiller->IsCOS()))
	{
		//Update mob inventory size...  for drop
		int nOrigSize = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x1C30, int);

		SDropConfig* pstDropConfig = CConfigMgr::GetDropConfig();

		float fEuroRate = pstDropConfig->fEuroDropRateMod;

		if (fEuroRate > 1.0f)
			fEuroRate = 1.0f;

		if (nOrigSize != 0 && nOrigSize > 1)
		{
			int nNewSize = nOrigSize * fEuroRate;

			if (nNewSize == 0 || nNewSize < 0)
				nNewSize = 1;

			if (nNewSize < nOrigSize)
				MEMUTIL_WRITE_BY_PTR_OFFSET(pSelf, 0x1C30, int, nNewSize);
		}
	}

	/*
	if (pSelf->IsMonster())
	{
		if (pKiller != NULL && (pKiller->IsPC() || pKiller->IsCOS()))
		{
			CPcInstanceState* pInstData = g_pIDM->GetStateForPC(pKillerPC);

			if(pInstData == NULL)
				return s_pfnCGObj_DropRandomItems(pSelf, pKiller);

			//Block item drops from this monster..
			if (pInstData->GetBool(E_PC_INSTANCE_STATE_BOOL::IS_USING_EXTERNAL_TOOL))
			{
				//Were too lazy with typedefs.. :)
				CGStorage* pMainStorage = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x1C10, CGStorage*);
				CGStorage* pAvatarStorage = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x1C34, CGStorage*);

				CGStorage::ClearStorage(pMainStorage);
				CGStorage::ClearStorage(pAvatarStorage);
				return 0;
			}
		}
	}
	*/

	return s_pfnCGObj_DropRandomItems(pSelf, pKiller);
}

void CGObjMisc::CGObjCOS_ForceDropItems(IGObj* pCOS)
{
	s_pfnCGObjCOS_DropAllItems(pCOS, NULL);
}

BOOL CGObjMisc::CGObjCOS_IHaveTradeItem(IGObj* pCOS)
{
	return s_pfnCGObjCOS_IHaveTradeItem(pCOS);
}

//need to do after normal logout shit ?

void CGObjMisc::CGObjCOS_ForceDropItemsOnLogout(CGObjPC* pPC)
{
	if (pPC == NULL)
		return;

	CGObjPC_COSManager& instCosMgr = pPC->GetCosManager();

	__MAP_GID_COSDATA_T mapCosData = instCosMgr.GetCosData();
	__MAP_GID_COSDATA_IT it = mapCosData.begin();

	void* pCosMgr = &instCosMgr;

	while (it != mapCosData.end())
	{
		DWORD dwGID = it->first;
		SCOSData* pCosData = it->second;
		IGObj* pCOS = pCosData->pObject;


		if (pCOS != NULL)
		{
			if (CGObjMisc::CGObjCOS_IHaveTradeItem(pCOS))
			{
				//This is CGObjCOS - release()
				//reinterpret_cast<void(__thiscall*)(IGObj*)>(0x0052D120)(pCOS);
				CGObjMisc::CGObjCOS_ForceDropItems(pCOS);

				//Called when cos terminated..
				DWORD dwCosGID = pCOS->GetGameID();
				WORD wResCode = 0;
				DWORD dwCallAddr = FORCE_DROP_ITEMS_ON_LOGOUT_INNER_CALL_ADDR;
				void* pwResCode = &wResCode;

				__asm pushad;
				__asm pushfd;

				__asm push pwResCode;
				__asm push 1;
				__asm push 0;
				__asm push dwCosGID;
				__asm mov edi, pCosMgr;
				__asm call dwCallAddr;

				__asm popfd;
				__asm popad;

				LOG_WRITE(LOG_WARNING, "Despawning pet...\n");

				CObjMgr::DespawnGObj(pCOS);
			}
		}

		++it;
	}

	//pPC->ForceDisconnect();

	//NOTE: Done externally, for more flexibility.
	// why clear if dropping connection? (done by dctor?)
	//instCosMgr.ClearCosData();
}

BYTE __fastcall CGObjMisc::MyCGObjPC_TimerSecTick(CGObjPC* pPC, void* /* dummy edx */)
{
	SJobCustomConfig* pstJobCfg = CConfigMgr::GetJobConfig();

	if (pstJobCfg->bEnableInstanceTradeGoodsDropOnDc)
	{
		BYTE* flags = NULL;
		BYTE btLogoutRemainSec = -1;

		flags = MEMUTIL_READ_BY_PTR_OFFSET(pPC, 0x30, BYTE*);
		btLogoutRemainSec = MEMUTIL_READ_BY_PTR_OFFSET(pPC, 0x202C, BYTE);

		//printf("flags[11] = %d, remainSec = %d", flags[0x11], btLogoutRemainSec);
		//0x11 == session state or smth.. 4 is 'in state of logging out'

		//-1 for next logout remain sec update by original fn
		if (flags[0x11] == 4 && (btLogoutRemainSec - 1) <= 0)
			CGObjMisc::CGObjCOS_ForceDropItemsOnLogout(pPC);
	}

	return s_pfnCGObjPC_TimerSecTick(pPC);
}

void __fastcall CGObjMisc::MyCGObjChar_ChangeMotionState(CGObjChar* pSelf, void* /* dummy edx */, BYTE btNewMotionState, BYTE btUnk1, float fUnk2)
{
	if (pSelf->IsPC())
	{
		CGObjPC* pPC = (CGObjPC*)pSelf;

		CAbnormalStatusStorage& stat = pPC->GetAbnormalStatuses();

		if (btNewMotionState == MOTIONSTATE_KNOCKDOWN)
		{
			//1 is frostbiten
			if (stat.IsStatusActiveByIndex(14))
			{
				//Remove frostbiten effect..
				pPC->RemoveAbnormalStatus(14);
			}
		}


	}

	s_pfnCGObjChar_ChangeMotionState(pSelf, btNewMotionState, btUnk1, fUnk2);
}

int __fastcall CGObjMisc::MyCGObj_UpdateStun(void* pSelf, void* /* dummy edx */, BYTE btType, int a3)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	LOG_WRITE(LOG_WARNING, "%s - ret addr 0x%x type %d a3 = %d", __FUNCTION__, dwRetAddr, btType, a3);

	if (dwRetAddr == 0x4a4444)
	{
		LOG_WRITE(LOG_WARNING, "%s - override, 0x4a5692 ret addr type = %d!", __FUNCTION__, btType);
		return 9;
	}

	return s_pfnCGObj_UpdateStun(pSelf, btType, a3);
}