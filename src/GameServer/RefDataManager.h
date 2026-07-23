#pragma once
#include "pch.h"
#include "SettingsDBSet.h"
#include "ShardDBSet.h"
#include "InstanceItem.h"
#include "STypeID.h"
#include "RefDataDef.h"
#include "MiscDBSet.h"
#include "RefObjCommon.h"
#include "FilterContentDBSet.h"

struct SUniqueMonsterInfo;

#define __UNIQUE_INFO_LST                               std::list<SUniqueMonsterInfo>
#define __UNIQUE_INFO_LST_IT                            __UNIQUE_INFO_LST::iterator

class CRefObj;
class CGObjPC;
class IGObj;

#define __REFDATA_ITEM_MAGICOPTION_LST					std::list<SItemMagParam>
#define __REFDATA_ITEM_MAGICOPTION_LST_IT				__REFDATA_ITEM_MAGICOPTION_LST::iterator



class CJmxRefDataManager;
#define g_pJmxRefDataMgr ((*CJmxRefDataManager**)0xD6AA14))

class CRefDataManager
{
private:
	static __UNIQUE_INFO_LST s_lstUniqueInfo;
	static __DBSET_REGION_ID_RECORD_LST s_lstFortressRegionIDs;
	static __DBSET_REGION_ID_RECORD_LST s_lstBattleArenaRegionIDs;
	static __DBSET_REGION_ID_RECORD_LST s_lstFlagWorldRegionIDs;
	static __DBSET_REGION_ID_RECORD_LST s_lstHideClothRegionIDs;
	static __DBSET_DISABLED_ITEM_DB_RECORD_LST s_lstDisabledItems;
	static __DBSET_AUTO_PVP_STATE_REGION_LST s_lstAutoPvpStateRegions;
	static __DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST s_lstRegionMobAttackRestrictions;
	static __DBSET_REGION_ATTACK_RESTRICTIONS_LST s_lstRegionAttackRestrictions;
	static __DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST s_lstRegionBlockSkills;
	static __DBSET_REFMAGICOPTION_DB_RECORD_LST s_lstRefMagicOption;
	static __DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST s_lstMagicOptionRandom;
	static __DBSET_BATTLE_FIELD_REGIONS_RECORD_LST s_lstBattleFieldRegions;
	static __DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST s_lstCustomRegionExpRate;
	static __DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST s_lstGlobalBlockSkills;
	static __DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST s_lstDisableNpcInteractionModes;
	static __DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST s_lstDisableNpcBuyByConds;
	static __DBSET_REGION_ID_RECORD_LST s_lstEventWorldRegionIDs;
	static __DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST s_lstTeleportLayerRedirDbRecords;
	static __DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST s_lstTeleportRegionLvlLayerRedirect;
	static __DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST s_lstTeleportRegionJobLayerRedirect;
	static __DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST s_lstBlockNpcInteractionByTime;
	static __DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST s_lstExtraItemDropOnDeath;
	static __DBSET_GLOBAL_CHAT_DEF_LST s_lstGlobalChatDef;
	static __DBSET_BASIC_CONFIG_RECORD_LST s_lstBasicConfigs;
	static __DBSET_RANDOM_ITEM_BOX_ITEMS s_lstRandomItemBoxItems;
	static __DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST s_lstRefFmnTidGroupMap;
	static __DBSET_CONSIGNMENT_CARAVAN_DROP_LST s_lstConsignmentCaravanDrops;
	static __DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST s_lstConsignmentCaravanDefs;

public:
	static bool LoadUniqueInfo();
	static bool LoadFortressRegionIDs();
	static bool LoadBattleArenaRegionIDs();
	static bool LoadFlagWorldRegionIDs();
	static bool LoadHideClothRegionIDs();
	static bool LoadDisabledItems();
	static bool LoadAutoPvpStateRegions();
	static bool LoadRegionMobAttackRestrictions();
	static bool LoadRegionAttackRestrictions();
	static bool LoadRegionBlockSkills();
	static bool LoadRefMagicOption();
	static bool LoadMagicOptionRandom();
	static bool LoadBattleFieldRegions();
	static bool LoadCustomRegionExpRate();
	static bool LoadGlobalBlockSkills();
	static bool LoadDisableNpcInteractionModes();
	static bool LoadDisableNpcBuyByConds();
	static bool LoadEventWorldRegionIDs();
	static bool LoadTeleportLayerRedirects();
	static bool LoadTeleportRegionLvlLayerRedirects();
	static bool LoadTeleportRegionJobLayerRedirects();
	static bool LoadBlockNpcInteractionByTime();
	static bool LoadExtraDropItemOnDeath();
	static bool LoadGlobalChatDef();
	static bool LoadBasicConfigs();
	static bool LoadRandomItemBoxItems();
	static bool LoadRefFmnTidGroupMap();
	static bool LoadConsignmentCaravanDrop();
	static bool LoadConsignmentCaravanDefs();

	static bool IsUniqueMonster(int dwObjID);
	static SUniqueMonsterInfo GetUniqueMonsterInfoByRefObjID(int dwObjID);
	static CRefObj* GetRefObjByID(int dwObjID);

	static bool IsInFortressRegion(CGObjPC* pPC);
	static bool IsInBattleArenaRegion(CGObjPC* pPC);
	static bool IsInFlagWorldRegion(CGObjPC* pPC);
	static bool IsInHideClothRegion(CGObjPC* pPC);
	static bool IsInBattleFieldRegion(CGObjPC* pPC);

	static bool IsItemDisabled(CGObjPC* pPC, IGObj* pItem);
	static bool IsSkillBlocked(WORD wRegionID, int nRefSkillID, bool bIsPlayerOnJob);
	
	static std::list<WORD> GetHideClothRegionIDsList();

	static bool GetAutoPvpStateRegions(__DBSET_AUTO_PVP_STATE_REGION_LST& result);
	static bool TryFindPvpStateRegionRecord(WORD wRegionID, SAutoPvpStateRegionDbRecord& result);

	
	static void GetRegionMobAttackRestrictionsByRegionID(WORD wRegionID, __DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST& result);
	static void GetRegionAttackRestrictionsByRegionID(WORD wRegionID, __DBSET_REGION_ATTACK_RESTRICTIONS_LST& result);

	static void GetRandomMagicOptsByTypeID(__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST& result, STypeID tid);
	static void GetRandomBlues(__REFDATA_ITEM_MAGICOPTION_LST& result, STypeID tid, int nCount);
	static bool TryGetRefItemMagicOptionByID(SRefMagicOptDbRecord& res, int nOptionID);
	static bool TryGetCustomExpRateInThisRegion(WORD wRegionID, SCustomExpRateRegionsDbRecord& result);

	static bool IsInteractionModeDisabled(IGObj* pNPC, int nInteractionID);

	static bool IsInEventWorldRegion(CGObjPC* pPC);

	static bool IsSpecialTradeGoodsNpcSelected(CGObjPC* pPC);
	static bool IsSpecialTradeGoodsNpc(IGObj* pObj);

	static bool IsTradeNpcBuyWithExtToolRestricted(CGObjPC* pPC, IGObj* pNPC);
	static bool IsTradeNpcBuyDailyLimitRestricted(CGObjPC* pPC);

	static bool TryFindTeleportLayerRedirectRecord(STeleportLayerRedirectDbRecord& result,
		WORD wTargetWorldID, WORD wTargetLayerID, WORD wTargetRegionID
	);

	static bool TryFindRegionLvlLayerRedirectRecord(STeleportRegionLvlLayerRedirectDbRecord& result,
		WORD wTargetRegionID, BYTE btPlayerLevel
	);

	static bool TryFindRegionJobLayerRedirectRecord(STeleportRegionJobLayerRedirectDbRecord& result,
		WORD wTargetRegionID, BYTE btPlayerJob
	);

	static bool IsExistRegionLvllayerRedirectRecord(WORD wTargetRegionID);

	static bool IsBlockNpcInteractionByTime(IGObj* pNPC);

	static void GetExtraDropItemsForMob(__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST& result, int nRefMobID);

	static DWORD GetGlobalChatColor(int nRefItemID);
	static bool IsGlobalChatMultiShard(int nRefItemID);

	static bool GetBasicConfigBool(const std::string& strName);
	static int GetBasicConfigInt(const std::string& strName);
	static float GetBasicConfigFloat(const std::string& strName);
	static std::string GetBasicConfigString(const std::string& strName);
	static bool GetRandomItemBoxItems(__DBSET_RANDOM_ITEM_BOX_ITEMS& result);

	static bool TryGetRefFmnTidGroupMap(SRefFmnTidGroupMap& result, STypeID tid);
	static bool TryGetRefFmnTidGroupMap(STypeID& tid, int nGroupID);



	static __DBSET_CONSIGNMENT_CARAVAN_DROP_LST GetConsignmentCaravanDrops(int nRefEventID);
	static __DBSET_CONSIGNMENT_CARAVAN_DROP_LST GetConsignmentCaravanDropsByMobHpPercent(int nRefEventID, int nHpPercent);
	static bool TryGetConsignmentCaravanEventDef(SConsignmentCaravanEventDefDbRecord& result, int nRefEventID);
	static CRefObjCommon* GetRefObjByCodename(const std::string& strCodename);
};