#include "pch.h"
#include "CustomScrollManager.h"
#include "MsgStreamBuffer.h"
#include "IGObj.h"
#include "GItem.h"
#include "GStorage.h"
#include "GObjPC.h"
#include "InstanceItem.h"
#include "DbMgr.h"
#include "ShardDBSet.h"
#include "DbTriggerActions.h"
#include "RefDataManager.h"

CCustomScrollManager::FN_CGOBJPC_USE_ITEM CCustomScrollManager::s_pfnCGObjPC_UseItem;
CCustomScrollManager::FN_CGITEMEXPENDABLE_USE_ITEM CCustomScrollManager::s_pfnCGItemExpendable_UseItem;
CCustomScrollManager::FN_CGITEMEXPENDABLE_USE_ITEM_CHECK_TID3 CCustomScrollManager::s_pfnCGItemExpendable_UseItem_Check_TID3;

#define FN_CGOBJPC_USE_ITEM_OFFSET							0x00510980
#define FN_CGITEMEXPENDABLE_USE_ITEM_OFFSET					0x0049C2B0
#define FN_CGITEMEXPENDABLE_USE_ITEM_CHECK_TID3_OFFSET		0x0049ACA0

bool bSpoofSlot = false;
int nSpoofSlotIndex = -1;

#define PENDING_RANDOM_ITEM_CONSUME_INTERVAL_MS				500
//#define ENABLE_ADDING_BLUES			

#ifdef ENABLE_ADDING_BLUES
struct SPendingItemData
{
	CGObjPC* pPC;
	CGItem* pItem;
	BYTE btMinMagOpts;
	BYTE btMaxMagOpts;

	SPendingItemData(CGObjPC* pPC, CGItem* pItem, BYTE btMinMagOpts, BYTE btMaxMagOpts) :
		pPC(pPC), pItem(pItem), btMinMagOpts(btMinMagOpts), btMaxMagOpts(btMaxMagOpts)
	{

	}
};

std::list<SPendingItemData> vPendingItems;
CRITICAL_SECTION stPendingItemCS;
#endif


//esp + 4 
const DWORD cdwFindFirstEmptySlotJneAddr = 0x004B8270;
const DWORD cdwFindFirstEmptySlotJumpback = 0x004B8266;

__declspec(naked) void IL_OnCGStorage_FindFirstEmptySlot()
{
	__asm push eax;
	__asm mov eax, [esp + 8];
	__asm cmp bSpoofSlot, 1;
	__asm je replace_slot_idx;
	__asm jmp exit_silent;

replace_slot_idx:
	__asm mov eax, nSpoofSlotIndex;
	__asm mov[esp + 8], eax;
	__asm mov bSpoofSlot, 0;

exit_silent:
	__asm pop eax;

	//emulate original code
	__asm cmp dword ptr ds : [esi + 0x14] , 0;
	__asm jne jump_to_jne_addr;
	__asm jmp dword ptr[cdwFindFirstEmptySlotJumpback];

jump_to_jne_addr:
	__asm jmp dword ptr[cdwFindFirstEmptySlotJneAddr];
}


std::list<SRandomItemScrollItem> lstRandomScrollItems;
std::vector<SRandomItemScrollItem> vRandomScrollItems;

SRandomItemScrollItem ChooseRandomItemByProbability()
{
	float fTotalProb = 0.0f;
	for (size_t i = 0; i < vRandomScrollItems.size(); ++i)
		fTotalProb += vRandomScrollItems[i].fProbability;

	if (fTotalProb <= 0.0f)
		return vRandomScrollItems[rand() % vRandomScrollItems.size()];

	float fRandom = (float)rand() / (float)RAND_MAX * fTotalProb;

	float fAccum = 0.0f;
	for (size_t i = 0; i < vRandomScrollItems.size(); ++i)
	{
		fAccum += vRandomScrollItems[i].fProbability;
		if (fRandom <= fAccum)
			return vRandomScrollItems[i];
	}
	return vRandomScrollItems[rand() % vRandomScrollItems.size()];
}


//NOTE: Not used.
void __fastcall CCustomScrollManager::MyCGObjPC_UseItem(CGObjPC* pPC, void* /* dummy edx*/, CMsgStreamBuffer* pMsg)
{
	s_pfnCGObjPC_UseItem(pPC, pMsg);
}

#ifdef ENABLE_ADDING_BLUES
DWORD WINAPI ProcessCreatedItemQueue(LPVOID lpParam)
{
	while (true)
	{
		Sleep(PENDING_RANDOM_ITEM_CONSUME_INTERVAL_MS);

		std::vector<DWORD64> vItemsToRemove;

		EnterCriticalSection(&stPendingItemCS);
		std::list<SPendingItemData>::iterator it = vPendingItems.begin();
		for (; it != vPendingItems.end(); it++)
		{
			CGItem* pItem = it->pItem;
			CInstanceItem* pInstance = pItem->GetInstance();
			if (pInstance == NULL)
				continue;

			DWORD64 qwItemID64 = pInstance->GetItemID64();
			if (qwItemID64 != 0)
			{
				SInstantItemAddRandomMagOptsDbRecord opts;
				opts.nID = -1; //not from db
				opts.nCharID = it->pPC->GetDBID();
				opts.nItemID64 = qwItemID64;
				opts.nCount = RAND_RANGED(it->btMinMagOpts, it->btMaxMagOpts);

				CDbTriggerActions::PushDeliveryItemRandMagOpts(opts);

				SInstantItemRandomizeMagParamValuesDbRecord opts2;
				opts2.nID = -1; //not from db
				opts2.nCharID = it->pPC->GetDBID();
				opts2.nItemID64 = qwItemID64;
				
				CDbTriggerActions::PushDeliveryItemRandMagParamValues(opts2);

				vItemsToRemove.push_back(qwItemID64);
			}
		}

		std::vector<DWORD64>::iterator itRemove = vItemsToRemove.begin();
		for (; itRemove != vItemsToRemove.end(); itRemove++)
		{
			DWORD64 id = *itRemove;

			std::list<SPendingItemData>::iterator itData = vPendingItems.begin();
			while (itData != vPendingItems.end())
			{
				CInstanceItem* pItemInst = itData->pItem->GetInstance();
				if (pItemInst == NULL)
				{
					++itData;
					continue;
				}

				if (pItemInst->GetItemID64() == id)
					itData = vPendingItems.erase(itData);
				else
					++itData;
			}
		}
		LeaveCriticalSection(&stPendingItemCS);
	}
	return 0;
}


void AddPendingItem(SPendingItemData data)
{
	EnterCriticalSection(&stPendingItemCS);
	vPendingItems.push_back(data);
	LeaveCriticalSection(&stPendingItemCS);
}
#endif

//NOTE: Not used.
//CGItem* OK, CMsgStreamBuffer* OK, wResCode = OK, a4 = Probably, a result but returns 1 if success.. soo.. a5 does not seem to be important, 
//but for example, for a speed scroll it points to 3820 (0xEEC) memory space
void __fastcall CCustomScrollManager::MyCGItemExpendable_UseItem(CGItem* pItem, void* /* dummy edx*/, CMsgStreamBuffer* pMsg, WORD& wResCode, DWORD& a4, int a5)
{
	//Get the owner.. but different cg CGObj.. hmm ?
	CGObjPC* pPC = MEMUTIL_READ_BY_PTR_OFFSET(pItem, 0x14C, CGObjPC*);

	const char* szScrollCodename = pItem->GetCodeName();
	LOG_WRITE(LOG_WARNING, "Scroll codename [%s]", szScrollCodename);

	if (strcmp(szScrollCodename, "ITEM_MALL_DAMAGE_ABS_20P_SCROLL") == 0) //special "scroll" codename
	{
		SRandomItemScrollItem item = ChooseRandomItemByProbability();

		LOG_WRITE(LOG_WARNING, "Chosen item = %s", item.strCodename.c_str());

		//forged random data
		struct
		{
			BYTE btPlus;
			int nCount;
		} data = {  };
		data.btPlus = RAND_RANGED(item.btMinPlus, item.btMaxPlus);
		data.nCount = RAND_RANGED(item.nMinCount, item.nMaxCount);

		DWORD dwAddItemRes = 0;

		CGStorage* pPcStorage = pPC->GetStorage(E_STORAGE_TYPE::PC_STORAGE);

		//Get slot index from packet
		BYTE btSlotIndex = 0;
		int readPos = pMsg->GetReadPos();
		pMsg->SetReadPos(6);
		btSlotIndex = pMsg->Read<BYTE>();
		pMsg->SetReadPos(readPos);

		//Delete scroll (the "box" scroll item)
		pPcStorage->DeleteItem(pPC, btSlotIndex);

		bSpoofSlot = true;
		nSpoofSlotIndex = btSlotIndex;

		std::list<SMagParamAddInfo> lstMagParams; //aka blues, just add empty first
		pPC->AddItemWithObjResult(
			dwAddItemRes,
			E_STORAGE_TYPE::PC_STORAGE,
			item.strCodename.c_str(),
			data.nCount,
			data.btPlus,
			true,
			lstMagParams
		);

		//CGItem* pAddedItem = (CGItem*)CGStorage::GetItemAtSlot(pPcStorage, btSlotIndex);
#ifdef ENABLE_ADDING_BLUES
		if (pAddedItem != NULL)
		{
			SPendingItemData stPendingItem(pPC, pAddedItem, 1, 2);
			AddPendingItem(stPendingItem); //to add blues
		}
#endif

		pMsg->SetReadPos(pMsg->GetWritePos());
		wResCode = 0;
		return;
	}

	s_pfnCGItemExpendable_UseItem(pItem, pMsg, wResCode, a4, a5);
}

void CCustomScrollManager::Setup()
{
	//lstRandomScrollItems.push_back(SRandomItemScrollItem("ITEM_CH_TBLADE_01_A", 1, 5, 1, 1, 0.1f));
	//lstRandomScrollItems.push_back(SRandomItemScrollItem("ITEM_CH_TBLADE_02_A", 1, 5, 1, 1, 0.1f));
	//lstRandomScrollItems.push_back(SRandomItemScrollItem("ITEM_CH_TBLADE_03_A", 1, 5, 1, 1, 0.1f));
	//lstRandomScrollItems.push_back(SRandomItemScrollItem("ITEM_CH_TBLADE_04_A", 1, 5, 1, 1, 0.1f));
	//lstRandomScrollItems.push_back(SRandomItemScrollItem("ITEM_CH_TBLADE_05_A", 1, 5, 1, 1, 0.1f));

	CRefDataManager::GetRandomItemBoxItems(lstRandomScrollItems);
	for (std::list<SRandomItemScrollItem>::iterator it = lstRandomScrollItems.begin(); it != lstRandomScrollItems.end(); it++)
		vRandomScrollItems.push_back(*it);

	s_pfnCGObjPC_UseItem = reinterpret_cast<FN_CGOBJPC_USE_ITEM>(FN_CGOBJPC_USE_ITEM_OFFSET);
	s_pfnCGItemExpendable_UseItem = reinterpret_cast<FN_CGITEMEXPENDABLE_USE_ITEM>(FN_CGITEMEXPENDABLE_USE_ITEM_OFFSET);

	DetourTransactionBegin(); 
	//more universal
	//DetourAttach(&(PVOID&)s_pfnCGObjPC_UseItem, CCustomScrollManager::MyCGObjPC_UseItem);
	DetourAttach(&(PVOID&)s_pfnCGItemExpendable_UseItem, CCustomScrollManager::MyCGItemExpendable_UseItem);
	DetourTransactionCommit();
	printf("%s - hooks are set !\n", __FUNCTION__);

#ifdef ENABLE_ADDING_BLUES
	InitializeCriticalSection(&stPendingItemCS);
	CreateThread(NULL, 0, ProcessCreatedItemQueue, NULL, 0, NULL);
#endif

	
	//CGStorage::FindFirstEmptySlot()
	MEMUTIL_NOP(0x004B8260, 6);
	MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)0x004B8266, (uintptr_t)IL_OnCGStorage_FindFirstEmptySlot);
}