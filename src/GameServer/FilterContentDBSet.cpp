#include "pch.h"
#include "FilterContentDBSet.h"
#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/DbRowReader.h"
#include "IGObj.h"

CFilterContentDBSet::CFilterContentDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS)
{
	m_pDbConnection = pConn;
	m_pACS = pACS;
}

CFilterContentDBSet::~CFilterContentDBSet()
{

}



bool CFilterContentDBSet::GetUniqueMonsterInfos(__DBSET_UNIQUE_MONSTER_INFO_LST& result)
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
		"SELECT RefObjID, UniqueName FROM %s",
		"_UniqueMonsters");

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
		SUniqueMonsterInfo record;
		ZeroMemory(&record, sizeof(SUniqueMonsterInfo));

		record.nID = id++;
		SQLGetData(hStmt, 1, SQL_C_LONG, (SQLPOINTER)&record.RefObjID, 0, &cb);
		SQLGetData(hStmt, 2, SQL_C_WCHAR, (SQLPOINTER)&record.wszName, sizeof(record.wszName), &cb);
		result.push_back(record);
		retCode = SQLFetch(hStmt);
	} while (SQL_SUCCEEDED(retCode));

	m_pDbConnection->FreeStmt(hStmt);
	m_pACS->Leave();
	return true;
}

bool CFilterContentDBSet::GetConsignmentCaravanDropRecords(__DBSET_CONSIGNMENT_CARAVAN_DROP_LST& result)
{
	CDbRowReader reader;
	m_pDbConnection->ExecuteReader(reader,
		"SELECT ID, RefEventID, CodeName128, AtHpPercent, CountOnGround, CountInStack FROM _ConsignmentCaravanDrop"
	);

	while (reader.FetchNext())
	{
		SConsignmentCaravanDropDbRecord record;
		record.nID = reader.Read<int>();
		record.nRefEventID = reader.Read<int>();
		record.strCodeName128 = reader.ReadStringA(128);
		record.btAtHpPercent = reader.Read<BYTE>();
		record.nCountOnGround = reader.Read<int>();
		record.nCountInStack = reader.Read<int>();
		result.push_back(record);
	}

	reader.Close();
	return true;
}


bool CFilterContentDBSet::GetConsignmentCaravanEventDefRecords(__DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST& result)
{
	CDbRowReader reader;

	m_pDbConnection->ExecuteReader(reader,
		"SELECT ID, RefEventID, MobTagID, MobCodename, StartRegion, StartPosX, StartPosY, StartPosZ, MaxRangeThief, MaxRangeHunter, "
		"HealAtPercent, ThiefAllowedTimeoutSec, HunterAllowedTimeoutSec "
		"FROM _ConsignmentCaravanDef WHERE Service = 1");

	while (reader.FetchNext())
	{
		SConsignmentCaravanEventDefDbRecord record;

		record.nID = reader.Read<int>();
		record.nRefEventID = reader.Read<int>();
		record.nMobTagID = reader.Read<int>();
		record.strMobCodename = reader.ReadStringA(128);
		record.shStartRegion = reader.Read<short>();
		record.nStartPosX = reader.Read<int>();
		record.nStartPosY = reader.Read<int>();
		record.nStartPosZ = reader.Read<int>();
		record.nMaxRangeThief = reader.Read<int>();
		record.nMaxRangeHunter = reader.Read<int>();
		record.btHealAtPercent = reader.Read<BYTE>();
		record.nThiefAllowedTimeout = reader.Read<int>();
		record.nHunterAllowedTimeout = reader.Read<int>();
		result.push_back(record);
	}
	reader.Close();

	return true;
}


void CFilterContentDBSet::CallConsignmentCaravan_RegisterKill(int nRefEventID, int nKillerCharID, JOBSTATE eKillerJob, int nVictimCharID, JOBSTATE eVictimJob, bool bInMobRange)
{
	char szQuery[256] = { 0 };// "EXEC _ConsignmentCaravan_OnKill %d, %d, %d";
	sprintf(szQuery, "EXEC _ConsignmentCaravan_OnKill %d, %d, %d, %d, %d, %d", 
		nRefEventID, nKillerCharID, eKillerJob, nVictimCharID, eVictimJob, (int)bInMobRange);
	CFilterContentDBSet::TryExecNonQuery(szQuery);
}


void CFilterContentDBSet::CallConsignmentCaravan_RegisterParticipant(int nRefEventID, int nCharID, JOBSTATE eJobState)
{
	char szQuery[256] = { 0 };
	sprintf(szQuery, "EXEC _ConsignmentCaravan_OnRegisterParticipant %d, %d, %d", nRefEventID, nCharID, eJobState);
	CFilterContentDBSet::TryExecNonQuery(szQuery);
}

bool CFilterContentDBSet::TryExecNonQuery(char* szQuery)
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
