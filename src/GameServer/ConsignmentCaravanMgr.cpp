#include "pch.h"
#include "ConsignmentCaravanMgr.h"
#include "DbMgr.h"
#include "FilterContentDBSet.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "ObjMgr.h"
#include "PcInstanceState.h"
#include "InstanceDataManager.h"
#include "NetHelper.h"
#include "NetCmdMgr.h"
#include "Game.h"

#include "../SilkCommonLib/DbRowReader.h"

CConsignmentCaravanMgr g_ConsignmentCaravanMgr;

CConsignmentCaravanMgr::CConsignmentCaravanMgr()
{
	bIsEventRunning = false;
	nRunningEventID = -1;
	nRunningMobTagID = -1;
}

void CConsignmentCaravanMgr::LoadHunterProtectionTimeFromDb()
{
	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return;

	g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.clear();

	CDbConnection* pDbConn = CDbMgr::GetFilterContentDbConnection();

	CDbRowReader reader;
	pDbConn->ExecuteReader(reader, 
		"SELECT CharID, ProtectionTimeSec FROM _ConsignmentCaravanHunterProgress WHERE RefEventID = %d",
		g_ConsignmentCaravanMgr.nRunningEventID);


	while (reader.FetchNext())
	{
		int nCharID = reader.Read<int>();
		int nProtectionTimeSec = reader.Read<int>();
		g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.insert(std::make_pair(nCharID, nProtectionTimeSec));
	}

	reader.Close();
}

void CConsignmentCaravanMgr::SaveHunterProtectionTimeToDb()
{
	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return;

	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	__MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC_IT it = this->mapCharIdHunterDurationSeconds.begin();
	for (; it != this->mapCharIdHunterDurationSeconds.end(); it++)
	{
		char szQuery[256] = { 0 };
		sprintf(szQuery, "EXEC _ConsignmentCaravanUpdateHunterProgress %d, %d, %d",
			it->first, this->nRunningEventID, it->second
		);

		pDbSet->TryExecNonQuery(szQuery);
	}
}


void CConsignmentCaravanMgr::SendShowEventInfoWndMsg(CGObjPC* pPC, bool bShow)
{
	CMsgStreamBuffer* pShowWndMsg = pPC->AllocMsgForPeer(0x5010);
	pShowWndMsg->Write<int>(2);
	pShowWndMsg->Write<bool>(bShow);
	pPC->SendMsgToPeer(pShowWndMsg);
}

void CConsignmentCaravanMgr::BroadcastMsgToParticipants(CMsgStreamBuffer* pMsg)
{
#define ADHOC_MSG_DATA_START_OFFSET 6

	__OBJ_MGR_PLAYER_LST lstPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT itPlayer = lstPlayers.begin();

	int nMsgDataLen = pMsg->GetWritePos() - ADHOC_MSG_DATA_START_OFFSET;

	BYTE* pMsgContent = new BYTE[nMsgDataLen];
	pMsg->SetReadPos(ADHOC_MSG_DATA_START_OFFSET);
	pMsg->Read(pMsgContent, nMsgDataLen);

	for (; itPlayer != lstPlayers.end(); itPlayer++)
	{
		CGObjPC* pPC = *itPlayer;
		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
		if (pState == NULL)
			continue;

		if (pState->GetBool(E_PC_INSTANCE_STATE_BOOL::IS_REGISTERED_FOR_CONSIGNMENT_CARAVAN))
		{
			CMsgStreamBuffer* pMsgCopy = pPC->AllocMsgForPeer(pMsg->GetID());
			pMsgCopy->Write(pMsgContent, nMsgDataLen);
			pPC->SendMsgToPeer(pMsg);

		}
	}

	delete[] pMsgContent;
	CNetHelper::FreeMsg(pMsg); //most likely is a good idea... so that caller does not have to do it :/ 
}

void CConsignmentCaravanMgr::BroadcastEventInfoCloseWndMsgToParticipants()
{
	CMsgStreamBuffer* pMsg = CNetHelper::AllocMsg(0x5010, false);
	pMsg->Write<int>(2);
	pMsg->Write<bool>(false);
	this->BroadcastMsgToParticipants(pMsg);
}

void CConsignmentCaravanMgr::SendRegisterParticipantReqToFilter(CGObjPC* pPC)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_GS_TO_FILTER);
	pMsg->Write<E_FILTER_GS_ACK_MSG_TYPE::Enum>(E_FILTER_GS_ACK_MSG_TYPE::CONSIGNMENT_CARAVAN_REGISTER_PARTICIPANT);
	pMsg->Write<int>(pPC->GetDBID());
	pPC->SendMsgToPeer(pMsg);
}

int CConsignmentCaravanMgr::GetHunterProtectionTimeSec(CGObjPC* pPC)
{
	__MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC_IT it = mapCharIdHunterDurationSeconds.find(pPC->GetDBID());
	return it != mapCharIdHunterDurationSeconds.end() ? it->second : 0;
}

void CConsignmentCaravanMgr::SendHunterProtectionTime(CGObjPC* pPC)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_GS_TO_FILTER);
	pMsg->Write(E_FILTER_GS_ACK_MSG_TYPE::CONSIGNMENT_CARAVAN_UPDATE);
	pMsg->Write<BYTE>(1);
	pMsg->Write<int>(pPC->GetDBID());
	pMsg->Write<int>(this->GetHunterProtectionTimeSec(pPC));
	pPC->SendMsgToPeer(pMsg);
}

void CConsignmentCaravanMgr::SendEventInfoUpdate(CGObjPC* pPC)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_GS_TO_FILTER);
	pMsg->Write(E_FILTER_GS_ACK_MSG_TYPE::CONSIGNMENT_CARAVAN_UPDATE);
	pMsg->Write<BYTE>(2);
	pMsg->Write<int>(pPC->GetDBID());
	pPC->SendMsgToPeer(pMsg);
}
void CConsignmentCaravanMgr::Initialize()
{
	InitializeCriticalSection(&m_RangeTimeoutUpdateCS);

	m_hRangeTimeoutUpdateThread = 
		CreateThread(NULL, 0, CConsignmentCaravanMgr::RangeTimeoutUpdateWorker, NULL, 0, NULL);
}

//Always running
DWORD WINAPI CConsignmentCaravanMgr::RangeTimeoutUpdateWorker(LPVOID lpParam)
{
	//1s, do not change
#define ADHOC_INTERVAL 1000 

	SConsignmentCaravanEventDefDbRecord eventDef;
	
	while (true)
	{
		Sleep(ADHOC_INTERVAL);

		if (!g_ConsignmentCaravanMgr.bIsEventRunning)
			continue;

		//Yes, needs to be here coz this thread running at all times so nRunningEventID not always valid
		if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
			continue;

		const float fMaxRange = std::max<int>(eventDef.nMaxRangeThief, eventDef.nMaxRangeHunter);
		const int nTimeoutSecs = std::max<int>(eventDef.nThiefAllowedTimeout, eventDef.nHunterAllowedTimeout);

		EnterCriticalSection(&g_ConsignmentCaravanMgr.m_RangeTimeoutUpdateCS);
		
		__MAP_CHAR_ID_RANGE_TIMEOUT_RECORD_IT it = g_ConsignmentCaravanMgr.mapCharIdRangeTimeout.begin();

		for (; it != g_ConsignmentCaravanMgr.mapCharIdRangeTimeout.end(); it++)
		{
			CGObjPC* pPlayer = CObjMgr::GetPlayerByDBID(it->first);
			if (pPlayer == NULL)
				continue; //erase from map

			float fDistanceToCaravan = 0.0f;
			if (g_ConsignmentCaravanMgr.TryGetDistanceToWalkingMob(fDistanceToCaravan, it->first))
			{
				if (fDistanceToCaravan > fMaxRange)
					it->second.nOutOfRangeSeconds++;	//out of caravan range
				else it->second.nOutOfRangeSeconds = 0; //in range of caravan
			}
			else
			{
				it->second.nOutOfRangeSeconds = (nTimeoutSecs + 1);
			}
		}

		LeaveCriticalSection(&g_ConsignmentCaravanMgr.m_RangeTimeoutUpdateCS);

	}

	return 0;
}

bool CConsignmentCaravanMgr::TryGetDistanceToWalkingMob(float& result, int nCharID)
{
	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return false;

	//=========================================================================
	SConsignmentCaravanEventDefDbRecord eventDef;
	if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find [%d] eevent def record",
			__FILE__, __FUNCTION__, g_ConsignmentCaravanMgr.nRunningEventID);
		return false;
	}

	SPosInfo mobPos;
	int nMobGameID = g_NetCmdMgr.GetNetCmdMobGameIdByTagID(g_ConsignmentCaravanMgr.nRunningMobTagID);
	if (nMobGameID <= 0)
		return false;

	IGObj* pMonster = CGame::GetObjByGameID(nMobGameID);
	if (pMonster == NULL)
		return false;

	pMonster->GetPosInfo(mobPos);

	//=========================================================================

	CGObjPC* pPlayer = CObjMgr::GetPlayerByDBID(nCharID);
	if (pPlayer == NULL)
		return false;

	SPosInfo playerPos;
	pPlayer->GetPosInfo(playerPos);

	result = CObjMgr::GetDistance(mobPos, playerPos);
	return true;
}

bool CConsignmentCaravanMgr::TryGetRangeTimeoutRecord(SConsignmentCaravanRangeTimeoutRecord& result, int nCharID)
{
	bool isSuccess = false;

	EnterCriticalSection(&m_RangeTimeoutUpdateCS);
	__MAP_CHAR_ID_RANGE_TIMEOUT_RECORD_IT it = mapCharIdRangeTimeout.find(nCharID);
	if (it != mapCharIdRangeTimeout.end())
	{
		result = it->second;
		isSuccess = true;
	}
	LeaveCriticalSection(&m_RangeTimeoutUpdateCS);

	return isSuccess;
}

void CConsignmentCaravanMgr::RegisterForRangeTimeoutCheck(int nDBID)
{
	EnterCriticalSection(&m_RangeTimeoutUpdateCS);
	__MAP_CHAR_ID_RANGE_TIMEOUT_RECORD_IT it = mapCharIdRangeTimeout.find(nDBID);
	if (it == mapCharIdRangeTimeout.end())
		mapCharIdRangeTimeout.insert(std::make_pair(nDBID, SConsignmentCaravanRangeTimeoutRecord()));
	LeaveCriticalSection(&m_RangeTimeoutUpdateCS);
}

void CConsignmentCaravanMgr::ClearRangeTimeoutCheckRecords()
{
	EnterCriticalSection(&m_RangeTimeoutUpdateCS);
	mapCharIdRangeTimeout.clear();
	LeaveCriticalSection(&m_RangeTimeoutUpdateCS);

}