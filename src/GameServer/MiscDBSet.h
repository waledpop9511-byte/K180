#pragma once
#include "pch.h"
#include "../SilkCommonLib/AutoCriticalSection.h"
#include "CustomScrollManager.h"

class CDbConnection;

struct STimedItemPlusDbRecord
{
	int nID;
	DWORD64 dwItemID64;
	BYTE btAddPlus;
	int nEndTime;
};

struct SLiveJobExpRatioConfig
{
	float fHunterRatio;
	float fRobberRatio;
	float fTraderRatio;

	float fCharKillByHunterRatio;
	float fCharKillByRobberRatio;
	float fCharKillByTraderRatio;

	float fNpcKillByHunterRatio;
	float fNpcKillByRobberRatio;
	float fNpcKillByTraderRatio;
};

#define __DBSET_TIMED_ITEM_PLUS_LST		std::list<STimedItemPlusDbRecord*>
#define __DBSET_TIMED_ITEM_PLUS_LST_IT	__DBSET_TIMED_ITEM_PLUS_LST::iterator

#define __DBSET_RANDOM_ITEM_BOX_ITEMS		std::list<SRandomItemScrollItem>
#define __DBSET_RANDOM_ITEM_BOX_ITEMS_IT	__DBSET_RANDOM_ITEM_BOX_ITEMS::iterator

class CMiscDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;

public:
	CMiscDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CMiscDBSet();


	bool CallUniqueEnteredSP(char* szUniqueName);
	bool CallUniqueKilledSP(char* szUniqueName, char* szKillerName);
	bool CallGameServerStartedSP();
	bool CallArenaRewardSP(int nCharID, int nPointCount);

	int GetTodayTradeCountByHwid(const char* szHwid);
	int GetTodayTradeCountByCharID(int nCharID);

	bool GetTimedItemPlusDbRecords(__DBSET_TIMED_ITEM_PLUS_LST& result);
	bool TryExecNonQuery(char* szQuery);

	bool AddAutoNetMsgBroadcastRecord(WORD wMsgID, bool bIsEncrypted, bool bIsMassive, const BYTE* pData, size_t nDataLen);

	bool GetRandomItemBoxItems(__DBSET_RANDOM_ITEM_BOX_ITEMS& result);

	bool IsQuestCompleted(int nCharID, int nQuestID);
	void UpdateOrInsertQuestStatus(int nCharID, int nQuestID, bool bIsCompleted);

	void UpdatePartyLeader(int nPartyID, int nLeaderCharID);

	bool TryGetLiveJobExpRatioConfig(SLiveJobExpRatioConfig& result);

	bool CanUseItemByDB(int nCharID, const std::string& strCharName, BYTE btSlot, int nRefItemID);
};