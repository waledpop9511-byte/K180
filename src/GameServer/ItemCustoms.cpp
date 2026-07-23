#include "pch.h"
#include "ItemCustoms.h"
#include "GObjPC.h"
#include "DbMgr.h"
#include "GItem.h"
#include "RefDataManager.h"
#include "../SilkCommonLib/RemodelUtility.h"

//CItemCustoms::FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT CItemCustoms::s_pfnCGObj_GetCurItemStackCount;
//CItemCustoms::FN_CGOBJ_UPDATE_ITEM_STACK_COUNT CItemCustoms::s_pfnCGObj_UpdateCurItemStackCount;
//CItemCustoms::FN_CGOBJ_RELOAD_MAGAZINE CItemCustoms::s_pfnCGObj_ReloadMagazine;
//CItemCustoms::FN_ADD_ITEM_EXT CItemCustoms::s_pfnOrigCGObjPC_AddItem_EXT;
CItemCustoms::FN_ITEM_GET_RAND_VARIANCE_PROB CItemCustoms::s_pfnOrigItemGetRandVarianceProb;
//CItemCustoms::FN_DROP_ITEM_AT_POS CItemCustoms::s_pfnDropItemAtPos;

CItemCustoms::FN_CGOBJ_IS_GOLD CItemCustoms::s_pfnCGObj_IsGold;
CItemCustoms::FN_CGOBJNPC_ON_DEAD_DROPITEMS CItemCustoms::s_pfnCGObjNPC_OnDead_DropItems;
CGObjPC* CItemCustoms::spLastMobKiller = NULL;

//CGItemExpendable
#define FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT_OFFSET						0x0049A150

//CGItemExpendable
#define FN_CGOBJ_UPDATE_ITEM_STACK_COUNT_OFFSET							0x0049A160

#define FN_CGOBJ_RELOAD_MAGAZINE_OFFSET									0x004EC340

#define FN_CGOBJ_GET_ITEM_STACK_COUNT_FOR_DISABLE_AMMO_RET_OFFSET		0x004EC2DF
#define FN_CGOBJ_UPDATE_ITEM_STACK_COUNT_FOR_DISABLE_AMMO_RET_OFFSET	0x004EC2F6

#define FN_CGOBJPC_ADD_ITEM_EXT_FN_OFFSET								0x004EE370
#define FN_CGOBJPC_ADD_ITEM_EXT_FROM_BA_RET_ADDR						0x006691D9



#define FN_ITEM_GET_RAND_VARIANCE_PROB_OFFSET							0x00729280
#define FN_DROP_ITEM_AT_POS_OFFSET										0x0048FA30

#define CGOBJ_IS_GOLD_FN_OFFSET							0x00483120
#define GOLD_DROP_IS_GOLD_CHECK_RET_ADDR				0x004C416B
#define CGOBJNPC_ONDEAD_DROP_ITEMS_FN_OFFSET			0x004C3F60


void CItemCustoms::Setup()
{
	//return;

#if 1 == 0
	s_pfnCGObj_GetCurItemStackCount = reinterpret_cast<FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT>(
		FN_CGOBJ_GET_CUR_ITEM_STACK_COUNT_OFFSET
		);

	s_pfnCGObj_UpdateCurItemStackCount = reinterpret_cast<FN_CGOBJ_UPDATE_ITEM_STACK_COUNT>(
		FN_CGOBJ_UPDATE_ITEM_STACK_COUNT_OFFSET
		);

	s_pfnCGObj_ReloadMagazine = reinterpret_cast<FN_CGOBJ_RELOAD_MAGAZINE>(
		FN_CGOBJ_RELOAD_MAGAZINE_OFFSET);

	s_pfnOrigCGObjPC_AddItem_EXT = reinterpret_cast<FN_ADD_ITEM_EXT>(
		FN_CGOBJPC_ADD_ITEM_EXT_FN_OFFSET);

	s_pfnOrigItemGetRandVarianceProb = reinterpret_cast<FN_ITEM_GET_RAND_VARIANCE_PROB>(
		FN_ITEM_GET_RAND_VARIANCE_PROB_OFFSET
		);
#endif


	//s_pfnDropItemAtPos = reinterpret_cast<FN_DROP_ITEM_AT_POS>(FN_DROP_ITEM_AT_POS_OFFSET);
	s_pfnCGObj_IsGold = reinterpret_cast<FN_CGOBJ_IS_GOLD>(CGOBJ_IS_GOLD_FN_OFFSET);
	s_pfnCGObjNPC_OnDead_DropItems = reinterpret_cast<FN_CGOBJNPC_ON_DEAD_DROPITEMS>(CGOBJNPC_ONDEAD_DROP_ITEMS_FN_OFFSET);


	DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnDropItemAtPos, CItemCustoms::MyDropItemAtPos);
	DetourAttach(&(PVOID&)s_pfnCGObj_IsGold, MyCGObj_IsGold);
	DetourAttach(&(PVOID&)s_pfnCGObjNPC_OnDead_DropItems, MyCGObjNPC_OnDead_DropItems);
	DetourTransactionCommit();
}


BOOL __fastcall CItemCustoms::MyCGObj_IsGold(IGObj* pObj, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	BOOL bRes = s_pfnCGObj_IsGold(pObj);

	if (dwRetAddr != GOLD_DROP_IS_GOLD_CHECK_RET_ADDR)
		return bRes;

	//The object is not gold.. we are not even interested in it.
	if (!bRes)
		return bRes;

	if (CItemCustoms::spLastMobKiller == NULL)
		return bRes;

	SPosInfo stPosInfo;
	CItemCustoms::spLastMobKiller->GetPosInfo(stPosInfo);

	SCustomExpRateRegionsDbRecord stCustomExp;
	bool bHasCustomExp = CRefDataManager::TryGetCustomExpRateInThisRegion(stPosInfo.wRegionID, stCustomExp);

	CGItem* pItem = (CGItem*)pObj;

	float fMultiplier = 1.0f;

	if (bHasCustomExp)
	{
		fMultiplier = (stCustomExp.fGoldRate < 1.0f) ? 1.0f : stCustomExp.fGoldRate;

		int nNewAmount = pItem->GetDurability() * fMultiplier;
		pItem->SetDurability(nNewAmount);

		return bRes;
	}

	//If no custom exp set, apply global ch / eu gold amount multiplier.
	bool bIsChina = CItemCustoms::spLastMobKiller->GetRefObjID() < 2000;
	SDropConfig* pstDropCfg = CConfigMgr::GetDropConfig();

	if (bIsChina)
	{
		//China
		fMultiplier = (pstDropCfg->fChGoldDropAmountMul < 1.0f) ? 1.0f : pstDropCfg->fChGoldDropAmountMul;
	}
	else
	{
		//Euro
		fMultiplier = (pstDropCfg->fEuGoldDropAmountMul < 1.0f) ? 1.0f : pstDropCfg->fEuGoldDropAmountMul;
	}

	int nNewAmount = pItem->GetDurability() * fMultiplier;
	pItem->SetDurability(nNewAmount);

	return bRes;
}

int __fastcall CItemCustoms::MyCGObjNPC_OnDead_DropItems(IGObj* pDead, void* /* dummy edx */, IGObj* pKiller)
{
	SPosInfo stPosInfo;
	pDead->GetPosInfo(stPosInfo);

	if (pKiller != NULL)
	{
		if (pKiller->IsPC())
			CItemCustoms::spLastMobKiller = (CGObjPC*)pKiller;
		else
		{
			CItemCustoms::spLastMobKiller = NULL;
			return s_pfnCGObjNPC_OnDead_DropItems(pDead, pKiller);
		}
	}
	else
	{
		CItemCustoms::spLastMobKiller = NULL;
		return s_pfnCGObjNPC_OnDead_DropItems(pDead, pKiller);
	}

#ifdef __ENABLE_CLEAR_STORAGE_TEST__
	if (pKiller != NULL && pKiller->IsPC())
	{
		CPcInstanceState* pState = g_pIDM->GetStateForPC((CGObjPC*)pKiller);

		if (pState != NULL && pState->GetBool(E_PC_INSTANCE_STATE_BOOL::BLOCK_DROPS_FROM_MOBS))
		{
			CGStorage* pStorageMain = pDead->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
			CGStorage* pStorageAvatar = pDead->GetStorage(E_STORAGE_TYPE::AVATAR_INVENTORY);

			if (pStorageMain != NULL)
				CGStorage::ClearStorage(pStorageMain);

			if (pStorageAvatar != NULL)
				CGStorage::ClearStorage(pStorageAvatar);
		}
	}
#endif
	return s_pfnCGObjNPC_OnDead_DropItems(pDead, pKiller);
}



void CItemCustoms::ApplyAmmoConsumptionDisablePatch()
{
	//Should be enough to check ret addr and always * do not consume ammo *
	//DetourTransactionBegin();

	//DetourAttach(&(PVOID&)s_pfnCGObj_GetCurItemStackCount, CItemCustoms::MyCGObj_GetCurItemStackCount);
	//DetourAttach(&(PVOID&)s_pfnCGObj_UpdateCurItemStackCount, CItemCustoms::MyCGObj_UpdateItemStackCount);
	//DetourAttach(&(PVOID&)s_pfnCGObj_ReloadMagazine, CItemCustoms::MyCGObj_ReloadMagazine);

	//DetourAttach(&(PVOID&)s_pfnOrigCGObjPC_AddItem_EXT, CItemCustoms::MyCGObjPC_AddItem_EXT);

	//DetourTransactionCommit();

	//printf("Item hooks are set");
}


#if 1 == 0
int __fastcall CItemCustoms::MyDropItemAtPos(
	void* pSelf, void* /* dummy edx */, int a2, int a3, int a4, __int16 a5, int a6, int a7, int a8, void* a9, int a10, __int16 a11, float a12, int a13, float a14, int a15, int a16
)
{
	IGObj* pObj = reinterpret_cast<IGObj*>(pSelf);

	//Fix zero or negative gold amount drop
	if (pObj->IsGold())
	{
		CGItem* pItem = reinterpret_cast<CGItem*>(pObj);
		if (pItem->GetDurability() <= 0)
			return	TRUE;
	}


	//return s_pfnDropItemAtPos(pSelf, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16);
}


int _fastcall CItemCustoms::MyCGObj_GetCurItemStackCount(IGObj* pSelf, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());

	if (dwRetAddr == FN_CGOBJ_GET_ITEM_STACK_COUNT_FOR_DISABLE_AMMO_RET_OFFSET)
	{
		LOG_WRITE(LOG_WARNING, "%s - return address = 0x%p", __FUNCTION__, REMODEL_GET_RETURN_ADDRESS());
		return 42; //magic
	}

	//return s_pfnCGObj_GetCurItemStackCount(pSelf);
}

void __fastcall CItemCustoms::MyCGObj_UpdateItemStackCount(IGObj* pSelf, void* /* dummy edx */, int nNewCount)
{
	DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());

	if (dwRetAddr == FN_CGOBJ_UPDATE_ITEM_STACK_COUNT_FOR_DISABLE_AMMO_RET_OFFSET)
	{
		LOG_WRITE(LOG_WARNING, "%s - return address = 0x%p", __FUNCTION__, REMODEL_GET_RETURN_ADDRESS());
		return;
	}

	//s_pfnCGObj_UpdateCurItemStackCount(pSelf, nNewCount);
}

BOOL __fastcall CItemCustoms::MyCGObj_ReloadMagazine(IGObj* pSelf, void* /* dummy edx*/, double a2, double a3, double a4, CGObjPC* pPC)
{
	LOG_WRITE(LOG_WARNING, "%s - return address = 0x%p", __FUNCTION__, REMODEL_GET_RETURN_ADDRESS());
	//return s_pfnCGObj_ReloadMagazine(pSelf, a2, a3, a4, pPC);
}

//Returns item ptr
LPVOID __fastcall CItemCustoms::MyCGObjPC_AddItem_EXT(
	CGObjPC* pSelf, void* /* dummy edx */, DWORD dwStorageType, LPCSTR lpszCodename, int nItemCount,
	DWORD& dwResultCode, BYTE  btUnk1, bool bRandomizeStats, //not sure actually
	DWORD dwUnk2, BYTE btPlusValue, DWORD dwUnk3, DWORD dwUnk4, DWORD dwUnk5, DWORD dwUnk6)
{
	LPVOID lpRes = s_pfnOrigCGObjPC_AddItem_EXT(pSelf, dwStorageType, lpszCodename, nItemCount,
		dwResultCode, btUnk1, bRandomizeStats, dwUnk2, btPlusValue, dwUnk3, dwUnk4, dwUnk5, dwUnk6);

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	LOG_WRITE(LOG_WARNING, "%s entered, ret addr = 0x%p CodeName = %s, Count = %d, pPlayer = %p, CharName = %s",
		__FUNCTION__, dwRetAddr,
		lpszCodename, nItemCount, pSelf, pSelf->GetCharName());

	if (dwRetAddr == FN_CGOBJPC_ADD_ITEM_EXT_FROM_BA_RET_ADDR)
	{
		printf("%s - Hey, we are giving item to player here ! Do stuff...", __FUNCTION__);
		//You have pPC, You have item codename, you have item reward count so u can know if the player is winner or not etc..

		if (nItemCount == 7)
		{
			//...
			CDbMgr::GetMiscDbSet()->CallArenaRewardSP(pSelf->GetDBID(), 1);
		}
	}
	//.text:006691A9                 mov     edx, [edx+22Ch] ba call
	return lpRes;
}

void CItemCustoms::ApplyUseItemExtHook()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnOrigCGObjPC_AddItem_EXT, CItemCustoms::MyCGObjPC_AddItem_EXT);
	DetourTransactionCommit();
}


double __stdcall MyItemGetRandVariance()
{
	int nRoundCount = 3;
	float fProb = 1.0f;
	double dResult;

	do
	{
		fProb = ((double)rand()) / SHRT_MAX;
		--nRoundCount;
	} while (nRoundCount);

	dResult = fProb;

	if (fProb > 1.0)
		dResult = fProb;

	LOG_WRITE(LOG_WARNING, "%s - res = %f", __FUNCTION__, dResult);
	return dResult;
}

void CItemCustoms::SetupItemRandVariance()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnOrigItemGetRandVarianceProb, MyItemGetRandVariance);
	DetourTransactionCommit();
}

#endif
