#include "pch.h"
#include "MobManager.h"
#include "ObjMgr.h"
#include "Game.h"
#include "NinjaMgr.h"
#include "RefDataManager.h"

CMobManager g_MobManager;

#define FN_ON_MOVE_ATTEMPT_OFFSET	0x004858E0
#define FN_ENTER_WORLD_OFFSET		0x00485360

CMobManager::FN_ON_MOVE_ATTEMPT CMobManager::s_pfnOnMoveAttempt;
CMobManager::FN_ENTER_WORLD CMobManager::s_pfnEnterWorld;

static int nLastWalkedPosResetTimestamp = 0;
static int nLastFixMobsTimestamp = 0;

CMobManager::CMobManager()
{
	m_nLastCheckTimestamp = 0;
	//It's ok to put it here ye ^^
	s_pfnOnMoveAttempt = NULL;
	s_pfnEnterWorld = NULL;
}

CMobManager::~CMobManager()
{

}

void CMobManager::Initialize()
{
	s_pfnOnMoveAttempt = reinterpret_cast<FN_ON_MOVE_ATTEMPT>(FN_ON_MOVE_ATTEMPT_OFFSET);
	s_pfnEnterWorld = reinterpret_cast<FN_ENTER_WORLD>(FN_ENTER_WORLD_OFFSET);

	DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnOnMoveAttempt, CMobManager::MyOnMoveAttempt);
	DetourAttach(&(PVOID&)s_pfnEnterWorld, CMobManager::MyEnterWorld);
	DetourTransactionCommit();
}

void CMobManager::AddMonster(int nGameID)
{
	IGObj* pObject = CGame::GetObjByGameID(nGameID);
	if (pObject == NULL)
		return;

	if (!pObject->IsMonster())
		return;

	if (strstr(pObject->GetCodeName(), "TRAP") != NULL)
		return;

	SMobStuckCheckInfo record;

	SPosInfo stSpawnPos;
	pObject->GetPosInfo(stSpawnPos);
	SWorldID stWorldID;
	pObject->GetWorldID(stWorldID);

	record.nSpawnTimestamp = GetTickCount();
	record.stSpawnWorldID = stWorldID;
	record.stSpawnPosition = stSpawnPos;

	//LOG_WRITE(LOG_WARNING, "Rat entered %d", stSpawnPos.wRegionID);

	m_mapMobs.insert(std::make_pair(nGameID, record));
}

void CMobManager::RemoveMonster(int nGameID)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	if (it != m_mapMobs.end())
		m_mapMobs.erase(it);
}


void CMobManager::DespawnStuckMonsters()
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.begin();
	std::vector<int> vToRemove;

	for (; it != m_mapMobs.end(); it++)
	{
		int nElapsedSinceSpawn = GetTickCount() - it->second.nSpawnTimestamp;
		if (nElapsedSinceSpawn < MOB_MEASURE_TIME_AFTER_SPAWN)
			continue;

		IGObj* pObj = CGame::GetObjByGameID(it->first);
		if (pObj == NULL)
			continue;

		SPosInfo curPos;
		pObj->GetPosInfo(curPos);
		float fDistanceFromSpawnPoint = CObjMgr::GetDistance(curPos, it->second.stSpawnPosition);

		if (it->second.fWalkedDistance < MOB_WALK_MIN_DISTANCE &&
			it->second.nLastWalkTimestamp != 0 && 
			fDistanceFromSpawnPoint > 10.0f
			)
		{
			IGObj* pObj = CGame::GetObjByGameID(it->first);

			if (pObj != NULL)
			{
				__CGOBJ_AGGRO_LIST_MAP* aggro_map = &MEMUTIL_READ_BY_PTR_OFFSET(pObj, 0x1CA0, __CGOBJ_AGGRO_LIST_MAP);
				bool bIsTargeted = this->IsTargetted(it->first, aggro_map);
				if (!bIsTargeted)
				{
					//LOG_WRITE(LOG_WARNING, "Despawning [%s]", pObj->GetCodeName());
					CObjMgr::DespawnGObj(pObj);
#if 0
					//not working atm
					try
					{
						pObj->CGObjMobile_Move(it->second.stSpawnPosition);
					}
					catch (...) {}
#endif
					vToRemove.push_back(it->first);
				}
				else
				{
					LOG_WRITE(LOG_WARNING, "Targeted - dont despawn !");
				}
			}
		}
	}

	LOG_WRITE(LOG_WARNING, "Despawned %d mobs (registered %d)", vToRemove.size(), m_mapMobs.size());

	std::vector<int>::iterator itRemove = vToRemove.begin();
	for (; itRemove != vToRemove.end(); itRemove++)
	{
		const int nGameID = *itRemove;
		m_mapMobs.erase(nGameID);
	}

}


bool CMobManager::CanWalkToThisPoint(int nGameID, SPosInfo dest)
{
	bool bResult = true;
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);

	if (it != m_mapMobs.end())
	{
		float fDistanceFromSpawnPoint = CObjMgr::GetDistance(it->second.stSpawnPosition, dest);
		//LOG_WRITE(LOG_WARNING, "Distance = %.3f", fDistanceFromSpawnPoint);
	}

	return bResult;
}


int __stdcall CMobManager::MyOnMoveAttempt(IGObj* pObject, int a2, int a3, STeleportPos pos, WORD eType)
{
	if (g_MobManager.IsMonitored(pObject->GetGameID()))
	{
		if (nLastWalkedPosResetTimestamp == 0)
			nLastWalkedPosResetTimestamp = GetTickCount();

		int nElapsed = GetTickCount() - nLastWalkedPosResetTimestamp;

		if (nElapsed > RESET_MOB_WALKED_DISTANCE_AFTER)
		{
			g_MobManager.ResetWalkedDistance(pObject->GetGameID());
			//LOG_WRITE(LOG_WARNING, "Reset walk distance...");
			nLastWalkedPosResetTimestamp = GetTickCount();
		}

		SPosInfo curPos;
		pObject->GetPosInfo(curPos);
		g_MobManager.UpdateLastLocation(pObject->GetGameID(), curPos);

		SPosInfo newPos(pos.wRegionID, pos.fltX, pos.fltY, pos.fltZ);

		float fDistance = CObjMgr::GetDistance(curPos, newPos);
		g_MobManager.AddWalkedDistance(pObject->GetGameID(), fDistance);
		
	}

	//=========================================================
	if (nLastFixMobsTimestamp == 0)
		nLastFixMobsTimestamp = GetTickCount();

	int nElapsed = GetTickCount() - nLastFixMobsTimestamp;
	if (nElapsed > DESPAWN_STUCK_MONSTERS_INTERVAL_MS)
	{
		g_MobManager.DespawnStuckMonsters();
		g_MobManager.CleanupDeadMonsters();
		nLastFixMobsTimestamp = GetTickCount();

		//g_MobManager.DumpTopWalkers();
	}
	//=========================================================

	return s_pfnOnMoveAttempt(pObject, a2, a3, pos, eType);
}

int __fastcall CMobManager::MyEnterWorld(IGObj* pObject, void* /* dummy edx */, SWorldID stWorldID, int a3, int a4, STeleportPos pos1, int a6, int a7, STeleportPos pos2, float fDir, int eReason)
{
#if 0
	if (pObject->IsPet() || pObject->IsCOS() || pObject->IsVehicle())
	{
		LOG_WRITE(LOG_WARNING, "Spawn COS FROM 0x%x", REMODEL_GET_RETURN_ADDRESS());
		//return 1;
	}
#endif
	int res = s_pfnEnterWorld(pObject, stWorldID, a3, a4, pos1, a6, a7, pos2, fDir, eReason);

	bool bIsUnique = CRefDataManager::IsUniqueMonster(pObject->GetRefObjID());
	if (bIsUnique)
	{
		g_NinjaMgr.AddObjForDmgMonitor(pObject->GetGameID());
	}

	return res;

	short sht = (short)pos1.wRegionID;
	//LOG_WRITE(LOG_WARNING, "IsDungeon = %s", sht < 0 ? "yes" : "no");
#if 1
	//dungeon mobs
	if (sht < 0)
	{
		const int nGameID = pObject->GetGameID();
		g_MobManager.AddMonster(nGameID);
	}
#endif

#if 0
	if (strcmp(pObject->GetCodeName(), "MOB_EU_MOVOI") == 0)
	{
		short sht = (short)pos1.wRegionID;
		LOG_WRITE(LOG_WARNING, "IsDungeon = %s", sht < 0 ? "yes" : "no");

		const int nGameID = pObject->GetGameID();

		g_MobManager.AddMonster(nGameID);
	}
#endif

	return res;
}

bool CMobManager::IsMonitored(int nGameID)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	return it != m_mapMobs.end();
}

void CMobManager::UpdateLastLocation(int nGameID, SPosInfo posInfo)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	if (it != m_mapMobs.end())
	{
		it->second.nLastMoveTimestamp = GetTickCount(); //if 0 -> never moved, means its a stationary mob ?
		it->second.stLastMoveLocation = posInfo;
	}
}

int CMobManager::GetMsElapsedSinceLastLocationUpdate(int nGameID)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	if (it != m_mapMobs.end())
		return GetTickCount() - it->second.nLastMoveTimestamp;
	return 0;
}

void CMobManager::AddWalkedDistance(int nGameID, float fDistance)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	if (it != m_mapMobs.end())
	{
		it->second.nLastWalkTimestamp = GetTickCount();
		it->second.fWalkedDistance += fDistance;
	}
}

void CMobManager::ResetWalkedDistance(int nGameID)
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.find(nGameID);
	if (it != m_mapMobs.end())
		it->second.fWalkedDistance = 0.0f;
}

bool CMobManager::IsTargetted(int nGameID, __CGOBJ_AGGRO_LIST_MAP* pAggroMap)
{
	bool bResult = false;
	__CGOBJ_AGGRO_LIST_MAP_IT it = pAggroMap->begin();

	for (; it != pAggroMap->end(); it++)
	{
		int gid = it->second.dwPlayerGID;
		IGObj* pPlayer = CGame::GetObjByGameID(gid);
		if (pPlayer == NULL)
			continue;

		IGObj* pSelectedObj = pPlayer->GetCurSelectedObj();
		if (pSelectedObj == NULL)
			continue;

		if (pSelectedObj->GetGameID() == nGameID)
		{
			bResult = true;
			break;
		}
	}

	return bResult;
}

void CMobManager::CleanupDeadMonsters()
{
	std::vector<int> vToRemove;

	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.begin();
	for (; it != m_mapMobs.end(); it++)
	{
		IGObj* pObj = CGame::GetObjByGameID(it->first);
		if (pObj == NULL)
			vToRemove.push_back(it->first);
	}

	std::vector<int>::iterator itRemove = vToRemove.begin();
	for (; itRemove != vToRemove.end(); itRemove++)
	{
		int gid = *itRemove;
		LOG_WRITE(LOG_WARNING, "Erase dead mob gid %d", gid);
		m_mapMobs.erase(gid);
	}
}

bool CMobManager::CompareByDistanceAsc(const WalkedDistanceInfo& a, const WalkedDistanceInfo& b)
{
	return a.fDistance < b.fDistance;
}

bool CMobManager::CompareByDistanceDesc(const WalkedDistanceInfo& a, const WalkedDistanceInfo& b)
{
	return a.fDistance > b.fDistance;
}


std::vector<WalkedDistanceInfo> CMobManager::GetTopWalkedDistanceMobs(bool bBiggest, int nCount)
{
	std::vector<WalkedDistanceInfo> vWalked;

	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.begin();
	for (; it != m_mapMobs.end(); ++it)
	{
		WalkedDistanceInfo info;
		info.nGameID = it->first;
		info.fDistance = it->second.fWalkedDistance;
		vWalked.push_back(info);
	}

	if (bBiggest)
		std::sort(vWalked.begin(), vWalked.end(), CompareByDistanceDesc);
	else
		std::sort(vWalked.begin(), vWalked.end(), CompareByDistanceAsc);

	if ((int)vWalked.size() > nCount)
		vWalked.resize(nCount);

	return vWalked;
}

void CMobManager::DumpTopWalkers()
{
	MOB_STUCK_GID_INFO_MAP_IT it = m_mapMobs.begin();
	int x = 0;
	for (; it != m_mapMobs.end(); it++)
	{
		SMobStuckCheckInfo info = it->second;
		if (info.fWalkedDistance < 1)
			x++;

	}
	LOG_WRITE(LOG_WARNING, "Count %d", x);

	return;
	std::vector<WalkedDistanceInfo> top = g_MobManager.GetTopWalkedDistanceMobs(false); // наименьшие

	int count_not_zero = 0;
	
	for (size_t i = 0; i < top.size(); ++i)
	{
		IGObj* pObj = CGame::GetObjByGameID(top[i].nGameID);
		
		LOG_WRITE(LOG_WARNING, "#%d GameID=%d Distance=%.3f, %s", i + 1, top[i].nGameID, top[i].fDistance, pObj != NULL ? pObj->GetCodeName() : "<none>");
		if (top[i].fDistance > 0.0f)
			++count_not_zero;
	}
	LOG_WRITE(LOG_WARNING, "Zero distance walkers %d", count_not_zero);
}