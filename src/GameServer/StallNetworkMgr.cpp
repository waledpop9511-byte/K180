#include "pch.h"
#include "StallNetworkMgr.h"
#include "MsgStreamBuffer.h"
#include "ObjMgr.h"
#include "NetHelper.h"
#include "GObjPC.h"
#include "GItem.h"
#include "InstanceItem.h"
#include "GStorage.h"
#include "STypeID.h"
#include "FleaMarket.h"
#include "NewNet.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"

CStallNetworkMgr g_StallNetworkMgr;

#define MSGID_STALLNET_SEARCH_REQ		0x7461
#define MSGID_STALL_UNK_0x7462			0x7462 //prolly search related..
#define MSGID_STALLNET_SEARCH_ACK		0xB461
#define MSGID_STALLNET_BUY_REQ			0x7463
#define MSGID_STALLNET_BUY_ACK			0xB463

#define MSGID_STALL_UPDATE_REQ			0x70BA


struct SBuyItemArgs
{
	CGObjPC* pBuyer;
	CGObjPC* pSeller;
	BYTE btStallSlotIdx;
};

void CStallNetworkMgr::Initialize()
{
	m_nLastSaleID = 0;
}


bool CStallNetworkMgr::HandleMsg(CMsgStreamBuffer* pMsg)
{
	const int nOldReadPos = pMsg->GetReadPos();
	const WORD wMsgID = pMsg->GetID();
	pMsg->SetReadPos(6); //data start

	if (wMsgID == MSGID_STALL_UNK_0x7462)
	{
		return true;
	}

	if (wMsgID == MSGID_STALLNET_BUY_REQ)
	{
		this->CleanupSales();

		int nCharID = pMsg->Read<int>(); //custom, added by filter
		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nCharID);
		if (pPC == NULL)
			return true;

		int nSaleID = pMsg->Read<int>();
		BYTE btUnk = pMsg->Read<BYTE>();
		DWORD64 qwPrice = pMsg->Read<DWORD64>();
		WORD wQuantity = pMsg->Read<WORD>();
		BYTE btDegree = pMsg->Read<BYTE>();
		DWORD64 qwPrice2 = pMsg->Read<DWORD64>();

		//LOG_WRITE(LOG_WARNING, "STALLNET_BUY_REQ -> char %d sale id %d price1 %llu price2 %llu",
		//	nCharID, nSaleID, qwPrice, qwPrice2);

		SStallNetItemSaleData sale;
		if (g_StallNetworkMgr.TryGetSaleData(sale, nSaleID))
		{
			CGObjPC* pSellerPC = CObjMgr::GetPlayerByDBID(sale.nSellerCharID);
			if (pSellerPC == NULL)
				return true;

			//check if enough gold & have empty slot
			CGStorage* pBuyerStorage = pPC->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
			if (pBuyerStorage == NULL)
				return true;

			BYTE btFirstEmptySlot = pBuyerStorage->GetFirstEmptySlot(13);
			if (btFirstEmptySlot <= 0 || btFirstEmptySlot >= 0xFE)
				return true;

			if (pPC->GetRemainGold() < sale.qwPrice)
				return true;


			//LOG_WRITE(LOG_WARNING, "Buying = %s, Selling = %s, StallSlot %d", pPC->GetCharName(), pSellerPC->GetCharName(), sale.btSellerStallSlotIdx);
			g_StallNetworkMgr.BuyItem(pPC, pSellerPC, sale.btSellerStallSlotIdx, sale.qwPrice);

			CMsgStreamBuffer* pAck = pPC->AllocMsgForPeer(MSGID_STALLNET_BUY_ACK);
			pAck->Write<BYTE>(1); //success 
			pPC->SendMsgToPeer(pAck);
		}
		else
		{
			//Notify player that the stall which he buying from was modified so not valid..
		}
		
		return true;
	}

	if (wMsgID == MSGID_STALLNET_SEARCH_REQ)
	{
		//Perform cleanup
		this->CleanupSales();

		//custom, char dbid inserted to beginning of this packet by FILTER (but ye can also do with client later)
		int nCharDBID = pMsg->Read<int>();

		BYTE btSearchType = pMsg->Read<BYTE>();
		BYTE btPageIndex = pMsg->Read<BYTE>();
		int nTidGroupID = pMsg->Read<int>();
		BYTE btDegree = pMsg->Read<BYTE>();

		STypeID tid(0);
		CRefDataManager::TryGetRefFmnTidGroupMap(tid, nTidGroupID);

		//LOG_WRITE(LOG_WARNING, "MSGID_STALLNET_SEARCH_REQ - session %d type %d idx %d tidgrp %d (0x%x) deg %d tid %s",
		//	pMsg->GetSessionID(), btSearchType, btPageIndex, nTidGroupID,nTidGroupID, btDegree, tid.Dump().c_str());

		pMsg->SetReadPos(pMsg->GetWritePos()); //seek to end to prevent dc

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nCharDBID);
		if (pPC == NULL)
			return true;

		CMsgStreamBuffer* pAck = pPC->AllocMsgForPeer(MSGID_STALLNET_SEARCH_ACK);

		//======================================================================================
		//Page system
		const int ITEMS_PER_PAGE = 15;
		__STALL_NET_MGR_ITEM_SALE_DATA_LST allSales = g_StallNetworkMgr.GetSales(tid, btDegree);

		int totalSales = (int)allSales.size();
		int totalPages = (totalSales + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
		btPageIndex = std::min<BYTE>(btPageIndex, totalPages - 1); //prevent out of bounds

		int startIndex = btPageIndex * ITEMS_PER_PAGE;
		int endIndex = std::min<int>(startIndex + ITEMS_PER_PAGE, totalSales);

		__STALL_NET_MGR_ITEM_SALE_DATA_LST::iterator it = allSales.begin();
		std::advance(it, startIndex);

		int count = 0;
		__STALL_NET_MGR_ITEM_SALE_DATA_LST lstSales;

		while (it != allSales.end() && count < ITEMS_PER_PAGE)
		{
			lstSales.push_back(*it);
			++it;
			++count;
		}

		//End page system
		//======================================================================================

		pAck->Write<BYTE>(1);				//result, 1 = ok
		pAck->Write<BYTE>(lstSales.size());
		pAck->Write<BYTE>(totalPages);		

		__STALL_NET_MGR_ITEM_SALE_DATA_LST_IT it2 = lstSales.begin();
		for (; it2 != lstSales.end(); it2++)
		{
			SStallNetItemSaleData sale = *it2;
			CGObjPC* pSeller = CObjMgr::GetPlayerByDBID(sale.nSellerCharID);
			if (pSeller == NULL)
			{
				g_StallNetworkMgr.RemoveSaleDataBySellerCharID(sale.nSellerCharID);
				continue;
			}

			CGStorage* pSellerStorage = pSeller->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
			if (pSellerStorage == NULL)
				continue;

			CGItem* pItem = (CGItem*)pSeller->GetItemAtStorageSlot(sale.btSellerItemSlotIdx);
			if (pItem == NULL)
				continue;

			pItem->AppendItemDataToMsg(pAck);

			STypeID itemTID = STypeID(pItem->GetTypeID());

			pAck->Write<int>(sale.nSaleID);
			pAck->WriteStringA(sale.strSellerName);
			pAck->Write<BYTE>(sale.btUnk);
			pAck->Write<WORD>(sale.wQuantity);
			pAck->Write<BYTE>(sale.btLevel);
			pAck->Write<DWORD64>(sale.qwPrice);
			pAck->Write<DWORD64>(sale.qwMaybeTime);
		}

		//DumpMainProcMsg5(pAck);
		pPC->SendMsgToPeer(pAck);

		return true;
	}

	if (wMsgID == MSGID_STALL_UPDATE_REQ)
	{
		BYTE btUpdateType = pMsg->Read<BYTE>();

		//opening & modifying
		if (btUpdateType == 5) //open/close
		{
			//Read char id appended by filter from end of msg and remove that charid from packet after
			//pMsg->Dump();

			bool bIsOpen = pMsg->Read<bool>();

			pMsg->SetReadPos(pMsg->GetWritePos() - 8);
			int nCharDBID = pMsg->Read<int>();
			pMsg->SetReadPos(6);
			pMsg->SetWritePos(pMsg->GetWritePos() - 8);

			//Need to execute handler
			CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nCharDBID);

			if(pPC != NULL)
				CNewNet::ExecHandlerForPC(pPC, pMsg);
			
			if (!bIsOpen && pPC != NULL)
				g_StallNetworkMgr.RemoveSaleDataBySellerCharID(pPC->GetDBID());

			if (bIsOpen && pPC != NULL)
			{
				CFleaMarket* pFleaMarket = pPC->GetFleaMarket();

				if (pFleaMarket == NULL)
				{
					LOG_WRITE(LOG_WARNING, "pFleaMarket == NULL , line %d", __LINE__);
					return true;
				}

				//======================================================================================
				//Update sales
				g_StallNetworkMgr.RemoveSaleDataBySellerCharID(pPC->GetDBID());

				for (int i = 0; i < 10; i++)
				{
					SFleaMarketSlot slot = pFleaMarket->arrSlots[i];
					if (!slot.IsUsed())
						continue;

					CGItem* pItem = slot.GetItem();
					if (pItem == NULL)
						continue;

					if (pItem->GetInstance() == NULL || pItem->GetRefObj() == NULL)
						continue;

					SStallNetItemSaleData sale;

					sale.nSaleID = -1; //set on add
					sale.strSellerName = pPC->GetCharName();
					sale.btUnk = 0; //deg (?)
					sale.wQuantity = slot.GetQuantity();
					sale.btLevel = pItem->GetItemDegree(); //this is NOT opt level, this is like degree i think
					sale.qwPrice = slot.GetPrice();
					sale.qwMaybeTime = 1;

					sale.nSellerCharID = pPC->GetDBID();
					sale.btSellerItemSlotIdx = slot.GetSellerInvSlotIndex();
					sale.btSellerStallSlotIdx = i;
					sale.nUniqueItemID = 0;

					g_StallNetworkMgr.AddSaleData(sale);

					//LOG_WRITE(LOG_WARNING, "Added sale data, slot idx %d char %d item = 0x%x", sale.btSellerItemSlotIdx, sale.nSellerCharID, slot.GetItem());
				}
				//======================================================================================
				//Need to rebuild this msg because cant pass to gs with extra 4 bytes... 
				
			}
			return true;
		}
	}


	pMsg->SetReadPos(nOldReadPos);
	return false;
}

bool CStallNetworkMgr::TryGetSaleData(SStallNetItemSaleData& result, int nSaleID)
{
	__STALL_NET_MGR_ITEM_SALE_DATA_LST_IT it = m_lstSaleData.begin();
	for (; it != m_lstSaleData.end(); it++)
	{
		SStallNetItemSaleData cur = *it;
		if (cur.nSaleID == nSaleID)
		{
			result = cur;
			return true;
		}
	}
	return false;
}

void CStallNetworkMgr::AddSaleData(SStallNetItemSaleData& data)
{
	++m_nLastSaleID;
	int nSaleID = m_nLastSaleID;

	data.nSaleID = nSaleID;
	m_lstSaleData.push_back(data);
}

void CStallNetworkMgr::RemoveSaleDataBySellerCharID(int nCharID)
{
	__STALL_NET_MGR_ITEM_SALE_DATA_LST_IT it = m_lstSaleData.begin();
	while (it != m_lstSaleData.end())
	{
		if (it->nSellerCharID == nCharID)
			it = m_lstSaleData.erase(it);
		else
			++it;
	}
}

//todo: pages, categories etc
__STALL_NET_MGR_ITEM_SALE_DATA_LST CStallNetworkMgr::GetSales(STypeID tid, BYTE degree)
{
	degree = std::max<int>(1, degree);
	//LOG_WRITE(LOG_WARNING, "Searching degree %d items", degree);

	__STALL_NET_MGR_ITEM_SALE_DATA_LST result;
	__STALL_NET_MGR_ITEM_SALE_DATA_LST_IT it = m_lstSaleData.begin();
	for (; it != m_lstSaleData.end(); it++)
	{
		SStallNetItemSaleData sale = *it;
		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(sale.nSellerCharID);
		if (pPC == NULL)
			continue;
		
		CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(sale.btSellerItemSlotIdx);
		if (pItem == NULL)
			continue;
		
		STypeID itemTID = pItem->GetTypeID();
		//LOG_WRITE(LOG_WARNING, "0x%x, %s, cgitem degree %d [Search tid %s, my tid %s]", pItem, pItem->GetCodeName(), pItem->GetItemDegree(),
		//	tid.Dump().c_str(), itemTID.Dump().c_str());
	
		
		//Only check first 3 type IDs
		if (pItem->IsExpendables() || pItem->IsContainerSummon() || pItem->IsSummonScroll()) //probably, also pets and some other groups like scrolls 
		{
			if (itemTID.GetFirstGroup() == tid.GetFirstGroup() && itemTID.GetSecondGroup() == tid.GetSecondGroup()
				&& itemTID.GetThirdGroup() == tid.GetThirdGroup()
				&& pItem->GetItemDegree() == degree)
			{
				result.push_back(sale);
			}
		}
		else
		{
			//Check all 4 type ids
			if (itemTID.GetFirstGroup() == tid.GetFirstGroup() && itemTID.GetSecondGroup() == tid.GetSecondGroup()
				&& itemTID.GetThirdGroup() == tid.GetThirdGroup() && itemTID.GetFourthGroup() == tid.GetFourthGroup()
				&& pItem->GetItemDegree() == degree)
			{
				result.push_back(sale);
			}
		}
	}
	return result;
}


void CStallNetworkMgr::BuyItem(CGObjPC* pBuyer, CGObjPC* pSeller, BYTE btStallSlotIdx, long long qwPrice)
{
#define OBJ_DISTANCE_CHECK_PATCH_OFFSET		0x0052B255
#define OBJ_DISTANCE_CHECK_PATCH_OFFSET_2	0x0051634A	
#define OBJ_DISTANCE_CHECK_PATCH_OFFSET_3	0x005163CC

#define ADHOC_INV_START_SLOT 13

	enum E_INV_UPDATE_TYPE { SP_ADD_ITEM_BY_SERVER = 14 };
	char arrObjDistCheckOrigPayload[] = { 0x0F, 0x85, 0x1C, 0x04, 0x00, 0x00 }; //jne 0x0052B677
	char arrObjDistCheckOrigPayload2[] = { 0x0F, 0x85, 0xFA, 0x00, 0x00, 0x00 }; //jne 0x0051644a


	CGStorage* pStorage = pBuyer->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
	if (pStorage == NULL)
		return;

	//Seller has no stall open
	CFleaMarket* pMarket = pSeller->GetFleaMarket();
	if (pMarket == NULL)
		return;

	//The stall is 'being modified'
	if (!pMarket->IsOpen())
		return;

	//The slot is empty
	SFleaMarketSlot stallSlot = pMarket->arrSlots[btStallSlotIdx];
	if (!stallSlot.IsUsed())
		return;

	//Item is null ??
	CGItem* pItem = stallSlot.GetItem();
	if (pItem == NULL)
		return;

	CPcInstanceState* pBuyerPcState = g_pIDM->GetStateForPC(pBuyer);
	if (pBuyerPcState == NULL)
		return;

	//Temporaly disable object selection distance check
	MEMUTIL_NOP(OBJ_DISTANCE_CHECK_PATCH_OFFSET, sizeof(arrObjDistCheckOrigPayload));
	MEMUTIL_NOP(OBJ_DISTANCE_CHECK_PATCH_OFFSET_2, sizeof(arrObjDistCheckOrigPayload2));
	MEMUTIL_WRITE_VALUE(BYTE, OBJ_DISTANCE_CHECK_PATCH_OFFSET_3, MEMUTIL_ASM_OPCODE_SHORT_JUMP); //JMP 0x005163D5

	//Buyer has to select the seller stall
	CMsgStreamBuffer* pSelectStallMsg = CNetHelper::AllocMsg(0x7045, false);
	pSelectStallMsg->Write<int>(pSeller->GetGameID());
	CNewNet::ExecHandlerForPC(pBuyer, pSelectStallMsg);
	pBuyerPcState->SetBool(E_PC_INSTANCE_STATE_BOOL::STALLNET_BLOCK_STALL_TALK_ACK, false);

	//Stall talk request
	pBuyerPcState->SetBool(E_PC_INSTANCE_STATE_BOOL::STALLNET_BLOCK_STALL_TALK_ACK, true);
	CMsgStreamBuffer* pStallTalkReqMsg = CNetHelper::AllocMsg(0x70B3, false);
	pStallTalkReqMsg->Write<int>(pSeller->GetGameID());
	CNewNet::ExecHandlerForPC(pBuyer, pStallTalkReqMsg);

	//LOG_WRITE(LOG_WARNING, "Buyer's pFleaMarket = 0x%x sellers = 0x%x", pBuyer->GetFleaMarket(), pSeller->GetFleaMarket());

	BYTE btBuyerInvTargetSlot = pStorage->GetFirstEmptySlot(ADHOC_INV_START_SLOT);

	//Send actual stall buy packet
	CMsgStreamBuffer* pNewMsg = CNetHelper::AllocMsg(0x70B4, false);
	pNewMsg->Write<BYTE>(btStallSlotIdx);
	CNewNet::ExecHandlerForPC(pBuyer, pNewMsg);

	//======================================================================================
	//Update buyer inventory with the purchached item
	//del 'old first'

	//Not needed now... but i just keep it for reference
#if 0
	CMsgStreamBuffer* pInvUpdateMsg = pBuyer->AllocMsgForPeer(0xB034);
	pInvUpdateMsg->Write<BYTE>(1); //success

	pInvUpdateMsg->Write<BYTE>(E_INV_UPDATE_TYPE::SP_ADD_ITEM_BY_SERVER); //SP_ADD_ITEM_BY_SERVER
	pInvUpdateMsg->Write<BYTE>(btBuyerInvTargetSlot);
	pInvUpdateMsg->Write<BYTE>(1); //reason

	pItem->AppendItemDataToMsg(pInvUpdateMsg);
	pBuyer->SendMsgToPeer(pInvUpdateMsg);
#endif
	//======================================================================================
	//Unselect seller's stall

#if 0
	CMsgStreamBuffer* pUnselectStallMsg = CNetHelper::AllocMsg(0x704B, false);
	pUnselectStallMsg->Write<int>(pSeller->GetGameID());
	CNewNet::ExecHandlerForPC(pBuyer, pUnselectStallMsg);
	Sleep(ADHOC_MSG_SLEEP_INTERVAL_MS);
#endif

	CMsgStreamBuffer* pStallLeaveReq = CNetHelper::AllocMsg(0x70B5, false);
	pStallLeaveReq->Write<int>(pSeller->GetGameID());
	CNewNet::ExecHandlerForPC(pBuyer, pStallLeaveReq);

	//Take gold from buyer
	pBuyer->OffsetGold(-qwPrice, 0, true, true);

	//Patch to original object selection distance
	MEMUTIL_WRITE_POINTER(OBJ_DISTANCE_CHECK_PATCH_OFFSET, &arrObjDistCheckOrigPayload, sizeof(arrObjDistCheckOrigPayload));
	MEMUTIL_WRITE_POINTER(OBJ_DISTANCE_CHECK_PATCH_OFFSET_2, &arrObjDistCheckOrigPayload2, sizeof(arrObjDistCheckOrigPayload2));
	MEMUTIL_WRITE_VALUE(BYTE, OBJ_DISTANCE_CHECK_PATCH_OFFSET_3, 0x75); //jne 0x005163d5
}

void CStallNetworkMgr::CleanupSales()
{
	__STALL_NET_MGR_ITEM_SALE_DATA_LST_IT it = m_lstSaleData.begin();
	while (it != m_lstSaleData.end())
	{
		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(it->nSellerCharID);

		bool bErase = false;
		if (pPC != NULL)
		{
			CFleaMarket* pMarket = pPC->GetFleaMarket();
			if (pMarket != NULL)
				bErase = pMarket->IsOpen() ? false : true; //!pMarket->IsOpen() but this easier to read
			else bErase = true;
		}
		else bErase = true;

		if (bErase)
			it = m_lstSaleData.erase(it);
		else
			++it;
	}
}