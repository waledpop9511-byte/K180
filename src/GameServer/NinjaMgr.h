#pragma once
#include "pch.h"
#include <map>

struct SDmgCritIgnoreInfo
{
    int nCharDBID;

    int nCritCount;
    int nIgnoreCount;
   // SDmgCritIgnoreInfo() : nCharDBID(0), nCritCount(0), nIgnoreCount(0) {}
};


#define __MAP_DMG_CRIT_IGNORE_INFO      std::map<int, std::list<SDmgCritIgnoreInfo>>
#define __MAP_DMG_CRIT_IGNORE_INFO_IT   __MAP_DMG_CRIT_IGNORE_INFO::iterator

class CNinjaMgr
{
private:
    __MAP_DMG_CRIT_IGNORE_INFO m_mapGidCritIgnoreInfo;

public:
	void Initialize();
    bool TryGetCritIgnoreDmgInfo(std::list<SDmgCritIgnoreInfo>& result, int nGameID);
    bool TryGetCritIgnoreDmgInfo(SDmgCritIgnoreInfo& result, std::list<SDmgCritIgnoreInfo>& lst, int nCharID);
    void AddObjForDmgMonitor(int nGameID);
    void RemoveObjForDmgMonitor(int nGameID);

    void ReportHit(int nGameID, int nCharDBID, bool bIsCrit, bool bIsIgnore);


};

extern CNinjaMgr g_NinjaMgr;