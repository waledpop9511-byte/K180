#pragma once
#include "pch.h"

class CDbConnection;
class CAutoCriticalSection;

struct SClientConfigRecord
{
public:
	int nCharID;
	BYTE btConfigType;
	BYTE btSlotSeq;
	BYTE btSlotType;
	int Data;
};

union USRefMagOptDbParam
{
	int nValue;
	struct
	{
		WORD wMaxValue;
		WORD wMinValue;
	};
};

struct SRefMagicOptDbRecord
{
public:
	int nMagicOptID;
	char szOptName128[128];
	//Unions, base type int
	USRefMagOptDbParam Param1;
	USRefMagOptDbParam Param2;
	USRefMagOptDbParam Param3;
	USRefMagOptDbParam Param4;
	
};


struct SRefFmnTidGroupMap
{
	int nGroupID;
	BYTE tid1;
	BYTE tid2;
	BYTE tid3;
	BYTE tid4;
};


#define __DBSET_SHARD_CLIENT_CONFIG_RECORD_LST			std::list<SClientConfigRecord>
#define __DBSET_SHARD_CLIENT_CONFIG_RECORD_LST_IT		__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST::iterator

#define __DBSET_REFMAGICOPTION_DB_RECORD_LST			std::list<SRefMagicOptDbRecord>
#define __DBSET_REFMAGICOPTION_DB_RECORD_LST_IT			__DBSET_REFMAGICOPTION_DB_RECORD_LST::iterator

#define __DBSET_BATTLE_FIELD_REGIONS_RECORD_LST			std::list<WORD>
#define __DBSET_BATTLE_FIELD_REGIONS_RECORD_LST_IT		__DBSET_BATTLE_FIELD_REGIONS_RECORD_LST::iterator

#define __DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST		std::list<SRefFmnTidGroupMap>
#define __DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST_IT		__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST::iterator

class CShardDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;

public:
	CShardDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CShardDBSet();


	bool TryGetClientConfigRecords(__DBSET_SHARD_CLIENT_CONFIG_RECORD_LST& result, int nCharID);
	bool TryExecNonQuery(char* szQuery);
	bool GetRefMagicOptionRecords(__DBSET_REFMAGICOPTION_DB_RECORD_LST& result);
	bool GetBattleFieldRegions(__DBSET_BATTLE_FIELD_REGIONS_RECORD_LST& result);
	bool GetRefFmnTidGroupMap(__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST& result);
};