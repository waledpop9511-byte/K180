#pragma once
#include "pch.h"

#include "../SilkAddonLib/DbTriggerActionsDef.h"
#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

#define __DBSET_INSTANT_DMG_DB_RECORD_LST						std::list<SInstantDmgDbRecord>
#define __DBSET_INSTANT_DMG_DB_RECORD_LST_IT					__DBSET_INSTANT_DMG_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_DB_RECORD_LST						std::list<SInstantItemDbRecord>
#define __DBSET_INSTANT_ITEM_DB_RECORD_LST_IT					__DBSET_INSTANT_ITEM_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_GOLD_DB_RECORD_LST						std::list<SInstantGoldDbRecord>
#define __DBSET_INSTANT_GOLD_DB_RECORD_LST_IT					__DBSET_INSTANT_GOLD_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_TELEPORT_DB_RECORD_LST					std::list<SInstantTeleportDbRecord>
#define __DBSET_INSTANT_TELEPORT_DB_RECORD_LST_IT				__DBSET_INSTANT_TELEPORT_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST				std::list<SInstantSkillPointDbRecord>
#define __DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST_IT			__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST				std::list<SInstantExperienceDbRecord>
#define __DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST_IT				__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST				std::list<SInstantCharReloadDbRecord>
#define __DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST_IT			__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_PVP_STATE_DB_RECORD_LST					std::list<SInstantPvpStateDbRecord>
#define __DBSET_INSTANT_PVP_STATE_DB_RECORD_LST_IT				__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_STAT_POINT_DB_RECORD_LST				std::list<SInstantStatPointDbRecord>
#define __DBSET_INSTANT_STAT_POINT_DB_RECORD_LST_IT				__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST				std::list<SInstantHwanLevelDbRecord>
#define __DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST_IT				__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST		std::list<SInstantMobSpawnNearPlayerDbRecord>
#define __DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST_IT	__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST			std::list<SInstantMobSpawnAtPosDbRecord>
#define __DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST_IT		__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_BUFFS_DB_RECORD_LST						std::list<SInstantBuffsDbRecord>
#define __DBSET_INSTANT_BUFFS_DB_RECORD_LST_IT					__DBSET_INSTANT_BUFFS_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_ZERK_DB_RECORD_LST						std::list<SInstantZerkDbRecord>
#define __DBSET_INSTANT_ZERK_DB_RECORD_LST_IT					__DBSET_INSTANT_ZERK_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_SILK_DB_RECORD_LST						std::list<SInstantSilkDbRecord>
#define __DBSET_INSTANT_SILK_DB_RECORD_LST_IT					__DBSET_INSTANT_SILK_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST				std::list<SInstantItemMutationDbRecord>
#define __DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST_IT			__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST				std::list<SInstantTeleportToTownDbRecord>
#define __DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST_IT			__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST::iterator

#define __DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST			std::list<SInstantTeleportAllToTownDbRecord>
#define __DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST_IT		__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST::iterator

#define __DBSET_INSTANT_DELETE_ITEM_RECORD_LST					std::list<SInstantDeleteItemDbRecord>
#define __DBSET_INSTANT_DELETE_ITEM_RECORD_LST_IT				__DBSET_INSTANT_DELETE_ITEM_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_PLUS_RECORD_LST					std::list<SInstantItemPlusDeliveryDbRecord>
#define __DBSET_INSTANT_ITEM_PLUS_RECORD_LST_IT					__DBSET_INSTANT_ITEM_PLUS_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST			std::list<SInstantItemAddMagParamDbRecord>
#define __DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST_IT		__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST		std::list<SInstantItemAddRandomMagOptsDbRecord>
#define __DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST_IT	__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST::iterator

#define __DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST		std::list<SInstantItemRandomizeMagParamValuesDbRecord>
#define __DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST_IT	__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST::iterator

#define __DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST				std::list<SInstantGrantNameDbRecord>
#define __DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST_IT				__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_DISCONNECT_DB_RECORD_LST				std::list<SInstantDisconnectDbRecord>
#define __DBSET_INSTANT_DISCONNECT_DB_RECORD_LST_IT				__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST			std::list<SInstantStatPointResetDbRecord>
#define __DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST_IT		__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_CLOTH_DB_RECORD_LST						std::list<SInstantClothDbRecord>
#define __DBSET_INSTANT_CLOTH_DB_RECORD_LST_IT					__DBSET_INSTANT_CLOTH_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST				std::list<SInstantCharIconDbRecord>
#define __DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST_IT				__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST::iterator

#define __DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST				std::list<SInstantInvExpandDbRecord>
#define __DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST_IT				__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST::iterator


class CDbTriggerActionDBSet
{
private:
	CDbConnection* m_pDbConnection;
	CAutoCriticalSection* m_pACS;
	bool DeleteRecordByDBID(int nID, const std::string& table);

public:
	CDbTriggerActionDBSet(CDbConnection* pConn, CAutoCriticalSection* pACS);
	~CDbTriggerActionDBSet();

	bool GetInstantDmgRecords(__DBSET_INSTANT_DMG_DB_RECORD_LST& result);
	bool GetInstantItemRecords(__DBSET_INSTANT_ITEM_DB_RECORD_LST& result);
	bool GetInstantGoldRecords(__DBSET_INSTANT_GOLD_DB_RECORD_LST& result);
	bool GetInstantTeleportRecords(__DBSET_INSTANT_TELEPORT_DB_RECORD_LST& result);
	bool GetInstantSkillPointRecords(__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST& result);
	bool GetInstantExperienceRecords(__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST& result);
	bool GetInstantCharReloadRecords(__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST& result);
	bool GetInstantPvpStateRecords(__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST& result);
	bool GetInstantStatPointRecords(__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST& result);
	bool GetInstantHwanLevelRecords(__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST& result);
	bool GetInstantMobSpawnNearPlayerRecords(__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST& result);
	bool GetInstantMobSpawnAtPosRecords(__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST& result);
	bool GetInstantBuffsRecords(__DBSET_INSTANT_BUFFS_DB_RECORD_LST& result);
	bool GetInstantZerkRecords(__DBSET_INSTANT_ZERK_DB_RECORD_LST& result);
	bool GetInstantSilkRecords(__DBSET_INSTANT_SILK_DB_RECORD_LST& result);
	bool GetInstantItemMutationRecords(__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST& result);
	bool GetInstantTeleportToTownRecords(__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST& result);
	bool GetInstantTeleportAllToTownRecords(__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST& result);
	bool GetInstantDeleteItemRecords(__DBSET_INSTANT_DELETE_ITEM_RECORD_LST& result);
	bool GetInstantItemPlusRecords(__DBSET_INSTANT_ITEM_PLUS_RECORD_LST& result);
	bool GetInstantItemAddMagParamRecords(__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST& result);
	bool GetInstantItemAddRandMagOptsRecords(__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST& result);
	bool GetInstantItemRandMagOptValuesRecords(__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST& result);
	bool GetInstantGrantNameRecords(__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST& result);
	bool GetInstantDisconnectRecords(__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST& result);
	bool GetInstantStatPointResetRecords(__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST& result);
	bool GetInstantClothDbRecords(__DBSET_INSTANT_CLOTH_DB_RECORD_LST& result);
	bool GetInstantCharIconsDbRecords(__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST& result);
	bool GetInstantInvExpandDbRecords(__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST& result);

	bool DeleteInstantDeliveryRecords(E_INSTANT_DELIVERY_RECORD_TYPE::Enum type, int nID);

	static std::string GetTableNameByRecordType(E_INSTANT_DELIVERY_RECORD_TYPE::Enum type);
};