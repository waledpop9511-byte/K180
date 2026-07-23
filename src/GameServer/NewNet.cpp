#include "pch.h"
#include "NewNet.h"

#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "DbTriggerActions.h"
#include "CustomTimedJobManager.h"
#include "AutoCharActionManager.h"
#include "RefDataManager.h"


#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "ConfigMgr.h"
#include "NetHelper.h"
#include "ShardNetManager.h"
#include "PartyManager.h"
#include "ObjMgr.h"
#include "Game.h"
#include "FleaMarket.h"

#include "InventorySorter.h"
#include "StallNetworkMgr.h"
#include "GItem.h"

#include "GStorage.h"
#include "QuestMgr.h"
#include "MiscDBSet.h"
#include "SkillManager.h"
#include "Skill.h"
#include "MySkillMgr.h"

#include "OldTrijobMgr.h"
#include "ConsignmentCaravanMgr.h"

#include "NetCmdMgr.h"
#include "ObjMgr.h"
#include "GuildManager.h"
#include "Guild.h"

#include "InstanceGuildMember.h"
#include "InstanceGuild.h"
#include "GuildMember.h"


CNewNet::FN_EXEC_HANDLER_FOR_CGOBJPC_MSG CNewNet::s_pfnExecHandlerForCGObjPC_Msg;
CNewNet::FN_DISPATCH_MSG CNewNet::s_pfnDispatchMsg;

#define FN_EXEC_HANDLER_FOR_CGOBJPC_MSG_OFFSET		0x0050EEE0
#define FN_DISPATCH_MSG_FN_OFFSET					0x004A8AD0


void DropItemByServer(CGObjPC* pPC, BYTE btSlotIdx)
{
	BYTE* pOpData = new BYTE[0x1024]();
	reinterpret_cast<void(__stdcall*)(BYTE*)>(0x0042F9F0)(pOpData);						//Initialize inventory operation data

	pOpData[0] = 23;	//operation id (drop item by server)
	pOpData[1] = 0x06;	//res code high
	pOpData[2] = 0xFF;	//res code low
	pOpData[3] = btSlotIdx;	//slot

	CMsgStreamBuffer* pMsg = (CMsgStreamBuffer*)malloc(2048);
	reinterpret_cast<void(__thiscall*)(CMsgStreamBuffer*)>(0x00471610)(pMsg);			//Initialize CMsgStreamBuffer (on allocated memory) #1
	reinterpret_cast<void(__thiscall*)(CMsgStreamBuffer*, int)>(0x00471500)(pMsg, 0);	//Initialize CMsgStreamBuffer (on allocated memory) #2

	//This one is 'convert storage operation request data -> CMsgStreamBuffer... basically, write 
	//op data -> msg
	__asm pushad;
	__asm pushfd;

	__asm push 0;
	__asm push pOpData;
	__asm mov eax, pMsg;
	__asm mov ebx, 0x4F76E0; 
	__asm call ebx;

	__asm popfd;
	__asm popad;

	//Handle inventory operation
	//.text:0050F5C0 ; void __thiscall CGObjPC::HandleInventoryOp_Any(srCGObj_PC_AND_OTHERS *CGObjPC, int pMsg)
	REMODEL_GET_VIRTUAL_FN(pPC, void(__thiscall*)(CGObjPC*, CMsgStreamBuffer*), 0x608)(pPC, pMsg);

	CNetHelper::FreeMsg(pMsg);
	reinterpret_cast<void(__thiscall*)(BYTE*)>(0x0042F910)(pOpData); //dctor for pOpData
}

//SP_BUY_ITEM = 8,  SP_BUY_ITEM_COS = 19, (InventoryOperation, 0x7034)
int __fastcall CNewNet::MyExecHandlerForCGObjPC_Msg(CGObjPC* pPC, void* /* dummy edx*/, CMsgStreamBuffer* pMsg)
{
	if (pMsg == NULL)
		return s_pfnExecHandlerForCGObjPC_Msg(pPC, pMsg);

	if (pMsg->GetID() == 0x5050)
	{
		int nReqType = pMsg->Read<int>();
		if (nReqType == 0) //get guild member list for recall op
		{
			CNewNet::SendRecallGuildMemberList(pPC);
		}

		if (nReqType == 1)
		{
			std::string strTargetName = pMsg->ReadStringA();
			CNewNet::SendRecallGuildMemberConfirmReq(pPC, strTargetName);
		}

		if (nReqType == 2)
		{
			CNewNet::HandleRecallGuildMemberConfirm(pPC);
		}

		pMsg->SetReadPos(pMsg->GetWritePos());
		CNetHelper::FreeMsg(pMsg);
		return NULL;

	}
#if 0
	CFleaMarket* pFleaMarket = pPC->GetFleaMarket();
	if (pFleaMarket != NULL)
	{
		LOG_WRITE(LOG_WARNING, "pFleaMarket = 0x%x", pFleaMarket);
		g_StallNetworkMgr.RemoveSaleDataBySellerCharID(pPC->GetDBID());
		
		for (int i = 0; i < 10; i++)
		{
			SFleaMarketSlot slot = pFleaMarket->arrSlots[i];
			if (!slot.IsUsed())
				continue;

			SStallNetItemSaleData sale;

			sale.nSaleID = -1; //set on add
			sale.strSellerName = pPC->GetCharName();
			sale.btUnk = 0; //deg (?)
			sale.wQuantity = slot.GetQuantity();
			sale.btLevel = slot.GetItem()->GetItemDegree(); //this is NOT opt level, this is like degree i think
			sale.qwPrice = slot.GetPrice();
			sale.qwMaybeTime = 1;
		
		
			sale.nSellerCharID = pPC->GetDBID();
			sale.btSellerItemSlotIdx = slot.GetSellerInvSlotIndex();

			g_StallNetworkMgr.AddSaleData(sale);

			LOG_WRITE(LOG_WARNING, "Added sale data, slot idx %d char %d item = 0x%x", sale.btSellerItemSlotIdx, sale.nSellerCharID, slot.GetItem());
		}
	}
#endif

	
	if (pMsg->GetID() == 0x7034)
	{
		WORD wOldReadPos = pMsg->GetReadPos();
		pMsg->SetReadPos(6); //DATA_START

		BYTE btOpType = pMsg->Read<BYTE>();

		LOG_WRITE(LOG_WARNING, "OperationType %d", btOpType);

		//UPDATE_SLOTS_INV
		if (btOpType == 0)
		{
			g_OldTrijobMgr.HandleItemMoveMsg(pPC, pMsg);
			pMsg->SetReadPos(wOldReadPos);
			return s_pfnExecHandlerForCGObjPC_Msg(pPC, pMsg);
		}

		pMsg->SetReadPos(wOldReadPos);
	}

	if (pMsg->GetID() == 0x7519)
	{
		WORD wOldReadPos = pMsg->GetReadPos();
		pMsg->SetReadPos(6); //DATA_START

		bool bPassThrough = CNewNet::OnForgotternWorldPartyAction(pPC, pMsg);
		if (bPassThrough)
		{
			pMsg->SetReadPos(wOldReadPos);
			return s_pfnExecHandlerForCGObjPC_Msg(pPC, pMsg);
		}
		else
		{
			pMsg->SetReadPos(pMsg->GetWritePos());
			CNetHelper::FreeMsg(pMsg);
			return NULL;
		}
	}
	return s_pfnExecHandlerForCGObjPC_Msg(pPC, pMsg);
}

#if 1 == 0
//TODO: Move this to some pretty place.
DWORD nMsElapsedSinceLastDelivery = 0;
DWORD nLastMsgRecvTime = 0;
bool bIsFirstMsg = true;
const int cnDeliveryIntervalMs = 10;
#endif

int nLastCaravanHunterDistanceCheckTime = 0;

void UpdateConsignmentCaravanParticipation(IGObj* pObject)
{
#define ADHOC_INTERVAL 1000
	//=========================================================================
	//Basic checks

	if (!pObject->IsPC())
		return;

	if (nLastCaravanHunterDistanceCheckTime == 0)
		nLastCaravanHunterDistanceCheckTime = GetTickCount();

	int nElapsed = GetTickCount() - nLastCaravanHunterDistanceCheckTime;
	if (nElapsed < ADHOC_INTERVAL)
		return;

	nLastCaravanHunterDistanceCheckTime = GetTickCount();

	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return;

	//=========================================================================

	SConsignmentCaravanEventDefDbRecord eventDef;
	if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find [%d] eevent def record",
			__FILE__, __FUNCTION__, g_ConsignmentCaravanMgr.nRunningEventID);
		return;
	}

	//=========================================================================
	__OBJ_MGR_PLAYER_LST lstPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();
	const float fRange = std::max<int>(eventDef.nMaxRangeThief, eventDef.nMaxRangeHunter);

	for (; it != lstPlayers.end(); it++)
	{
		CGObjPC* pPlayer = *it;

		if (pPlayer->GetJobState() != JOBSTATE_HUNTER)
			continue;

		if (pPlayer->GetLifeState() != LIFESTATE_ALIVE)
			continue;

		float fDistance = 0.0f;
		if(!g_ConsignmentCaravanMgr.TryGetDistanceToWalkingMob(fDistance, pPlayer->GetDBID()))
			continue;

		if (fDistance > fRange)
			continue;

		//Need to update :)
		__MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC_IT it = g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.find(pPlayer->GetDBID());
		if (it != g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.end())
			it->second++; //increase by 1 second
		else g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.insert(
			std::make_pair(pPlayer->GetDBID(), 1)
		);
	}
	//=========================================================================
}

int nLastRegisterConsignmentCaravanParticipantsTime = 0;

void RegisterConsignmentCaravanParticipants(IGObj* pObject)
{
#define ADHOC_INTERVAL 5000

	//===========================================================================
	//Basic checks
	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return;

	if (!pObject->IsPC())
		return;

	if (nLastRegisterConsignmentCaravanParticipantsTime == 0)
		nLastRegisterConsignmentCaravanParticipantsTime = GetTickCount();

	int nElapsed = GetTickCount() - nLastRegisterConsignmentCaravanParticipantsTime;
	if (nElapsed < ADHOC_INTERVAL)
		return;
	
	//Period expired, now try to register players if its needed for em

	nLastRegisterConsignmentCaravanParticipantsTime = GetTickCount();

	SConsignmentCaravanEventDefDbRecord eventDef;
	if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find [%d] eevent def record",
			__FILE__, __FUNCTION__, g_ConsignmentCaravanMgr.nRunningEventID);
		return;
	}

	//===========================================================================

	int nMobGameID = g_NetCmdMgr.GetNetCmdMobGameIdByTagID(g_ConsignmentCaravanMgr.nRunningMobTagID);

	IGObj* pMonster = CGame::GetObjByGameID(nMobGameID);
	if (pMonster == NULL)
		return;

	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();

	const float fRange = std::max<int>(eventDef.nMaxRangeThief, eventDef.nMaxRangeHunter);

	__OBJ_MGR_PLAYER_LST lstNearbyPlayers = CObjMgr::GetPlayersNearGameObj(pMonster, fRange);
	__OBJ_MGR_PLAYER_LST_IT itPlayer = lstNearbyPlayers.begin();


	for (; itPlayer != lstNearbyPlayers.end(); itPlayer++)
	{
		CGObjPC* pCurPC = *itPlayer;

		//
		if (pCurPC->GetJobState() != JOBSTATE_THIEF && pCurPC->GetJobState() != JOBSTATE_HUNTER)
			continue;

		CPcInstanceState* pInstanceState = g_pIDM->GetStateForPC(pCurPC);
		if (pInstanceState == NULL)
			continue;

		bool bIsRegisteredForParticipation = pInstanceState->GetBool(
			E_PC_INSTANCE_STATE_BOOL::IS_REGISTERED_FOR_CONSIGNMENT_CARAVAN
				);

		if (bIsRegisteredForParticipation)
			continue;

		//Player needs to be registered..
		pInstanceState->SetBool(E_PC_INSTANCE_STATE_BOOL::IS_REGISTERED_FOR_CONSIGNMENT_CARAVAN, true);

		g_ConsignmentCaravanMgr.RegisterForRangeTimeoutCheck(pCurPC->GetDBID());


		pDbSet->CallConsignmentCaravan_RegisterParticipant(
			g_ConsignmentCaravanMgr.nRunningEventID, pCurPC->GetDBID(), pCurPC->GetJobState()
		);

		//send show event info window to player
		g_ConsignmentCaravanMgr.SendShowEventInfoWndMsg(pCurPC, true);
		g_ConsignmentCaravanMgr.SendRegisterParticipantReqToFilter(pCurPC);

		if (pCurPC->GetJobState() == JOBSTATE_HUNTER)
			g_ConsignmentCaravanMgr.SendHunterProtectionTime(pCurPC);

		g_ConsignmentCaravanMgr.SendEventInfoUpdate(pCurPC);
	}
}

void __stdcall CNewNet::MyDispatchMsg(IGObj* pObject)
{
	if (pObject->IsPC())
	{
		try
		{
			CDbTriggerActions::ConsumeAll();
		}
		catch (...)
		{
			LOG_WRITE(LOG_ERROR, "Exception occoured on %s, calling CDbTriggerActions::ConsumeAll()", __FUNCTION__);
		}

		try
		{
			CAutoCharActionManager::UseRepairHammer(static_cast<CGObjPC*>(pObject));
		}
		catch (...)
		{
			LOG_WRITE(LOG_ERROR, "Exception occoured on %s, calling CAutoCharActionManager::UseRePairHammer(pPC)", __FUNCTION__);
		}


		try
		{
			//Consignment caravan system
			UpdateConsignmentCaravanParticipation(pObject);
			RegisterConsignmentCaravanParticipants(pObject);
		}
		catch (...)
		{
			LOG_WRITE(LOG_ERROR, "Exception occoured on [%s][%s], check consignment caravan update hunter protection time/register participant",
				__FILE__, __FUNCTION__);
		}
	}

	return s_pfnDispatchMsg(pObject);
}


void CNewNet::Setup()
{
	s_pfnExecHandlerForCGObjPC_Msg = reinterpret_cast<FN_EXEC_HANDLER_FOR_CGOBJPC_MSG>(
		FN_EXEC_HANDLER_FOR_CGOBJPC_MSG_OFFSET
		);

	s_pfnDispatchMsg = reinterpret_cast<FN_DISPATCH_MSG>(
		FN_DISPATCH_MSG_FN_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnExecHandlerForCGObjPC_Msg, CNewNet::MyExecHandlerForCGObjPC_Msg);
	DetourAttach(&(PVOID&)s_pfnDispatchMsg, CNewNet::MyDispatchMsg);
	DetourTransactionCommit();
}

void CNewNet::ExecHandlerForPC(CGObjPC* pPC, CMsgStreamBuffer* pMsg)
{
	s_pfnExecHandlerForCGObjPC_Msg(pPC, pMsg);
	CNetHelper::FreeMsg(pMsg);
}

//true = pass-through original, false = custom handled
bool CNewNet::OnForgotternWorldPartyAction(CGObjPC* pPC, CMsgStreamBuffer* pMsg)
{
	int nGameID = pMsg->Read<int>();

	IGObj* pSelectedObj = pPC->GetCurSelectedObj();
	if (pSelectedObj == NULL)
		return true;

	//Not our special guild recall npc
	if (strcmp(pSelectedObj->GetCodeName(), "NPC_FWORLD_RECALL_GUILD") != 0)
		return true;

	CNewNet::SendRecallGuildMemberList(pPC);

	return false;

#if 0 

	CGuild* pGuild = pPC->GetGuild();
	if (pGuild == NULL)
	{
		//Player does not have a guild... report it somehow idk
		return false;
	}

	CGuildMember* pGuildMember = pGuild->GetMemberByCharID(pPC->GetDBID());
	if (pGuildMember == NULL)
		return false;

	if (!pGuildMember->IsGuildMaster())
		return false;

	CInstanceGuild* pInstanceGuild = pGuild->GetInstance();

	SWorldID recallWorld;
	pPC->GetWorldID(recallWorld);

	SPosInfo recallPos;
	pPC->GetPosInfo(recallPos);

	STeleportPos recallTpPos(recallPos);

	__OBJ_MGR_PLAYER_LST lstGuildMembers = CObjMgr::GetGuildMembers(pInstanceGuild->GetID());
	__OBJ_MGR_PLAYER_LST_IT itGuildMember = lstGuildMembers.begin();

	
	for (; itGuildMember != lstGuildMembers.end(); itGuildMember++)
	{
		CGObjPC* pMemberPC = *itGuildMember;

		//Dont need to teleport himself
		if (pMemberPC == pPC)
			continue;

		pMemberPC->TeleportTo(recallWorld, recallTpPos);
		LOG_WRITE(LOG_WARNING, "recalled %s", pMemberPC->GetCharName());

	}
#endif

	return false;
}

bool CNewNet::SendRecallGuildMemberList(CGObjPC* pCaller)
{
	CGuild* pGuild = pCaller->GetGuild();
	if (pGuild == NULL)
		return false;

	CInstanceGuild* pGuildInstance = pGuild->GetInstance();
	if (pGuildInstance == NULL)
		return false;

	__OBJ_MGR_PLAYER_LST lstGuildMembers = CObjMgr::GetGuildMembers(pGuildInstance->GetID());
	__OBJ_MGR_PLAYER_LST_IT itGuildMember = lstGuildMembers.begin();
	
	CMsgStreamBuffer* pMsg = pCaller->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<int>(6);

	pMsg->Write<int>(lstGuildMembers.size() - 1);
	for (; itGuildMember != lstGuildMembers.end(); itGuildMember++)
	{
		CGObjPC* pMemberPC = *itGuildMember;

		//No point showing 'recaller' in the list
		if (pMemberPC == pCaller)
			continue;

		pMsg->WriteStringA(pMemberPC->GetCharName());
		pMsg->Write<bool>(true);						//todo: get this info later
		pMsg->Write<BYTE>(pMemberPC->GetLevel());
		pMsg->Write<int>(10);							//todo: get this info later (TJ?)
	}

	pCaller->SendMsgToPeer(pMsg);
	return true;
}

bool CNewNet::SendRecallGuildMemberConfirmReq(CGObjPC* pCaller, const std::string& strTargetName)
{
	//Checks... just in case :/
	CGuild* pGuild = pCaller->GetGuild();
	if (pGuild == NULL)
		return false;

	CInstanceGuild* pGuildInstance = pGuild->GetInstance();
	if (pGuildInstance == NULL)
		return false;

	CGObjPC* pTargetPC = NULL;

	__OBJ_MGR_PLAYER_LST lstGuildMembers = CObjMgr::GetGuildMembers(pGuildInstance->GetID());
	__OBJ_MGR_PLAYER_LST_IT itGuildMember = lstGuildMembers.begin();

	for (; itGuildMember != lstGuildMembers.end(); itGuildMember++)
	{
		CGObjPC* pMemberPC = *itGuildMember;
		if (strcmp(pMemberPC->GetCharName(), strTargetName.c_str()) == 0)
		{
			pTargetPC = pMemberPC;
			break;
		}
	}

	if (pTargetPC == NULL)
	{
		LOG_WRITE(LOG_ERROR, "[%s][%s] - recall player is not in caller guild ! caller = [%s], target = [%s]",
			__FILE__, __FUNCTION__, pCaller->GetCharName(), strTargetName.c_str());

		return false;
	}

	CPcInstanceState* pTargetInstance = g_pIDM->GetStateForPC(pTargetPC);
	if (pTargetInstance == NULL)
		return false;

	//anti-abuse, check if actual caller was that one saved-up (on confirm / decline)
	pTargetInstance->SetString(
		E_PC_INSTANCE_STATE_STRING::LAST_GUILD_RECALL_CALLER_NAME, pCaller->GetCharName()
	);

	pTargetInstance->SetInt(
		E_PC_INSTANCE_STATE_INT::LAST_GUILD_RECALL_GUILD_TIMESTAMP, GetTickCount()
	);

	CMsgStreamBuffer* pMsg = pTargetPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<int>(7);
	pMsg->WriteStringA(pCaller->GetCharName());
	pTargetPC->SendMsgToPeer(pMsg);

	return true;
}

//note: may want to add more checks here... for confirming 
//if player can be teleported
bool CNewNet::HandleRecallGuildMemberConfirm(CGObjPC* pRecalledPlayer)
{
#define ADHOC_ACCEPT_REQUEST_TIMEOUT_MS	60 * 1000 
	CPcInstanceState* pTargetInstance = g_pIDM->GetStateForPC(pRecalledPlayer);

	if (pTargetInstance == NULL)
		return false;

	int nElapsed = GetTickCount() - pTargetInstance->GetInt(
		E_PC_INSTANCE_STATE_INT::LAST_GUILD_RECALL_GUILD_TIMESTAMP
	);

	//Timed out to accept recall request
	if (nElapsed > ADHOC_ACCEPT_REQUEST_TIMEOUT_MS)
	{
		pTargetInstance->SetString(E_PC_INSTANCE_STATE_STRING::LAST_GUILD_RECALL_CALLER_NAME, std::string());
		pTargetInstance->SetInt(E_PC_INSTANCE_STATE_INT::LAST_GUILD_RECALL_GUILD_TIMESTAMP, 0);
		return false;
	}

	std::string strCallerName = pTargetInstance->GetString(
		E_PC_INSTANCE_STATE_STRING::LAST_GUILD_RECALL_CALLER_NAME
	);
	
	CGObjPC* pCallerPC = CObjMgr::GetPlayerByCharName(strCallerName);
	if (pCallerPC == NULL)
		return false;

	SWorldID recallWorld;
	pCallerPC->GetWorldID(recallWorld);

	SPosInfo recallPos;
	pCallerPC->GetPosInfo(recallPos);

	STeleportPos recallTpPos(recallPos);
	pRecalledPlayer->TeleportTo(recallWorld, recallTpPos);

	pTargetInstance->SetString(
		E_PC_INSTANCE_STATE_STRING::LAST_GUILD_RECALL_CALLER_NAME, 
		std::string());

	pTargetInstance->SetInt(E_PC_INSTANCE_STATE_INT::LAST_GUILD_RECALL_GUILD_TIMESTAMP, 0);
	return true;
}