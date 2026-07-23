#pragma once
#include "pch.h"
#include "GObjPC.h"
#include "RefDataManager.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CGObjNPCNPC;
class CGObjMob;

class CRTNavCellQuad;
class CRefObj;


#pragma pack(push, 1)
struct SPosInfoForMobSpawn
{
	void* ptr;
	DWORD dwUnk1; //0
	DWORD dwRegionID;
	float fltPosX;
	float fltPosY;
	float fltPosZ;

	SPosInfoForMobSpawn(DWORD dwRegionID, float fltPosX, float fltPosY, float fltPosZ)
	{
		this->ptr = 0;
		this->dwUnk1 = 0;
		this->dwRegionID = dwRegionID;
		this->fltPosX = fltPosX;
		this->fltPosY = fltPosY;
		this->fltPosZ = fltPosZ;
	}
};
#pragma pack(pop)


#define __OBJ_MGR_PLAYER_LST		std::list<CGObjPC*>
#define __OBJ_MGR_PLAYER_LST_IT		std::list<CGObjPC*>::iterator

#define __OBJ_MGR_NPCNPC_LST		std::list<CGObjNPCNPC*>
#define __OBJ_MGR_NPCNPC_LST_IT		std::list<CGObjNPCNPC*>::iterator

#define __OBJ_MGR_MOB_LST			std::list<CGObjMob*>
#define __OBJ_MGR_MOB_LST_IT		std::list<CGObjMob*>::iterator

class CObjMgr
{
private:
	static __OBJ_MGR_PLAYER_LST s_lstPlayers;
	static __OBJ_MGR_NPCNPC_LST s_lstNPCNPCs;
	static __OBJ_MGR_MOB_LST s_lstMobs;

	static CAutoCriticalSection* s_playerListACS;
	static CAutoCriticalSection* s_npcnpcListACS;
	static CAutoCriticalSection* s_mobListACS;

public:
	static bool Initialize();
	static __OBJ_MGR_PLAYER_LST& GetPlayers();
	static __OBJ_MGR_NPCNPC_LST& GetNPCNPCs();
	static __OBJ_MGR_MOB_LST& GetMobs();

	static CAutoCriticalSection* GetPlayerListACS();
	static CAutoCriticalSection* GetNPCNPCListACS();
	static CAutoCriticalSection* GetMobListACS();

	static CGObjPC* GetPlayerByDBID(int nID);
	static CGObjPC* GetPlayerByGameID(int nGameID);
	static CGObjPC* GetPlayerByCharName(std::string strCharName);
	static std::list<CGObjPC*> GetPlayersByRegionIDs(std::list<WORD>& lstRegionIDs);
	static CGObjPC* GetPlayerByJID(int nJID);
	
	static CGObjNPCNPC* GetNPCNPC_ByCodeName(const char* szCodeName);
	static __OBJ_MGR_MOB_LST GetMobsByCodeName(const char* szCodeName);

	static IGObj* SpawnMonster(SPosInfoForMobSpawn* pPosInfo, BYTE btType, float fltRange, DWORD dwRefObjID, SWorldID worldID);
	static void SpawnMonsterNearPlayer(CGObjPC* pPC, BYTE btType, float fltRange, DWORD dwRefObjID);
	static void EngageBuffSkill(CGObjPC* pPC, const char* szSkillCodeName128);
	static void DespawnGObj(IGObj* pObj);
	static __OBJ_MGR_PLAYER_LST GetPlayersNearGameObj(IGObj* pObj, float fRange);
	static std::vector<CGObjPC*> GetPartyMembersNearby(CGObjPC* pPC, float fRange);
	static float GetDistance(SPosInfo point1, SPosInfo point2);

	static __OBJ_MGR_PLAYER_LST GetPartyMembers(int nPartyID);
	static __OBJ_MGR_PLAYER_LST GetGuildMembers(int nGuildID);
	static __OBJ_MGR_PLAYER_LST GetTrainingCampMembers(int nCampID);
	static __OBJ_MGR_PLAYER_LST GetAllianceMembers(int nAllianceID);
	static __OBJ_MGR_PLAYER_LST GetStallMembers(int nOwnerGID);

	static void BroadcastToAllPC(CMsgStreamBuffer* pMsg);
	static CGObjPC* GetSessionToSendFilterMsg();
	
};