#include "pch.h"
#include "MiscDBSet.h"
#include "ConfigMgr.h"

#include "../SilkCommonLib/DbConnection.h"

CMiscDBSet::CMiscDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS)
{
	m_pDbConnection = pConn;
	m_pACS = pACS;
}

CMiscDBSet::~CMiscDBSet()
{

}

bool CMiscDBSet::CallUniqueEnteredSP(char* szUniqueName)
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
	sprintf(szQuery, "EXEC _OnUniqueEntered '%s'", szUniqueName);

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

bool CMiscDBSet::CallUniqueKilledSP(char* szUniqueName, char* szKillerName)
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
	sprintf(szQuery, "EXEC _OnUniqueKilled '%s', '%s'", szUniqueName, szKillerName);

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

bool CMiscDBSet::CallGameServerStartedSP()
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
	sprintf(szQuery, "EXEC _OnGameServerStarted %d", CConfigMgr::GetGameServerConfig()->nServerID);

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


bool CMiscDBSet::CallArenaRewardSP(int nCharID, int nPointCount)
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
	sprintf(szQuery, "EXEC _OnBattleArenaGiveReward %d, %d", nCharID, nPointCount);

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

bool CMiscDBSet::GetTimedItemPlusDbRecords(__DBSET_TIMED_ITEM_PLUS_LST& result)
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
		"SELECT ID, ItemID64, AddPlus, EndTime FROM _TimedItemPlus"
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
		STimedItemPlusDbRecord* pRecord = new STimedItemPlusDbRecord();

		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&pRecord->nID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_UBIGINT, (SQLPOINTER)&pRecord->dwItemID64, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&pRecord->btAddPlus, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&pRecord->nEndTime, 0, &cb);
		result.push_back(pRecord);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}


bool CMiscDBSet::TryExecNonQuery(char* szQuery)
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


int CMiscDBSet::GetTodayTradeCountByHwid(const char* szHwid)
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
	sprintf(szQuery, "EXEC _GetTodayTradeCountByHwid '%s'", szHwid);

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	//Now try to get the query result..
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

	int nRes = 0;
	SQLINTEGER cb;

	SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&nRes, 0, &cb);

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return nRes;
}

int CMiscDBSet::GetTodayTradeCountByCharID(int nCharID)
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
	sprintf(szQuery, "EXEC _GetTodayTradeCountByCharID %d", nCharID);

	m_pACS->Enter();

	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	//Now try to get the query result..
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

	int nRes = 0;
	SQLINTEGER cb;

	SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&nRes, 0, &cb);

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	return nRes;
}

bool CMiscDBSet::AddAutoNetMsgBroadcastRecord(WORD wMsgID, bool bIsEncrypted, bool bIsMassive, const BYTE* pData, size_t nDataLen)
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
		"EXEC [dbo].[_InsertAutoNetMsgBroadcastRecords] ?, ?, ?, ?, ?");

	m_pACS->Enter();

	retCode = SQLPrepareA(hStmt, (SQLCHAR*)szQuery, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLPrepare failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	// Bind parameter values
	SQLLEN wMsgIDParam = wMsgID;
	SQLLEN bIsEncryptedParam = bIsEncrypted;
	SQLLEN bIsMassiveParam = bIsMassive;
	SQLLEN nDataLenParam = nDataLen;

	SQLBindParameter(hStmt, 1, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_SMALLINT, 0, 0, &wMsgIDParam, 0, NULL);
	SQLBindParameter(hStmt, 2, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, &bIsEncryptedParam, 0, NULL);
	SQLBindParameter(hStmt, 3, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, &bIsMassiveParam, 0, NULL);
	SQLBindParameter(hStmt, 4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &nDataLenParam, 0, NULL);
	SQLBindParameter(hStmt, 5, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, nDataLen, 0, (SQLPOINTER)pData, nDataLen, &nDataLenParam);

	retCode = SQLExecute(hStmt);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecute failed", __FUNCTION__);

		LOG_WRITE(LOG_ERROR, "%s", m_pDbConnection->GetDiagRecord(hStmt).c_str());


		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CMiscDBSet::GetRandomItemBoxItems(__DBSET_RANDOM_ITEM_BOX_ITEMS& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	const LPCSTR szQuery = "SELECT CodeName128, MinPlus, MaxPlus, MinCount, MaxCount, Probability FROM _RandomItemBoxItems";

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
		SRandomItemScrollItem record;
		ZeroMemory(&record, sizeof(SRandomItemScrollItem));
		char szCodename[128] = { 0 };

		SQLGetData(hStmt, 1, SQL_C_CHAR, (SQLPOINTER)&szCodename, sizeof(szCodename), &cb);
		SQLGetData(hStmt, 2, SQL_C_TINYINT, (SQLPOINTER)&record.btMinPlus, 0, &cb);
		SQLGetData(hStmt, 3, SQL_C_TINYINT, (SQLPOINTER)&record.btMaxPlus, 0, &cb);
		SQLGetData(hStmt, 4, SQL_C_LONG, (SQLPOINTER)&record.nMinCount, 0, &cb);
		SQLGetData(hStmt, 5, SQL_C_LONG, (SQLPOINTER)&record.nMaxCount, 0, &cb);
		SQLGetData(hStmt, 6, SQL_C_FLOAT, (SQLPOINTER)&record.fProbability, 0, &cb);

		record.strCodename = szCodename;

		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CMiscDBSet::IsQuestCompleted(int nCharID, int nQuestID)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	char szQuery[256] = { 0 };
	sprintf(szQuery, "SELECT IsCompleted FROM _QuestStatus WHERE CharID = %d AND QuestID = %d", nCharID, nQuestID);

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
		return false;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	bool bIsCompleted = false;
	SQLINTEGER cb;

	SQLGetData(hStmt, 1, SQL_C_BIT, (SQLPOINTER)&bIsCompleted, 0, &cb);
	LOG_WRITE(LOG_WARNING, "IsCompleted = %s", bIsCompleted ? "yes" : "no");


	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return bIsCompleted;
}

void CMiscDBSet::UpdateOrInsertQuestStatus(int nCharID, int nQuestID, bool bIsCompleted)
{
	LOG_WRITE(LOG_WARNING, "Update or insert quest status");

	char szQuery[512];
	sprintf(szQuery,
		"UPDATE _QuestStatus SET IsCompleted = %d WHERE CharID = %d AND QuestID = %d; "
		"IF @@ROWCOUNT = 0 "
		"INSERT INTO _QuestStatus (CharID, QuestID, IsCompleted) VALUES (%d, %d, %d);",
		bIsCompleted ? 1 : 0, nCharID, nQuestID,
		nCharID, nQuestID, bIsCompleted ? 1 : 0
	);
	this->TryExecNonQuery(szQuery);
}


void CMiscDBSet::UpdatePartyLeader(int nPartyID, int nLeaderCharID)
{
	char szQuery[512];
	sprintf(szQuery,
		"UPDATE _PartyData SET IsMaster = 0 WHERE PartyID = %d; " \
		"UPDATE _PartyData SET IsMaster = 1 WHERE PartyID = %d AND CharID = %d;",
		nPartyID, nPartyID, nLeaderCharID
	);
	this->TryExecNonQuery(szQuery);
}


bool CMiscDBSet::TryGetLiveJobExpRatioConfig(SLiveJobExpRatioConfig& result)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	const LPCSTR szQuery =
		"SELECT r.Value "
		"FROM _RefSetting r "
		"JOIN ( "
		"    VALUES "
		"        ('LIVE_VARIABLE_JOBBING_HUNTER_EXP_RATIO', 1), "
		"        ('LIVE_VARIABLE_JOBBING_ROBBER_EXP_RATIO', 2), "
		"        ('LIVE_VARIABLE_JOBBING_TRADER_EXP_RATIO', 3), "
		"        ('LIVE_VARIABLE_JOB_CHAR_KILLS_HUNTER_EXP_RATIO', 4), "
		"        ('LIVE_VARIABLE_JOB_CHAR_KILLS_ROBBER_EXP_RATIO', 5), "
		"        ('LIVE_VARIABLE_JOB_CHAR_KILLS_TRADER_EXP_RATIO', 6), "
		"        ('LIVE_VARIABLE_JOB_NPC_KILLS_HUNTER_EXP_RATIO', 7), "
		"        ('LIVE_VARIABLE_JOB_NPC_KILLS_ROBBER_EXP_RATIO', 8), "
		"        ('LIVE_VARIABLE_JOB_NPC_KILLS_TRADER_EXP_RATIO', 9) "
		") AS ordered_list(code_name, sort_order) "
		"ON r.CodeName128 = ordered_list.code_name "
		"ORDER BY ordered_list.sort_order";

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
		return false;
	}

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLFetch failed, query = %s", __FUNCTION__, szQuery);
		m_pDbConnection->FreeStmt(hStmt);
		m_pACS->Leave();
		return false;
	}

	SQLINTEGER cb;

	std::vector<float> vValues;

	do
	{
		char szValue[128] = { 0 };
		SQLGetData(hStmt, 1, SQL_C_CHAR, (SQLPOINTER)&szValue, sizeof(szValue), &cb);

		float fValue = atof(szValue);
		vValues.push_back(fValue);

		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();

	result.fHunterRatio = vValues[0];
	result.fRobberRatio = vValues[1];
	result.fTraderRatio = vValues[2];

	result.fCharKillByHunterRatio = vValues[3];
	result.fCharKillByRobberRatio = vValues[4];
	result.fCharKillByTraderRatio = vValues[5];

	result.fNpcKillByHunterRatio = vValues[6];
	result.fNpcKillByRobberRatio = vValues[7];
	result.fNpcKillByTraderRatio = vValues[8];

	return true;
}


bool CMiscDBSet::CanUseItemByDB(int nCharID, const std::string& strCharName, BYTE btSlot, int nRefItemID)
{
	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!m_pDbConnection->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		return false;
	}

	int nReturnValue = 0;
	SQLINTEGER cb = 0;

	SQLRETURN retCode = SQLBindParameter(
		hStmt,
		1,                
		SQL_PARAM_OUTPUT, 
		SQL_C_LONG,       
		SQL_INTEGER,      
		0, 0,             
		&nReturnValue,    
		0,                
		&cb               
	);

	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to bind return value", __FUNCTION__);
		m_pDbConnection->FreeStmt(hStmt);
		return false;
	}

	char szQuery[1024] = { 0 };
	sprintf(szQuery,
		"{? = CALL _OnItemUseRequest(%d, '%s', %d, %d)}",
		nCharID, strCharName.c_str(), (int)btSlot, nRefItemID);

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

	return nReturnValue != 0;
}
