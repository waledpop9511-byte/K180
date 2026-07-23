#include "pch.h"
#include "DbMgr.h"
#include "ConfigMgr.h"
#include "MiscDBSet.h"
#include "DbTriggerActionDBSet.h"

#include "../SilkCommonLib/DbConnection.h"

CDbConnection* CDbMgr::s_pAddonDbConnection;
CMiscDBSet* CDbMgr::s_pMiscDbSet;
CDbTriggerActionDBSet* CDbMgr::s_pDbTriggerActionDbSet;

bool CDbMgr::Initialize()
{
	SShardManagerConfig* pstShardMgrCfg = CConfigMgr::GetShardManagerConfig(); 

	s_pAddonDbConnection = new CDbConnection(pstShardMgrCfg->strAddonDbConn);

	if (!s_pAddonDbConnection->Connect())
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to establish addon db connection", __FUNCTION__);
		s_pAddonDbConnection->Disconnect();
		return false;
	}

	CAutoCriticalSection* pACS = new CAutoCriticalSection();
	s_pMiscDbSet = new CMiscDBSet(s_pAddonDbConnection, pACS);
	s_pDbTriggerActionDbSet = new CDbTriggerActionDBSet(s_pAddonDbConnection, pACS);

	return true;
}

CDbConnection* CDbMgr::GetAddonDbConnection()
{
	return s_pAddonDbConnection;
}


CMiscDBSet* CDbMgr::GetMiscDbSet()
{
	return s_pMiscDbSet;
}

CDbTriggerActionDBSet* CDbMgr::GetDbTriggerActionDbSet()
{
	return s_pDbTriggerActionDbSet;
}