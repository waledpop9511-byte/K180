#include "pch.h"
#include "NetMsgBuilder.h"
#include "MsgStreamBuffer.h"
#include "GItem.h"
#include "InstanceItem.h"
#include "GObjPC.h"
#include "NetHelper.h"

#include "../SilkAddonLib/DbTriggerActionsDef.h"


//NOTE: This msg (pChatUpdateMsg) needs to be sent to shard mgr so it can broadcast to all the players online
CMsgStreamBuffer* CNetMsgBuilder::BuildChatItemLinkMsg(CGObjPC* pItemOwner, CMsgStreamBuffer* pItemInfoReq, CMsgStreamBuffer* pChatUpdateMsg)
{
	int nItemCount = pItemInfoReq->Read<int>();
	

	//Append item count to 'final' msg that will be broadcasted to players
	pChatUpdateMsg->Write<int>(nItemCount);

	for (int i = 0; i < nItemCount; i++)
	{
		BYTE btSlotIndex = pItemInfoReq->Read<BYTE>();

		CGItem* pItem = (CGItem*)pItemOwner->GetItemAtStorageSlot(btSlotIndex);
		if (pItem == NULL)
		{
			LOG_WRITE(LOG_ERROR, "%s - pItem == NULL !", __FUNCTION__);
			return NULL;
		}

		LOG_WRITE(LOG_WARNING, "%s - found item %s, begin append info...\n", __FUNCTION__, pItem->GetCodeName());
		
		//NOTE/TODO: Very hacky way (find a better solution to determine item data length)
		CMsgStreamBuffer* pTmpMsg = CNetHelper::AllocMsg(0x1234, false);
		pItem->WriteItemDataToMsg(pTmpMsg, 1);
		int nItemDataLen = pTmpMsg->GetWritePos();
		CNetHelper::FreeMsg(pTmpMsg);

		LOG_WRITE(LOG_WARNING, "%s - item idx %d, data length = %d", __FUNCTION__, i, nItemDataLen);

		//Length if item data 
		pChatUpdateMsg->Write<int>(nItemDataLen);
		pItem->WriteItemDataToMsg(pChatUpdateMsg, 1);
	}
}

CMsgStreamBuffer* CNetMsgBuilder::BuildItemUpdate_StoragePC_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity)
{
	CMsgStreamBuffer* pMsg = CNetHelper::AllocMsg(0x7034, true);
	pMsg->Write<BYTE>(0);	//SP_UPDATE_SLOTS_INV
	pMsg->Write<BYTE>(btSourceSlot);
	pMsg->Write<BYTE>(btTargetSlot);
	pMsg->Write<WORD>(wQuantity);
	return pMsg;
}

CMsgStreamBuffer* CNetMsgBuilder::BuildItemUpdate_StorageChest_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity, int nNpcGID)
{
	CMsgStreamBuffer* pMsg = CNetHelper::AllocMsg(0x7034, true);
	pMsg->Write<BYTE>(1);	//SP_UPDATE_SLOTS_CHEST
	pMsg->Write<BYTE>(btSourceSlot);
	pMsg->Write<BYTE>(btTargetSlot);
	pMsg->Write<WORD>(wQuantity);
	pMsg->Write<int>(nNpcGID);
	return pMsg;
}

CMsgStreamBuffer* CNetMsgBuilder::BuildItemUpdate_CosInventory_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity, int nCosGID)
{
	CMsgStreamBuffer* pMsg = CNetHelper::AllocMsg(0x7034, true);
	pMsg->Write<BYTE>(16); //SP_UPDATE_SLOTS_INV_COS
	pMsg->Write<int>(nCosGID);
	pMsg->Write<BYTE>(btSourceSlot);
	pMsg->Write<BYTE>(btTargetSlot);
	pMsg->Write<WORD>(wQuantity);
	return pMsg;
}


CMsgStreamBuffer* CNetMsgBuilder::BuildSetClothesMsg(CGObjPC* pPC, std::string strCharName, BYTE btClothID)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<int>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_CLOTH);
	pMsg->WriteStringA(strCharName);
	pMsg->Write<BYTE>(btClothID);
	return pMsg;
}

void CNetMsgBuilder::SendTopMsg(CGObjPC* pPC, std::wstring msg, BYTE eType)
{
	CMsgStreamBuffer* pNoticeMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pNoticeMsg->Write<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::Enum>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_TOP_MESSAGE);
	pNoticeMsg->WriteStringW(msg);
	pNoticeMsg->Write<BYTE>(eType);
	pPC->SendMsgToPeer(pNoticeMsg);
}

void CNetMsgBuilder::SendBottomMsg(CGObjPC* pPC, std::wstring msg)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::Enum>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_BOTTOM_MSG);
	pMsg->WriteStringW(msg);
	pPC->SendMsgToPeer(pMsg);
}

void CNetMsgBuilder::SendSysMsg(CGObjPC* pPC, std::wstring msg, DWORD dwColor, int nFontSize)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::Enum>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_SYS_MESSAGE);
	pMsg->WriteStringW(msg);
	pMsg->Write<DWORD>(dwColor);
	pMsg->Write<int>(nFontSize);
	pPC->SendMsgToPeer(pMsg);

}

CMsgStreamBuffer* CNetMsgBuilder::BuildSetIconMsg(CGObjPC* pPC, SInstantCharIconDbRecord stRecord)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::Enum>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_CHAR_ICON);
	pMsg->WriteStringA(std::string(stRecord.szCharName));
	pMsg->Write<BYTE>(stRecord.btIconType);
	pMsg->Write<int>(stRecord.nRefIconID);
	return pMsg;
}