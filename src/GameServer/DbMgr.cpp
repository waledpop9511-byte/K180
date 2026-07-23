#include "pch.h"
#include "DbMgr.h"
#include "../SilkCommonLib/DbConnection.h"

CDbConnection* CDbMgr::s_pAddonDbConnection;
CDbConnection* CDbMgr::s_pFilterContentDbConnection;
CDbConnection* CDbMgr::s_pShardDbConnection;
CRegionRestrictionDBSet* CDbMgr::s_pRegionRestrictionDbSet;
CSettingsDBSet* CDbMgr::s_pSettingsDbSet;
CMiscDBSet* CDbMgr::s_pMiscDbSet;
CFilterContentDBSet* CDbMgr::s_pFilterContentDbSet;
CShardDBSet* CDbMgr::s_pShardDbSet;

bool CDbMgr::Initialize()
{
	SGameServerConfig* pstGameServerConfig = CConfigMgr::GetGameServerConfig();

	s_pAddonDbConnection = new CDbConnection(pstGameServerConfig->strAddonDbConn);
	s_pFilterContentDbConnection = new CDbConnection(pstGameServerConfig->strFilterContentDbConn);
	s_pShardDbConnection = new CDbConnection(pstGameServerConfig->strShardDbConn);

	if (!s_pAddonDbConnection->Connect())
	{
		LOG_WRITE(LOG_ERROR, "Failed to connect to the addon DB");
		s_pAddonDbConnection->Disconnect();
		return false;
	}

	if (!s_pFilterContentDbConnection->Connect())
	{
		LOG_WRITE(LOG_ERROR, "Failed to connect to the filter content DB");
		s_pAddonDbConnection->Disconnect();
		s_pFilterContentDbConnection->Disconnect();
		return false;
	}

	if (!s_pShardDbConnection->Connect())
	{
		LOG_WRITE(LOG_ERROR, "Failed to connect to the shard DB");
		s_pAddonDbConnection->Disconnect();
		s_pFilterContentDbConnection->Disconnect();
		s_pShardDbConnection->Disconnect();
	}

	CAutoCriticalSection* pACS = new CAutoCriticalSection();

	s_pRegionRestrictionDbSet = new CRegionRestrictionDBSet(s_pAddonDbConnection, pACS);
	s_pSettingsDbSet = new CSettingsDBSet(s_pAddonDbConnection, pACS);
	s_pMiscDbSet = new CMiscDBSet(s_pAddonDbConnection, pACS);
	s_pFilterContentDbSet = new CFilterContentDBSet(s_pFilterContentDbConnection, pACS);
	s_pShardDbSet = new CShardDBSet(s_pShardDbConnection, pACS);

	return true;
}

CDbConnection* CDbMgr::GetAddonDbConnection()
{
	return s_pAddonDbConnection;
}


CDbConnection* CDbMgr::GetFilterContentDbConnection()
{
	return s_pFilterContentDbConnection;
}

CDbConnection* CDbMgr::GetShardDbConnection()
{
	return s_pShardDbConnection;
}

CRegionRestrictionDBSet* CDbMgr::GetRegionRestrictionDbSet()
{
	return s_pRegionRestrictionDbSet;
}

CSettingsDBSet* CDbMgr::GetSettingsDbSet()
{
	return s_pSettingsDbSet;
}

CMiscDBSet* CDbMgr::GetMiscDbSet()
{
	return s_pMiscDbSet;
}

CFilterContentDBSet* CDbMgr::GetFilterContentDbSet()
{
	return s_pFilterContentDbSet;
}

CShardDBSet* CDbMgr::GetShardDbSet()
{
	return s_pShardDbSet;
}