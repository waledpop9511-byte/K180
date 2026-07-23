#pragma once
#include "pch.h"

struct E_CONSIGNMENT_CARAVAN_STATUS_UPDATE_TYPE
{
	enum Enum
	{
		EVENT_START = 0,
		EVENT_END = 1
	};
};

struct SConsignmentCaravanProtectionTimeRecord
{
	int nCharID;
	int nDurationSeconds;
};

//Last known player distance from caravan (thief/hunter)
struct SConsignmentCaravanRangeTimeoutRecord
{
	float fDistance;
	int nOutOfRangeSeconds;

	SConsignmentCaravanRangeTimeoutRecord() : fDistance(0.0f), nOutOfRangeSeconds(0) {}
};

class CGObjPC;
class CMsgStreamBuffer;

#define __MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC		std::map<int, int>
#define __MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC_IT		__MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC::iterator

#define __MAP_CHAR_ID_RANGE_TIMEOUT_RECORD				std::map<int, SConsignmentCaravanRangeTimeoutRecord>
#define __MAP_CHAR_ID_RANGE_TIMEOUT_RECORD_IT			__MAP_CHAR_ID_RANGE_TIMEOUT_RECORD::iterator

class CConsignmentCaravanMgr
{
private:
	int GetHunterProtectionTimeSec(CGObjPC* pPC);
	HANDLE m_hRangeTimeoutUpdateThread;
	

public:
	bool bIsEventRunning;
	int nRunningEventID;
	int nRunningMobTagID;
	int nRunningMobLowestHpPercent;
public:
	__MAP_CHAR_ID_HUNTER_PROTECITON_TIME_SEC mapCharIdHunterDurationSeconds;
	__MAP_CHAR_ID_RANGE_TIMEOUT_RECORD mapCharIdRangeTimeout;
	CRITICAL_SECTION m_RangeTimeoutUpdateCS;

	CConsignmentCaravanMgr();
	
	void Initialize();
	
	void SendShowEventInfoWndMsg(CGObjPC* pPC, bool bShow);
	void BroadcastMsgToParticipants(CMsgStreamBuffer* pMsg);
	void BroadcastEventInfoCloseWndMsgToParticipants();
	void SendRegisterParticipantReqToFilter(CGObjPC* pPC);

	void LoadHunterProtectionTimeFromDb();
	void SaveHunterProtectionTimeToDb();
	void SendHunterProtectionTime(CGObjPC* pPC);
	void SendEventInfoUpdate(CGObjPC* pPC);

	bool TryGetDistanceToWalkingMob(float& result, int nCharID);
	bool TryGetRangeTimeoutRecord(SConsignmentCaravanRangeTimeoutRecord& result, int nCharID);
	void RegisterForRangeTimeoutCheck(int nDBID);
	void ClearRangeTimeoutCheckRecords();

private:
	static DWORD WINAPI RangeTimeoutUpdateWorker(LPVOID lpParam);

};

extern CConsignmentCaravanMgr g_ConsignmentCaravanMgr;