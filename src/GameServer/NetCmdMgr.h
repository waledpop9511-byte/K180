#pragma once
#include "pch.h"
#include "IGObj.h"

#pragma push(pack, 1)
struct SNetCmdMgrWalkPos
{
	short shRegionID;
	short shOffsetX;
	short shOffsetY;
	short shOffsetZ;
};
#pragma pack(pop)

//Filter->GS
struct E_SRV_ADDON_NET_CMD_REQ_TYPE
{
	enum Enum : int
	{
		//Consignment caravan event control
		SM_BROADCAST_MSG_TO_ALL_GS = 0
	};
};

struct E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE
{
	enum Enum : int
	{
		UPDATE_CONSIGNMENT_CARAVAN_STATUS = 0,
		TAG_SPAWN_MONSTER = 1,
		TAG_START_WALKING = 2,
		TAG_TELEPORT = 3,
		TAG_KILL_MONSTER = 4,
		TAG_CHANGE_BODYMODE = 5,
		TAG_RESPAWN_MOB_WITH_OLD_SPECS = 6,
		TAG_GET_OBJ_INFO = 7,
		TAG_UPDATE_OBJ_INFO = 8
	};
};

#pragma pack(push, 1)
struct SNetCmdObjInfo
{
	int nTagID;
	int nGameID;
	SPosInfo posInfo;
	int nCurHealth;
	int nMaxHealth;
	int nRefObjID;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SNetCmdObjUpdateInfo
{
	int nTagID;
	int nHealth;
};
#pragma pack(pop)

#define __MAP_OBJ_TAG_GID		std::map<int, int>
#define __MAP_OBJ_TAG_GID_IT	__MAP_OBJ_TAG_GID::iterator

class CNetCmdMgr
{
private:
	__MAP_OBJ_TAG_GID m_mapObjTagGid;
private:
	void CGObjChar_InvokeHandleMsg(IGObj* pObject, CMsgStreamBuffer* pMsg);
private:
	IGObj* SpawnMonsterAt(const std::string& strCodeName, BYTE btMobType, SWorldID stWorldID, SPosInfo posInfo);
	bool StartWalking(IGObj* pObject, SNetCmdMgrWalkPos pos);
	bool TeleportToPos(IGObj* pObject, SWorldID world, SPosInfo posInfo);

private:
	void HandleSpawnMonsterMsg(CMsgStreamBuffer* pMsg);
	void HandleStartWalkingMsg(CMsgStreamBuffer* pMsg);
	void HandleTeleportToPosMsg(CMsgStreamBuffer* pMsg);
	void HandleConsignmentCaravanEventStatusUpdateMsg(CMsgStreamBuffer* pMsg);
	void HandleMobKillMsg(CMsgStreamBuffer* pMsg);
	void HandleChangeBodymodeMsg(CMsgStreamBuffer* pMsg);
	void HandleRespawnMobWithOldSpecsMsg(CMsgStreamBuffer* pMsg);
	void HandleGetObjInfo(CMsgStreamBuffer* pMsg);
	void HandleUpdateObjInfo(CMsgStreamBuffer* pMsg);

	void ResetConsignmentCaravanParticipationStates();

	void CleanupObjTagGidMap();
public:
	void HandleMsg(CMsgStreamBuffer* pMsg);
	bool IsSpecialWalkModeMob(int nGameID);
	int GetNetCmdMobGameIdByTagID(int nTagID);
	int GetNetCmdMobTagIdByGameID(int nGameID);
};

extern CNetCmdMgr g_NetCmdMgr;