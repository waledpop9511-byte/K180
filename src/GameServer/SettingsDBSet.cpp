#include "pch.h"
#include "SettingsDBSet.h"

#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/DbRowReader.h"

CSettingsDBSet::CSettingsDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS)
{
	m_pDbConnection = pConn;
	m_pACS = pACS;
}

CSettingsDBSet::~CSettingsDBSet()
{

}

bool CSettingsDBSet::GetCustomNpcInteractionRecords(__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	const LPCSTR szQuery = "SELECT ID, CodeName128, InteractionID FROM _CustomNpcInteraction";

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SCustomNpcInteractionDbRecord record;
		ZeroMemory(&record, sizeof(SCustomNpcInteractionDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szCodeName128, sizeof(record.szCodeName128), &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&record.nInteractionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetFortressRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID FROM %s", "_FortressRegionIDs");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionIDDbRecord record;
		ZeroMemory(&record, sizeof(SRegionIDDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CSettingsDBSet::GetBattleArenaRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID FROM %s", "_BattleArenaRegionIDs");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionIDDbRecord record;
		ZeroMemory(&record, sizeof(SRegionIDDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetFlagWorldRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID FROM %s", "_FlagWorldRegionIDs");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionIDDbRecord record;
		ZeroMemory(&record, sizeof(SRegionIDDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetHideClothRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID FROM %s", "_HideClothRegions");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionIDDbRecord record;
		ZeroMemory(&record, sizeof(SRegionIDDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetDisabledItemRecords(__DBSET_DISABLED_ITEM_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT " \
		"ID, ItemCodeName, DisableOnFortress, DisableOnJob, DisableOnBA, DisableOnCTF, DisableOutsideTown, DisableOnEventWorld, MinLevelReq, MaxLevelReq, ReqEmptyInvSlot, ReqChRace, ReqEuRace " \
		"FROM %s", "_DisabledItems");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SDisabledItemDbRecord record;
		ZeroMemory(&record, sizeof(SDisabledItemDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szItemCodeName128, sizeof(record.szItemCodeName128), &cb);
		SQLGetData(hStmt, 3, SQL_C_BIT, (SQLPOINTER)&record.bDisableOnFort, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bDisableOnJob, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_BIT, (SQLPOINTER)&record.bDisableOnBA, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_BIT, (SQLPOINTER)&record.bDisableOnCTF, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_BIT, (SQLPOINTER)&record.bDisableOutsideTown, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_BIT, (SQLPOINTER&)record.bDisableOnEventWorld, 0, &cb);
		SQLGetData(hStmt, 9, SQL_C_TINYINT, (SQLPOINTER)&record.btMinLevelReq, 0, &cb);
		SQLGetData(hStmt, 10, SQL_C_TINYINT, (SQLPOINTER)&record.btMaxLevelReq, 0, &cb);
		SQLGetData(hStmt, 11, SQL_C_TINYINT, (SQLPOINTER)&record.btReqEmptyInvSlot, 0, &cb);
		SQLGetData(hStmt, 12, SQL_C_BIT, (SQLPOINTER)&record.bReqChRace, 0, &cb);
		SQLGetData(hStmt, 13, SQL_C_BIT, (SQLPOINTER)&record.bReqEuRace, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetAutoPvpStateRegionRecords(__DBSET_AUTO_PVP_STATE_REGION_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, PvpMode FROM %s", "_AutoPvpStateRegions");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SAutoPvpStateRegionDbRecord record;
		ZeroMemory(&record, sizeof(SAutoPvpStateRegionDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&record.btPvpMode, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetRegionMobAttackRestrictionsRecords(__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, CodeName, OnlyOnJob FROM %s", "_RegionMobAttackRestrictions");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionMobAttackRestrictionsDbRecord record;
		ZeroMemory(&record, sizeof(SRegionMobAttackRestrictionsDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_CHAR, (SQLPOINTER)&record.szCodeName128, sizeof(record.szCodeName128), &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bOnlyOnJob, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CSettingsDBSet::GetRegionAttackRestrictionRecords(__DBSET_REGION_ATTACK_RESTRICTIONS_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, CanAttackOtherPcOffJob, CanAttackOtherPcOnJob, CanAttackMob FROM %s", "_RegionAttackRestrictions");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionAttackRestrictionsDbRecord record;
		ZeroMemory(&record, sizeof(SRegionAttackRestrictionsDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_BIT, (SQLPOINTER)&record.bCanAttackOtherPcOffJob, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bCanAttackOtherPcOnJob, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_BIT, (SQLPOINTER)&record.bCanAttackMob, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetRegionBlockSkillRecords(__DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, RefSkillID, BlockIfJobOff, BlockIfJobOn FROM %s", "_RegionBlockSkills");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionBlockSkillDbRecord record;
		ZeroMemory(&record, sizeof(SRegionBlockSkillDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&record.nRefSkillID, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bBlockIfJobOff, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_BIT, (SQLPOINTER)&record.bBlockIfJobOn, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}



bool CSettingsDBSet::GetGlobalBlockSkillDbRecords(__DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RefSkillID, BlockIfJobOff, BlockIfJobOn FROM %s", "_GlobalBlockSkillsByCond");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SGlobalBlockSkillDbRecord record;
		ZeroMemory(&record, sizeof(SGlobalBlockSkillDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&record.nRefSkillID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_BIT, (SQLPOINTER)&record.bBlockIfJobOff, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bBlockIfJobOn, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetMagicOptionRandomRecords(__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, TypeID1, TypeID2, TypeID3, TypeID4, OptID, OptMinValue, OptMaxValue FROM %s", "_MagicOptRandom");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SMagicOptRandomDbRecord record;
		ZeroMemory(&record, sizeof(SMagicOptRandomDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_TINYINT, (SQLPOINTER)&record.btTypeID1, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&record.btTypeID2, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_TINYINT, (SQLPOINTER)&record.btTypeID3, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_TINYINT, (SQLPOINTER)&record.btTypeID4, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_LONG, (SQLPOINTER)&record.nOptID, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_LONG, (SQLPOINTER)&record.nMinValue, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_LONG, (SQLPOINTER)&record.nMaxValue, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetCustomRegionExpRateDbRecords(__DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST& result)
{

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, ExpRate, SpRate, GoldRate, DropRate FROM %s", "_CustomExpRateRegions");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SCustomExpRateRegionsDbRecord record;
		ZeroMemory(&record, sizeof(SCustomExpRateRegionsDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_FLOAT, (SQLPOINTER)&record.fExpRate, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_FLOAT, (SQLPOINTER)&record.fSpRate, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_FLOAT, (SQLPOINTER)&record.fGoldRate, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_FLOAT, (SQLPOINTER)&record.fDropRate, 0, &cb);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CSettingsDBSet::GetDisableNpcInteractionModeDbRecords(__DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST& result)
{

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, CodeName128, InteractionID FROM %s", "_DisableNpcInteractionModes");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SDisableNpcInteractionMode record;
		ZeroMemory(&record, sizeof(SDisableNpcInteractionMode));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szCodeName128, sizeof(record.szCodeName128), &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&record.nInteractionID, 0, &cb);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetDisableNpcBuyByCondDbRecords(__DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST& result)
{

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, CodeName128, IfUsingExtTool FROM %s", "_DisableNpcBuyByCond");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SDisableNpcBuyByCond record;
		ZeroMemory(&record, sizeof(SDisableNpcBuyByCond));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szCodeName128, sizeof(record.szCodeName128), &cb);
		SQLGetData(hStmt, 3, SQL_C_BIT, (SQLPOINTER)&record.bIfIsUsingExtTool, 0, &cb);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetEventWorldRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID FROM %s", "_EventWorldRegionIDs");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SRegionIDDbRecord record;
		ZeroMemory(&record, sizeof(SRegionIDDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetTeleportLayerRedirectDbRecords(__DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, TargetWorldID, TargetLayerID, TargetRegionID, NewLayerID FROM %s", "_TeleportLayerRedirect");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		STeleportLayerRedirectDbRecord record;
		ZeroMemory(&record, sizeof(STeleportLayerRedirectDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wTargetWorldID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_SSHORT, (SQLPOINTER)&record.wTargetLayerID, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_SHORT, (SQLPOINTER)&record.wTargetRegionID, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_SSHORT, (SQLPOINTER)&record.wNewLayerID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetTeleportRegionLvlLayerRedirectRecords(__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, LevelMin, LevelMax, RedirLayerID FROM %s", "_TeleportRegionLvlLayerRedirect");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		STeleportRegionLvlLayerRedirectDbRecord record;
		ZeroMemory(&record, sizeof(STeleportRegionLvlLayerRedirectDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UTINYINT, (SQLPOINTER)&record.btLevelMin, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_UTINYINT, (SQLPOINTER)&record.btLevelMax, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_SSHORT, (SQLPOINTER)&record.wRedirLayerID, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetTeleportRegionJobLayerRedirectRecords(__DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RegionID, JobType, RedirLayerID, RedirRegionID, RedirPosX, RedirPosY, RedirPosZ FROM %s", "_TeleportRegionJobLayerRedirect");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		STeleportRegionJobLayerRedirectDbRecord record;
		ZeroMemory(&record, sizeof(STeleportRegionJobLayerRedirectDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&record.wRegionID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UTINYINT, (SQLPOINTER)&record.btJobType, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_SSHORT, (SQLPOINTER)&record.wRedirLayerID, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_SSHORT, (SQLPOINTER)&record.wRedirRegionID, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_FLOAT, (SQLPOINTER)&record.fRedirPosX, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_FLOAT, (SQLPOINTER)&record.fRedirPosY, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_FLOAT, (SQLPOINTER)&record.fRedirPosZ, 0, &cb);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetBlockNpcByTimeRecords(__DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, CodeName, StartHour, StartMinute, EndHour, EndMinute FROM %s", "_BlockNpcInteractionByTime");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SBlockNpcInteractionByTimeDbRecord record;
		ZeroMemory(&record, sizeof(SBlockNpcInteractionByTimeDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szCodeName, sizeof(record.szCodeName), &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&record.nStartHour, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&record.nStartMinute, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&record.nEndHour, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_LONG, (SQLPOINTER)&record.nEndMinute, 0, &cb);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CSettingsDBSet::GetExtraItemDropOnDeathRecords(__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RefMobID, ItemCodeName128, Count FROM %s", "_ExtraItemDropOnDeath");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SExtraItemDropOnDeathDbRecord record;
		ZeroMemory(&record, sizeof(SExtraItemDropOnDeathDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&record.nRefMobID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_CHAR, (SQLPOINTER)&record.szItemCodeName, sizeof(record.szItemCodeName), &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&record.nCount, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CSettingsDBSet::GetGlobalChatDefRecords(__DBSET_GLOBAL_CHAT_DEF_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, RefItemID, Color, IsMultiShard FROM %s", "_GlobalChatDef");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SGlobalChatDefDbRecord record;
		ZeroMemory(&record, sizeof(SGlobalChatDefDbRecord));

		DWORD64 qwColorTmp = 0;
		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&record.nRefItemID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UBIGINT, (SQLPOINTER)&qwColorTmp, 0, &cb); //reading bigint->dw
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&record.bIsMultiShard, 0, &cb);

		record.dwColor = (DWORD)qwColorTmp;
		//LOG_WRITE(LOG_NORMAL, "Color = 0x%x", record.dwColor);


		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CSettingsDBSet::GetBasicConfigRecords(__DBSET_BASIC_CONFIG_RECORD_LST& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"SELECT ID, Name, BOOL, INT, FLOAT, STRING FROM %s", "_BasicConfig");

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	retCode = SQLFetch(hStmt);

	if (retCode == SQL_NO_DATA)
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return true;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	do
	{
		SBasicConfigDbRecord record;
		ZeroMemory(&record, sizeof(SBasicConfigDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szName, sizeof(record.szName), &cb);
		SQLGetData(hStmt, 3, SQL_C_BIT, (SQLPOINTER)&record.bBool, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&record.nInt, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_FLOAT, (SQLPOINTER)&record.fFloat, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_CHAR, (SQLPOINTER)&record.szString, sizeof(record.szString), &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}