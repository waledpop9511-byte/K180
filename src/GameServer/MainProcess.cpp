#include "pch.h"
#include "MainProcess.h"
#include "MsgStreamBuffer.h"
#include "DbTriggerActions.h"
#include "GObjPC.h"
#include "ObjMgr.h"
#include "Game.h"
#include "ShardNetManager.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "GObjMisc.h"
#include "AutoPotManager.h"
#include "IGObj.h"
#include "NetHelper.h"
#include "GItem.h"
#include "Party.h"
#include "Guild.h"
#include "InstanceGuild.h"
#include "TrainingCamp.h"
#include "InstanceTrainingCamp.h"
#include "ConfigMgr.h"
#include "FleaMarket.h"
#include "StallNetworkMgr.h"
#include "NetCmdMgr.h"



CMainProcess::FN_SET_MSG_HANDLER CMainProcess::s_pfnSetMsgHandler;
CMainProcess::FN_HANDLE_MSG CMainProcess::s_pfnHandleMsg;
//CMainProcess::FN_MSG_HANDLER CMainProcess::s_pfnCustomMsgHandler;
CMainProcess::FN_GET_INSTANCE CMainProcess::s_pfnGetInstance;
//__MSG_HANDLER_MAP CMainProcess::s_mapMsgHandlers;
#define SET_MSG_HANDLER_FUNC_OFFSET			0x0094CBE0
#define HANDLE_MSG_FUNC_OFFSET				0x0094CBF0
#define GET_INSTANCE_FUNC_OFFSET			0x00401D30


void CMainProcess::Initialize()
{
	s_pfnSetMsgHandler = reinterpret_cast<FN_SET_MSG_HANDLER>(SET_MSG_HANDLER_FUNC_OFFSET);
	s_pfnHandleMsg = reinterpret_cast<FN_HANDLE_MSG>(HANDLE_MSG_FUNC_OFFSET);
	s_pfnGetInstance = reinterpret_cast<FN_GET_INSTANCE>(GET_INSTANCE_FUNC_OFFSET);

	//CMainProcess* pInst = CMainProcess::GetInstance();

	//s_pfnSetMsgHandler(pInst, 0x7777, MyFilterMsgHandler);

	//std::cout << "Custom msg handler registered for 0x7777" << std::endl;

	//SR_READY_TO_PLAY, userpurge, weirrd one :P
	//s_pfnCustomMsgHandler = reinterpret_cast<FN_MSG_HANDLER>(0x00403350);

	
	DetourTransactionBegin();

	//DetourAttach(&(PVOID&)s_pfnSetMsgHandler, CMainProcess::MySetMsgHandler);
	DetourAttach(&(PVOID&)s_pfnHandleMsg, CMainProcess::MyHandleMsg);
	//DetourAttach(&(PVOID&)s_pfnCustomMsgHandler, CMainProcess::MyCustomMsgHandler);
	
	

	DetourTransactionCommit();
	
}

__int16 __fastcall CMainProcess::MySetMsgHandler(CMainProcess* self, void* /* dummy edx */, __int16 id, void* handler)
{
	LOG_WRITE(LOG_WARNING, " id = 0x%04X, handler = 0x%p",
		id, handler);

	return s_pfnSetMsgHandler(self, id, handler);
}

/*
//TODO: Move this to some pretty place.
DWORD nMsElapsedSinceLastDelivery = 0;
DWORD nLastMsgRecvTime = 0;
bool bIsFirstMsg = true;
const int cnDeliveryIntervalMs = 1000;
*/

int nLastMsgProcStartTime = 0;
#define MSG_HANDLER_REPORT_LAG_AFTER_MS		2500


struct SItemInfo
{
	std::wstring strName;
	BYTE* pItemData;
	int nDataLen;
};

CMsgStreamBuffer* BuildChatItemLinkClientMsg(BYTE eChatType, std::string strSenderName, std::wstring strMsgText, int nGameID, std::vector<SItemInfo> vItemInfo)
{
	CMsgStreamBuffer* pClientMsg = CNetHelper::AllocMsg(0x5010, false);
	pClientMsg->Write<int>(37); //ChatInfoNew

	wchar_t szBuffer[512] = { 0 };

	//Depending on format..
	wchar_t szPrefix[16] = { 0 };

	if (eChatType == E_CHAT_TYPE::LOCAL_ALL || eChatType == E_CHAT_TYPE::LOCAL_GM 
		|| eChatType == E_CHAT_TYPE::GLOBAL || eChatType == E_CHAT_TYPE::STALL
		)
		wsprintf(szBuffer, L"%s:%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());

	if (eChatType == E_CHAT_TYPE::LOCAL_ALL)
	{
		CGObjPC* pSender = CObjMgr::GetPlayerByCharName(strSenderName);
		if (pSender != NULL)
		{
			if (pSender->GetJobState() != 4)
			{
				std::string strNickName = pSender->GetNickName();
				wsprintf(szBuffer, L"*%s:%s", std::wstring(strNickName.begin(), strNickName.end()).c_str(), strMsgText.c_str());
			}
			else
				wsprintf(szBuffer, L"%s:%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());
		}
	}

	if (eChatType == E_CHAT_TYPE::PARTY)
		wsprintf(szBuffer, L"%s(Party):%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());

	if (eChatType == E_CHAT_TYPE::GUILD)
		wsprintf(szBuffer, L"%s(Guild):%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());

	if (eChatType == E_CHAT_TYPE::UNION)
		wsprintf(szBuffer, L"%s(Union%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());

	if (eChatType == E_CHAT_TYPE::ACADEMY)
		wsprintf(szBuffer, L"%s(Academy):%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());

	//Formatting outside.
	if (eChatType == E_CHAT_TYPE::PRIVATE)
		wsprintf(szBuffer, L"%s", strMsgText.c_str());

	if (eChatType == E_CHAT_TYPE::GLOBAL)
	{
		CGObjPC* pPC = CObjMgr::GetPlayerByGameID(nGameID);
		if (pPC != NULL)
		{
			CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
			int nGlobalRefItemID = pState->GetInt(E_PC_INSTANCE_STATE_INT::LAST_USED_GLOBAL_CHAT_ITEM_REF_ID);
			if (CRefDataManager::IsGlobalChatMultiShard(nGlobalRefItemID))
			{
				const SMiscConfig* pMiscConfig = CConfigMgr::GetMiscConfig();
				wsprintf(szBuffer, L"[%s]%s:%s", pMiscConfig->strMultiShardSrvTag.c_str(), std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgText.c_str());
			}
		}
	}

	pClientMsg->Write<BYTE>(eChatType);
	pClientMsg->WriteStringW(szBuffer);

	if (eChatType == E_CHAT_TYPE::LOCAL_ALL || eChatType == E_CHAT_TYPE::LOCAL_GM || eChatType == E_CHAT_TYPE::GLOBAL)
		pClientMsg->Write<int>(nGameID);

	if (eChatType == E_CHAT_TYPE::GLOBAL)
	{
		CGObjPC* pPC = CObjMgr::GetPlayerByGameID(nGameID);
		if (pPC != NULL)
		{
			CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
			int nGlobalRefItemID = pState->GetInt(E_PC_INSTANCE_STATE_INT::LAST_USED_GLOBAL_CHAT_ITEM_REF_ID);
			pClientMsg->Write<DWORD>(CRefDataManager::GetGlobalChatColor(nGlobalRefItemID));
		}
		else
		{
			pClientMsg->Write<DWORD>(0xFFFFFF00);
		}
	}

	pClientMsg->Write<int>(vItemInfo.size());

	for (int i = 0; i < vItemInfo.size(); i++)
	{
		SItemInfo stCur = vItemInfo[i];
		pClientMsg->WriteStringW(stCur.strName);
		pClientMsg->Write<int>(stCur.nDataLen);
		pClientMsg->Write(stCur.pItemData, stCur.nDataLen);
	}
	return pClientMsg;
}

int __fastcall CMainProcess::MyHandleMsg(
	CMainProcess* self, void* /* dummy edx */, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg
)
{
	int res = 0;

	try
	{
		//Massive msg.
		if (pMsg == NULL)
			return res = s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);

		nLastMsgProcStartTime = GetTickCount();

#if 0
		if (pMsg->GetID() != 0x2007 && pMsg->GetID() != 0x600D)
		{
			LOG_WRITE(LOG_WARNING, "%s - MsgID = 0x%x", __FUNCTION__, pMsg->GetID());
			pMsg->Dump();
	}
#endif

		bool bHandledStallNet = g_StallNetworkMgr.HandleMsg(pMsg);
		if (bHandledStallNet)
			return NULL;

		if (pMsg->GetID() == MSGID_FILTER_CMD_NEW)
		{
			//pMsg->Dump();
			g_NetCmdMgr.HandleMsg(pMsg);
			pMsg->SetReadPos(pMsg->GetWritePos());
			CNetHelper::FreeMsg(pMsg);

			return NULL;
		}

		if (pMsg->GetID() == MSGID_SM_TO_GS)
		{
			WORD wWritePos = pMsg->GetWritePos();

			BYTE btType = pMsg->Read<BYTE>();

			//SM delivery job DTO 
			if (btType == 0x05)
				CDbTriggerActions::HandleSmDtoMsg(pMsg);

			if (btType == 0x06) //CHAT_ITEMLINK_FROM_SHARD
			{
				E_CHAT_TYPE::Enum eChatType = pMsg->Read<E_CHAT_TYPE::Enum>();
				int nSenderDBID;

			}
			if (pMsg->GetReadPos() != pMsg->GetWritePos())
				pMsg->SetReadPos(wWritePos);

			int nElapsed = GetTickCount() - nLastMsgProcStartTime;
			if (nElapsed >= MSG_HANDLER_REPORT_LAG_AFTER_MS)
			{
				LOG_WRITE(LOG_WARNING, "%s -> it took over %d ms (%d ms) to process msgid 0x%x",
					__FUNCTION__, MSG_HANDLER_REPORT_LAG_AFTER_MS, nElapsed, pMsg->GetID()
				);
			}

			CNetHelper::FreeMsg(pMsg);

			return NULL;
		}

#ifdef ENABLE_SHARDNET_CONTAINER_MSG_HOOK
		if (pMsg->GetID() == 0xB808)
		{
			WORD wInnerMsgID = pMsg->Read<WORD>();
				
			if (wInnerMsgID == 0xB808)
			{
				BYTE btChatType = pMsg->Read<BYTE>();
				if (btChatType == 0x06)
				{
					std::string strMsg = pMsg->ReadStringA();
					LOG_WRITE(LOG_WARNING, "GlobalChat (from sm), Msg = %s",
						strMsg.c_str());
				}
			}



			WORD wWritePos = pMsg->GetWritePos();
			if (pMsg->GetReadPos() != pMsg->GetWritePos())
				pMsg->SetReadPos(wWritePos);
		}
#endif
		
#ifdef __SHARDNET_DEMO__
		//16.01.2022 shard mgr net update demo
		if (pMsg->GetID() == 0x8888)
		{
			LOG_WRITE(LOG_WARNING, "%s - shard net demo", __FUNCTION__);

			//Demo for sending a packet to shard manager.
#if 1 == 0
			CMsgStreamBuffer* pAckMsg = CShardNetManager::AllocMsgForSM();
			pAckMsg->SetMsgID(0x8888);
			pAckMsg->WriteStringA("Hello from GS!");

			CShardNetManager::SendMsgToSM(pAckMsg);
			CNetHelper::FreeMsg(pMsg);
			return NULL;
#endif

			BYTE btType = pMsg->Read<BYTE>();

			//0 - request player position.
			if (btType == 0x00)
			{
				std::string strTeleportThisPlayerCharname = pMsg->ReadStringA();
				std::string strTeleportToThisPlayerCharname = pMsg->ReadStringA();

				//Get the 'target' player charnaame *TO WHICH* we will teleport..
				CGObjPC* pPC = CGame::GetPlayerByCharName(strTeleportToThisPlayerCharname.c_str());

				//The player is not present on this gameserver.
				if (pPC == NULL)
				{
					CNetHelper::FreeMsg(pMsg);
					return NULL;
				}

				SWorldID stWorldID;
				pPC->GetWorldID(stWorldID);

				SPosInfo posInfo;
				pPC->GetPosInfo(posInfo);


				//Allocate for SM
				CMsgStreamBuffer* pAckMsg = CShardNetManager::AllocMsgForSM();
				pAckMsg->SetMsgID(0x8888);

				//0x00 = pos info for shard net
				pAckMsg->Write<BYTE>(0x00);
				pAckMsg->WriteStringA(strTeleportThisPlayerCharname);
				pAckMsg->WriteStringA(strTeleportToThisPlayerCharname);
				pAckMsg->Write<DWORD>(stWorldID.dwWorldID);
				pAckMsg->Write<WORD>(posInfo.wRegionID);
				pAckMsg->Write<float>(posInfo.fltX);
				pAckMsg->Write<float>(posInfo.fltY);
				pAckMsg->Write<float>(posInfo.fltZ);

				//Send to SM
				CShardNetManager::SendMsgToSM(pAckMsg);
			}

			if (btType == 0x01)
			{
				std::string strCharName = pMsg->ReadStringA();
				DWORD dwWorldID = pMsg->Read<DWORD>();
				WORD wRegionID = pMsg->Read<WORD>();
				float fPosX = pMsg->Read<float>();
				float fPosY = pMsg->Read<float>();
				float fPosZ = pMsg->Read<float>();

					
				CGObjPC* pPC = CGame::GetPlayerByCharName(strCharName.c_str());
				if (pPC != NULL)
				{
					SWorldID stWorldID(dwWorldID);
					SPosInfo posInfo(wRegionID, fPosX, fPosY, fPosZ);

					pPC->TeleportTo(stWorldID, posInfo);
					LOG_WRITE(LOG_WARNING, "teleporting player...");
				}
				else
				{
					LOG_WRITE(LOG_WARNING, "cannot tp player on this gs coz hes not there ... this is a job for other gs");
				}
			}
		}

#endif

		//In-development

	
		//lag reported after this scope exit
		if (pMsg->GetID() == MSGID_FILTER_TO_GS)
		{
			WORD wReadPos = pMsg->GetReadPos();
			WORD wWritePos = pMsg->GetWritePos();

			std::string key = pMsg->ReadStringA();
			E_FILTER_GS_REQ_MSG_TYPE::Enum type = pMsg->Read<E_FILTER_GS_REQ_MSG_TYPE::Enum>();

			int nDBID = pMsg->Read<int>();

			if (strcmp(key.c_str(), FILTER_API_KEY) != 0)
			{
				LOG_WRITE(LOG_WARNING, "Player DBID %d trying to abuse filter internal msg.", nDBID);

				if (pMsg->GetReadPos() != pMsg->GetWritePos())
					pMsg->SetReadPos(wWritePos);
			}

			if (type == E_FILTER_GS_REQ_MSG_TYPE::CURRENT_REGION)
			{
				CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);

				//Send the player region.
				if (pPC != NULL && pPC->GetInstance() != NULL)
				{
					CMsgStreamBuffer* pAckMsg = pPC->AllocMsgForPeer(MSGID_GS_TO_FILTER);

					SPosInfo posInfo;
					pPC->GetPosInfo(posInfo);

					SWorldID worldID;
					pPC->GetWorldID(worldID);

					pAckMsg->Write<E_FILTER_GS_ACK_MSG_TYPE::Enum>(E_FILTER_GS_ACK_MSG_TYPE::CURRENT_REGION);
					pAckMsg->Write<short>(posInfo.wRegionID);

					//31.01.2023
					pAckMsg->Write<float>(posInfo.fltX);
					pAckMsg->Write<float>(posInfo.fltY);
					pAckMsg->Write<float>(posInfo.fltZ);

					pAckMsg->Write<WORD>(worldID.wWorldID);
					pAckMsg->Write<WORD>(worldID.wLayerID);

					//FreeMsg is called by net engine.
					pPC->SendMsgToPeer(pAckMsg);

					//Sleep(253);

					//std::cout << "[Debug] Sent region id to player by peer" << std::endl;
				}
			}

			if (type == E_FILTER_GS_REQ_MSG_TYPE::SESSION_INFO)
			{
				bool bIsUsingExtTool = pMsg->Read<bool>();
				bool bHasPremium = pMsg->Read<bool>();
				//13.05.2022
				std::string strHwid = pMsg->ReadStringA();

				CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);
				if (pPC != NULL && pPC->GetInstance() != NULL)
				{
					CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);

					if (pState != NULL)
					{
						pState->SetBool(E_PC_INSTANCE_STATE_BOOL::IS_USING_EXTERNAL_TOOL, bIsUsingExtTool);
						pState->SetBool(E_PC_INSTANCE_STATE_BOOL::HAS_PREMIUM_SUBSCRIPTION, bHasPremium);
						//13.05.2022
						pState->SetString(E_PC_INSTANCE_STATE_STRING::HWID, strHwid);
					}
				}
			}

			if (type == E_FILTER_GS_REQ_MSG_TYPE::TELEPORT_TO_TOWN)
			{
				CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);
				if (pPC != NULL && pPC->GetInstance() != NULL)
					pPC->TeleportToTown();
			}

			if (type == E_FILTER_GS_REQ_MSG_TYPE::CHAT_ITEMLINK_FROM_SHARD)
			{
				int nGameID = pMsg->Read<int>();
				int nIdentifier = pMsg->Read<int>();
				E_CHAT_TYPE::Enum eChatType = pMsg->Read<E_CHAT_TYPE::Enum>();
				std::string strSenderName = pMsg->ReadStringA();
				std::string strReceiverName = pMsg->ReadStringA();
				std::wstring strMsgText = pMsg->ReadStringW();
				std::wstring strMsgTextOriginal(strMsgText.c_str());

				int nItemCount = pMsg->Read<int>();

				std::vector<SItemInfo> vItemInfo;

				for (int i = 0; i < nItemCount; i++)
				{
					std::wstring strItemName = pMsg->ReadStringW();
					BYTE btSlotIndex = pMsg->Read<BYTE>();
					int nItemDataLen = pMsg->Read<int>();

					BYTE* pItemData = new BYTE[nItemDataLen];
					pMsg->Read(pItemData, nItemDataLen);

					SItemInfo stInfo;
					stInfo.strName = strItemName;
					stInfo.pItemData = pItemData;
					stInfo.nDataLen = nItemDataLen;

					vItemInfo.push_back(stInfo);
				}

				if (eChatType == E_CHAT_TYPE::PRIVATE)
				{
					wchar_t szBuffer[512] = { 0 };
					wsprintf(szBuffer, L"%s(TO):%s", std::wstring(strReceiverName.begin(), strReceiverName.end()).c_str(), strMsgText.c_str());
					strMsgText = szBuffer;
				}

				CMsgStreamBuffer* pClientMsg = BuildChatItemLinkClientMsg(eChatType, strSenderName, strMsgText, nGameID, vItemInfo);

				if (eChatType == E_CHAT_TYPE::LOCAL_ALL || eChatType == E_CHAT_TYPE::LOCAL_GM)
				{
					CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);

					if(pPC != NULL)
						pPC->BroadcastMsgToNearbyPlayers(pClientMsg);

				}

				if (eChatType == E_CHAT_TYPE::PARTY)
				{
					__OBJ_MGR_PLAYER_LST lstParty = CObjMgr::GetPartyMembers(nIdentifier);
					__OBJ_MGR_PLAYER_LST_IT itMember = lstParty.begin();

					for (; itMember != lstParty.end(); itMember++)
					{
						CGObjPC* pMember = *itMember;
						CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pMember);
						pMember->SendMsgToPeer(pMemberMsg);


						CMsgStreamBuffer* pBotMsg = pMember->AllocMsgForPeer(0x3026);
						pBotMsg->Write(eChatType);
						pBotMsg->WriteStringA(strSenderName);
						pBotMsg->WriteStringA(std::string(strMsgTextOriginal.begin(), strMsgTextOriginal.end()));
						pMember->SendMsgToPeer(pBotMsg);
					}
				}

				if (eChatType == E_CHAT_TYPE::GUILD)
				{
					__OBJ_MGR_PLAYER_LST lstGuild = CObjMgr::GetGuildMembers(nIdentifier);
					__OBJ_MGR_PLAYER_LST_IT itMember = lstGuild.begin();

					for (; itMember != lstGuild.end(); itMember++)
					{
						CGObjPC* pMember = *itMember;
						CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pMember);
						pMember->SendMsgToPeer(pMemberMsg);
					}
				}

				if (eChatType == E_CHAT_TYPE::UNION)
				{
					__OBJ_MGR_PLAYER_LST lstAlliance = CObjMgr::GetAllianceMembers(nIdentifier);
					__OBJ_MGR_PLAYER_LST_IT itMember = lstAlliance.begin();

					for (; itMember != lstAlliance.end(); itMember++)
					{
						CGObjPC* pMember = *itMember;
						CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pMember);
						pMember->SendMsgToPeer(pMemberMsg);
					}
				}

				if (eChatType == E_CHAT_TYPE::ACADEMY)
				{
					__OBJ_MGR_PLAYER_LST lstAcademy = CObjMgr::GetTrainingCampMembers(nIdentifier);
					__OBJ_MGR_PLAYER_LST_IT itMember = lstAcademy.begin();

					for (; itMember != lstAcademy.end(); itMember++)
					{
						CGObjPC* pMember = *itMember;
						CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pMember);
						pMember->SendMsgToPeer(pMemberMsg);
					}
				}

				if (eChatType == E_CHAT_TYPE::GLOBAL)
				{
					//*must* use CObjMgr to get by gid only on this GS
					IGObj* pPC = CObjMgr::GetPlayerByGameID(nGameID);
					int nLastGlobalRefItemID = nIdentifier;

					if (pPC != NULL)
					{
						if (CRefDataManager::IsGlobalChatMultiShard(nLastGlobalRefItemID))
						{
							CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();

							WORD wOldReadPos = pClientMsg->GetReadPos();
							pClientMsg->SetReadPos(6);
							int nDataLen = pClientMsg->GetWritePos() - pClientMsg->GetReadPos();
							BYTE* pBuffer = new BYTE[nDataLen];
							pClientMsg->Read(pBuffer, nDataLen);
							pClientMsg->SetReadPos(wOldReadPos);

							pDbSet->AddAutoNetMsgBroadcastRecord(pClientMsg->GetID(), false, false, pBuffer, nDataLen);

							delete[] pBuffer;
						}
					}

					//Not a multi-shard global, so simply send msg to all players 
					if (!CRefDataManager::IsGlobalChatMultiShard(nLastGlobalRefItemID))
					{
						CObjMgr::GetPlayerListACS()->Enter();

						__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
						__OBJ_MGR_PLAYER_LST_IT itPlayer = lstPlayers.begin();

						for (; itPlayer != lstPlayers.end(); itPlayer++)
						{
							CGObjPC* pPlayer = *itPlayer;
							CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pPlayer);
							pPlayer->SendMsgToPeer(pMemberMsg);
						}

						CObjMgr::GetPlayerListACS()->Leave();
					}
				}

				if (eChatType == E_CHAT_TYPE::PRIVATE)
				{
					CGObjPC* pSender = CObjMgr::GetPlayerByDBID(nDBID);
					CGObjPC* pTarget = CObjMgr::GetPlayerByCharName(strReceiverName);

					if (pSender != NULL)
						pSender->SendMsgToPeer(CNetHelper::CopyMsg(pClientMsg, pSender));

					if (pTarget != NULL)
					{
						wchar_t szBuffer[512] = { 0 };
						wsprintf(szBuffer, L"%s(FROM):%s", std::wstring(strSenderName.begin(), strSenderName.end()).c_str(), strMsgTextOriginal.c_str());
		
						CMsgStreamBuffer* pClientMsgForTarget = BuildChatItemLinkClientMsg(eChatType, strSenderName, szBuffer, nGameID, vItemInfo);
						pTarget->SendMsgToPeer(CNetHelper::CopyMsg(pClientMsgForTarget, pTarget));
					}
				}

				if (eChatType == E_CHAT_TYPE::STALL)
				{
					__OBJ_MGR_PLAYER_LST lstStallMembers = CObjMgr::GetStallMembers(nIdentifier);
					__OBJ_MGR_PLAYER_LST_IT itMember = lstStallMembers.begin();

					for (; itMember != lstStallMembers.end(); itMember++)
					{
						CGObjPC* pMember = *itMember;
						CMsgStreamBuffer* pMemberMsg = CNetHelper::CopyMsg(pClientMsg, pMember);
						pMember->SendMsgToPeer(pMemberMsg);
					}
				}


				CNetHelper::FreeMsg(pClientMsg);
			}


			//Coming from filter (GID used when local)
			if (type == E_FILTER_GS_REQ_MSG_TYPE::CHAT_ITEMLINK)
			{
				CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);

				if (pPC != NULL)
				{
					E_CHAT_TYPE::Enum eChatType = pMsg->Read<E_CHAT_TYPE::Enum>();
					std::string strReceiverName = pMsg->ReadStringA();
					
					std::wstring strMsgText = pMsg->ReadStringW();

					//'relay' msg here (will be sent first to shard then sent back to all gameservers)
					CMsgStreamBuffer* pSmMsg = CNetHelper::AllocMsg(0x8888, false);
					pSmMsg->Write<BYTE>(0x07);

					pSmMsg->Write<int>(nDBID);
					pSmMsg->Write<int>(pPC->GetGameID());


					int nIdentifier = 0;
					if (eChatType == E_CHAT_TYPE::PARTY)
					{
						CParty* pParty = pPC->GetParty();
						if (pParty != NULL)
							nIdentifier = pParty->GetID();
					}

					if (eChatType == E_CHAT_TYPE::GUILD)
					{
						CGuild* pGuild = pPC->GetGuild();
						if (pGuild != NULL)
							nIdentifier = pGuild->GetInstance()->GetID();
					}

					if (eChatType == E_CHAT_TYPE::UNION)
					{
						CGuild* pGuild = pPC->GetGuild();
						if (pGuild != NULL)
							nIdentifier = pGuild->GetInstance()->GetAllianceID();
					}

					if (eChatType == E_CHAT_TYPE::ACADEMY)
					{
						CTrainingCamp* pCamp = pPC->GetTrainingCamp();
						if (pCamp != NULL)
							nIdentifier = pCamp->GetInstaneTrainingCamp()->GetID();
					}

					if (eChatType == E_CHAT_TYPE::GLOBAL)
					{
						CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
						if (pState != NULL)
							nIdentifier = pState->GetInt(E_PC_INSTANCE_STATE_INT::LAST_USED_GLOBAL_CHAT_ITEM_REF_ID);
					}

					if (eChatType == E_CHAT_TYPE::STALL)
					{
						CFleaMarket* pFleaMarket = pPC->GetFleaMarket();
						if (pFleaMarket != NULL)
							nIdentifier = pFleaMarket->GetOwnerGID();
					}

					//Depending on chat type
					pSmMsg->Write<int>(nIdentifier);

					pSmMsg->Write<E_CHAT_TYPE::Enum>(eChatType);
					char szNameBuf[32] = { 0 };
					if (eChatType != E_CHAT_TYPE::PARTY)
						sprintf(szNameBuf, "%s", pPC->GetCharName());
					else sprintf(szNameBuf, "*%s", pPC->GetNickName());

					pSmMsg->WriteStringA(szNameBuf);
					pSmMsg->WriteStringA(strReceiverName);
					pSmMsg->WriteStringW(strMsgText);


					int nItemCount = pMsg->Read<int>();

					pSmMsg->Write<int>(nItemCount);

					for (int i = 0; i < nItemCount; i++)
					{
						//===============================================================
						std::wstring strItemName = pMsg->ReadStringW();
						BYTE btSlotIndex = pMsg->Read<BYTE>();

						//===============================================================
						CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(btSlotIndex);
						if (pItem == NULL)
							continue;

						//===============================================================


						CMsgStreamBuffer* pTmpMsg = CNetHelper::AllocMsg(0x0000, false);
						CNetHelper::BindStreamBufferWithMsg(pTmpMsg);
						pItem->WriteItemDataToMsg((void*)g_CStreamBufferUnk, 1);
						CNetHelper::FlushStreamBufferMsg(pTmpMsg);

						int nLen = pTmpMsg->GetWritePos() - 6;
						//===============================================================
						//read item data from dummy msg
						BYTE* pItemDataBuf = new BYTE[nLen];

						pTmpMsg->SetReadPos(6);
						pTmpMsg->Read(pItemDataBuf, nLen);
						//===============================================================
						//write item data to sm msg
						pSmMsg->WriteStringW(strItemName);
						pSmMsg->Write<BYTE>(btSlotIndex);
						pSmMsg->Write<int>(nLen);
						pSmMsg->Write(pItemDataBuf, nLen);
						delete[] pItemDataBuf;

						CNetHelper::FreeMsg(pTmpMsg);
						//===============================================================
					}
					
					CNetHelper::SendMsgToSM(pSmMsg);
				}
			}

#ifdef ENABLE_SERVER_AUTOPOT_SYSTEM_UPDATE
			if (type == E_FILTER_REQ_MSG_TYPE::AUTOPOT_CONFIG)
			{
				CGObjPC* pPC = CObjMgr::GetPlayerByDBID(nDBID);

				if (pPC != NULL && pPC->GetInstance() != NULL)
				{
					CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
					CAutoPotManager* pAutopotMgr = pState->GetAutoPotManager();

					if (pAutopotMgr != NULL)
					{
						for (int i = 0; i < E_AUTOPOT_PILL_TYPE::COUNT; i++)
						{
							bool bEnabled = pMsg->Read<bool>();
							int nRefItemID = pMsg->Read<int>();
							int nDelay = pMsg->Read<int>();
							int nUseAtPercentage = pMsg->Read<int>();

							pAutopotMgr->SetUseDef((E_AUTOPOT_PILL_TYPE::Enum)i, bEnabled, nRefItemID, nDelay, nUseAtPercentage);
						}
					}

				}
			}
#endif

			if (pMsg->GetReadPos() != pMsg->GetWritePos())
				pMsg->SetReadPos(wWritePos);

			int nElapsed = GetTickCount() - nLastMsgProcStartTime;
			if (nElapsed >= MSG_HANDLER_REPORT_LAG_AFTER_MS)
			{
				LOG_WRITE(LOG_WARNING, "=============================================");
				LOG_WRITE(LOG_WARNING, "%s -> it took over %d ms (%d ms) to process msgid 0x%x",
					__FUNCTION__, MSG_HANDLER_REPORT_LAG_AFTER_MS, nElapsed, pMsg->GetID()
				);

				pMsg->Dump();

			}

			CNetHelper::FreeMsg(pMsg);
			return NULL;
		}

		//Handlign non-massive msg.
		res = s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);

		int nElapsed = GetTickCount() - nLastMsgProcStartTime;
		if (nElapsed >= MSG_HANDLER_REPORT_LAG_AFTER_MS)
		{
			if (pMsg != NULL)
			{
				LOG_WRITE(LOG_WARNING, "=============================================");
				LOG_WRITE(LOG_WARNING, "%s -> it took over %d ms (%d ms) to process msgid 0x%x",
					__FUNCTION__, MSG_HANDLER_REPORT_LAG_AFTER_MS, nElapsed, pMsg->GetID()
				);
				pMsg->Dump();
			}
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_WARNING, "%s - Exception occoured !", __FUNCTION__);
		LOG_WRITE(LOG_WARNING, "!!! This could lead to gameserver entering invalid state !!!");
		LOG_WRITE(LOG_WARNING, "!!! It is recommended to shut the server down until the issue is resolved !!!");

		if (pMsg != NULL)
		{
			LOG_WRITE(LOG_WARNING, "Dumping last [non-massive] msg.", __FUNCTION__);
			pMsg->Dump();
		}
	}

	return res;
	//return s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);
}

/*
void* __fastcall CMainProcess::MyFilterMsgHandler(
	CMainProcess* self, void* /* dummy edx * /, CMsgStreamBuffer* pMsg, int a3, int a4, int a5
)
{
	LOG_WRITE(LOG_WARNING, "[custom msg] %s entered ! self = 0x%p, pMsg = 0x%p, a3 = 0x%x, a4 = 0x%x, a5 = 0x%x",
		__FUNCTION__,
		self, pMsg, a3, a4, a5);

	WORD wReadPos = pMsg->GetReadPos();
	WORD wWritePos = pMsg->GetWritePos();

	//LOG_WRITE(LOG_WARNING, "ReadPos %d WritePos %d", wReadPos, wWritePos);

	int first = pMsg->Read<int>();
	BYTE second = pMsg->Read<BYTE>();
	std::string third = pMsg->ReadStringA();
	int fourth = pMsg->Read<int>();

	LOG_WRITE(LOG_WARNING, "First = %d, Second = 0x%x, Third = %s, Fouth = %d",
		first, second, third.c_str(), fourth);

	if (pMsg->GetReadPos() != pMsg->GetWritePos())
		pMsg->SetReadPos(wWritePos);

	return NULL;//should be handler result i suppose idk
}
*/

CMainProcess* CMainProcess::GetInstance()
{
	return s_pfnGetInstance();
}

void CMainProcess::RegisterMsgHandler(__int16 id, FN_MSG_HANDLER handler)
{
	s_pfnSetMsgHandler(CMainProcess::GetInstance(), id, handler);
	LOG_WRITE(LOG_NORMAL, "%s - msg handler registered, id = 0x%x", __FUNCTION__, id);
}

/*
void* __fastcall CMainProcess::MyCustomMsgHandler(
	CMainProcess* self, void* /* dummy edx * /, CMsgStreamBuffer* pMsg, int a3, int a4, int a5
)
{
	LOG_WRITE(LOG_WARNING, "%s entered ! self = 0x%p, pMsg = 0x%p, a3 = 0x%x, a4 = 0x%x, a5 = 0x%x", 
		__FUNCTION__, 
		self, pMsg, a3, a4, a5);
	return s_pfnCustomMsgHandler(self, pMsg, a3, a4, a5);
}
*/