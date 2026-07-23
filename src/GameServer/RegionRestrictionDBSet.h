#pragma once
#include "pch.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CDbConnection;

struct SHideNameRegionDbRecord
{
	int nID;
	WORD wRegionID;
};

struct SHideClothRegionDbRecord
{
	int nID;
	WORD wRegionID;
};


#define __DBSET_HIDE_NAME_REGION_DB_RECORD_LST			std::list<SHideNameRegionDbRecord>
#define __DBSET_HIDE_NAME_REGION_DB_RECORD_LST_IT		__DBSET_HIDE_NAME_REGION_DB_RECORD_LST::iterator

#define __DBSET_HIDE_CLOTH_REGION_DB_RECORD_LST			std::list<SHideClothRegionDbRecord>
#define __DBSET_HIDE_CLOTH_REGION_DB_RECORD_LST_IT		__DBSET_HIDE_CLOTH_REGION_DB_RECORD_LST::iterator

class CRegionRestrictionDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;
public:
	CRegionRestrictionDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CRegionRestrictionDBSet();

	bool GetHideNameRegionRecords(__DBSET_HIDE_NAME_REGION_DB_RECORD_LST& result);
};