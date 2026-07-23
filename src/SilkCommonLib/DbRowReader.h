#pragma once
#include "pch.h"
#include "DbConnection.h"

class CDbRowReader
{
private:
    SQLHANDLE m_hStmt;
    int m_nColID;
    bool m_bIsClosed;

    template<typename T>
    static SQLSMALLINT GetColType()
    {

        if (sizeof(T) == sizeof(unsigned char)) return SQL_C_TINYINT;
        if (sizeof(T) == sizeof(short)) return SQL_C_SHORT;
        if (sizeof(T) == sizeof(unsigned short)) return SQL_C_USHORT;
        if (sizeof(T) == sizeof(int)) return SQL_C_LONG;
        if (sizeof(T) == sizeof(unsigned int)) return SQL_C_ULONG;
        if (sizeof(T) == sizeof(long)) return SQL_C_LONG;
        if (sizeof(T) == sizeof(unsigned long)) return SQL_C_ULONG;
        if (sizeof(T) == sizeof(long long)) return SQL_C_SBIGINT;
        if (sizeof(T) == sizeof(unsigned long long)) return SQL_C_UBIGINT;
        if (sizeof(T) == sizeof(float)) return SQL_C_FLOAT;
        if (sizeof(T) == sizeof(double)) return SQL_C_DOUBLE;
        // bool
        if (sizeof(T) == sizeof(bool)) return SQL_C_BIT;

        return SQL_C_CHAR; // fallback
    }

public:

    CDbRowReader();
    CDbRowReader(SQLHANDLE hStmt);
    ~CDbRowReader();
    void Close();

    std::vector<unsigned char> ReadBinary(int nDataLen);
    std::string ReadStringA(const int nMaxLen);
    std::wstring ReadStringW(const int nMaxLen);
    SQL_TIMESTAMP_STRUCT ReadDatetime();

    bool FetchNext();

    template<typename T>
    T Read()
    {
        T result;
        SQLLEN cb;

        SQLSMALLINT nColType = GetColType<T>();
        SQLGetData(m_hStmt, m_nColID++, nColType, &result, 0, &cb);

        if (cb == SQL_NULL_DATA)
        {
            // <type_traits> 
            result = (T)0;
        }

        return result;
    }
};
