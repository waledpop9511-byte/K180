#pragma once
#include "pch.h"

class CDbRowReader;

class CDbConnection
{
private:
	std::string m_strConnStr;
	SQLHENV m_hEnv;
	SQLHANDLE m_hConn;
public:
	CDbConnection(std::string strConnStr);
	virtual ~CDbConnection();

	bool Connect();
	void Disconnect();

	SQLHANDLE GetEnvHandle() const;
	SQLHANDLE GetConnHandle() const;
	std::string GetConnString() const;

	bool AllocStmt(SQLHANDLE& hStmt);
	bool ExecuteDirect(SQLHANDLE& hResult, const char* szQueryFormat, ...);
	bool ExecuteNonQuery(const char* szQueryFormat, ...);
	bool ExecuteReader(CDbRowReader& reader, const char* szQueryFormat, ...);

	static bool FreeStmt(SQLHANDLE& hStmt);

	static std::string GetDiagRecord(SQLHANDLE hStmt);
};