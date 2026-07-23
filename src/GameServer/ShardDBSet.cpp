#include "pch.h"
#include "ShardDBSet.h"

#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

CShardDBSet::CShardDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS)
{
	m_pDbConnection = pConn;
	m_pACS = pACS;
}

CShardDBSet::~CShardDBSet()
{

}

bool CShardDBSet::TryGetClientConfigRecords(__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST& result, int nCharID)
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
		"SELECT CharID, ConfigType, SlotSeq, SlotType, Data FROM %s WHERE CharID = %d",
		"_ClientConfig", nCharID);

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

	int id = 0;

	do
	{
		SClientConfigRecord record;
		ZeroMemory(&record, sizeof(SClientConfigRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nCharID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_TINYINT, (SQLPOINTER)&record.btConfigType, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&record.btSlotSeq, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_TINYINT, (SQLPOINTER)&record.btSlotType, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&record.Data, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CShardDBSet::TryExecNonQuery(char* szQuery)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	m_pDbConnection->FreeStmt(hStmt);

	m_pACS->Leave();

	return true;
}

bool CShardDBSet::GetRefMagicOptionRecords(__DBSET_REFMAGICOPTION_DB_RECORD_LST& result)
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
		"SELECT ID, MOptName128, Param1, Param2, Param3, Param4 FROM %s",
		"_RefMagicOpt");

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

	int id = 0;

	do
	{
		SRefMagicOptDbRecord record;
		ZeroMemory(&record, sizeof(SRefMagicOptDbRecord));

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nMagicOptID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_CHAR, (SQLPOINTER)&record.szOptName128, sizeof(record.szOptName128), &cb);
		SQLGetData(hStmt, 3, SQL_C_LONG, (SQLPOINTER)&record.Param1, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&record.Param2, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&record.Param3, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_LONG, (SQLPOINTER)&record.Param4, 0, &cb);

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CShardDBSet::GetBattleFieldRegions(__DBSET_BATTLE_FIELD_REGIONS_RECORD_LST& result)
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
		"SELECT wRegionID FROM %s WHERE IsBattleField = 1",
		"_RefRegion");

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

	int id = 0;

	do
	{
		WORD wRegionID = 0;

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&wRegionID, 0, &cb);
		result.push_back(wRegionID);

		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}

bool CShardDBSet::GetRefFmnTidGroupMap(__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST& result)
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
	sprintf(szQuery, "SELECT TidGroupID, TypeID1, TypeID2, TypeID3, TypeID4 FROM _RefFmnTidGroupMap");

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

	int id = 0;

	do
	{
		SRefFmnTidGroupMap record;

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.nGroupID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_TINYINT, (SQLPOINTER)&record.tid1, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&record.tid2, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_TINYINT, (SQLPOINTER)&record.tid3, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_TINYINT, (SQLPOINTER)&record.tid4, 0, &cb);
		result.push_back(record);

		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return true;
}