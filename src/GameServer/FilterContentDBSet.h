#pragma once
#include "pch.h"
#include "IGObj.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CDbConnection;

struct SUniqueMonsterInfo
{
	int nID;
	int RefObjID;
	wchar_t wszName[128];
};

struct SConsignmentCaravanDropDbRecord
{
	int nID;
	int nRefEventID;
	std::string strCodeName128;
	BYTE btAtHpPercent;
	int nCountOnGround;
	int nCountInStack;
};


struct SConsignmentCaravanEventDefDbRecord
{
	int nID;
	int nRefEventID;
	int nMobTagID;
	std::string strMobCodename;
	short shStartRegion;
	int nStartPosX;
	int nStartPosY;
	int nStartPosZ;
	int nMaxRangeThief;
	int nMaxRangeHunter;
	BYTE btHealAtPercent;
	int nThiefAllowedTimeout;
	int nHunterAllowedTimeout;
};


#define __DBSET_UNIQUE_MONSTER_INFO_LST				std::list<SUniqueMonsterInfo>
#define __DBSET_UNIQUE_MONSTER_INFO_LST_IT			__DBSET_INSTANT_DMG_DB_RECORD_LST::iterator

#define __DBSET_CONSIGNMENT_CARAVAN_DROP_LST		std::list<SConsignmentCaravanDropDbRecord>
#define __DBSET_CONSIGNMENT_CARAVAN_DROP_LST_IT		__DBSET_CONSIGNMENT_CARAVAN_DROP_LST::iterator

#define __DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST		std::list<SConsignmentCaravanEventDefDbRecord>
#define __DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST_IT	__DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST::iterator

class CFilterContentDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;

public:
	CFilterContentDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CFilterContentDBSet();

	bool GetUniqueMonsterInfos(__DBSET_UNIQUE_MONSTER_INFO_LST& result);
	bool GetConsignmentCaravanDropRecords(__DBSET_CONSIGNMENT_CARAVAN_DROP_LST& result);
	bool GetConsignmentCaravanEventDefRecords(__DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST& result);

	void CallConsignmentCaravan_RegisterKill(int nRefEventID, int nKillerCharID, JOBSTATE eKillerJob, int nVictimCharID, JOBSTATE eVictimJob, bool bInMobRange);
	void CallConsignmentCaravan_RegisterParticipant(int nRefEventID, int nCharID, JOBSTATE eJobState);
	bool TryExecNonQuery(char* szQuery);
};