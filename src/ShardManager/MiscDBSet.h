#pragma once
#include "pch.h"

class CDbConnection;
class CAutoCriticalSection;

struct SDataStructure
{
	int nID;
	int nCharID;
	char szSomeString[128];
};

#define __DBSET_MISC_SDATASTRUCT_LST		std::list<SDataStructure>
#define __DBSET_MISC_SDATASTRUCT_LST_IT		__DBSET_MISC_SDATASTRUCT_LST::iterator

class CMiscDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;

public:
	CMiscDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CMiscDBSet();

	bool TryExecNonQuery(const char* szQuery);

	bool CallStoredProcedure(int nParam1, char* szParam2);
	bool LoadDataStructures(__DBSET_MISC_SDATASTRUCT_LST& res);

	bool CallUniqueEnteredSP(int nRefObjID);
	bool CallUniqueKilledSP(int nRefObjID, const char* szKillerName);

};