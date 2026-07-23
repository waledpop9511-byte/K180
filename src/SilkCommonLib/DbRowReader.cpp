#include "pch.h"
#include "DbRowReader.h"

CDbRowReader::CDbRowReader()
{
    m_hStmt = NULL;
    m_nColID = 1;
    m_bIsClosed = false;
}

CDbRowReader::CDbRowReader(SQLHANDLE hStmt)
{
    m_hStmt = hStmt;
    m_nColID = 1;
    m_bIsClosed = false;
}

CDbRowReader::~CDbRowReader()
{
}

void CDbRowReader::Close()
{
    if (!m_bIsClosed)
    {
        CDbConnection::FreeStmt(m_hStmt);
        m_bIsClosed = true;
    }
}

std::vector<unsigned char> CDbRowReader::ReadBinary(int nDataLen)
{
    std::vector<unsigned char> result;
    SQLLEN cb;

    if (nDataLen > 0)
    {
        result.resize(nDataLen);

        SQLRETURN ret = SQLGetData(m_hStmt, m_nColID++, SQL_C_BINARY, &result[0], nDataLen, &cb);

        if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
            throw std::runtime_error("Failed to read varbinary data.");
    }
    else
    {
        m_nColID++;
    }

    return result;
}

std::string CDbRowReader::ReadStringA(const int nMaxLen)
{
    char* pBuffer = new char[nMaxLen + 1];
    memset(pBuffer, 0x00, (nMaxLen + 1));

    SQLLEN cb;
    SQLGetData(m_hStmt, m_nColID++, SQL_C_CHAR, pBuffer, nMaxLen + 1, &cb);

    std::string result(pBuffer);
    delete[] pBuffer;
    return result;
}

std::wstring CDbRowReader::ReadStringW(const int nMaxLen)
{
    wchar_t* pBuffer = new wchar_t[nMaxLen + 1];
    memset(pBuffer, 0x00, (nMaxLen + 1) * sizeof(wchar_t));

    SQLLEN cb;
    SQLGetData(m_hStmt, m_nColID++, SQL_C_WCHAR, pBuffer, (nMaxLen + 1) * sizeof(wchar_t), &cb);

    std::wstring result(pBuffer);
    delete[] pBuffer;
    return result;
}

SQL_TIMESTAMP_STRUCT CDbRowReader::ReadDatetime()
{
    SQL_TIMESTAMP_STRUCT result;
    SQLLEN cb;

    SQLGetData(m_hStmt, m_nColID++, SQL_C_TYPE_TIMESTAMP, &result, 0, &cb);

    return result;
}

bool CDbRowReader::FetchNext()
{
    m_nColID = 1;

    SQLRETURN retCode;
    retCode = SQLFetch(m_hStmt);

    if (retCode == SQL_NO_DATA || retCode == SQL_NULL_DATA)
        return false;

    return SQL_SUCCEEDED(retCode);
}
