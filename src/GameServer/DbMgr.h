#pragma once
#include "pch.h"
#include "RegionRestrictionDBSet.h"
#include "SettingsDBSet.h"
#include "MiscDBSet.h"
#include "FilterContentDBSet.h"
#include "ShardDBSet.h"
#include "ConfigMgr.h"

class CDbConnection;

class CDbMgr
{
private:
	static CDbConnection* s_pAddonDbConnection;
	static CDbConnection* s_pFilterContentDbConnection;
	static CDbConnection* s_pShardDbConnection;

	static CRegionRestrictionDBSet* s_pRegionRestrictionDbSet;
	static CSettingsDBSet* s_pSettingsDbSet;
	static CMiscDBSet* s_pMiscDbSet;
	static CFilterContentDBSet* s_pFilterContentDbSet;
	static CShardDBSet* s_pShardDbSet;

public:
	static bool Initialize();
	static CDbConnection* GetAddonDbConnection();
	static CDbConnection* GetFilterContentDbConnection();
	static CDbConnection* GetShardDbConnection();

	static CRegionRestrictionDBSet* GetRegionRestrictionDbSet();
	static CSettingsDBSet* GetSettingsDbSet();
	static CMiscDBSet* GetMiscDbSet();
	static CFilterContentDBSet* GetFilterContentDbSet();
	static CShardDBSet* GetShardDbSet();
};