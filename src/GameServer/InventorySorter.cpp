#include "pch.h"
#include "InventorySorter.h"
#include "GObjPC.h"
#include "GItem.h"
#include "RefObjItem.h"
#include "InstanceItem.h"
#include "GStorage.h"
#include "RefDataManager.h"
#include "NetMsgBuilder.h"
#include "NetHelper.h"
#include "GObjPC_COSManager.h"

#define PC_INVENTORY_START_SLOT				13
#define CHEST_INVENTORY_START_SLOT			0
#define MAX_PC_INVENTORY_SLOT_COUNT			109
#define MAX_CHEST_INVENTORY_SLOT_COUNT		210
#define COS_INVENTORY_START_SLOT			0
#define COS_INVENTORY_SLOT_COUNT			240

CInventorySorter::CInventorySorter(CGObjPC* pPC, E_STORAGE_TYPE::Enum eStorageType)
{
	m_pPC = pPC;
	m_eStorageType = eStorageType;
}

CInventorySorter::~CInventorySorter()
{

}

bool CInventorySorter::BuildSortableItemsMap()
{
	CGStorage* pStorage = m_pPC->GetStorage(m_eStorageType);

	int nStartSlot;
	int nEndSlot;
	this->GetStorageStartEndSlot(nStartSlot, nEndSlot);

	for (int nSlotIndex = nStartSlot; nSlotIndex < nEndSlot; nSlotIndex++)
	{
		CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nSlotIndex);

		if (pItem == NULL)
			continue;

		if (!pItem->IsExpendables())
			continue;

		if (pItem->IsQuest_n_EventItem())
			continue;

		int nRefObjID = pItem->GetRefObjID();
		CInstanceItem* pInst = (CInstanceItem*)pItem->GetInstance();
		CRefObjItem* pRefObj = pInst->GetRefObj();

#ifdef __ENABLE_OLD_SORT_SYS_ADD_DEL_ITEM__
		//update item max stack (per stack)
		m_mapItemMaxStack[nRefObjID] = pRefObj->GetMaxStack();
		m_mapItemIdCodenames[nRefObjID] = pItem->GetCodeName();
#endif

		//update m_mapSortableItems
		int nItemCount = ((CGItem*)pItem)->GetDurability();

		__INVENTORY_SORTER_ITEM_REF_ID_LST_IT it = std::find(m_lstSortableItemRefIDs.begin(), m_lstSortableItemRefIDs.end(), nRefObjID);

		if (it == m_lstSortableItemRefIDs.end())
			m_lstSortableItemRefIDs.push_back(nRefObjID);
	}

	return true;
}

bool CInventorySorter::Sort()
{
	return this->SortPcOrChestStorage(m_pPC->GetStorage(m_eStorageType));
}

bool CInventorySorter::SortPcOrChestStorage(CGStorage* pStorage)
{
    if (!pStorage)
        return false;

    __INVENTORY_SORTER_ITEM_REF_ID_LST_IT itSortItems = m_lstSortableItemRefIDs.begin();
    for (; itSortItems != m_lstSortableItemRefIDs.end(); ++itSortItems)
    {
        int nRefItemID = *itSortItems;

        __INVENTORY_SORTER_ITEM_SLOT_LST lstSameItemSlots = GetSameItemSlotIndexes(nRefItemID);
        __INVENTORY_SORTER_ITEM_SLOT_LST_IT itItemSlot1 = lstSameItemSlots.begin();

        for (; itItemSlot1 != lstSameItemSlots.end(); ++itItemSlot1)
        {
            int nCurSlot = *itItemSlot1;
            CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nCurSlot);
            if (!pItem)
                continue;

            int nCurStack = pItem->GetStackCount();
            CRefObjItem* pRefObj = (CRefObjItem*)pItem->GetRefObj();
            int nMaxStack = pRefObj->GetMaxStack();

            if (nCurStack >= nMaxStack)
                continue; 

            __INVENTORY_SORTER_ITEM_SLOT_LST_IT itItemSlot2 = itItemSlot1;
            ++itItemSlot2;
            for (; itItemSlot2 != lstSameItemSlots.end() && nCurStack < nMaxStack; ++itItemSlot2)
            {
                int nOtherSlot = *itItemSlot2;
                CGItem* pOtherItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nOtherSlot);
                if (!pOtherItem)
                    continue;

                int nOtherStack = pOtherItem->GetStackCount();
                int nCanMove = nMaxStack - nCurStack;

                int nMoveCount = (nOtherStack > nCanMove) ? nCanMove : nOtherStack;

                if (nMoveCount <= 0)
                    continue;

                CMsgStreamBuffer* pMsgForSort = NULL;

                if (m_eStorageType == E_STORAGE_TYPE::PC_STORAGE)
                {
                    pMsgForSort = CNetMsgBuilder::BuildItemUpdate_StoragePC_SlotsInvActionReq(
                        nOtherSlot, nCurSlot, nMoveCount);
                }
                else if (m_eStorageType == E_STORAGE_TYPE::CHEST)
                {
                    IGObj* pSelectedObj = m_pPC->GetCurSelectedObj();
                    if (pSelectedObj)
                    {
                        pMsgForSort = CNetMsgBuilder::BuildItemUpdate_StorageChest_SlotsInvActionReq(
                            nOtherSlot, nCurSlot, nMoveCount, pSelectedObj->GetGameID());
                    }
                }
                else if (m_eStorageType == E_STORAGE_TYPE::COS_INVENTORY)
                {
                    IGObj* pStorageOwner = pStorage->GetOwner();
                    if (pStorageOwner)
                    {
                        pMsgForSort = CNetMsgBuilder::BuildItemUpdate_CosInventory_SlotsInvActionReq(
                            nOtherSlot, nCurSlot, nMoveCount, pStorageOwner->GetGameID());
                    }
                }

                if (pMsgForSort)
                    CNetHelper::SendMsgToPC(m_pPC, pMsgForSort);

                nCurStack += nMoveCount;
            }
        }


        lstSameItemSlots = GetSameItemSlotIndexes(nRefItemID); 
        __INVENTORY_SORTER_ITEM_SLOT_LST_IT itFinalSlot = lstSameItemSlots.begin();

        for (; itFinalSlot != lstSameItemSlots.end(); ++itFinalSlot)
        {
            int nCurSlot = *itFinalSlot;
            int nTargetSlot = pStorage->GetFirstEmptySlot(m_eStorageType == E_STORAGE_TYPE::PC_STORAGE ? PC_INVENTORY_START_SLOT : 0);

            if (nTargetSlot == -1 || nTargetSlot == nCurSlot)
                continue;

            CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nCurSlot);
            if (!pItem)
                continue;

            int nMoveCount = pItem->GetStackCount();

            CMsgStreamBuffer* pMsgForSort = NULL;

            if (m_eStorageType == E_STORAGE_TYPE::PC_STORAGE)
            {
                pMsgForSort = CNetMsgBuilder::BuildItemUpdate_StoragePC_SlotsInvActionReq(
                    nCurSlot, nTargetSlot, nMoveCount);
            }
            else if (m_eStorageType == E_STORAGE_TYPE::CHEST)
            {
                IGObj* pSelectedObj = m_pPC->GetCurSelectedObj();
                if (pSelectedObj)
                {
                    pMsgForSort = CNetMsgBuilder::BuildItemUpdate_StorageChest_SlotsInvActionReq(
                        nCurSlot, nTargetSlot, nMoveCount, pSelectedObj->GetGameID());
                }
            }
            else if (m_eStorageType == E_STORAGE_TYPE::COS_INVENTORY)
            {
                IGObj* pStorageOwner = pStorage->GetOwner();
                if (pStorageOwner)
                {
                    pMsgForSort = CNetMsgBuilder::BuildItemUpdate_CosInventory_SlotsInvActionReq(
                        nCurSlot, nTargetSlot, nMoveCount, pStorageOwner->GetGameID());
                }
            }

            if (pMsgForSort)
                CNetHelper::SendMsgToPC(m_pPC, pMsgForSort);
        }
    }

    return true;
}


int CInventorySorter::FindSlotBelowMaxStack(int nRefItemID, int& nStackRemain)
{
	int nResultSlot = -1;

	CGStorage* pStorage = m_pPC->GetStorage(m_eStorageType);

	int nStartSlot;
	int nEndSlot;
	this->GetStorageStartEndSlot(nStartSlot, nEndSlot);

	for (int nSlotIndex = nStartSlot; nSlotIndex < nEndSlot; nSlotIndex++)
	{
		CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nSlotIndex);
		if (pItem == NULL)
			continue;

		if (pItem->GetRefObjID() == nRefItemID)
		{
			CRefObjItem* pRefObj = (CRefObjItem*)pItem->GetRefObj();

			if (pItem->GetStackCount() < pRefObj->GetMaxStack())
			{
				nResultSlot = nSlotIndex;
				nStackRemain = pRefObj->GetMaxStack() - pItem->GetStackCount();
				break;
			}
		}
	}

	return nResultSlot;
}

std::list<int> CInventorySorter::GetSameItemSlotIndexes(int nRefItemID)
{
	std::list<int> lstResult;

	CGStorage* pStorage = m_pPC->GetStorage(m_eStorageType);

	int nStartSlot;
	int nEndSlot;
	this->GetStorageStartEndSlot(nStartSlot, nEndSlot);

	for (int nSlotIndex = nStartSlot; nSlotIndex < nEndSlot; nSlotIndex++)
	{
		CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, nSlotIndex);
		if (pItem == NULL)
			continue;

		if (pItem->GetRefObjID() == nRefItemID)
			lstResult.push_back(nSlotIndex);
	}

	return lstResult;
}

bool CInventorySorter::GetStorageStartEndSlot(int& nStartSlot, int& nEndSlot)
{
	bool bResult = false;

	switch (m_eStorageType)
	{
	case E_STORAGE_TYPE::PC_STORAGE:
		nStartSlot = PC_INVENTORY_START_SLOT;
		nEndSlot = MAX_PC_INVENTORY_SLOT_COUNT;
		bResult = true;
		break;
	case E_STORAGE_TYPE::CHEST:
		nStartSlot = CHEST_INVENTORY_START_SLOT;
		nEndSlot = MAX_CHEST_INVENTORY_SLOT_COUNT;
		bResult = true;
		break;
	case E_STORAGE_TYPE::COS_INVENTORY:
		nStartSlot = COS_INVENTORY_START_SLOT;
		nEndSlot = COS_INVENTORY_SLOT_COUNT;
		bResult = true;
		break;
	}

	return bResult;
}