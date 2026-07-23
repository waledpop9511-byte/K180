#pragma once
#include "pch.h"
#include "IGObj.h"

struct SMobStuckCheckInfo
{
	int nSpawnTimestamp;
	SWorldID stSpawnWorldID;
	SPosInfo stSpawnPosition;

	int nLastMoveTimestamp;
	SPosInfo stLastMoveLocation;

	//reset after some time
	int nLastWalkTimestamp;
	float fWalkedDistance;

	SMobStuckCheckInfo()
	{
		nSpawnTimestamp = 0;
		stSpawnPosition = SPosInfo();
		nLastMoveTimestamp = 0;
		stLastMoveLocation = SPosInfo();
		nLastWalkTimestamp = 0;
		fWalkedDistance = 0.0f;
	}
};

struct WalkedDistanceInfo
{
	int nGameID;
	float fDistance;
};

#define MOB_STUCK_GID_INFO_MAP		std::map<int, SMobStuckCheckInfo>
#define MOB_STUCK_GID_INFO_MAP_IT	MOB_STUCK_GID_INFO_MAP::iterator

#define DESPAWN_STUCK_MONSTERS_INTERVAL_MS	60000
#define RESET_MOB_WALKED_DISTANCE_AFTER		60000

#define MOB_MEASURE_TIME_AFTER_SPAWN		30000 //time after spawn to gather walk distance info
#define MOB_WALK_MIN_DISTANCE				15.0f

class CMobManager
{
private:
	MOB_STUCK_GID_INFO_MAP m_mapMobs;
	int m_nLastCheckTimestamp;

	typedef int(__stdcall* FN_ON_MOVE_ATTEMPT)(IGObj* pObject, int a2, int a3, STeleportPos pos, WORD eType);
	typedef int(__thiscall* FN_ENTER_WORLD)(IGObj* pObject, SWorldID stWorlDID, int a3, int a4, STeleportPos pos1, int a6, int a7, STeleportPos pos2, float fDir, int eReason);

	static FN_ON_MOVE_ATTEMPT s_pfnOnMoveAttempt;
	static FN_ENTER_WORLD s_pfnEnterWorld;
	static int __stdcall MyOnMoveAttempt(IGObj* pObject, int a2, int a3, STeleportPos pos, WORD eType);
	static int __fastcall MyEnterWorld(IGObj* pObject, void* /* dummy edx */, SWorldID stWorldID, int a3, int a4, STeleportPos pos1, int a6, int a7, STeleportPos pos2, float fDir, int eReason);

private:
	static bool CompareByDistanceAsc(const WalkedDistanceInfo& a, const WalkedDistanceInfo& b);
	static bool CompareByDistanceDesc(const WalkedDistanceInfo& a, const WalkedDistanceInfo& b);

public:
	CMobManager();
	~CMobManager();

	void Initialize();

	void AddMonster(int nGameID);
	void RemoveMonster(int nGameID);

	void DespawnStuckMonsters();

	bool CanWalkToThisPoint(int nGameID, SPosInfo dest);
	bool IsMonitored(int nGameID);

	void UpdateLastLocation(int nGameID, SPosInfo posInfo);
	int GetMsElapsedSinceLastLocationUpdate(int nGameID);

	void AddWalkedDistance(int nGameID, float fDistance);
	void ResetWalkedDistance(int nGameID);

	bool IsTargetted(int nGameID, __CGOBJ_AGGRO_LIST_MAP* pAggroMap);
	void CleanupDeadMonsters();

public:
	void DumpTopWalkers();
	std::vector<WalkedDistanceInfo> GetTopWalkedDistanceMobs(bool bBiggest, int nCount = 100);
};

extern CMobManager g_MobManager;