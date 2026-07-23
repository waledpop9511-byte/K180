#include "pch.h"
#include "DbConnection.h"
#include "Logger.h"
#include "DbRowReader.h"

CDbConnection::CDbConnection(std::string strConnStr)
{
	m_strConnStr = strConnStr;
	m_hEnv = SQL_NULL_HENV;
	m_hConn = SQL_NULL_HDBC;
}

CDbConnection::~CDbConnection()
{

}

bool CDbConnection::Connect()
{
	SQLCHAR retConnStr[1024] = { 0 };
	SQLRETURN retCode;

	retCode = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to allocate env handle", __FUNCTION__);
		return false;
	}

	retCode = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to set ODBC version env attr", __FUNCTION__);
		SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
		return false;
	}

	retCode = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hConn);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to allocate conn handle", __FUNCTION__);
		SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
		return false;
	}

	retCode = SQLDriverConnectA(m_hConn, NULL, (SQLCHAR*)m_strConnStr.c_str(), SQL_NTS, retConnStr, sizeof(retConnStr), NULL, SQL_DRIVER_NOPROMPT);
	if (!SQL_SUCCEEDED(retCode))
	{
		SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hConn);
		return false;
	}

	return true;
}

void CDbConnection::Disconnect()
{
	if (GetConnHandle() != SQL_NULL_HDBC)
	{
		SQLDisconnect(GetConnHandle());
		SQLFreeHandle(SQL_HANDLE_DBC, GetConnHandle());
	}

	if (GetEnvHandle() != SQL_NULL_HENV)
	{
		SQLFreeHandle(SQL_HANDLE_ENV, GetEnvHandle());
	}

	m_hEnv = SQL_NULL_HENV;
	m_hConn = SQL_NULL_HDBC;
}

SQLHANDLE CDbConnection::GetEnvHandle() const
{
	return m_hEnv;
}

SQLHANDLE CDbConnection::GetConnHandle() const
{
	return m_hConn;
}

std::string CDbConnection::GetConnString() const
{
	return m_strConnStr;
}

bool CDbConnection::AllocStmt(SQLHANDLE& hStmt)
{
	if (GetEnvHandle() == SQL_NULL_HENV || GetConnHandle() == SQL_NULL_HDBC)
	{
		LOG_WRITE(LOG_FATAL, "%s - Cannot allocate stmt (null env/conn handle)", __FUNCTION__);
		return false;
	}

	const SQLRETURN retCode = SQLAllocStmt(GetConnHandle(), &hStmt);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to allocate stmt", __FUNCTION__);
		return false;
	}

	return true;
}

bool CDbConnection::FreeStmt(SQLHANDLE& hStmt)
{
	if (hStmt == SQL_NULL_HSTMT)
		return true;

	SQLRETURN retCode = SQLFreeStmt(hStmt, SQL_CLOSE);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to allocate stmt", __FUNCTION__);
		return false;
	}

	retCode = SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_FATAL, "%s - Failed to free stmt handle", __FUNCTION__);
		return false;
	}

	return true;
}

//WARNING: Leaves the handle open
bool CDbConnection::ExecuteDirect(SQLHANDLE& hResult, const char* szQueryFormat, ...)
{
	va_list lstVA;
	va_start(lstVA, szQueryFormat);

	char szFinalBuffer[1024] = { 0 };
	vsprintf(szFinalBuffer, szQueryFormat, lstVA);

	va_end(lstVA);

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!this->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szFinalBuffer, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode))
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szFinalBuffer);
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	hResult = hStmt;
	return true;
}

bool CDbConnection::ExecuteNonQuery(const char* szQueryFormat, ...)
{
	va_list lstVA;
	va_start(lstVA, szQueryFormat);

	char szFinalBuffer[1024] = { 0 };
	vsprintf(szFinalBuffer, szQueryFormat, lstVA);

	va_end(lstVA);

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!this->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szFinalBuffer, SQL_NTS);

	if (!SQL_SUCCEEDED(retCode) && retCode != SQL_NO_DATA)
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szFinalBuffer);
		LOG_WRITE(LOG_ERROR, "%s", GetDiagRecord(hStmt).c_str());
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	CDbConnection::FreeStmt(hStmt);

	return true;
}

bool CDbConnection::ExecuteReader(CDbRowReader& reader, const char* szQueryFormat, ...)
{
	va_list lstVA;
	va_start(lstVA, szQueryFormat);

	char szFinalBuffer[1024] = { 0 };
	vsprintf(szFinalBuffer, szQueryFormat, lstVA);

	va_end(lstVA);

	SQLHANDLE hStmt = SQL_NULL_HSTMT;

	if (!this->AllocStmt(hStmt))
	{
		LOG_WRITE(LOG_ERROR, "%s - Failed to allocate stmt", __FUNCTION__);
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	SQLRETURN retCode;
	retCode = SQLExecDirectA(hStmt, (SQLCHAR*)szFinalBuffer, SQL_NTS);
	if (!SQL_SUCCEEDED(retCode) && retCode != SQL_NULL_DATA)
	{
		LOG_WRITE(LOG_ERROR, "%s - SQLExecDirect failed, query = %s", __FUNCTION__, szFinalBuffer);
		CDbConnection::FreeStmt(hStmt);
		return false;
	}

	reader = CDbRowReader(hStmt);
	return true;
}

std::string CDbConnection::GetDiagRecord(SQLHANDLE hStmt)
{
	SQLCHAR sqlState[6];
	SQLINTEGER nativeError;
	SQLCHAR messageText[256];
	SQLSMALLINT textLength;
	SQLGetDiagRecA(SQL_HANDLE_STMT, hStmt, 1, sqlState, &nativeError, messageText, 256, &textLength);
	return std::string((char*)(messageText));
}