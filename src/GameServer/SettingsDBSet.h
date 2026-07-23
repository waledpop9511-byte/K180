#pragma once
#include "pch.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CDbConnection;

struct SCustomNpcInteractionDbRecord
{
	int nID;
	char szCodeName128[128];
	int nInteractionID;
};

struct SRegionIDDbRecord
{
	int nID;
	WORD wRegionID;
};

struct SDisabledItemDbRecord
{
	int nID;
	char szItemCodeName128[128];
	bool bDisableOnFort;
	bool bDisableOnJob;
	bool bDisableOnBA;
	bool bDisableOnCTF;
	bool bDisableOutsideTown;
	bool bDisableOnEventWorld;
	BYTE btMinLevelReq;
	BYTE btMaxLevelReq;
	BYTE btReqEmptyInvSlot;
	bool bReqChRace;
	bool bReqEuRace;
};

struct SAutoPvpStateRegionDbRecord
{
	int nID;
	WORD wRegionID;
	BYTE btPvpMode; //0xFF - random (255)
};

struct SRegionMobAttackRestrictionsDbRecord
{
	int nID;
	WORD wRegionID;
	char szCodeName128[128];
	bool bOnlyOnJob;
	bool bOnlyStrChar;
	bool bOnlyIntChar;
};

struct SRegionAttackRestrictionsDbRecord
{
	int nID;
	WORD wRegionID;
	bool bCanAttackOtherPcOffJob;
	bool bCanAttackOtherPcOnJob;
	bool bCanAttackMob;
};


struct SRegionBlockSkillDbRecord
{
public:
	int nID;
	WORD wRegionID;
	int nRefSkillID;

	bool bBlockIfJobOff;
	bool bBlockIfJobOn;
};

struct SGlobalBlockSkillDbRecord
{
public:
	int nID;
	int nRefSkillID;
	
	bool bBlockIfJobOff;
	bool bBlockIfJobOn;
};

struct SMagicOptRandomDbRecord
{
public:
	int nID;
	BYTE btTypeID1;
	BYTE btTypeID2;
	BYTE btTypeID3;
	BYTE btTypeID4;
	int nOptID;
	int nMinValue;
	int nMaxValue;
};

struct SCustomExpRateRegionsDbRecord
{
public:
	int nID;
	WORD wRegionID;
	float fExpRate;
	float fSpRate;
	float fGoldRate;
	float fDropRate;
};

struct SDisableNpcInteractionMode
{
public:
	int nID;
	char szCodeName128[128];
	int nInteractionID;
};

struct SDisableNpcBuyByCond
{
public:
	int nID;
	char szCodeName128[128];
	bool bIfIsUsingExtTool;
};

struct STeleportLayerRedirectDbRecord
{
public:
	int nID;
	WORD wTargetWorldID;
	WORD wTargetLayerID;
	WORD wTargetRegionID;
	WORD wNewLayerID;
};

struct STeleportRegionLvlLayerRedirectDbRecord
{
public:
	int nID;
	WORD wRegionID;
	BYTE btLevelMin;
	BYTE btLevelMax;
	WORD wRedirLayerID;
};

struct STeleportRegionJobLayerRedirectDbRecord
{
public:
	int nID;
	WORD wRegionID;
	BYTE btJobType;
	WORD wRedirLayerID;
	WORD wRedirRegionID;
	float fRedirPosX;
	float fRedirPosY;
	float fRedirPosZ;
};

struct SBlockNpcInteractionByTimeDbRecord
{
public:
	int nID;
	char szCodeName[128];
	int nStartHour;
	int nStartMinute;
	int nEndHour;
	int nEndMinute;
};

struct SExtraItemDropOnDeathDbRecord
{
public:
	int nID;
	int nRefMobID;
	char szItemCodeName[128];
	int nCount;
};

struct SGlobalChatDefDbRecord
{
public:
	int nID;
	int nRefItemID;
	DWORD dwColor;
	bool bIsMultiShard;
};

struct SBasicConfigDbRecord
{
	int nID;
	char szName[64];
	bool bBool;
	int nInt;
	float fFloat;
	char szString[128];
};


#define __DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST			std::list<SCustomNpcInteractionDbRecord>
#define __DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST_IT			__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST::iterator

#define __DBSET_REGION_ID_RECORD_LST							std::list<SRegionIDDbRecord>
#define __DBSET_REGION_ID_RECORD_LST_IT							__DBSET_REGION_ID_RECORD_LST::iterator

#define __DBSET_DISABLED_ITEM_DB_RECORD_LST						std::list<SDisabledItemDbRecord>
#define __DBSET_DISABLED_ITEM_DB_RECORD_LST_IT					__DBSET_DISABLED_ITEM_DB_RECORD_LST::iterator


#define __DBSET_AUTO_PVP_STATE_REGION_LST						std::list<SAutoPvpStateRegionDbRecord>
#define __DBSET_AUTO_PVP_STATE_REGION_LST_IT					__DBSET_AUTO_PVP_STATE_REGION_LST::iterator

//Should override other restrictions.
#define __DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST				std::list<SRegionMobAttackRestrictionsDbRecord>
#define __DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST_IT			__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST::iterator

#define __DBSET_REGION_ATTACK_RESTRICTIONS_LST					std::list<SRegionAttackRestrictionsDbRecord>
#define __DBSET_REGION_ATTACK_RESTRICTIONS_LST_IT				__DBSET_REGION_ATTACK_RESTRICTIONS_LST::iterator

#define __DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST				std::list<SRegionBlockSkillDbRecord>
#define __DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST_IT				__DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST::iterator

#define __DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST				std::list<SMagicOptRandomDbRecord>
#define __DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST_IT			__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST::iterator

#define __DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST			std::list<SCustomExpRateRegionsDbRecord>
#define __DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST_IT			__DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST::iterator

#define __DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST				std::list<SGlobalBlockSkillDbRecord>
#define __DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST_IT				__DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST::iterator

#define __DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST		std::list<SDisableNpcInteractionMode>
#define __DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST_IT	__DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST::iterator

#define __DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST			std::list<SDisableNpcBuyByCond>
#define __DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST_IT		__DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST::iterator

#define __DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST			std::list<STeleportLayerRedirectDbRecord>
#define __DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST_IT		__DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST::iterator

#define __DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST				std::list<STeleportRegionLvlLayerRedirectDbRecord>
#define __DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST_IT			__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST::iterator

#define __DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST				std::list<STeleportRegionJobLayerRedirectDbRecord>
#define __DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST_IT			__DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST::iterator

#define __DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST				std::list<SBlockNpcInteractionByTimeDbRecord>
#define __DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST_IT			__DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST::iterator

#define __DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST					std::list<SExtraItemDropOnDeathDbRecord>
#define __DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST_IT				__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST::iterator

#define __DBSET_GLOBAL_CHAT_DEF_LST		std::list<SGlobalChatDefDbRecord>
#define __DBSET_GLOBAL_CHAT_DEF_LST_IT	__DBSET_GLOBAL_CHAT_DEF_LST::iterator

#define __DBSET_BASIC_CONFIG_RECORD_LST							std::list<SBasicConfigDbRecord>
#define __DBSET_BASIC_CONFIG_RECORD_LST_IT						__DBSET_BASIC_CONFIG_RECORD_LST::iterator

class CSettingsDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;
public:
	CSettingsDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CSettingsDBSet();

	bool GetCustomNpcInteractionRecords(__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST& result);
	bool GetFortressRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result);
	bool GetBattleArenaRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result);
	bool GetFlagWorldRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result);
	bool GetHideClothRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result);
	bool GetEventWorldRegionIDRecords(__DBSET_REGION_ID_RECORD_LST& result);

	bool GetDisabledItemRecords(__DBSET_DISABLED_ITEM_DB_RECORD_LST& result);
	bool GetCustomRegionExpRateDbRecords(__DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST& result);

	bool GetAutoPvpStateRegionRecords(__DBSET_AUTO_PVP_STATE_REGION_LST& result);
	bool GetRegionMobAttackRestrictionsRecords(__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST& result);
	bool GetRegionAttackRestrictionRecords(__DBSET_REGION_ATTACK_RESTRICTIONS_LST& result);
	bool GetRegionBlockSkillRecords(__DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST& result);
	
	bool GetMagicOptionRandomRecords(__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST& result);

	bool GetGlobalBlockSkillDbRecords(__DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST& result);

	bool GetDisableNpcInteractionModeDbRecords(__DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST& result);
	bool GetDisableNpcBuyByCondDbRecords(__DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST& result);
	bool GetTeleportLayerRedirectDbRecords(__DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST& result);
	bool GetTeleportRegionLvlLayerRedirectRecords(__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST& result);
	bool GetTeleportRegionJobLayerRedirectRecords(__DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST& result);

	bool GetBlockNpcByTimeRecords(__DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST& result);

	bool GetExtraItemDropOnDeathRecords(__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST& result);
	bool GetGlobalChatDefRecords(__DBSET_GLOBAL_CHAT_DEF_LST& result);

	bool GetBasicConfigRecords(__DBSET_BASIC_CONFIG_RECORD_LST& result);
};