#include "pch.h"
#include "DbTriggerActionDBSet.h"
#include "ConfigMgr.h"

CDbTriggerActionDBSet::CDbTriggerActionDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS)
{
	m_pDbConnection = pConn;
	m_pACS = pACS;
}

CDbTriggerActionDBSet::~CDbTriggerActionDBSet()
{

}

bool CDbTriggerActionDBSet::GetInstantDmgRecords(__DBSET_INSTANT_DMG_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, ReasonMask, Amount FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Damage).c_str());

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
		SInstantDmgDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantDmgDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nReasonMask, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nAmount, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);

	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantItemRecords(__DBSET_INSTANT_ITEM_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, StorageType, CodeName, Count, Plus, VarianceRand, AddMagParams, MagParams FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Item).c_str());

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
		SInstantItemDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btStorageType, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_CHAR, (SQLPOINTER)&stRecord.szCodename, sizeof(stRecord.szCodename), &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&stRecord.nItemCount, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btPlusValue, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_BIT, (SQLPOINTER)&stRecord.bVarianceRand, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_BIT, (SQLPOINTER)&stRecord.bAddMagParams, 0, &cb);
		SQLGetData(hStmt, 9, SQL_C_CHAR, (SQLPOINTER)&stRecord.szMagParams, sizeof(stRecord.szMagParams), &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CDbTriggerActionDBSet::GetInstantGoldRecords(__DBSET_INSTANT_GOLD_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Amount, ShowDeliveryMsg FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Gold).c_str());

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
		SInstantGoldDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantGoldDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nAmount, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&stRecord.bShowDeliveryMsg, 0, &cb);
		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantTeleportRecords(__DBSET_INSTANT_TELEPORT_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, WorldLayerID, WorldID, RegionID, PosX, PosY, PosZ FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Teleport).c_str());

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
		SInstantTeleportDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantTeleportDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_USHORT, (SQLPOINTER)&stRecord.wWorldLayerID, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_USHORT, (SQLPOINTER)&stRecord.wWorldID, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&stRecord.wRegionID, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosX, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosY, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosZ, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));


	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantSkillPointRecords(__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST& result)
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
	sprintf(szQuery, "SELECT ID, CharID, Amount FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::SkillPoint).c_str());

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
		SInstantSkillPointDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantSkillPointDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nAmount, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantExperienceRecords(__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, LevelExperience, SkillExperience FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Experience).c_str());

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
		SInstantExperienceDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantExperienceDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_SBIGINT, (SQLPOINTER)&stRecord.qwLevelExperience, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_SBIGINT, (SQLPOINTER)&stRecord.qwSkillExperience, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}


bool CDbTriggerActionDBSet::GetInstantCharReloadRecords(__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST& result)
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
	sprintf(szQuery, "SELECT ID, CharID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::CharReload).c_str());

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
		SInstantCharReloadDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantCharReloadDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantPvpStateRecords(__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, State FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::PvpState).c_str());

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
		SInstantPvpStateDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantPvpStateDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btState, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantStatPointRecords(__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, FreeStatPoints, Str, Int FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::StatPoint).c_str());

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
		SInstantStatPointDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantStatPointDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_SHORT, (SQLPOINTER)&stRecord.wFreeStatPoints, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_SHORT, (SQLPOINTER)&stRecord.wStr, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_SHORT, (SQLPOINTER)&stRecord.wInt, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantHwanLevelRecords(__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Level FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::HwanLevel).c_str());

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
		SInstantHwanLevelDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantHwanLevelDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btLevel, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantMobSpawnNearPlayerRecords(__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Type, Range, RefObjID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnNearPlayer).c_str());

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
		SInstantMobSpawnNearPlayerDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantMobSpawnNearPlayerDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btType, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltRange, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&stRecord.dwRefObjID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantMobSpawnAtPosRecords(__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST& result)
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
		"SELECT ID, ServerID, WorldLayerID, WorldID, RegionID, PosX, PosY, PosZ, MobType, Range, RefObjID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnAtPos).c_str()
	);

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
		SInstantMobSpawnAtPosDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantMobSpawnAtPosDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nServerID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_SHORT, (SQLPOINTER)&stRecord.wWorldLayerID, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_SHORT, (SQLPOINTER)&stRecord.wWorldID, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_SHORT, (SQLPOINTER)&stRecord.wRegionID, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosX, 0, &cb);
		SQLGetData(hStmt, 7, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosY, 0, &cb);
		SQLGetData(hStmt, 8, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltPosZ, 0, &cb);
		SQLGetData(hStmt, 9, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btMobType, 0, &cb);
		SQLGetData(hStmt, 10, SQL_C_FLOAT, (SQLPOINTER)&stRecord.fltRange, 0, &cb);
		SQLGetData(hStmt, 11, SQL_C_LONG, (SQLPOINTER)&stRecord.dwRefObjID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CDbTriggerActionDBSet::GetInstantBuffsRecords(__DBSET_INSTANT_BUFFS_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, CodeName128 FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Buffs).c_str());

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
		SInstantBuffsDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantBuffsDbRecord));


		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_CHAR, (SQLPOINTER)&stRecord.szCodeName128, sizeof(stRecord.szCodeName128), &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantZerkRecords(__DBSET_INSTANT_ZERK_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Points FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Berserker).c_str());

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
		SInstantZerkDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantZerkDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nPoints, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CDbTriggerActionDBSet::GetInstantSilkRecords(__DBSET_INSTANT_SILK_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Silk, SilkGift, SilkPoint, SendPacket FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Silk).c_str());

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
		SInstantSilkDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantSilkDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nSilk, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nSilkGift, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&stRecord.nSilkPoint, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_BIT, (SQLPOINTER)&stRecord.bSendPacket, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantItemMutationRecords(__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, SlotIndex, NewCodeName FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ItemMutation).c_str());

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
		SInstantItemMutationDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemMutationDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&stRecord.nSlotIndex, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_CHAR, (SQLPOINTER)&stRecord.szNewCodeName, sizeof(stRecord.szNewCodeName), &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantTeleportToTownRecords(__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST& result)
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
		"SELECT ID, CharID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::TeleportToTown).c_str());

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
		SInstantTeleportToTownDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantTeleportToTownDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantTeleportAllToTownRecords(__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST& result)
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
		"SELECT ID, RegionID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::TeleportAllToTown).c_str());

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
		SInstantTeleportAllToTownDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantTeleportAllToTownDbRecord));


		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_SSHORT, (SQLPOINTER)&stRecord.wRegionID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantGrantNameRecords(__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, Name FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::GrantName).c_str());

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
		SInstantGrantNameDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantGrantNameDbRecord));


		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_CHAR, (SQLPOINTER)&stRecord.szGrantName12, sizeof(stRecord.szGrantName12), &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantDisconnectRecords(__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST& result)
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
		"SELECT ID, CharID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Disconnect).c_str());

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
		SInstantDisconnectDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantDisconnectDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::DeleteInstantDeliveryRecords(E_INSTANT_DELIVERY_RECORD_TYPE::Enum type, int nID)
{
	std::string strTableName = GetTableNameByRecordType(type);
	DeleteRecordByDBID(nID, strTableName);
	return true;
}


std::string CDbTriggerActionDBSet::GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Enum type)
{
	std::string name;

	switch (type)
	{
	case E_INSTANT_DELIVERY_RECORD_TYPE::Damage:
		name = "_InstantDmgDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Item:
		name = "_InstantItemDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Gold:
		name = "_InstantGoldDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Teleport:
		name = "_InstantTeleportDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::SkillPoint:
		name = "_InstantSkillPointDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Experience:
		name = "_InstantExperienceDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::CharReload:
		name = "_InstantCharReloadDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::PvpState:
		name = "_InstantPvpStateDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::StatPoint:
		name = "_InstantStatPointDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::HwanLevel:
		name = "_InstantHwanLevelDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnNearPlayer:
		name = "_InstantMobSpawnNearPlayerDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnAtPos:
		name = "_InstantMobSpawnAtPosDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Buffs:
		name = "_InstantBuffsDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Berserker:
		name = "_InstantZerkDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Silk:
		name = "_InstantSilkDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemMutation:
		name = "_InstantItemMutationDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::TeleportToTown:
		name = "_InstantTeleportToTownDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::TeleportAllToTown:
		name = "_InstantTeleportAllToTownDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::DeleteItem:
		name = "_InstantItemDeleteDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemPlus:
		name = "_InstantItemPlusDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddMagParam:
		name = "_InstantItemMagParamDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddRandomMagParams:
		name = "_InstantItemRandOptionDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemRandomizeMagParamValues:
		name = "_InstantItemRandOptionValueDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::GrantName:
		name = "_InstantGrantNameDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Disconnect:
		name = "_InstantDisconnectDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ResetStatPoints:
		name = "_InstantStatPointResetDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Cloth:
		name = "_InstantClothDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::CharIcon:
		name = "_InstantCharIconDelivery";
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::InvExpand:
		name = "_InstantInvExpandDelivery";
		break;
	}

	return name;
}

bool CDbTriggerActionDBSet::DeleteRecordByDBID(int nID, const std::string& table)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
	}


	const LPCSTR szQueryFormat = "DELETE FROM %s WHERE ID=%d";
	char szQuery[512] = { 0 };
	sprintf(szQuery, szQueryFormat, table.c_str(), nID);

	m_pACS->Enter();

	SQLRETURN retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);

	if (!SQL_SUCCEEDED(retCode))
	{
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantDeleteItemRecords(__DBSET_INSTANT_DELETE_ITEM_RECORD_LST& result)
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
		"SELECT ID, CharID, CodeName128, Count FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::DeleteItem).c_str());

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
		SInstantDeleteItemDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantDeleteItemDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_CHAR, (SQLPOINTER)&stRecord.szCodeName128, sizeof(stRecord.szCodeName128), &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nCount, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CDbTriggerActionDBSet::GetInstantItemPlusRecords(__DBSET_INSTANT_ITEM_PLUS_RECORD_LST& result)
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
		"SELECT ID, CharID, ItemID64, Append, Value FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ItemPlus).c_str());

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
		SInstantItemPlusDeliveryDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemPlusDeliveryDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UBIGINT, (SQLPOINTER)&stRecord.nItemID64, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_BIT, (SQLPOINTER)&stRecord.bAppend, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btValue, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantItemAddMagParamRecords(__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST& result)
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
		"SELECT ID, CharID, ItemID64, ParamValue, ParamType FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddMagParam).c_str());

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
		SInstantItemAddMagParamDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemAddMagParamDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UBIGINT, (SQLPOINTER)&stRecord.nItemID64, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nParamValue, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&stRecord.nParamType, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantItemAddRandMagOptsRecords(__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST& result)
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
		"SELECT ID, CharID, ItemID64, Count FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddRandomMagParams).c_str());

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
		SInstantItemAddRandomMagOptsDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemAddRandomMagOptsDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UBIGINT, (SQLPOINTER)&stRecord.nItemID64, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nCount, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CDbTriggerActionDBSet::GetInstantItemRandMagOptValuesRecords(__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST& result)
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
		"SELECT ID, CharID, ItemID64 FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ItemRandomizeMagParamValues).c_str());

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
		SInstantItemRandomizeMagParamValuesDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantItemRandomizeMagParamValuesDbRecord));


		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_UBIGINT, (SQLPOINTER)&stRecord.nItemID64, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantStatPointResetRecords(__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST& result)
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
		"SELECT ID, CharID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::ResetStatPoints).c_str());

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
		SInstantStatPointResetDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantStatPointResetDbRecord));


		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}



bool CDbTriggerActionDBSet::GetInstantClothDbRecords(__DBSET_INSTANT_CLOTH_DB_RECORD_LST& result)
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
		"SELECT ID, CharName, ClothID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Cloth).c_str());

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
		SInstantClothDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantClothDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&stRecord.szCharName, sizeof(stRecord.szCharName), &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btClothID, 0, &cb);
		
		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantCharIconsDbRecords(__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST& result)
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
		"SELECT ID, CharName, IconType, RefIconID FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::CharIcon).c_str());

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
		SInstantCharIconDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantCharIconDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&stRecord.szCharName, sizeof(stRecord.szCharName), &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btIconType, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&stRecord.nRefIconID, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CDbTriggerActionDBSet::GetInstantInvExpandDbRecords(__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST& result)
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
		"SELECT ID, CharID, ExpandBy FROM %s",
		GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::InvExpand).c_str());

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
		SInstantInvExpandDbRecord stRecord;
		ZeroMemory(&stRecord, sizeof(SInstantInvExpandDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&stRecord.nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_LONG, (SQLPOINTER)&stRecord.nCharID, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&stRecord.btExpandBy, 0, &cb);

		result.push_back(stRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}