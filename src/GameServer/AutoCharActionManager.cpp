#include "pch.h"
#include "AutoCharActionManager.h"
#include "GObjPC.h"
#include "GItem.h"
#include "ConfigMgr.h"
#include "MsgStreamBuffer.h"

#include "PcInstanceState.h"
#include "InstanceDataManager.h"
#include "NetHelper.h"

CAutoCharActionManager::FN_CGOBJPC_HANDLE_MSG CAutoCharActionManager::s_pfnCGObjPC_HandleItemUseReq;

#define FN_CGOBJPC_HANDLE_ITEM_USE_REQ_OFFSET		0x00510980

void CAutoCharActionManager::Setup()
{
	s_pfnCGObjPC_HandleItemUseReq = reinterpret_cast<FN_CGOBJPC_HANDLE_MSG>(
		FN_CGOBJPC_HANDLE_ITEM_USE_REQ_OFFSET
		);
}


void CAutoCharActionManager::UseRepairHammer(CGObjPC* pPC)
{
#define ADHOC_START_REPAIR_SLOT		0
#define ADHOC_END_REPAIR_SLOT		7

#define ADHOC_START_INV_SLOT		12
#define ADHOC_END_INV_SLOT			(13 + 96)

	try
	{
		SMiscConfig* pstMiscConfig = CConfigMgr::GetMiscConfig();
		if (!pstMiscConfig->bAutoRepairHammerEnable)
			return;

		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
		if (pState == NULL)
			return;

		if (pstMiscConfig->bAutoRepairHammerRequirePremium)
		{
			bool bHasPremiumSub = pState->GetBool(
				E_PC_INSTANCE_STATE_BOOL::HAS_PREMIUM_SUBSCRIPTION
			);

			//Premium required, but player does not have it.
			if (!bHasPremiumSub)
				return;
		}

		//First, find a repair hammer item in the players inventory.
		CGItem* pRepairHammer = NULL;
		int nRepairHammerSlot = -1;

		for (int nSlotIndex = ADHOC_START_INV_SLOT; nSlotIndex < ADHOC_END_INV_SLOT; nSlotIndex++)
		{
			CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(nSlotIndex);
			if (pItem == NULL)
				continue;

			const char* szCodeName128 = pItem->GetCodeName();
			if (strcmp(szCodeName128, pstMiscConfig->strAutoRepairHammerCodeName.c_str()) == 0)
			{
				pRepairHammer = pItem;
				nRepairHammerSlot = nSlotIndex;
				break;
			}
		}

		//This player does not have a repair hammer..
		if (pRepairHammer == NULL)
			return;

		bool bMustRepair = false;

		for (int nSlotIndex = ADHOC_START_REPAIR_SLOT; nSlotIndex < ADHOC_END_REPAIR_SLOT; nSlotIndex++)
		{
			CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(nSlotIndex);

			//No item at this slot.
			if (pItem == NULL)
				continue;

			if (nSlotIndex == 7 && !pItem->IsShield())
				continue;

			//printf("slot = %d, codename = %s, durability = %d\n", nSlotIndex, pItem->GetCodeName(), pItem->GetDurability());

			if (pItem->IsEquip())
			{
				if (pItem->GetDurability() <= pstMiscConfig->nAutoRepairHammerMinItemDur)
				{
					bMustRepair = true;
					break;
				}
			}
		}

		//No item found that needs to be repaired.
		if (!bMustRepair)
			return;

		CMsgStreamBuffer* pMsg = NEWMSG(0x704C, true);

		pMsg->Write<BYTE>((BYTE)nRepairHammerSlot);
		pMsg->Write<WORD>(pRepairHammer->GetTypeID());

		//CNetHelper::SendMsgToPC(pPC, pMsg);

		s_pfnCGObjPC_HandleItemUseReq(pPC, pMsg);

		FREEMSG(pMsg);
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception while using repair hammer", __FUNCTION__);
	}
}