#include "pch.h"
#include "Enchant_Reinforce.h"
#include "AlchemyMisc.h"
#include "IGObj.h"
#include "GItem.h"
#include "InstanceItem.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "DbMgr.h"
#include "ShardDBSet.h"

CEnchant_Reinforce::FN_Execute CEnchant_Reinforce::s_pfnExecute;

#define LUCKY_POWDER_CODENAME			"ITEM_ETC_ARCHEMY_REINFORCE_PROB_UP_A_01"

struct
{
	BYTE btLastPlusBeforeExec;
	BYTE btLastPlusAfterExec;
	BYTE btLastItemPlusSlotIdx;

	void Reset()
	{
		btLastPlusBeforeExec = -1;
		btLastPlusAfterExec = -1;
		btLastItemPlusSlotIdx = -1;
	}
} exec_data;

void CEnchant_Reinforce::OnBeforeExecuteWithSpecialLuckyPowder()
{
	MEMUTIL_WRITE_VALUE(BYTE, 0x00506CF4 + 2, 100);
}

void CEnchant_Reinforce::OnAfterExecuteWithSpecialLuckyPowder(CGObjPC* pPC, CGItem* pEnchantTargetItem)
{
	MEMUTIL_WRITE_VALUE(BYTE, 0x00506CF4 + 2, 5); //restore to original value (after +5 items can be destroyed/fucked dur)

	if (exec_data.btLastPlusAfterExec < exec_data.btLastPlusBeforeExec)
	{
		CInstanceItem* pItemInstance = pEnchantTargetItem->GetInstance();
		BYTE btNewPlus = (BYTE)exec_data.btLastPlusBeforeExec == 0 ? 0 : exec_data.btLastPlusBeforeExec - 1;
		pItemInstance->SetPlus(btNewPlus);
		pEnchantTargetItem->RefreshItemStats();

		CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
		pMsg->Write<BYTE>(exec_data.btLastItemPlusSlotIdx);
		pMsg->Write<BYTE>(2); //flag opt lvl
		pMsg->Write<BYTE>((BYTE)btNewPlus);
		pPC->SendMsgToPeer(pMsg);

		CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

		char szQuery[256] = { 0 };
		sprintf(szQuery, "UPDATE _Items SET OptLevel = %d WHERE ID64 = %lld",
			btNewPlus, pItemInstance->GetItemID64());

		if (!pShardDbSet->TryExecNonQuery(szQuery))
			LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
				__FUNCTION__, szQuery);

	}
}

WORD __fastcall CEnchant_Reinforce::MyExecute(CEnchant_Reinforce* pEnchant, void* /* dummy edx */, WORD& wResCode)
{
	CGObjPC* pPC = pEnchant->pPC;

	SEnchantItemInfo& stTargetItem = CAlchemyMisc::GetEnchantItemInfo(pPC, 0);
	SEnchantItemInfo& stElixirItem = CAlchemyMisc::GetEnchantItemInfo(pPC, 1);
	SEnchantItemInfo& stLuckItem = CAlchemyMisc::GetEnchantItemInfo(pPC, 3); 

	if (stLuckItem.bIsSet)
	{
		//todo: maybe need to check if no haz astral (recovery)
		if (strcmp(stLuckItem.pItem->GetCodeName(), LUCKY_POWDER_CODENAME) == 0)
		{
			CInstanceItem* pInstItem = (CInstanceItem*)stTargetItem.pItem->GetInstance();

			//===================================================
			//Save-up some basic item data before the enchancement gets executed
			exec_data.btLastPlusBeforeExec = pInstItem->GetPlus();
			exec_data.btLastItemPlusSlotIdx = stTargetItem.nSlotIndex;

			//===================================================
			CEnchant_Reinforce::OnBeforeExecuteWithSpecialLuckyPowder();

			WORD wRes = s_pfnExecute(pEnchant, wResCode);

			//===================================================
			//Save new item plus after enchancement complete
			exec_data.btLastPlusAfterExec = pInstItem->GetPlus();

			//Perform actions needed
			CEnchant_Reinforce::OnAfterExecuteWithSpecialLuckyPowder(pEnchant->pPC, (CGItem*)stTargetItem.pItem);

			exec_data.Reset();

			//===================================================
			return wRes;
		}
	}

#if 0 
	for (int i = 0; i < 5; i++)
	{
		SEnchantItemInfo& stItemInfo = CAlchemyMisc::GetEnchantItemInfo(pPC, i);
		LOG_WRITE(LOG_WARNING, "%s -> idx = %d, nSlotIndex = %d, pItem = 0x%x (%s), IsSet = %d\n",
			__FUNCTION__, i, stItemInfo.nSlotIndex, stItemInfo.pItem,
			(stItemInfo.bIsSet) ? stItemInfo.pItem->GetCodeName() : "<Not set>",
			stItemInfo.bIsSet);
	}
#endif

	return s_pfnExecute(pEnchant, wResCode);
}

void CEnchant_Reinforce::Initialize()
{
	exec_data.Reset();

	s_pfnExecute =  reinterpret_cast<CEnchant_Reinforce::FN_Execute>(0x00506090);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnExecute, CEnchant_Reinforce::MyExecute);
	DetourTransactionCommit();
	//REMODEL_GET_VIRTUAL_FN_BY_IDX(this, WORD(__thiscall*)(CEnchant*, int nSlotIndex, IGObj * pItem), 0);
}