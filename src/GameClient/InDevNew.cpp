#include "pch.h"
#include "InDevNew.h"
#include "MemoryUtility.h"

#define CIFINVENTORY_GET_ITEM_BY_SLOT_IDX_FN_OFFSET		0x006B3E50

int CInDevNew::s_nGlobalRefItemID;

std::vector<int> vGlobalChatRefItemIDs;

struct CSOItem;
class CIFInventory;

typedef CSOItem* (__thiscall* FN_CIFINVENTORY_GET_ITEM_BY_SLOT_IDX)(CIFInventory*, int nSlotIndex);
CSOItem* __fastcall MyCIFInventory_GetItemBySlotIndex(CIFInventory*, void* /* dummy edx */, int nSlotIndex);

FN_CIFINVENTORY_GET_ITEM_BY_SLOT_IDX pfnCIFInventory_GetItemBySlotIdx;

void CInDevNew::Setup()
{
	s_nGlobalRefItemID = -1;

	pfnCIFInventory_GetItemBySlotIdx = reinterpret_cast<FN_CIFINVENTORY_GET_ITEM_BY_SLOT_IDX>(
		CIFINVENTORY_GET_ITEM_BY_SLOT_IDX_FN_OFFSET
		);


	vGlobalChatRefItemIDs.push_back(3851); //ITEM_MALL_GLOBAL_CHATTING
	vGlobalChatRefItemIDs.push_back(33887); //ITEM_EVENT_RENT_GLOBAL_CHATTING
	vGlobalChatRefItemIDs.push_back(35592); //ITEM_EVENT_GLOBAL_CHATTING

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnCIFInventory_GetItemBySlotIdx, MyCIFInventory_GetItemBySlotIndex);
	DetourTransactionCommit();

	printf("%s - detours are set\n", __FUNCTION__);
}


int CInDevNew::GetGlobalRefItemID()
{
	return s_nGlobalRefItemID;
}

void CInDevNew::SetGlobalRefItemID(int nRefItemID)
{
	s_nGlobalRefItemID = nRefItemID;
}


CSOItem* __fastcall MyCIFInventory_GetItemBySlotIndex(CIFInventory* pInventory, void* /* dummy edx */, int nSlotIndex)
{
	CSOItem* pItem = pfnCIFInventory_GetItemBySlotIdx(pInventory, nSlotIndex);

	//Skip other checks if this func could not even get the item at that slot..
	if (pItem == NULL)
		return NULL;

	//TODO: Ensure, on CSRO it's the same offset, but ye.. should be identical, u can ask kyuubi..
	int nRefItemID = MEMUTIL_READ_BY_PTR_OFFSET(pItem, 0x34, int);
	bool bIsGlobalChatItem = std::find(vGlobalChatRefItemIDs.begin(), vGlobalChatRefItemIDs.end(), nRefItemID) != vGlobalChatRefItemIDs.end();
	if (bIsGlobalChatItem)
	{
		CInDevNew::SetGlobalRefItemID(nRefItemID);
		printf("%s - set global ref item id to %d\n", __FUNCTION__, nRefItemID);
	}

	return pItem;
}
