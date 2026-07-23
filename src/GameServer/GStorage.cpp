#include "pch.h"
#include "GStorage.h"
#include "GItem.h"
#include "GObjPC.h"
#include "IGObj.h"
#include "MsgStreamBuffer.h"

const DWORD cdwCGStorage_GetItem_Offset = 0x004B8000;
const DWORD cdwCGStorage_DelItem_EXT_Offset = 0x004EEB70;
CGStorage::FN_CLEAR_STORAGE CGStorage::s_pfnClearStorage;


#define FN_CGSTORAGE_CLEAR_STORAGE_OFFSET		0x004B7DE0
#define PC_INVENTORY_MAX_SLOTS					(13 + 6 + 96)

struct E_ITEM_UPDATE_FLAG 
{
public:
	enum Enum : BYTE
	{
		NONE = 0,
		REF_OBJ_ID = 1,
		OPT_LEVEL = 2,
		VARIANCE = 4,
		QUANTITY = 8,
		DURABILITY = 16,
		MAG_PARAMS = 32,
		STATE = 64
	};
};
//BOOL __userpurge WIP_CGObjPC_ConsumeAmmoIfPresent_sub_4EC290@<eax>(srCGObj_PC_AND_OTHERS *pPC@<ebx>, double a2@<st0>, double st6_0@<st1>, double a4@<st2>, int nAmmoToConsume)

/*
//int __userpurge DEC_CGStorage_GetItem_sub_4B8000@<eax>(srCGStorage *CGStorage@<esi>, int slot)
CGItem* CGStorage::GetItem(int nSlotIndex)
{
#define CALL_ADDR 0x004B8000
	CGItem* pItem = NULL;

	__asm pushad;
	__asm pushfd;

	__asm push nSlotIndex;
	__asm mov esi, this;
	__asm call cdwCGStorage_GetItem_Offset;
	__asm mov pItem, eax;

	__asm popfd;
	__asm popad;

	return pItem;
}
*/

//	DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0); -> expendables
// 	DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 2); -> non expendables
void DelItem_EXT(CGObjPC* pPC, int a2, int nSlotIndex, int a4, int& a5, int a6, int a7)
{
	reinterpret_cast<void(__thiscall*)(CGObjPC*, int, int, int, int&, int, int)>(0x004EEB70)(pPC, a2, nSlotIndex, a4, a5, a6, a7);
}

#pragma pack(push, 1)
struct SOpDataForMoveItemBetweenStorages
{
	BYTE btOpType;
	WORD wResCode;
	BYTE btSrcSlot;
	BYTE btTargetSlot;
} * pTmpMoveItemOpData;
#pragma pack(pop)

typedef BYTE(__stdcall* FN_CGStorage_Ace)(CGStorage* pStorage, BYTE btStartSlot);
FN_CGStorage_Ace pfnCGStorage_Ace = reinterpret_cast<FN_CGStorage_Ace>(0x004B9F20);

BYTE __stdcall MyCGStorage_Ace(CGStorage* pStorage, BYTE btStartSlot)
{
	BYTE btOrigResult = pfnCGStorage_Ace(pStorage, btStartSlot);
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	LOG_WRITE(LOG_WARNING, "%s entered, caller = 0x%x, orig result = 0x%x", __FUNCTION__, dwRetAddr, btOrigResult);
	return btOrigResult;
}


typedef BYTE(__thiscall* FN_CGObjPC_FindEmptySlotNum)(CGObjPC* pPC, E_STORAGE_TYPE::Enum eStorageType, WORD& wResCode);
FN_CGObjPC_FindEmptySlotNum pfnCGObjPC_FindEmptySlotNum = reinterpret_cast<FN_CGObjPC_FindEmptySlotNum>(0x004ED880);

BYTE __fastcall MyCGObjPC_FindEmptySlotNum(CGObjPC* pPC, void* /* dummy edx */, E_STORAGE_TYPE::Enum eStorageType, WORD& wResCode)
{
	BYTE btOrigResult = pfnCGObjPC_FindEmptySlotNum(pPC, eStorageType, wResCode);
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	LOG_WRITE(LOG_WARNING, "%s entered, caller = 0x%x, orig result = 0x%x, wResCode = 0x%x",
		__FUNCTION__, dwRetAddr, btOrigResult, wResCode);

	//ok
	//wResCode = 0x1807;
	//return 0;

	return btOrigResult;
}

typedef BYTE(__stdcall* FN_CGStorage_FindEmptySlotNumEx)(CGStorage* pStorage, int nStartSlot);
FN_CGStorage_FindEmptySlotNumEx pfnCGStorage_FindEmptySlotNumEx = reinterpret_cast<FN_CGStorage_FindEmptySlotNumEx>(0x004B9F80);

BYTE __stdcall MyCGStorage_FindEmptySlotNumEx(CGStorage* pStorage, int nStartSlot)
{
	int nOldMaxSlots = pStorage->nMaxSlots;

	pStorage->nMaxSlots = 44;
	BYTE btOrigRes = pfnCGStorage_FindEmptySlotNumEx(pStorage, nStartSlot);
	pStorage->nMaxSlots = nOldMaxSlots;

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	LOG_WRITE(LOG_WARNING, "%s entered, caller = 0x%x, orig result = 0x%x, start slot = %d",
		__FUNCTION__, dwRetAddr, btOrigRes, nStartSlot);

	return btOrigRes;
}

typedef WORD(__stdcall* FN_MOVE_ITEM_BETWEEN_STORAGES)(CGStorage* pFirst, CGStorage* pSecond);
FN_MOVE_ITEM_BETWEEN_STORAGES pfnMoveItemBetweenStorages = reinterpret_cast<FN_MOVE_ITEM_BETWEEN_STORAGES>(0x00523F70);

WORD __stdcall MyMoveItemBetweenStorages(CGStorage* pFirst,CGStorage* pSecond)
{
	SOpDataForMoveItemBetweenStorages* pOp = NULL;
	__asm mov pOp, ebx;
	
	if (pOp->btTargetSlot == 0)
	{
		LOG_WRITE(LOG_WARNING, "Returned 0x1807 (inv full)");
		return 0x1807;
	}

	if (pSecond->eType == E_STORAGE_TYPE::PC_STORAGE && pOp->btTargetSlot == 13)
	{
		//???
		return 0x1807;
	}

	//Keep this for safety to make compiler not fk up ebx before calling original fn
	__asm mov ebx, pOp; 
	return pfnMoveItemBetweenStorages(pFirst, pSecond);
}

void CGStorage::Setup()
{
	//DetourTransactionBegin();
	//DetourAttach(&(PVOID&)pfnCGStorage_Ace, MyCGStorage_Ace);
	//DetourAttach(&(PVOID&)pfnCGObjPC_FindEmptySlotNum, MyCGObjPC_FindEmptySlotNum);
	//DetourAttach(&(PVOID&)pfnCGStorage_FindEmptySlotNumEx, MyCGStorage_FindEmptySlotNumEx);
	//DetourAttach(&(PVOID&)pfnMoveItemBetweenStorages, MyMoveItemBetweenStorages);
	//DetourTransactionCommit();

	CGItem::Setup();

	s_pfnClearStorage = reinterpret_cast<FN_CLEAR_STORAGE>(
		FN_CGSTORAGE_CLEAR_STORAGE_OFFSET
		);
}

void CGStorage::DeleteOrConsumeItem(CGObjPC* pPC, const char* szCodeName128, int nCount)
{
	int nConsumedCount = 0;
	std::list<std::pair<int, CGItem*>> lstItems;

	for (int i = 0; i < PC_INVENTORY_MAX_SLOTS; i++)
	{
		CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
		if (pItem == NULL)
			continue;

		if (strcmp(pItem->GetCodeName(), szCodeName128) == 0)
			lstItems.push_back(std::make_pair(i, pItem));
	}

	std::list<std::pair<int, CGItem*>>::iterator it = lstItems.begin();
	int nRemainConsume = nCount;

	while (it != lstItems.end())
	{
		int nSlotIndex = (*it).first;
		CGItem* pItem = (*it).second;

		if (!pItem->IsExpendables() && nRemainConsume > 0)
		{
			int dwTmp = 0;
			DelItem_EXT(pPC, 0, nSlotIndex, 1, dwTmp, 2, 2);
			--nRemainConsume;

			++it;
			continue;
		}

		if (pItem->IsExpendables())
		{
			int nStackCount = pItem->GetStackCount();

			if (nStackCount == nRemainConsume)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				break;
			}

			if (nRemainConsume < nStackCount)
			{
				pItem->SetStackCount(nStackCount - nRemainConsume);

				//Send stack count update msg to the client for instant visual.
				CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
				pMsg->Write<BYTE>((BYTE)nSlotIndex);
				E_ITEM_UPDATE_FLAG::Enum flag = E_ITEM_UPDATE_FLAG::QUANTITY;
				pMsg->Write<BYTE>(flag);
				pMsg->Write<WORD>((WORD)pItem->GetStackCount());
				
				pPC->SendMsgToPeer(pMsg);

				break;
			}

			if (nRemainConsume > nStackCount)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				nRemainConsume -= nStackCount;
			}
		}
		++it;
	}
}

void CGStorage::ClearStorage(CGStorage* pStorage)
{
	s_pfnClearStorage(pStorage);
}

void CGStorage::DeleteOrConsumeItem(CGObjPC* pPC, int nRefItemID, int nCount)
{
	int nConsumedCount = 0;
	std::list<std::pair<int, CGItem*>> lstItems;

	for (int i = 0; i < PC_INVENTORY_MAX_SLOTS; i++)
	{
		CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
		if (pItem == NULL)
			continue;

		if (pItem->GetRefObjID() == nRefItemID)
			lstItems.push_back(std::make_pair(i, pItem));
	}

	std::list<std::pair<int, CGItem*>>::iterator it = lstItems.begin();
	int nRemainConsume = nCount;

	while (it != lstItems.end())
	{
		int nSlotIndex = (*it).first;
		CGItem* pItem = (*it).second;

		if (!pItem->IsExpendables() && nRemainConsume > 0)
		{
			int dwTmp = 0;
			DelItem_EXT(pPC, 0, nSlotIndex, 1, dwTmp, 2, 2);
			--nRemainConsume;

			++it;
			continue;
		}

		if (pItem->IsExpendables())
		{
			int nStackCount = pItem->GetStackCount();

			if (nStackCount == nRemainConsume)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				break;
			}

			if (nRemainConsume < nStackCount)
			{
				pItem->SetStackCount(nStackCount - nRemainConsume);

				//Send stack count update msg to the client for instant visual.
				CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
				pMsg->Write<BYTE>((BYTE)nSlotIndex);
				E_ITEM_UPDATE_FLAG::Enum flag = E_ITEM_UPDATE_FLAG::QUANTITY;
				pMsg->Write<BYTE>(flag);
				pMsg->Write<WORD>((WORD)pItem->GetStackCount());

				pPC->SendMsgToPeer(pMsg);

				break;
			}

			if (nRemainConsume > nStackCount)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				nRemainConsume -= nStackCount;
			}
		}
		++it;
	}
}

void CGStorage::DeleteOrConsumeItem(CGObjPC* pPC, CGStorage* pStorage, int nRefItemID, int nCount)
{
	int nConsumedCount = 0;
	std::list<std::pair<int, CGItem*>> lstItems;

	for (int i = 0; i < PC_INVENTORY_MAX_SLOTS; i++)
	{
		CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, i);
		if (pItem == NULL)
			continue;

		if (pItem->GetRefObjID() == nRefItemID)
			lstItems.push_back(std::make_pair(i, pItem));
	}

	std::list<std::pair<int, CGItem*>>::iterator it = lstItems.begin();
	int nRemainConsume = nCount;

	while (it != lstItems.end())
	{
		int nSlotIndex = (*it).first;
		CGItem* pItem = (*it).second;

		if (!pItem->IsExpendables() && nRemainConsume > 0)
		{
			int dwTmp = 0;
			DelItem_EXT(pPC, 0, nSlotIndex, 1, dwTmp, 2, 2);
			--nRemainConsume;

			++it;
			continue;
		}

		if (pItem->IsExpendables())
		{
			int nStackCount = pItem->GetStackCount();

			if (nStackCount == nRemainConsume)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				break;
			}

			if (nRemainConsume < nStackCount)
			{
				pItem->SetStackCount(nStackCount - nRemainConsume);

				//Send stack count update msg to the client for instant visual.
				CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
				pMsg->Write<BYTE>((BYTE)nSlotIndex);
				E_ITEM_UPDATE_FLAG::Enum flag = E_ITEM_UPDATE_FLAG::QUANTITY;
				pMsg->Write<BYTE>(flag);
				pMsg->Write<WORD>((WORD)pItem->GetStackCount());

				pPC->SendMsgToPeer(pMsg);

				break;
			}

			if (nRemainConsume > nStackCount)
			{
				int dwTmp = 1;
				DelItem_EXT(pPC, 0, nSlotIndex, -1, dwTmp, 2, 0);
				nRemainConsume -= nStackCount;
			}
		}
		++it;
	}
}

IGObj* CGStorage::GetItemAtSlot(CGStorage* pStorage, int nSlotIndex)
{
	DWORD dwFuncAddr = 0x004B8000;
	IGObj* pResult = NULL;
	__asm pushad;
	__asm pushfd;
	__asm push nSlotIndex;
	__asm mov esi, pStorage;
	__asm call dwFuncAddr;
	__asm mov pResult, eax;
	__asm popfd;
	__asm popad;

	return pResult;
}

BYTE CGStorage::GetFirstEmptySlot(BYTE btStartSlot)
{
	BYTE btResult = -1;

	for (int i = btStartSlot; i < this->nMaxSlots; i++)
	{
		if (CGStorage::GetItemAtSlot(this, i) == NULL)
		{
			btResult = i;
			break;
		}
	}

	return btResult;
}

void CGStorage::DeleteItem(CGObjPC* pPC, BYTE btSlot)
{
	CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(this, btSlot);
	if (pItem == NULL)
		return;

	int dwTmp = 1;

	DelItem_EXT(pPC, 0, btSlot, -1, dwTmp, 2, 0);


}