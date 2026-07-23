#include "pch.h"
#include "RefDataManager.h"
#include "DbMgr.h"
#include "IGObj.h"
#include "GObjPC.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include <algorithm>

#define GET_REF_OBJ_BY_OBJ_ID_FUNC_OFFSET					0x004260B0
#define REF_OBJ_MGR_FIRST_REF_OFFSET						0x00D16C80			


__UNIQUE_INFO_LST CRefDataManager::s_lstUniqueInfo;
__DBSET_REGION_ID_RECORD_LST CRefDataManager::s_lstFortressRegionIDs;
__DBSET_DISABLED_ITEM_DB_RECORD_LST CRefDataManager::s_lstDisabledItems;
__DBSET_REGION_ID_RECORD_LST CRefDataManager::s_lstBattleArenaRegionIDs;
__DBSET_REGION_ID_RECORD_LST CRefDataManager::s_lstFlagWorldRegionIDs;
__DBSET_REGION_ID_RECORD_LST CRefDataManager::s_lstHideClothRegionIDs;
__DBSET_AUTO_PVP_STATE_REGION_LST CRefDataManager::s_lstAutoPvpStateRegions;
__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST CRefDataManager::s_lstRegionMobAttackRestrictions;
__DBSET_REGION_ATTACK_RESTRICTIONS_LST CRefDataManager::s_lstRegionAttackRestrictions;
__DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST CRefDataManager::s_lstRegionBlockSkills;
__DBSET_REFMAGICOPTION_DB_RECORD_LST CRefDataManager::s_lstRefMagicOption;
__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST CRefDataManager::s_lstMagicOptionRandom;
__DBSET_BATTLE_FIELD_REGIONS_RECORD_LST CRefDataManager::s_lstBattleFieldRegions;
__DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST CRefDataManager::s_lstCustomRegionExpRate;
__DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST CRefDataManager::s_lstGlobalBlockSkills;
__DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST CRefDataManager::s_lstDisableNpcInteractionModes;
__DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST CRefDataManager::s_lstDisableNpcBuyByConds;
__DBSET_REGION_ID_RECORD_LST CRefDataManager::s_lstEventWorldRegionIDs;
__DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST CRefDataManager::s_lstTeleportLayerRedirDbRecords;
__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST CRefDataManager::s_lstTeleportRegionLvlLayerRedirect;
__DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST CRefDataManager::s_lstTeleportRegionJobLayerRedirect;
__DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST CRefDataManager::s_lstBlockNpcInteractionByTime;
__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST CRefDataManager::s_lstExtraItemDropOnDeath;
__DBSET_GLOBAL_CHAT_DEF_LST CRefDataManager::s_lstGlobalChatDef;
__DBSET_BASIC_CONFIG_RECORD_LST CRefDataManager::s_lstBasicConfigs;
__DBSET_RANDOM_ITEM_BOX_ITEMS CRefDataManager::s_lstRandomItemBoxItems;
__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST CRefDataManager::s_lstRefFmnTidGroupMap;
__DBSET_CONSIGNMENT_CARAVAN_DROP_LST CRefDataManager::s_lstConsignmentCaravanDrops;
__DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST CRefDataManager::s_lstConsignmentCaravanDefs;

bool CRefDataManager::LoadUniqueInfo()
{
	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	bool loaded = pDbSet->GetUniqueMonsterInfos(s_lstUniqueInfo);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstUniqueInfo.size());
	return loaded;
}

bool CRefDataManager::LoadFortressRegionIDs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetFortressRegionIDRecords(s_lstFortressRegionIDs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstFortressRegionIDs.size());
	return loaded;
}

bool CRefDataManager::LoadBattleArenaRegionIDs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetBattleArenaRegionIDRecords(s_lstBattleArenaRegionIDs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstBattleArenaRegionIDs.size());
	return loaded;
}

bool CRefDataManager::LoadFlagWorldRegionIDs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetFlagWorldRegionIDRecords(s_lstFlagWorldRegionIDs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstFlagWorldRegionIDs.size());
	return loaded;
}

bool CRefDataManager::LoadHideClothRegionIDs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetHideClothRegionIDRecords(s_lstHideClothRegionIDs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstHideClothRegionIDs.size());
	return loaded;
}

bool CRefDataManager::LoadDisabledItems()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetDisabledItemRecords(s_lstDisabledItems);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstDisabledItems.size());
	return loaded;
}

bool CRefDataManager::LoadAutoPvpStateRegions()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetAutoPvpStateRegionRecords(s_lstAutoPvpStateRegions);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstAutoPvpStateRegions.size());
	return loaded;
}

bool CRefDataManager::LoadRegionMobAttackRestrictions()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetRegionMobAttackRestrictionsRecords(s_lstRegionMobAttackRestrictions);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstRegionMobAttackRestrictions.size());
	return loaded;
}

bool CRefDataManager::LoadRegionAttackRestrictions()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetRegionAttackRestrictionRecords(s_lstRegionAttackRestrictions);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstRegionAttackRestrictions.size());
	return loaded;
}

bool CRefDataManager::LoadRegionBlockSkills()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetRegionBlockSkillRecords(s_lstRegionBlockSkills);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstRegionBlockSkills.size());
	return loaded;
}


bool CRefDataManager::LoadRefMagicOption()
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	bool loaded = pDbSet->GetRefMagicOptionRecords(s_lstRefMagicOption);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstRefMagicOption.size());
	return loaded;
	/*
	__DBSET_REFMAGICOPTION_DB_RECORD_LST_IT it = s_lstRefMagicOption.begin();
	int nIndex = 0;
	while (it != s_lstRefMagicOption.end())
	{
		SRefMagicOptDbRecord record = *it;

		printf("[idx %d, %s] -> Param 1 [Min = %d, Max = %d], Param 2 [Min = %d, Max = %d], Param 3 [Min = %d, Max = %d], Param 4 [Min = %d, Max = %d]",
			nIndex,
			record.szOptName128,
			record.Param1.wMinValue, record.Param1.wMaxValue,
			record.Param2.wMinValue, record.Param2.wMaxValue,
			record.Param3.wMinValue, record.Param3.wMaxValue,
			record.Param4.wMinValue, record.Param4.wMaxValue);
		++nIndex;
		++it;
	}
	return loaded;
	*/
}

bool CRefDataManager::LoadCustomRegionExpRate()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetCustomRegionExpRateDbRecords(s_lstCustomRegionExpRate);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstCustomRegionExpRate.size());
	return loaded;
}

bool CRefDataManager::LoadMagicOptionRandom()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetMagicOptionRandomRecords(s_lstMagicOptionRandom);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstMagicOptionRandom.size());
	return loaded;
}


bool CRefDataManager::LoadGlobalBlockSkills()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetGlobalBlockSkillDbRecords(s_lstGlobalBlockSkills);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstGlobalBlockSkills.size());
	return loaded;
}

bool CRefDataManager::LoadDisableNpcInteractionModes()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetDisableNpcInteractionModeDbRecords(s_lstDisableNpcInteractionModes);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstDisableNpcInteractionModes.size());
	return loaded;
}

bool CRefDataManager::LoadDisableNpcBuyByConds()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetDisableNpcBuyByCondDbRecords(s_lstDisableNpcBuyByConds);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstDisableNpcBuyByConds.size());
	return loaded;
}


bool CRefDataManager::LoadEventWorldRegionIDs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetEventWorldRegionIDRecords(s_lstEventWorldRegionIDs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstEventWorldRegionIDs.size());
	return loaded;
}

bool CRefDataManager::LoadTeleportLayerRedirects()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetTeleportLayerRedirectDbRecords(s_lstTeleportLayerRedirDbRecords);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstTeleportLayerRedirDbRecords.size());
	return loaded;
}

bool CRefDataManager::LoadTeleportRegionLvlLayerRedirects()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetTeleportRegionLvlLayerRedirectRecords(s_lstTeleportRegionLvlLayerRedirect);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstTeleportRegionLvlLayerRedirect.size());
	return loaded;
}

bool CRefDataManager::LoadTeleportRegionJobLayerRedirects()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetTeleportRegionJobLayerRedirectRecords(s_lstTeleportRegionJobLayerRedirect);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstTeleportRegionJobLayerRedirect.size());
	return loaded;
}

bool CRefDataManager::LoadBlockNpcInteractionByTime()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetBlockNpcByTimeRecords(s_lstBlockNpcInteractionByTime);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstBlockNpcInteractionByTime.size());
	return loaded;
}

bool CRefDataManager::LoadExtraDropItemOnDeath()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetExtraItemDropOnDeathRecords(s_lstExtraItemDropOnDeath);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstExtraItemDropOnDeath.size());
	return loaded;
}

bool CRefDataManager::LoadGlobalChatDef()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool loaded = pDbSet->GetGlobalChatDefRecords(s_lstGlobalChatDef);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstGlobalChatDef.size());
	return loaded;
}

bool CRefDataManager::LoadBasicConfigs()
{
	CSettingsDBSet* pDbSet = CDbMgr::GetSettingsDbSet();
	bool bLoaded = pDbSet->GetBasicConfigRecords(s_lstBasicConfigs);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d record", __FUNCTION__, s_lstBasicConfigs.size());
	return bLoaded;
}

bool CRefDataManager::LoadRandomItemBoxItems()
{
	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();
	bool bLoaded = pDbSet->GetRandomItemBoxItems(s_lstRandomItemBoxItems);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d record", __FUNCTION__, s_lstRandomItemBoxItems.size());

	return bLoaded;
}

bool CRefDataManager::LoadRefFmnTidGroupMap()
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	bool bLoaded = pDbSet->GetRefFmnTidGroupMap(s_lstRefFmnTidGroupMap);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d record", __FUNCTION__, s_lstRefFmnTidGroupMap.size());

	return bLoaded;
}

bool CRefDataManager::LoadConsignmentCaravanDrop()
{
	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	bool bLoaded = pDbSet->GetConsignmentCaravanDropRecords(s_lstConsignmentCaravanDrops);
	LOG_WRITE(LOG_WARNING, "%s - loaded %d records", __FUNCTION__, s_lstConsignmentCaravanDrops.size());
	return bLoaded;
}

bool CRefDataManager::LoadConsignmentCaravanDefs()
{
	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	bool bLoaded = pDbSet->GetConsignmentCaravanEventDefRecords(s_lstConsignmentCaravanDefs);
	LOG_WRITE(LOG_WARNING, "%s - loaded %d records", __FUNCTION__, s_lstConsignmentCaravanDefs.size());
	return bLoaded;
}

bool CRefDataManager::IsUniqueMonster(int dwObjID)
{
	__UNIQUE_INFO_LST_IT cur = s_lstUniqueInfo.begin();
	__UNIQUE_INFO_LST_IT end = s_lstUniqueInfo.end();

	while (cur != end)
	{
		SUniqueMonsterInfo record = *cur;

		if (record.RefObjID == dwObjID)
			return true;

		++cur;
	}
	return false;
}

SUniqueMonsterInfo CRefDataManager::GetUniqueMonsterInfoByRefObjID(int dwObjID)
{
	__UNIQUE_INFO_LST_IT cur = s_lstUniqueInfo.begin();
	__UNIQUE_INFO_LST_IT end = s_lstUniqueInfo.end();

	while (cur != end)
	{
		SUniqueMonsterInfo record = *cur;

		if (record.RefObjID == dwObjID)
			return record;

		++cur;
	}
}

//0x00D6AA14 - set of objects, that one is for npcs 
//(first one = 0x00D16C80), we use it for mobs. there are more...
CRefObj* CRefDataManager::GetRefObjByID(int dwObjID)
{
	CRefDataManager* pRef = reinterpret_cast<CRefDataManager*>(REF_OBJ_MGR_FIRST_REF_OFFSET);

	CRefObj* pResult = NULL;
	DWORD dwCallAddr = GET_REF_OBJ_BY_OBJ_ID_FUNC_OFFSET;

	__asm push dwObjID;
	__asm mov edi, REF_OBJ_MGR_FIRST_REF_OFFSET;
	__asm call dwCallAddr;
	__asm mov pResult, eax;

	return pResult;
}

bool CRefDataManager::IsInFortressRegion(CGObjPC* pPC)
{
	bool res = false;

	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstFortressRegionIDs.begin();
	__DBSET_REGION_ID_RECORD_LST_IT itEnd = s_lstFortressRegionIDs.end();

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	for (; itCur != itEnd; itCur++)
	{
		SRegionIDDbRecord record = (SRegionIDDbRecord)(*itCur);
		if (posInfo.wRegionID == record.wRegionID)
		{
			res = true;
			break;
		}
	}

	return res;
}

bool CRefDataManager::IsInBattleArenaRegion(CGObjPC* pPC)
{
	bool res = false;

	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstBattleArenaRegionIDs.begin();
	__DBSET_REGION_ID_RECORD_LST_IT itEnd = s_lstBattleArenaRegionIDs.end();

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	for (; itCur != itEnd; itCur++)
	{
		SRegionIDDbRecord record = (SRegionIDDbRecord)(*itCur);
		if (posInfo.wRegionID == record.wRegionID)
		{
			res = true;
			break;
		}
	}

	return res;
}

bool CRefDataManager::IsInFlagWorldRegion(CGObjPC* pPC)
{
	bool res = false;

	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstFlagWorldRegionIDs.begin();
	__DBSET_REGION_ID_RECORD_LST_IT itEnd = s_lstFlagWorldRegionIDs.end();

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	for (; itCur != itEnd; itCur++)
	{
		SRegionIDDbRecord record = (SRegionIDDbRecord)(*itCur);
		if (posInfo.wRegionID == record.wRegionID)
		{
			res = true;
			break;
		}
	}

	return res;
}

bool CRefDataManager::IsInBattleFieldRegion(CGObjPC* pPC)
{
	bool res = false;


	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	__DBSET_BATTLE_FIELD_REGIONS_RECORD_LST_IT itCur = s_lstBattleFieldRegions.begin();
	while (itCur != s_lstBattleFieldRegions.end())
	{
		WORD wRegionID = *itCur;
		if (posInfo.wRegionID == wRegionID)
		{
			res = true;
			break;
		}
		++itCur;
	}

	return res;
}

bool CRefDataManager::IsInEventWorldRegion(CGObjPC* pPC)
{
	bool res = false;

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstEventWorldRegionIDs.begin();
	while (itCur != s_lstEventWorldRegionIDs.end())
	{
		WORD wRegionID = itCur->wRegionID;
		if (posInfo.wRegionID == wRegionID)
		{
			res = true;
			break;
		}
		++itCur;
	}

	return res;
}

bool CRefDataManager::IsSkillBlocked(WORD wRegionID, int nRefSkillID, bool bIsPlayerOnJob)
{
	bool res = false;
	__DBSET_REGION_BLOCK_SKILL_DB_RECORD_LST_IT itRegionBlockSkill = s_lstRegionBlockSkills.begin();

	while (itRegionBlockSkill != s_lstRegionBlockSkills.end())
	{
		SRegionBlockSkillDbRecord record = *itRegionBlockSkill;

		if (record.wRegionID == wRegionID && record.nRefSkillID == nRefSkillID)
		{
			if (!bIsPlayerOnJob && record.bBlockIfJobOff)
			{
				res = true;
				break;
			}

			if (bIsPlayerOnJob && record.bBlockIfJobOn)
			{
				res = true;
				break;
			}
		}
		++itRegionBlockSkill;
	}

	//Blocking skill by region in effect, this overrides the global skill block
	//description table.
	if (res)
		return res;

	//Otherwise, check if the skill is blocked globally.
	__DBSET_GLOBAL_BLOCK_SKILL_DB_RECORD_LST_IT itGlobalBlockSkill = s_lstGlobalBlockSkills.begin();

	while (itGlobalBlockSkill != s_lstGlobalBlockSkills.end())
	{
		SGlobalBlockSkillDbRecord record = *itGlobalBlockSkill;

		if (record.nRefSkillID == nRefSkillID)
		{
			if (!bIsPlayerOnJob && record.bBlockIfJobOff)
			{
				res = true;
				break;
			}

			if (bIsPlayerOnJob && record.bBlockIfJobOn)
			{
				res = true;
				break;
			}
		}

		++itGlobalBlockSkill;
	}

	return res;
}

bool CRefDataManager::IsItemDisabled(CGObjPC* pPC, IGObj* pItem)
{
#define INV_START_SLOT 13

	bool res = false;

	__DBSET_DISABLED_ITEM_DB_RECORD_LST_IT itCur = s_lstDisabledItems.begin();
	__DBSET_DISABLED_ITEM_DB_RECORD_LST_IT itEnd = s_lstDisabledItems.end();

	for (; itCur != itEnd; itCur++)
	{
		SDisabledItemDbRecord record = (SDisabledItemDbRecord)(*itCur);

		const char* szCodeName = pItem->GetCodeName();

		if (strcmp(szCodeName, record.szItemCodeName128) == 0)
		{
			if (record.bDisableOnFort && CRefDataManager::IsInFortressRegion(pPC))
			{
				res = true;
				break;
			}

			if (record.bDisableOnBA && CRefDataManager::IsInBattleArenaRegion(pPC))
			{
				res = true;
				break;
			}

			if (record.bDisableOnCTF && CRefDataManager::IsInFlagWorldRegion(pPC))
			{
				res = true;
				break;
			}

			if (record.bDisableOutsideTown && CRefDataManager::IsInBattleFieldRegion(pPC))
			{
				res = true;
				break;
			}

			if (record.bDisableOnEventWorld && CRefDataManager::IsInEventWorldRegion(pPC))
			{
				res = true;
				break;
			}

			//EQUIPSLOT_EXTRA
			IGObj* pSuitItem = pPC->GetItemAtStorageSlot(8);
			bool bIsOnJob = false;

			if (pSuitItem != NULL)
			{
				std::string strCodeName(pSuitItem->GetCodeName());

				bool isTraderSuitEquiped = strCodeName.find("TRADE_TRADER") != std::string::npos;
				bool isHunterSuitEquiped = strCodeName.find("TRADE_HUNTER") != std::string::npos;
				bool isThiefSuitEquiped = strCodeName.find("TRADE_THIEF") != std::string::npos;
				bIsOnJob = (isTraderSuitEquiped || isHunterSuitEquiped || isThiefSuitEquiped);
			}

			if (record.bDisableOnJob && bIsOnJob)
			{
				res = true;
				break;
			}

			if (record.btMinLevelReq != 0 && pPC->GetLevel() < record.btMinLevelReq)
			{
				res = true;
				break;
			}

			if (record.btMaxLevelReq != 0 && pPC->GetLevel() > record.btMaxLevelReq)
			{
				res = true;
				break;
			}


			int nEmptySlotCount = pPC->CountEmptyInventory(INV_START_SLOT, -1);
			if (nEmptySlotCount != -1)
			{
				if (record.btReqEmptyInvSlot != 0 && nEmptySlotCount < record.btReqEmptyInvSlot)
				{
					res = true;
					break;
				}
			}


			bool bIsChina = pPC->GetRace() == 0;
			bool bIsEurope = pPC->GetRace() == 1;

			if (record.bReqChRace && !bIsChina)
			{
				res = true;
				break;
			}

			if (record.bReqEuRace && !bIsEurope)
			{
				res = true;
				break;
			}
		}
	}

	return res;
}

bool CRefDataManager::IsInHideClothRegion(CGObjPC* pPC)
{
	bool res = false;

	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstHideClothRegionIDs.begin();
	__DBSET_REGION_ID_RECORD_LST_IT itEnd = s_lstHideClothRegionIDs.end();

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	for (; itCur != itEnd; itCur++)
	{
		SRegionIDDbRecord record = (SRegionIDDbRecord)(*itCur);
		if (posInfo.wRegionID == record.wRegionID)
		{
			res = true;
			break;
		}
	}

	return res;
}

std::list<WORD> CRefDataManager::GetHideClothRegionIDsList()
{
	std::list<WORD> res;
	__DBSET_REGION_ID_RECORD_LST_IT itCur = s_lstHideClothRegionIDs.begin();
	__DBSET_REGION_ID_RECORD_LST_IT itEnd = s_lstHideClothRegionIDs.end();

	while (itCur != itEnd)
	{
		SRegionIDDbRecord record = *itCur;
		res.push_back(record.wRegionID);
		++itCur;
	}

	return res;
}

bool CRefDataManager::GetAutoPvpStateRegions(__DBSET_AUTO_PVP_STATE_REGION_LST& result)
{
	result = s_lstAutoPvpStateRegions;
	return true;
}

bool CRefDataManager::TryFindPvpStateRegionRecord(WORD wRegionID, SAutoPvpStateRegionDbRecord& result)
{
	bool found = false;
	__DBSET_AUTO_PVP_STATE_REGION_LST_IT itCur = s_lstAutoPvpStateRegions.begin();
	while (itCur != s_lstAutoPvpStateRegions.end())
	{
		SAutoPvpStateRegionDbRecord curRecord = *itCur;
		if (curRecord.wRegionID == wRegionID)
		{
			found = true;
			result = curRecord;
			break;
		}

		++itCur;
	}
	return found;
}

void CRefDataManager::GetRegionMobAttackRestrictionsByRegionID(WORD wRegionID, __DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST& result)
{
	__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST_IT itCur = s_lstRegionMobAttackRestrictions.begin();
	while (itCur != s_lstRegionMobAttackRestrictions.end())
	{
		SRegionMobAttackRestrictionsDbRecord record = *itCur;
		if (record.wRegionID == wRegionID)
			result.push_back(record);

		++itCur;
	}
}

void CRefDataManager::GetRegionAttackRestrictionsByRegionID(WORD wRegionID, __DBSET_REGION_ATTACK_RESTRICTIONS_LST& result)
{
	__DBSET_REGION_ATTACK_RESTRICTIONS_LST_IT itCur = s_lstRegionAttackRestrictions.begin();
	while (itCur != s_lstRegionAttackRestrictions.end())
	{
		SRegionAttackRestrictionsDbRecord record = *itCur;

		if (record.wRegionID == wRegionID)
			result.push_back(record);

		++itCur;
	}
}

bool RandMagParamExists(__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST& lst, int nOptID)
{
	bool res = false;

	__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST_IT it = lst.begin();

	while (it != lst.end())
	{
		SMagicOptRandomDbRecord record = *it;

		if (record.nOptID == nOptID)
		{
			res = true;
			break;
		}
		++it;
	}

	return res;
}


void CRefDataManager::GetRandomMagicOptsByTypeID(__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST& result, STypeID tid)
{
	__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST_IT it = s_lstMagicOptionRandom.begin();
	while (it != s_lstMagicOptionRandom.end())
	{
		SMagicOptRandomDbRecord record = *it;
		if (record.btTypeID1 == tid.GetFirstGroup() &&
			record.btTypeID2 == tid.GetSecondGroup() &&
			record.btTypeID3 == tid.GetThirdGroup() &&
			record.btTypeID4 == tid.GetFourthGroup())
		{
			result.push_back(record);
		}
		++it;
	}
}
void CRefDataManager::GetRandomBlues(__REFDATA_ITEM_MAGICOPTION_LST& result, STypeID tid, int nCount)
{
	//options to apply
	__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST lstRandomOptions;

	//all options
	__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST lstRandomOptionsForThisTID;

	CRefDataManager::GetRandomMagicOptsByTypeID(lstRandomOptionsForThisTID, tid);

	int nIndex = 0;
	const int nMaxAttempts = 100;
	int nTotalLoopIters = 0;

	while (nIndex != nCount)
	{
		if (++nTotalLoopIters >= nMaxAttempts)
		{
			LOG_WRITE(LOG_FATAL, "%s - Breaking loop because of max attempts to prevent overlap. Check blue count you want to assign and db data.", __FUNCTION__);
			break;
		}

		if (lstRandomOptionsForThisTID.size() > 0)
		{
			__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST_IT itRndOpt = lstRandomOptionsForThisTID.begin();
			std::advance(itRndOpt, rand() % lstRandomOptionsForThisTID.size());

			//Do not allow duplicates. TODO: Check if this finding stuff properly
			if (!RandMagParamExists(lstRandomOptions, (*itRndOpt).nOptID))
			{
				SMagicOptRandomDbRecord rndRecord = *itRndOpt;
				lstRandomOptions.push_back(*itRndOpt);
				++nIndex;
			}
		}
	}

	__DBSET_MAGIC_OPTION_RANDOM_DB_RECORD_LST_IT itCurRndMagOpt = lstRandomOptions.begin();


	while (itCurRndMagOpt != lstRandomOptions.end())
	{
		SMagicOptRandomDbRecord rndOpt = *itCurRndMagOpt;

		//Now randomize :)
		SItemMagParam record;
		record.nParamType = rndOpt.nOptID;
		//record.nParamValue = (rand() % rndOpt.nMaxValue) + rndOpt.nMinValue;
		record.nParamValue = rand() % (rndOpt.nMaxValue - rndOpt.nMinValue + 1) + rndOpt.nMinValue;
		result.push_back(record);
		++itCurRndMagOpt;
	}
}

bool CRefDataManager::TryGetRefItemMagicOptionByID(SRefMagicOptDbRecord& res, int nOptionID)
{
	bool success = false;
	__DBSET_REFMAGICOPTION_DB_RECORD_LST_IT it = s_lstRefMagicOption.begin();

	while (it != s_lstRefMagicOption.end())
	{
		SRefMagicOptDbRecord record = *it;
		if (record.nMagicOptID == nOptionID)
		{
			res = record;
			success = true;
			break;
		}
		++it;
	}

	return success;
}

bool CRefDataManager::LoadBattleFieldRegions()
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	bool loaded = pDbSet->GetBattleFieldRegions(s_lstBattleFieldRegions);
	LOG_WRITE(LOG_NORMAL, "%s - loaded %d records", __FUNCTION__, s_lstBattleFieldRegions.size());
	return loaded;
}

bool CRefDataManager::TryGetCustomExpRateInThisRegion(WORD wRegionID, SCustomExpRateRegionsDbRecord& result)
{
	bool bRes = false;
	
	__DBSET_CUSTOM_REGION_EXP_RATE_DB_RECORD_LST_IT it = s_lstCustomRegionExpRate.begin();

	while (it != s_lstCustomRegionExpRate.end())
	{
		SCustomExpRateRegionsDbRecord cur = *it;
		if (cur.wRegionID == wRegionID)
		{
			result = cur;
			bRes = true;
			break;
		}
		++it;
	}

	return bRes;
}

bool CRefDataManager::IsInteractionModeDisabled(IGObj* pNPC, int nInteractionID)
{
	bool bRes = false;
	const char* szNpcCodename = pNPC->GetCodeName();

	__DBSET_DISABLE_NPC_INTERACTION_MODE_DB_RECORD_LST_IT it = s_lstDisableNpcInteractionModes.begin();

	while (it != s_lstDisableNpcInteractionModes.end())
	{
		SDisableNpcInteractionMode cur = *it;

		if (strcmp(szNpcCodename, cur.szCodeName128) == 0 && nInteractionID == cur.nInteractionID)
		{
			bRes = true;
			break;
		}
	
		++it;
	}

	return bRes;
}

bool CRefDataManager::IsTradeNpcBuyWithExtToolRestricted(CGObjPC* pPC, IGObj* pNPC)
{
	bool bRes = false;

	const char* szNpcCodename = pNPC->GetCodeName();

	__DBSET_DISABLE_NPC_BUY_BY_COND_DB_RECORD_LST_IT it = s_lstDisableNpcBuyByConds.begin();
	
	while (it != s_lstDisableNpcBuyByConds.end())
	{
		SDisableNpcBuyByCond cond = *it;

		if (strcmp(cond.szCodeName128, szNpcCodename) == 0)
		{
			CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);

			if (pState != NULL)
			{
				if (cond.bIfIsUsingExtTool && pState->GetBool(E_PC_INSTANCE_STATE_BOOL::IS_USING_EXTERNAL_TOOL))
				{
					bRes = true;
					break;
				}
			}
		}
		++it;
	}


	return bRes;
}

bool CRefDataManager::IsSpecialTradeGoodsNpcSelected(CGObjPC* pPC)
{
	const std::string strNpcCodenameSubstr = "SPECIAL";

	bool bResult = false;

	if (pPC->GetInstance() == NULL)
		return bResult;

	IGObj* pSelectedObj = pPC->GetSelectedObject();
	
	if (pSelectedObj != NULL)
	{
		if (CRefDataManager::IsSpecialTradeGoodsNpc(pSelectedObj))
			bResult = true;
	}

	return bResult;
}


bool CRefDataManager::IsSpecialTradeGoodsNpc(IGObj* pObj)
{
	if (pObj == NULL)
		return false;
	
	if (!pObj->IsNPCNPC())
		return false;

	const std::string strNpcCodenameSubstr = "SPECIAL";
	const std::string strNpcCodename = pObj->GetCodeName();
	return strNpcCodename.find(strNpcCodenameSubstr) != std::string::npos;
}


bool CRefDataManager::IsTradeNpcBuyDailyLimitRestricted(CGObjPC* pPC)
{
	bool bRes = false;
	SJobCustomConfig* pstJobConfig = CConfigMgr::GetJobConfig();

	if (pstJobConfig->bEnableTradeCountLimit)
	{
		bool bIsTradeGoodsNpc = CRefDataManager::IsSpecialTradeGoodsNpcSelected(pPC);

		if (bIsTradeGoodsNpc)
		{
			CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
			if (pState != NULL)
			{
				int nDailyTradeCount = pState->GetInt(E_PC_INSTANCE_STATE_INT::TODAY_TRADE_COUNT_PER_HWID);
				int nDailyTradeCountPerCharID = pState->GetInt(E_PC_INSTANCE_STATE_INT::TODAY_TRADE_COUNT_FOR_CHARID);

				if (nDailyTradeCount >= pstJobConfig->nDailyTradeCountLimitHwid || 
					nDailyTradeCountPerCharID >= pstJobConfig->nDailyTradeCountLimitCharID
					)
					bRes = true;

				
			}
		}
	}
	return bRes;
}

bool CRefDataManager::TryFindTeleportLayerRedirectRecord(STeleportLayerRedirectDbRecord& result,
	WORD wTargetWorldID, WORD wTargetLayerID, WORD wTargetRegionID
)
{
	bool bFound = false;

	__DBSET_TELEPORT_LAYER_REDIRECT_DB_RECORD_LST_IT it;
	for (it = s_lstTeleportLayerRedirDbRecords.begin(); it != s_lstTeleportLayerRedirDbRecords.end(); it++)
	{
		STeleportLayerRedirectDbRecord item = *it;
		if (item.wTargetWorldID == wTargetWorldID && item.wTargetLayerID == wTargetLayerID && item.wTargetRegionID == wTargetRegionID)
		{
			bFound = true;
			result = item;
			break;
		}
	}

	return bFound;
}


bool CRefDataManager::TryFindRegionLvlLayerRedirectRecord(STeleportRegionLvlLayerRedirectDbRecord& result,
	WORD wTargetRegionID, BYTE btPlayerLevel
)
{
	bool bFound = false;

	__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST_IT it;

	for (it = s_lstTeleportRegionLvlLayerRedirect.begin(); it != s_lstTeleportRegionLvlLayerRedirect.end(); it++)
	{
		STeleportRegionLvlLayerRedirectDbRecord item = *it;

		if (item.wRegionID == wTargetRegionID && (btPlayerLevel >= item.btLevelMin && btPlayerLevel <= item.btLevelMax))
		{
			bFound = true;
			result = item;
			break;
		}
	}

	return bFound;
}

bool CRefDataManager::TryFindRegionJobLayerRedirectRecord(STeleportRegionJobLayerRedirectDbRecord& result,
	WORD wTargetRegionID, BYTE btPlayerJob
)
{
	bool bFound = false;

	__DBSET_TELEPORT_REGION_JOB_LAYER_REDIR_LST_IT it = s_lstTeleportRegionJobLayerRedirect.begin();

	for (; it != s_lstTeleportRegionJobLayerRedirect.end(); it++)
	{
		STeleportRegionJobLayerRedirectDbRecord item = *it;

		if (item.wRegionID == wTargetRegionID && btPlayerJob == item.btJobType)
		{
			bFound = true;
			result = item;
			break;
		}
	}

	return bFound;
}
bool CRefDataManager::IsExistRegionLvllayerRedirectRecord(WORD wTargetRegionID)
{
	bool bFound = false;

	__DBSET_TELEPORT_REGION_LVL_LAYER_REDIR_LST_IT it;

	for (it = s_lstTeleportRegionLvlLayerRedirect.begin(); it != s_lstTeleportRegionLvlLayerRedirect.end(); it++)
	{
		STeleportRegionLvlLayerRedirectDbRecord item = *it;

		if (item.wRegionID == wTargetRegionID)
		{
			bFound = true;
			break;
		}
	}

	return bFound;
}


bool CRefDataManager::IsBlockNpcInteractionByTime(IGObj* pNPC)
{
	bool bResult = false;
	const char* szNpcCodename = pNPC->GetCodeName();
	SYSTEMTIME stTime;
	GetLocalTime(&stTime);

	__DBSET_BLOCK_NPC_INTERACTION_BY_TIME_LST_IT it = s_lstBlockNpcInteractionByTime.begin();

	for (; it != s_lstBlockNpcInteractionByTime.end(); it++)
	{
		SBlockNpcInteractionByTimeDbRecord item = *it;
		if (strcmp(item.szCodeName, szNpcCodename) == 0)
		{
			/*
			LOG_WRITE(LOG_WARNING, "stTime.wHour = %d, item.nStartHour = %d, item.nEndHour = %d",
				stTime.wHour, item.nStartHour, item.nEndHour);

			LOG_WRITE(LOG_WARNING, "stTime.wMinute = %d, item.nStartMinute = %d, item.nEndMinute = %d",
				stTime.wMinute, item.nStartMinute, item.nEndMinute);
				*/
			if (item.nEndHour == 0)
				item.nEndHour = 24;

			if (stTime.wHour >= item.nStartHour && stTime.wHour <= item.nEndHour)
			{
				if (item.nEndMinute == 0)
					item.nEndMinute = 60;

				if (stTime.wMinute >= item.nStartMinute && stTime.wMinute <= item.nEndMinute)
				{
					//LOG_WRITE(LOG_WARNING, "Talk blocked = true");

					//printf("In range");
					bResult = true;
					break;
				}
			}
		}
	}

	return bResult;
}

void CRefDataManager::GetExtraDropItemsForMob(__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST& result, int nRefMobID)
{
	__DBSET_EXTRA_ITEM_ON_DEATH_RECORD_LST_IT it = s_lstExtraItemDropOnDeath.begin();

	for (; it != s_lstExtraItemDropOnDeath.end(); it++)
	{
		SExtraItemDropOnDeathDbRecord stRecord = *it;

		if(stRecord.nRefMobID == nRefMobID)
			result.push_back(stRecord);
	}
}

DWORD CRefDataManager::GetGlobalChatColor(int nRefItemID)
{
	//default yellow
	DWORD dwColor = 0xFFFFFF00;

	__DBSET_GLOBAL_CHAT_DEF_LST_IT it = s_lstGlobalChatDef.begin();
	for (; it != s_lstGlobalChatDef.end(); it++)
	{
		SGlobalChatDefDbRecord stRecord = *it;
		if (stRecord.nRefItemID == nRefItemID)
		{
			dwColor = stRecord.dwColor;
			break;
		}
	}

	return dwColor;
}

bool CRefDataManager::IsGlobalChatMultiShard(int nRefItemID)
{
	bool bResult = false;

	__DBSET_GLOBAL_CHAT_DEF_LST_IT it = s_lstGlobalChatDef.begin();
	for (; it != s_lstGlobalChatDef.end(); it++)
	{
		SGlobalChatDefDbRecord stRecord = *it;
		if (stRecord.nRefItemID == nRefItemID)
		{
			bResult = stRecord.bIsMultiShard;
			break;
		}
	}


	return bResult;
}

bool CRefDataManager::GetBasicConfigBool(const std::string& strName)
{
	bool bFound = false;
	__DBSET_BASIC_CONFIG_RECORD_LST_IT it = s_lstBasicConfigs.begin();
	for (; it != s_lstBasicConfigs.end(); it++)
	{
		SBasicConfigDbRecord stRecord = *it;
		if (strcmp(stRecord.szName, strName.c_str()) == 0)
		{
			bFound = true;
			return stRecord.bBool;
		}
	}

	if (!bFound)
		LOG_WRITE(LOG_ERROR, "Failed to get basic config bool (%s)", strName.c_str());
	return false;
}

int CRefDataManager::GetBasicConfigInt(const std::string& strName)
{
	bool bFound = false;
	__DBSET_BASIC_CONFIG_RECORD_LST_IT it = s_lstBasicConfigs.begin();
	for (; it != s_lstBasicConfigs.end(); it++)
	{
		SBasicConfigDbRecord stRecord = *it;
		if (strcmp(stRecord.szName, strName.c_str()) == 0)
		{
			bFound = true;
			return stRecord.nInt;
		}
	}

	if (!bFound)
		LOG_WRITE(LOG_ERROR, "Failed to get basic config int (%s)", strName.c_str());
	return 0;
}

float CRefDataManager::GetBasicConfigFloat(const std::string& strName)
{
	bool bFound = false;
	__DBSET_BASIC_CONFIG_RECORD_LST_IT it = s_lstBasicConfigs.begin();
	for (; it != s_lstBasicConfigs.end(); it++)
	{
		SBasicConfigDbRecord stRecord = *it;
		if (strcmp(stRecord.szName, strName.c_str()) == 0)
		{
			bFound = true;
			return stRecord.fFloat;
		}
	}

	if (!bFound)
		LOG_WRITE(LOG_ERROR, "Failed to get basic config float (%s)", strName.c_str());
	return 0;
}

std::string CRefDataManager::GetBasicConfigString(const std::string& strName)
{
	bool bFound = false;
	__DBSET_BASIC_CONFIG_RECORD_LST_IT it = s_lstBasicConfigs.begin();
	for (; it != s_lstBasicConfigs.end(); it++)
	{
		SBasicConfigDbRecord stRecord = *it;
		if (strcmp(stRecord.szName, strName.c_str()) == 0)
		{
			bFound = true;
			return std::string(stRecord.szString);
		}
	}

	if (!bFound)
		LOG_WRITE(LOG_ERROR, "Failed to get basic config string (%s)", strName.c_str());
	return std::string();
}


bool CRefDataManager::GetRandomItemBoxItems(__DBSET_RANDOM_ITEM_BOX_ITEMS& result)
{
	result = s_lstRandomItemBoxItems;
	return true; //meh 
}

bool CRefDataManager::TryGetRefFmnTidGroupMap(SRefFmnTidGroupMap& result, STypeID tid)
{
	__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST_IT it = s_lstRefFmnTidGroupMap.begin();
	for (; it != s_lstRefFmnTidGroupMap.end(); it++)
	{
		SRefFmnTidGroupMap record = *it;
		if (record.tid1 == tid.GetFirstGroup() && record.tid2 == tid.GetSecondGroup() &&
			record.tid3 == tid.GetThirdGroup() && record.tid4 == tid.GetFourthGroup())
		{
			result = record;
			return true;
		}
	}

	return false;
}

bool CRefDataManager::TryGetRefFmnTidGroupMap(STypeID& tid, int nGroupID)
{
	__DBSET_REF_FMN_TID_GROUP_MAP_RECORD_LST_IT it = s_lstRefFmnTidGroupMap.begin();
	for (; it != s_lstRefFmnTidGroupMap.end(); it++)
	{
		SRefFmnTidGroupMap record = *it;
		if (record.nGroupID == nGroupID)
		{
			tid = STypeID(STypeID::MakeTypeID(record.tid1, record.tid2, record.tid3, record.tid4));
			return true;
		}
	}

	return false;
}

__DBSET_CONSIGNMENT_CARAVAN_DROP_LST CRefDataManager::GetConsignmentCaravanDrops(int nRefEventID)
{
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST lstResult;
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST_IT it = s_lstConsignmentCaravanDrops.begin();
	for (; it != s_lstConsignmentCaravanDrops.end(); it++)
	{
		if (it->nRefEventID == nRefEventID)
			lstResult.push_back(*it);
	}
	return lstResult;
}

__DBSET_CONSIGNMENT_CARAVAN_DROP_LST CRefDataManager::GetConsignmentCaravanDropsByMobHpPercent(int nRefEventID, int nHpPercent)
{
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST lstResult;
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST lstEventDrops = CRefDataManager::GetConsignmentCaravanDrops(nRefEventID);
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST_IT it = lstEventDrops.begin();
	for (; it != lstEventDrops.end(); it++)
	{
		SConsignmentCaravanDropDbRecord record = *it;
		if (it->btAtHpPercent == nHpPercent)
			lstResult.push_back(record);
	}

	return lstResult;
}

bool CRefDataManager::TryGetConsignmentCaravanEventDef(SConsignmentCaravanEventDefDbRecord& result, int nRefEventID)
{
	__DBSET_CONSIGNMENT_CARAVAN_EVENT_DEF_LST_IT it = s_lstConsignmentCaravanDefs.begin();
	for (; it != s_lstConsignmentCaravanDefs.end(); it++)
	{
		SConsignmentCaravanEventDefDbRecord record = *it;
		if (record.nRefEventID == nRefEventID)
		{
			result = record;
			return true;
		}
	}
	return false;
}

CRefObjCommon* CRefDataManager::GetRefObjByCodename(const std::string& strCodename)
{
	const std::string* pStr = &strCodename;

	__asm mov eax, pStr;
	__asm mov esi, dword ptr ds:[0x00D6AA14] ; //g_RefDataManager
	return reinterpret_cast<CRefObjCommon* (__stdcall*)()>(0x00426760)();
}