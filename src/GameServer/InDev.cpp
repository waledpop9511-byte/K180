#include "pch.h"
#include "InDev.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "DbMgr.h"
#include "ObjMgr.h"

CInDev::FN_CGOBJPC_ALLOC_MSG_FOR_PEER CInDev::s_pfnCGObjPC_AllocMsgForPeer;
CInDev::FN_CGOBJPC_GET_JOB_STATE CInDev::s_pfnCGObjPC_GetJobState;

#if TRUE == FALSE


typedef void(__thiscall* FN_CGOBJCHAR_SET_BODYMODE)(IGObj* pObj, BYTE btNewBodyMode, BYTE a3, float a4, BYTE a5);
FN_CGOBJCHAR_SET_BODYMODE pfnOrigCGObjChar_SetBodyMode = reinterpret_cast<FN_CGOBJCHAR_SET_BODYMODE>(0x004EF470);



typedef BYTE(__thiscall* FN_GET_LEVEL)(CGObjPC* pPC);

//CSROR-R -> 0x00516E00
FN_GET_LEVEL pfnGetMaxLevel = reinterpret_cast<FN_GET_LEVEL>(0x04EF470);


BYTE __fastcall MyCGObjPC_GetMaxLevel(CGObjPC* pPC, void* /* dummy edx */)
{
	//csro-r 0054A7B0
#define ADHOC_RESSURECT_AT_SAME_POINT_RET_ADDR	0x51017F

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	LOG_WRITE(LOG_WARNING, "return address = 0x%x", dwRetAddr);

	BYTE btMaxLevel = pfnGetMaxLevel(pPC);

	if (dwRetAddr == ADHOC_RESSURECT_AT_SAME_POINT_RET_ADDR)
	{
		LOG_WRITE(LOG_WARNING, "ret addr match");
		SPosInfo posInfo;

		pPC->GetPosInfo(posInfo);
		if (posInfo.wRegionID == 24744)
		{
			LOG_WRITE(LOG_WARNING, "region match");
			btMaxLevel = 1;
		}
	}

	return btMaxLevel;
}


void SetupLevelHook()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnGetMaxLevel, MyCGObjPC_GetMaxLevel);
	DetourTransactionCommit();
}

void __fastcall MyCGObjChar_SetBodyMode(IGObj* pObj, void* /* dummy edx*/, BYTE btNewBodyMode, BYTE a3, float a4, BYTE a5)
{
	if(!pObj->IsPC())
		return pfnOrigCGObjChar_SetBodyMode(pObj, btNewBodyMode, a3, a4, a5);

	LOG_WRITE(LOG_WARNING, "%s entered, pObj = 0x%p, btnewBodyMode = %d, a3 = 0x%x, a4 = %f, a5 = 0x%x, CurBodyMode = %d",
		__FUNCTION__, pObj, btNewBodyMode, a3, a4, a5, pObj->GetBodyMode());
	LOG_WRITE(LOG_WARNING, "%s - ret addr 0x%p", __FUNCTION__,  REMODEL_GET_RETURN_ADDRESS());

	
	//Find zerk potion in inventory.
	BYTE btStartSlotIdx = 13;
	BYTE btEndSlotIndex = 98;

	//Player body mode is changing from hwan (zerk) to normal.
	if (pObj->GetBodyMode() == BODYMODE_HWAN && btNewBodyMode == BODYMODE_NORMAL)
	{
		
		//for (BYTE btCurSlotIdx = btStartSlotIdx; btCurSlotIdx < btEndSlotIndex; btCurSlotIdx++)
		{
			CGObjPC* pPC = (CGObjPC*)(pObj);
			//IGObj* pItem = pPC->GetItemAtStorageSlot(btCurSlotIdx);
			IGObj* pItem = pPC->GetItemAtStorageSlot(btStartSlotIdx);

			if (pItem != NULL)
			{
				if (strcmp(pItem->GetCodeName(), "ITEM_ETC_E080723_HWAN_POTION") == 0)
				{
					//First, switch the bodymode to normal so client can activate zerk.
					pfnOrigCGObjChar_SetBodyMode(pObj, btNewBodyMode, a3, a4, a5);

					//Make client perform attempt to use this item...
					CMsgStreamBuffer* pResp = pPC->AllocMsgForPeer(0x1337);
					pResp->Write<__int8>(btStartSlotIdx);
					pResp->Write<__int16>(pItem->GetTypeID());
					pPC->SendMsgToPeer(pResp);
					return;
				}
			}
		}
	}

	//Player body mode is changing from normal to hwan (zerk).
	if (pObj->GetBodyMode() == BODYMODE_NORMAL && btNewBodyMode == BODYMODE_HWAN)
	{

	}



	return pfnOrigCGObjChar_SetBodyMode(pObj, btNewBodyMode, a3, a4, a5);
}

#endif

#define CGOBJPC_ALLOC_MSG_FOR_PEER_FN_OFFSET			0x004E0830
#define CGOBJPC_GET_JOB_STATE_FN_OFFSET					0x004DDC80
#define UI_DISPATCH_COMMAND_FN_OFFSET					0x00B92540

#if TRUE == FALSE
typedef BYTE(__thiscall* FN_MY_CGOBJPC_UPDATE_PK_PENALTY)(CGObjPC* pFirst, CGObjPC* pSecond);
FN_MY_CGOBJPC_UPDATE_PK_PENALTY pfnOrigCGObjPC_UpdatePkPenalty = reinterpret_cast<FN_MY_CGOBJPC_UPDATE_PK_PENALTY>(0x004E6980);
#endif

#if TRUE == FALSE
typedef int(__thiscall* FN_CGOBJPC_PK_UNK)(CGObjPC* pFirst, CGObjPC* pSecond, int a3, WORD* lpwResult);
FN_CGOBJPC_PK_UNK pfnOrigCGObjPCPkUnk = reinterpret_cast<FN_CGOBJPC_PK_UNK>(0x005293A0);
#endif

#if TRUE == FALSE
int __fastcall MyCGObjPnPkUnk(CGObjPC* pFirst, void*, CGObjPC* pSecond, int a3, WORD* lpwResult)
{
	DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());
	int res = pfnOrigCGObjPCPkUnk(pFirst, pSecond, a3, lpwResult);

	LOG_WRITE(LOG_WARNING, "%s, ret value = 0x%x (%d), ret addr = 0x%x, res = 0x%x, 0x%x", __FUNCTION__, res, res, dwRetAddr, lpwResult, *lpwResult);

	return res;
}



BYTE __fastcall MyCGObjPC_UpdatePkPenalty(CGObjPC* pFirst, void* /* dummy edx*/, CGObjPC* pSecond)
{

	BYTE btJobStateFirst = pFirst->GetJobState();
	BYTE btJobStateSecond = pSecond->GetJobState();

	LOG_WRITE(LOG_WARNING, "%s - pFirst JobState = %d, pSecond JobState = %d", __FUNCTION__, btJobStateFirst, btJobStateSecond);

	//return pfnOrigCGObjPC_UpdatePkPenalty(pFirst, pSecond);

	//One of the players is not on job, give full penalty !
	if (btJobStateFirst == 4 || btJobStateSecond == 4)
		return pfnOrigCGObjPC_UpdatePkPenalty(pFirst, pSecond);


	if (btJobStateFirst > 0 && btJobStateSecond > 0)
	{
		LOG_WRITE(LOG_WARNING, "%s - overriding because of job state...", __FUNCTION__);
		
		return 0;
	}

	return pfnOrigCGObjPC_UpdatePkPenalty(pFirst, pSecond);

	//BYTE btRes = pfnOrigCGObjPC_UpdatePkPenalty(pFirst, pSecond);
	//LOG_WRITE(LOG_WARNING, "%s entered, btRes = %d (0x%x)", __FUNCTION__, btRes, btRes);
	//LOG_WRITE(LOG_WARNING, "%s entered, ret addr = 0x%x", __FUNCTION__, (DWORD)(REMODEL_GET_RETURN_ADDRESS()));

	//LOG_WRITE(LOG_WARNING, "pFirst = %p, pSecond = %p", pFirst, pSecond);

	//return btRes;
}

//userpurge @ 0x004EB620
__declspec(naked) void OnCheckIsConflictingJob()
{
	//edi = first
	//esi = second
	//eax = result

	//TODO: Check if the return address is that FFA no-penalty patch addr, if it is, put dummy stuff there
}

#endif




//NOTE: You really need to make it BOOL for it to occouply whole EAX register,
//because BOOL is 4 bytes and bool 1 byte :D so the result could be at AL register.
BOOL __stdcall IsChaoticRegion(CGObjPC* pPC)
{
	//Does not matter how  u check the region here, ill just do a simple PoC.
	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	if (posInfo.wRegionID == 25000)
		return true;

	return false;
}

void __stdcall EnterPvpMode(CGObjPC* pPC, BYTE btMode)
{
	reinterpret_cast<void(__thiscall*)(CGObjPC*, BYTE)>(0x004F0E90)(pPC, btMode);
}

const DWORD cdwOnAutoEnterPvpRegionHookAddr = 0x005D6638;
const DWORD cdwOnAutoEnterPvpRegionHookAddr_Jumpback = 0x005D663D;
CGObjPC* pAutoHidePvpRegionsCurPC = NULL;

__declspec(naked) void ASM_MyOnAutoEnterPvpRegions()
{
	//=====================================================================
	//Obtain the CGObjPC* pointer from CMessenger, save it to pAutoHidePvpRegionsCurPC.
	//CMessenger + 0x08 = CGObjPC*
	__asm push edx;
	//CMessenger + 0x08 = CGObjPC*
	__asm mov edx, dword ptr[ebx + 0x08];
	__asm mov pAutoHidePvpRegionsCurPC, edx;
	__asm pop edx;
	//=====================================================================

	//#1 - Save up registers before calling IsChaoticRegion (stdcall) func.
	REMODEL_SAVE_REGISTERS_BEFORE_STDCALL;

	//Check if the player is in chaotic region.
	//CGObjPC*
	__asm push pAutoHidePvpRegionsCurPC;
	__asm call IsChaoticRegion;
	__asm cmp eax, TRUE;
 
	//#1 - Restore registers after calling IsChaoticRegion (stdcall) func.
	REMODEL_RESTORE_REGISTERS_AFTER_STDCALL;

	//The player is in chaotic region, enter pvp mode.
	__asm je APPLY_PVP_STATE;

	//The player is not in chaotic region, don't do anything.
	__asm jmp NORMAL_JUMPBACK;
	//=====================================================================

APPLY_PVP_STATE:
	//=====================================================================
	//#2 - Save up registers before calling EnterPvpMode (stdcall) func.
	REMODEL_SAVE_REGISTERS_BEFORE_STDCALL;

	__asm push 3; //The random PVP mode that will be applied.
	__asm push pAutoHidePvpRegionsCurPC;
	__asm call EnterPvpMode;

	//#2 - Restore registers after calling EnterPvpMode (stdcall) func.
	REMODEL_RESTORE_REGISTERS_AFTER_STDCALL;

	//=====================================================================

NORMAL_JUMPBACK:
	__asm jmp cdwOnAutoEnterPvpRegionHookAddr_Jumpback;

	//=====================================================================
}


void CInDev::Setup()
{
	
	//CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LongJump, cdwOnAutoEnterPvpRegionHookAddr, (uintptr_t)ASM_MyOnAutoEnterPvpRegions);
	//s_pfnCGObjChar_HandleObjActionMsg = reinterpret_cast<FN_CGOBJCHAR_HANDLE_OBJ_ACTION_MSG>(CGOBJCHAR_HANDLE_OBJ_ATION_MSG_FN_OFFSET);

	/*
	s_pfnCGObjPC_AllocMsgForPeer = reinterpret_cast<FN_CGOBJPC_ALLOC_MSG_FOR_PEER>(CGOBJPC_ALLOC_MSG_FOR_PEER_FN_OFFSET);
	s_pfnCGObjPC_GetJobState = reinterpret_cast<FN_CGOBJPC_GET_JOB_STATE>(CGOBJPC_GET_JOB_STATE_FN_OFFSET);
	
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjPC_AllocMsgForPeer, MyOnCGObjPC_AllocMsgForPeer);
	DetourTransactionCommit();
	*/

	//DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnCGObjPC_AllocMsgForPeer, CInDev::MyOnCGObjPC_AllocMsgForPeer);
	//DetourAttach(&(PVOID&)pfnOrigCGObjChar_SetBodyMode, MyCGObjChar_SetBodyMode);
	//DetourAttach(&(PVOID&)s_pfnCGObjPC_GetJobState, CInDev::MyCGObjPC_GetJobState);
	//DetourAttach(&(PVOID&)pfnOrigCGObjPC_UpdatePkPenalty, MyCGObjPC_UpdatePkPenalty);
	
	//DetourAttach(&(PVOID&)pfnOrigCGObjPCPkUnk, MyCGObjPnPkUnk);
	//SetupLevelHook();

	//DetourTransactionCommit();
}

void BroadcastSpawnedGameIDToPlayersInRegions(DWORD dwGameID, std::list<WORD>& lstRegionIDs)
{
	std::list<CGObjPC*> lstPlayers = CObjMgr::GetPlayersByRegionIDs(lstRegionIDs);

	__OBJ_MGR_PLAYER_LST_IT itCurPlayer = lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEndPlayer = lstPlayers.end();

	while (itCurPlayer != itEndPlayer)
	{
		CGObjPC* pPC = *itCurPlayer;
		try
		{
			CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x1340);
			pMsg->Write<DWORD>(dwGameID);
			pPC->SendMsgToPeer(pMsg);

			LOG_WRITE(LOG_WARNING, "Broadcasting msg !");
		}
		catch (...)
		{
		}
		++itCurPlayer;
	}
}

CMsgStreamBuffer* __fastcall CInDev::MyOnCGObjPC_AllocMsgForPeer(CGObjPC* pPC, void* /* dummy edx*/, WORD wMsgID)
{
	//LOG_WRITE(LOG_WARNING, "MsgID = 0x%x", wMsgID);
#if TRUE == FALSE

#if 1 == 1
	if (wMsgID == 0xB025) //chat resp
	{
		SPartyInfo* partyInfo = new SPartyInfo();
		if (pPC->GetPartyInfo(partyInfo))
		{
			LOG_WRITE(LOG_WARNING, "party info returned 1");
			LOG_WRITE(LOG_WARNING, "ptr = 0x%x", partyInfo);

			//std::list<void*>::iterator itCur = partyInfo->lstPartyMembers.begin();
			//std::list<void*>::iterator itEnd = partyInfo->lstPartyMembers.end();

			//LOG_WRITE(LOG_WARNING, "size = %d", partyInfo->lstPartyMembers.size());

		}
		else 
		{
			LOG_WRITE(LOG_WARNING, "party info returned 0");

		}

	}
#endif

#if 1 == 0
	//Gameserver is sending community info to the player (allocating msg). 
	if (wMsgID == 0x3305) //chat resp?
	{
		LOG_WRITE(LOG_WARNING, "Server is sending 0x3305");

		std::list<WORD> lstHideClothRegionIDs = CRefDataManager::GetHideClothRegionIDsList();

		CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x1338);
		pMsg->Write<int>(lstHideClothRegionIDs.size());

		std::list<WORD>::iterator itCur = lstHideClothRegionIDs.begin();
		std::list<WORD>::iterator itEnd = lstHideClothRegionIDs.end();

		while (itCur != itEnd)
		{
			WORD wRegionID = *itCur;
			pMsg->Write<WORD>(wRegionID);
			++itCur;
		}

		pPC->SendMsgToPeer(pMsg);

		//Notify other players in this regions that this player has spawned nearby and his cape needs to be visible.
		if (CRefDataManager::IsInHideClothRegion(pPC))
			BroadcastSpawnedGameIDToPlayersInRegions(pPC->GetGameID(), lstHideClothRegionIDs);

	}
#endif

#if 1 == 0
	//The community info packet
	if (wMsgID == 0x3305)
	{
		//LOG_WRITE(LOG_WARNING, "%s - CGObjPC = 0x%p wMsgID = 0x%x", __FUNCTION__, pPC, wMsgID);
		//LOG_WRITE(LOG_WARNING, "%s - Loading client config data, char dbid = %d", __FUNCTION__, pPC->GetDBID());

		CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();

		__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST res;
		if (!pDbSet->TryGetClientConfigRecords(res, pPC->GetDBID()))
		{
			LOG_WRITE(LOG_WARNING, "%s - Failed to get client config for char dbid %d", __FUNCTION__, pPC->GetDBID());
			return s_pfnCGObjPC_AllocMsgForPeer(pPC, wMsgID);
		}

		__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST_IT itCur = res.begin();
		__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST_IT itEnd = res.end();

	
#define INV_START_SLOT 13
		//a2 maybe remain count
		typedef void(__thiscall* FN_USE_ITEM)(IGObj* pItem, int a2);

		while (itCur != itEnd)
		{
			SClientConfigRecord record = *itCur;
	
			//btConfigType:
			//0 = unk
			//1 = skill bar?
			//btSlotType
			//70 = item
			//73 = skill (data = ref skill id)
			if (record.btConfigType == 1 && record.btSlotType == 70)
			{
				//Data is the "index" of slot in the inventory in this case (+ the inv start slot idx 13)
				IGObj* pItem = pPC->GetItemAtStorageSlot(INV_START_SLOT + record.Data);

				LOG_WRITE(LOG_WARNING, "CharID = %d, ConfigType = %d, SlotSeq = %d, SlotType = %d, Data = %d",
					record.nCharID, record.btConfigType, record.btSlotSeq, record.btSlotType, record.Data);

				if (pItem != NULL)
				{
					LOG_WRITE(LOG_WARNING, "pItem = 0x%p, CodeName = %s", pItem, pItem->GetCodeName());

					if (strcmp(pItem->GetCodeName(), "ITEM_ETC_E080723_HWAN_POTION") == 0)
					{
						//TODO: Use the item.
						LOG_WRITE(LOG_WARNING, "pItem->CanUse = %d", pItem->CanUse());
						
						/*
						//LOG_WRITE(LOG_WARNING, "UseItem VFT FN REL ADDR = 0x%p",
						FN_USE_ITEM pfnUseItem = REMODEL_GET_VIRTUAL_FN(pItem, FN_USE_ITEM, 0x4EC);
						pfnUseItem(pItem, 0);*/

						if (pPC->GetBodyMode() != BODYMODE_HWAN)
						{
							CMsgStreamBuffer* pResp = pPC->AllocMsgForPeer(0x1337);
							pResp->Write<__int8>(INV_START_SLOT + record.Data);
							pResp->Write<__int16>(pItem->GetTypeID());
							pPC->SendMsgToPeer(pResp);
						}
					}
				}
			}
			++itCur;
		}

	}
#endif
#endif

	//The gameserver is sending the friend info after spawn.
	if (wMsgID == 0x3305)
	{
		__DBSET_AUTO_PVP_STATE_REGION_LST lstPvpStateRegions;

		SPosInfo posInfo;
		pPC->GetPosInfo(posInfo);

		SAutoPvpStateRegionDbRecord record;

		bool foundPvpRegion = CRefDataManager::TryFindPvpStateRegionRecord(posInfo.wRegionID, record);
		if (foundPvpRegion)
		{
			pPC->SetPvpState(record.btPvpMode);
			LOG_WRITE(LOG_WARNING, "%s - PVP Mode is set", __FUNCTION__);
		}
	}
	return s_pfnCGObjPC_AllocMsgForPeer(pPC, wMsgID);
}

#if TRUE == FALSE
BYTE __fastcall CInDev::MyCGObjPC_GetJobState(CGObjPC* pPC, void* /* dummy edx*/)
{
	DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());
	LOG_WRITE(LOG_WARNING, "%s entered, pPC = 0x%p, ret addr = 0x%x", __FUNCTION__, pPC, dwRetAddr);

	BYTE btRes = s_pfnCGObjPC_GetJobState(pPC);



	if (dwRetAddr == 0x004EB63B)
	{
		LOG_WRITE(LOG_WARNING, "ret addr #1");
		return 1;
	}

	if (dwRetAddr == 0x004EB649)
	{
		LOG_WRITE(LOG_WARNING, "ret addr #2");
		return 2;
	}


	return btRes;
}

#endif

