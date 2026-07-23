#include "pch.h"
#include "NetCmdMgr.h"
#include "NetHelper.h"
#include "MsgStreamBuffer.h"
#include "ObjMgr.h"
#include "RefDataManager.h"
#include "RefObjCommon.h"
#include "Game.h"
#include "ConsignmentCaravanMgr.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"

CNetCmdMgr g_NetCmdMgr;

IGObj* CNetCmdMgr::SpawnMonsterAt(const std::string& strCodeName, BYTE btMobType, SWorldID stWorldID, SPosInfo posInfo)
{
	CRefObjCommon* pRefObj = CRefDataManager::GetRefObjByCodename(strCodeName);
	if (pRefObj == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pRefObj == NULL (invalid codename?)!", 
			__FILE__, __FUNCTION__
		);
		return NULL;
	}

	SPosInfoForMobSpawn spawnPos(posInfo.wRegionID, posInfo.fltX, posInfo.fltY, posInfo.fltZ);
	IGObj* pObject = CObjMgr::SpawnMonster(&spawnPos, btMobType, 1.0f, pRefObj->nRefObjID, stWorldID);

	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pObject == NULL (SpawnMonster() returned NULL)!", 
			__FILE__, __FUNCTION__
		);
		return NULL;
	}

	return pObject;
}

bool CNetCmdMgr::StartWalking(IGObj* pObject, SNetCmdMgrWalkPos pos)
{
#define MSGID_WALK_REQ		0x7021

	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pObject == NULL !", 
			__FILE__, __FUNCTION__
		);

		return false;
	}

	CMsgStreamBuffer* pMsg = CNetHelper::AllocMsg(MSGID_WALK_REQ, false);
	pMsg->Write<bool>(true);					  //HasDestination
	pMsg->Write(&pos, sizeof(SNetCmdMgrWalkPos)); //meh ok in this case, struct matches
	this->CGObjChar_InvokeHandleMsg(pObject, pMsg);

	return true;
}

//Not used by consignment caravan system (not working for mobs appearently)
bool CNetCmdMgr::TeleportToPos(IGObj* pObject, SWorldID world, SPosInfo posInfo)
{
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pObject == NULL !",
			__FILE__, __FUNCTION__
		);

		return false;
	}

	//yes, teleport function is defined in CGObjPC... but we try to use it for mob anyways
	CGObjPC* pCasted = (CGObjPC*)pObject;
	pCasted->TeleportTo(world, posInfo);

	return true;
}

void CNetCmdMgr::CGObjChar_InvokeHandleMsg(IGObj* pObject, CMsgStreamBuffer* pMsg)
{
	reinterpret_cast<void(__thiscall*)(IGObj*, CMsgStreamBuffer*)>(0x004B0D70)(pObject, pMsg);
	CNetHelper::FreeMsg(pMsg);
}

void CNetCmdMgr::HandleMsg(CMsgStreamBuffer* pMsg)
{
	E_SRV_ADDON_NET_CMD_REQ_TYPE::Enum eCmdType = (E_SRV_ADDON_NET_CMD_REQ_TYPE::Enum)pMsg->Read<WORD>();
	E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::Enum eInnerType = (E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::Enum)pMsg->Read<DWORD>();
	
	switch (eInnerType)
	{
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::UPDATE_CONSIGNMENT_CARAVAN_STATUS:
		this->HandleConsignmentCaravanEventStatusUpdateMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_SPAWN_MONSTER:
		this->HandleSpawnMonsterMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_START_WALKING:
		this->HandleStartWalkingMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_TELEPORT:
		this->HandleTeleportToPosMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_KILL_MONSTER:
		this->HandleMobKillMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_CHANGE_BODYMODE:
		this->HandleChangeBodymodeMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_RESPAWN_MOB_WITH_OLD_SPECS:
		this->HandleRespawnMobWithOldSpecsMsg(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_GET_OBJ_INFO:
		this->HandleGetObjInfo(pMsg);
		break;
	case E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE::TAG_UPDATE_OBJ_INFO:
		this->HandleUpdateObjInfo(pMsg);
		break;

	default:	
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Unknown NetCmdMgr cmd id received [%d]",
		__FILE__, __FUNCTION__, eInnerType);
	}

	pMsg->SetReadPos(pMsg->GetWritePos());
	CNetHelper::FreeMsg(pMsg);
}

void CNetCmdMgr::HandleSpawnMonsterMsg(CMsgStreamBuffer* pMsg)
{
	g_ConsignmentCaravanMgr.LoadHunterProtectionTimeFromDb();
	this->CleanupObjTagGidMap();

	int nTagID = pMsg->Read<int>();

	std::string strCodename = pMsg->ReadStringA();
	BYTE btMobType = pMsg->Read<BYTE>();
	SWorldID stWorldID;
	pMsg->Read(&stWorldID, sizeof(SWorldID));
	SPosInfo stPosInfo;
	pMsg->Read(&stPosInfo, sizeof(SPosInfo));

	LOG_WRITE(LOG_WARNING, "Will spawn tag [%d] [%s], type [%d], world [0x%x] posRegion %d x %f y %f z %f",
		nTagID,
		strCodename.c_str(), btMobType, 
		stWorldID.dwWorldID,
		stPosInfo.wRegionID, stPosInfo.fltX, stPosInfo.fltY, stPosInfo.fltZ
	);

	IGObj* pObject = this->SpawnMonsterAt(strCodename, btMobType, stWorldID, stPosInfo);

	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] Failed to spawn mob tag [%d] [%s], type [%d], world [0x%x] posRegion %d x %f y %f z %f",
			__FILE__, __FUNCTION__,
			nTagID,
			strCodename.c_str(), btMobType,
			stWorldID.dwWorldID,
			stPosInfo.wRegionID, stPosInfo.fltX, stPosInfo.fltY, stPosInfo.fltZ
		);

		return;
	}

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);

	if (it == m_mapObjTagGid.end())
	{
		m_mapObjTagGid.insert(std::make_pair(nTagID, pObject->GetGameID()));
	}
	else
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] Trying to insert duplicate mob tag id (codename %s, tag id %d)",
			__FILE__, __FUNCTION__, strCodename.c_str(), nTagID);

		return;
	}

	g_ConsignmentCaravanMgr.nRunningMobTagID = nTagID;
	g_ConsignmentCaravanMgr.nRunningMobLowestHpPercent = 100;
}

void CNetCmdMgr::HandleStartWalkingMsg(CMsgStreamBuffer* pMsg)
{
	int nObjectTagID = pMsg->Read<int>();

	SNetCmdMgrWalkPos walkPos;
	pMsg->Read(&walkPos, sizeof(SNetCmdMgrWalkPos));

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nObjectTagID);

	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find object to walk by tag, tag [%d]",
			__FILE__, __FUNCTION__, nObjectTagID);

		return;
	}

	IGObj* pObject = CGame::GetObjByGameID(it->second);
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find object by tag for walk to pos [%d]",
			__FILE__, __FUNCTION__, nObjectTagID);

		return;
	}

	this->StartWalking(pObject, walkPos);
}

void CNetCmdMgr::HandleTeleportToPosMsg(CMsgStreamBuffer* pMsg)
{
	int nObjectTagID = pMsg->Read<int>();
	SWorldID worldID;
	pMsg->Read(&worldID, sizeof(SWorldID));
	SPosInfo posInfo;
	pMsg->Read(&posInfo, sizeof(SPosInfo));

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nObjectTagID);
	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find object to teleport by tag, tag [%d]",
			__FILE__, __FUNCTION__, nObjectTagID);
		return;
	}
	IGObj* pObject = CGame::GetObjByGameID(it->second);
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find object by tag for teleporting [%d]",
			__FILE__, __FUNCTION__, nObjectTagID);
		return;
	}

	this->TeleportToPos(pObject, worldID, posInfo);
}

void CNetCmdMgr::HandleConsignmentCaravanEventStatusUpdateMsg(CMsgStreamBuffer* pMsg)
{
	E_CONSIGNMENT_CARAVAN_STATUS_UPDATE_TYPE::Enum eUpdateType =
		pMsg->Read<E_CONSIGNMENT_CARAVAN_STATUS_UPDATE_TYPE::Enum>();

	int nRefEventID = pMsg->Read<int>();

	if (eUpdateType == E_CONSIGNMENT_CARAVAN_STATUS_UPDATE_TYPE::EVENT_START)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Consignment caravan event *START* EventID [%d]",
			__FILE__, __FUNCTION__, nRefEventID);

		g_ConsignmentCaravanMgr.bIsEventRunning = true;
		g_ConsignmentCaravanMgr.nRunningEventID = nRefEventID;
		g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.clear();

	}
	else if (eUpdateType == E_CONSIGNMENT_CARAVAN_STATUS_UPDATE_TYPE::EVENT_END)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Consignment caravan event *END* EventID [%d]",
			__FILE__, __FUNCTION__, nRefEventID);

		g_ConsignmentCaravanMgr.bIsEventRunning = false;
		g_ConsignmentCaravanMgr.nRunningEventID = -1;
		g_ConsignmentCaravanMgr.nRunningMobTagID = -1;
		g_ConsignmentCaravanMgr.nRunningMobLowestHpPercent = -1;

		g_ConsignmentCaravanMgr.SaveHunterProtectionTimeToDb();

		LOG_WRITE(LOG_WARNING, "Supposed to give reward to hunters now  (protection time)");
		
		g_ConsignmentCaravanMgr.BroadcastEventInfoCloseWndMsgToParticipants();
		g_ConsignmentCaravanMgr.ClearRangeTimeoutCheckRecords();
		g_ConsignmentCaravanMgr.mapCharIdHunterDurationSeconds.clear();
		this->ResetConsignmentCaravanParticipationStates();
	}
	else
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Unknown consignment caravan status update type [%d], EventID [%d]",
			__FILE__, __FUNCTION__, eUpdateType, nRefEventID);
	}
}

bool CNetCmdMgr::IsSpecialWalkModeMob(int nGameID)
{
	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.begin();
	for (; it != m_mapObjTagGid.end(); it++)
	{
		if (it->second == nGameID)
			return true;
	}

	return false;
}

void CNetCmdMgr::CleanupObjTagGidMap()
{
	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.begin();

	for (; it != m_mapObjTagGid.end(); )
	{
		IGObj* pObject = CGame::GetObjByGameID(it->second);
		if (pObject == NULL)
			it = m_mapObjTagGid.erase(it);
		else
			++it;
	}
}

void CNetCmdMgr::HandleMobKillMsg(CMsgStreamBuffer* pMsg)
{
	g_ConsignmentCaravanMgr.SaveHunterProtectionTimeToDb();

	this->CleanupObjTagGidMap();

	int nTagID = pMsg->Read<int>();

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);

	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Trying to despawn unexisting mob with tag [%d]",
			__FILE__, __FUNCTION__, nTagID
		);
		return;
	}
	
	IGObj* pObject = CGame::GetObjByGameID(it->second);
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s] pObject == NULL ???", __FUNCTION__);
		return;
	}

	CObjMgr::DespawnGObj(pObject);
	m_mapObjTagGid.erase(it->first);
}

void CNetCmdMgr::HandleChangeBodymodeMsg(CMsgStreamBuffer* pMsg)
{
	int nTagID = pMsg->Read<int>();
	BODYMODE btMode = pMsg->Read<BODYMODE>();

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);

	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Trying to change bodymode of unexisting mob with tag [%d]",
			__FILE__, __FUNCTION__, nTagID
		);
		return;
	}

	IGObj* pObject = CGame::GetObjByGameID(it->second);

	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s] pObject == NULL ???", __FUNCTION__);
		return;
	}

	BODYMODE eCurMode = pObject->GetBodyMode();

	if (eCurMode != btMode)
		pObject->SetBodyMode(btMode, 0xFF, 0.0f, 0);
}

//kinda like teleport
void CNetCmdMgr::HandleRespawnMobWithOldSpecsMsg(CMsgStreamBuffer* pMsg)
{
	g_ConsignmentCaravanMgr.SaveHunterProtectionTimeToDb();
	g_ConsignmentCaravanMgr.LoadHunterProtectionTimeFromDb();

	int nTagID = pMsg->Read<int>();
	SPosInfo posInfo;
	pMsg->Read(&posInfo, sizeof(SPosInfo));

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);
	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Trying to respawn unexisting mob with tag [%d]",
			__FILE__, __FUNCTION__, nTagID
		);
	}

	IGObj* pOldObject = CGame::GetObjByGameID(it->second);
	if (pOldObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s] pOldObject == NULL ???", __FUNCTION__);
		return;
	}

	int nOldHealth = pOldObject->GetHealth();
	std::string strOldCodename = pOldObject->GetCodeName();
	
	CObjMgr::DespawnGObj(pOldObject);

	this->CleanupObjTagGidMap();

	IGObj* pNewObject = this->SpawnMonsterAt(strOldCodename, 0, SWorldID(1, 1), posInfo);
	if (pNewObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "%s - Failed to respawn object", __FUNCTION__);
		return;
	}

	//reason 0 is ok ? check..
	pNewObject->ConsumeHpMp(pNewObject->GetMaxHealth() - nOldHealth, 0, 0);

	__MAP_OBJ_TAG_GID_IT it2 = m_mapObjTagGid.find(nTagID);

	if (it2 == m_mapObjTagGid.end())
		m_mapObjTagGid.insert(std::make_pair(nTagID, pNewObject->GetGameID()));
	else m_mapObjTagGid[nTagID] = pNewObject->GetGameID();

}


void CNetCmdMgr::HandleGetObjInfo(CMsgStreamBuffer* pMsg)
{
	int nTagID = pMsg->Read<int>();

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);
	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find such tag id [%d]",
			__FILE__, __FUNCTION__, nTagID);

		return;
	}

	IGObj* pObject = CGame::GetObjByGameID(it->second);
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pObject == NULL",
			__FILE__, __FUNCTION__);

		return;
	}

	CGObjPC* pSessionForFilter = CObjMgr::GetSessionToSendFilterMsg();
	if (pSessionForFilter == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pSessionForFilter == NULL !",
			__FILE__, __FUNCTION__);

		return;
	}

	SNetCmdObjInfo objInfo;
	objInfo.nTagID = nTagID;
	objInfo.nGameID = pObject->GetGameID();
	pObject->GetPosInfo(objInfo.posInfo);
	objInfo.nCurHealth = pObject->GetHealth();
	objInfo.nMaxHealth = pObject->GetMaxHealth();
	objInfo.nRefObjID = pObject->GetRefObjID();

	CMsgStreamBuffer* pFilterMsg = pSessionForFilter->AllocMsgForPeer(MSGID_GS_TO_FILTER);
	pFilterMsg->Write(E_FILTER_GS_ACK_MSG_TYPE::TAG_OBJ_INFO);
	pFilterMsg->Write(&objInfo, sizeof(SNetCmdObjInfo));
	pSessionForFilter->SendMsgToPeer(pFilterMsg);
}

void CNetCmdMgr::HandleUpdateObjInfo(CMsgStreamBuffer* pMsg)
{
	SNetCmdObjUpdateInfo info;
	pMsg->Read(&info, sizeof(SNetCmdObjUpdateInfo));

	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(info.nTagID);
	if (it == m_mapObjTagGid.end())
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Could not find such tag id [%d]",
			__FILE__, __FUNCTION__, info.nTagID);

		return;
	}

	IGObj* pObject = CGame::GetObjByGameID(it->second);
	if (pObject == NULL)
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - pObject == NULL",
			__FILE__, __FUNCTION__);

		return;
	}


	//0x3057
	//updateKind  = 0; //health
	//updateKind |= 2; //mana
	//updateKind |= 4; //abnormal state

	if (pObject->IsChar())
	{
		if (info.nHealth != INT_MAX)
		{
			CGObjChar* pChar = (CGObjChar*)pObject;
			pChar->SetHealth(info.nHealth);
			pChar->RefreshHealthMana();
		}
	}
}

int CNetCmdMgr::GetNetCmdMobGameIdByTagID(int nTagID)
{
	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.find(nTagID);

	return it != m_mapObjTagGid.end() ? it->second : -1;
}

int CNetCmdMgr::GetNetCmdMobTagIdByGameID(int nGameID)
{
	__MAP_OBJ_TAG_GID_IT it = m_mapObjTagGid.begin();
	for (; it != m_mapObjTagGid.end(); it++)
	{
		if (it->second == nGameID)
			return it->first;
	}
	return -1;
}

void CNetCmdMgr::ResetConsignmentCaravanParticipationStates()
{
	//Mark all players as non-registered for next time for it to work fine
	__OBJ_MGR_PLAYER_LST lstPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT itPlayer = lstPlayers.begin();

	for (; itPlayer != lstPlayers.end(); itPlayer++)
	{
		CGObjPC* pPC = *itPlayer;
		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
		if (pState == NULL)
			continue;

		pState->SetBool(E_PC_INSTANCE_STATE_BOOL::IS_REGISTERED_FOR_CONSIGNMENT_CARAVAN, false);
	}
}