#include "pch.h"
#include "ConfigMgr.h"
#include "../SilkCommonLib/MemoryUtility.h"

#define SM_CONFIG_PATH									".\\Phoenix\\ShardManager\\ShardManager.ini"
#define SM_DB_TRIGGER_ACTIONS_CONFIG_PATH				".\\Phoenix\\ShardManager\\DbTriggerActions.ini"
#define SM_PARTY_CONFIG_PATH							".\\Phoenix\\ShardManager\\Party.ini"
#define SM_PET_CONFIG_PATH								".\\Phoenix\\ShardManager\\Pet.ini"

const std::string& strShardSection = "ShardManager";
const std::string& strDbTriggerActionsSection = "DbTriggerActions";
const std::string& strPartySection = "Party";
const std::string& strPetConfigSection = "Pet";

SShardManagerConfig* CConfigMgr::s_pstShardManagerConfig = NULL;
SDbTriggerActionsConfig* CConfigMgr::s_pstDbTriggerActionsConfig = NULL;
SPartyConfig* CConfigMgr::s_pstPartyConfig;
SPetConfig* CConfigMgr::s_pstPetConfig;

void CConfigMgr::Initialize()
{
	s_pstShardManagerConfig = new SShardManagerConfig;
	s_pstDbTriggerActionsConfig = new SDbTriggerActionsConfig;
	s_pstPartyConfig = new SPartyConfig();
	s_pstPetConfig = new SPetConfig();
}
#undef CFG_ENABLE_NEW_DB_CONFIG_SYS

bool CConfigMgr::LoadIniSettings()
{
	CIniReader* pReader = NULL;

	//==============================================================================================================================
	//GameServer common
	pReader = new CIniReader(SM_CONFIG_PATH);
	LOG_WRITE(LOG_NORMAL, "READING [%s] @ [%s] ~~", strShardSection.c_str(), SM_CONFIG_PATH);

	LOG_WRITE(LOG_NORMAL, "---------------------------");
	s_pstShardManagerConfig->strAddonDbConn = pReader->ReadStringA(strShardSection, "AddonDbConnStr", "[None]", false);
	s_pstShardManagerConfig->strFilterContentDbConn = pReader->ReadStringA(strShardSection, "FilterDbConnStr", "[None]", false);
	s_pstShardManagerConfig->strShardDbConn = pReader->ReadStringA(strShardSection, "ShardDbConnStr", "[None]", false);
	s_pstShardManagerConfig->nServerID = pReader->ReadInt(strShardSection, "ServerID", 1);

#if 1 == 0
	s_pstShardManagerConfig->bEnablePartyMatchingDcFix = true;
	s_pstShardManagerConfig->btMaxCharsPerAccount = 4;

	s_pstDbTriggerActionsConfig->nDbPollInterval = 100;
	s_pstDbTriggerActionsConfig->bDeliverDamage = true;
	s_pstDbTriggerActionsConfig->bDeliverItems = true;
	s_pstDbTriggerActionsConfig->bDeliverGold = true;
	s_pstDbTriggerActionsConfig->bDeliverTeleports = true;
	s_pstDbTriggerActionsConfig->bDeliverSkillPoints = true;
	s_pstDbTriggerActionsConfig->bDeliverExperience = true;
	s_pstDbTriggerActionsConfig->bDeliverCharReload = true;
	s_pstDbTriggerActionsConfig->bDeliverPvpState = true;
	s_pstDbTriggerActionsConfig->bDeliverStatPoints = true;
	s_pstDbTriggerActionsConfig->bDeliverHwanLevel = true;
	s_pstDbTriggerActionsConfig->bDeliverMobSpawnNearPlayer = true;
	s_pstDbTriggerActionsConfig->bDeliverMobSpawnAtPos = true;
	s_pstDbTriggerActionsConfig->bDeliverBuffs = true;
	s_pstDbTriggerActionsConfig->bDeliverZerk = true;
	s_pstDbTriggerActionsConfig->bDeliverSilk = true;
	s_pstDbTriggerActionsConfig->bDeliverItemMutation = true;
	s_pstDbTriggerActionsConfig->bDeliverTeleportToTown = true;
	s_pstDbTriggerActionsConfig->bDeliverTeleportAllToTown = true;
	s_pstDbTriggerActionsConfig->bDeliverDeleteItem = true;
	s_pstDbTriggerActionsConfig->bDeliverItemPlus = true;
	s_pstDbTriggerActionsConfig->bDeliverItemAddMagParam = true;
	s_pstDbTriggerActionsConfig->bDeliverItemAddRandomMagParams = true;
	s_pstDbTriggerActionsConfig->bDeliverItemRandomizeMagParamValues = true;
	s_pstDbTriggerActionsConfig->bDeliverGrantName = true;
	s_pstDbTriggerActionsConfig->bDeliverDisconnect = true;
	s_pstDbTriggerActionsConfig->bDeliverResetStatPoints = true;
	s_pstDbTriggerActionsConfig->bDeliverCloth = true;
	s_pstDbTriggerActionsConfig->bDeliverCharIcons = true;
	s_pstDbTriggerActionsConfig->bDeliverInvExpand = true;


	s_pstDbTriggerActionsConfig->bEnableDelayReportMsg = false;
	s_pstPartyConfig->btMaxAutoSharePtMemberCount = 8;
	s_pstPartyConfig->btMaxFreeForAllPtMemberCount = 4;
	s_pstPartyConfig->btBattleArenaPartyMemberReqCount = 5;
	s_pstPetConfig->btGrabPetMaxInventorySize = 140;
#endif

#ifndef CFG_ENABLE_NEW_DB_CONFIG_SYS

	//Bugfixes.
	s_pstShardManagerConfig->bEnablePartyMatchingDcFix = pReader->ReadBool(strShardSection, "EnablePartyMatchingDcFix", true);

	//Core game customs.
	s_pstShardManagerConfig->btMaxCharsPerAccount = pReader->ReadInt(strShardSection, "MaxCharsPerAccount", 4);


	//DB triggered actions
	pReader = new CIniReader(SM_DB_TRIGGER_ACTIONS_CONFIG_PATH);

	LOG_WRITE(LOG_NORMAL, "~~ READING [%s] @ [%s] ~~", strDbTriggerActionsSection.c_str(), SM_DB_TRIGGER_ACTIONS_CONFIG_PATH);


	LOG_WRITE(LOG_NORMAL, "---------------------------");

	s_pstDbTriggerActionsConfig->nDbPollInterval = pReader->ReadInt(strDbTriggerActionsSection, "DbPollInterval", 1000);
	s_pstDbTriggerActionsConfig->bDeliverDamage = pReader->ReadBool(strDbTriggerActionsSection, "DeliverDamage", false);
	s_pstDbTriggerActionsConfig->bDeliverItems = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItems", false);
	s_pstDbTriggerActionsConfig->bDeliverGold = pReader->ReadBool(strDbTriggerActionsSection, "DeliverGold", false);
	s_pstDbTriggerActionsConfig->bDeliverTeleports = pReader->ReadBool(strDbTriggerActionsSection, "DeliverTeleports", false);
	s_pstDbTriggerActionsConfig->bDeliverSkillPoints = pReader->ReadBool(strDbTriggerActionsSection, "DeliverSkillPoints", false);
	s_pstDbTriggerActionsConfig->bDeliverExperience = pReader->ReadBool(strDbTriggerActionsSection, "DeliverExperience", false);
	s_pstDbTriggerActionsConfig->bDeliverCharReload = pReader->ReadBool(strDbTriggerActionsSection, "DeliverInstantCharReload", false);
	s_pstDbTriggerActionsConfig->bDeliverPvpState = pReader->ReadBool(strDbTriggerActionsSection, "DeliverPvpState", false);
	s_pstDbTriggerActionsConfig->bDeliverStatPoints = pReader->ReadBool(strDbTriggerActionsSection, "DeliverStatPoint", false);
	s_pstDbTriggerActionsConfig->bDeliverHwanLevel = pReader->ReadBool(strDbTriggerActionsSection, "DeliverHwanLevel", false);
	s_pstDbTriggerActionsConfig->bDeliverMobSpawnNearPlayer = pReader->ReadBool(strDbTriggerActionsSection, "DeliverMobSpawnNearPlayer", false);
	s_pstDbTriggerActionsConfig->bDeliverMobSpawnAtPos = pReader->ReadBool(strDbTriggerActionsSection, "DeliverMobSpawnAtPos", false);
	s_pstDbTriggerActionsConfig->bDeliverBuffs = pReader->ReadBool(strDbTriggerActionsSection, "DeliverBuffs", false);
	s_pstDbTriggerActionsConfig->bDeliverZerk = pReader->ReadBool(strDbTriggerActionsSection, "DeliverZerk", false);
	s_pstDbTriggerActionsConfig->bDeliverSilk = pReader->ReadBool(strDbTriggerActionsSection, "DeliverSilk", false);
	s_pstDbTriggerActionsConfig->bDeliverItemMutation = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItemMutation", false);
	s_pstDbTriggerActionsConfig->bDeliverTeleportToTown = pReader->ReadBool(strDbTriggerActionsSection, "DeliverTeleportToTown", false);
	s_pstDbTriggerActionsConfig->bDeliverTeleportAllToTown = pReader->ReadBool(strDbTriggerActionsSection, "DeliverTeleportAllToTown", false);
	s_pstDbTriggerActionsConfig->bDeliverDeleteItem = pReader->ReadBool(strDbTriggerActionsSection, "DeliverDeleteItem", false);
	s_pstDbTriggerActionsConfig->bDeliverItemPlus = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItemPlus", false);
	s_pstDbTriggerActionsConfig->bDeliverItemAddMagParam = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItemAddMagParam", false);
	s_pstDbTriggerActionsConfig->bDeliverItemAddRandomMagParams = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItemAddRandomMagParams", false);
	s_pstDbTriggerActionsConfig->bDeliverItemRandomizeMagParamValues = pReader->ReadBool(strDbTriggerActionsSection, "DeliverItemRandomizeMagParamValues", false);
	s_pstDbTriggerActionsConfig->bDeliverGrantName = pReader->ReadBool(strDbTriggerActionsSection, "DeliverGrantName", false);
	s_pstDbTriggerActionsConfig->bDeliverDisconnect = pReader->ReadBool(strDbTriggerActionsSection, "DeliverDisconnect", false);
	s_pstDbTriggerActionsConfig->bDeliverResetStatPoints = pReader->ReadBool(strDbTriggerActionsSection, "DeliverStatPointsReset", false);
	s_pstDbTriggerActionsConfig->bDeliverCloth = pReader->ReadBool(strDbTriggerActionsSection, "DeliverCloth", false);
	s_pstDbTriggerActionsConfig->bDeliverCharIcons = pReader->ReadBool(strDbTriggerActionsSection, "DeliverCharIcons", false);
	s_pstDbTriggerActionsConfig->bDeliverInvExpand = pReader->ReadBool(strDbTriggerActionsSection, "EnableDeliverInvExpand", false);

	s_pstDbTriggerActionsConfig->bEnableDelayReportMsg = pReader->ReadBool(strDbTriggerActionsSection, "EnableDelayReportMsg", true);

	//DB triggered actions
	pReader = new CIniReader(SM_PARTY_CONFIG_PATH);

	LOG_WRITE(LOG_NORMAL, "~~ READING [%s] @ [%s] ~~", strPartySection.c_str(), SM_PARTY_CONFIG_PATH);

	s_pstPartyConfig->btMaxAutoSharePtMemberCount = pReader->ReadInt(strPartySection, "MaxAutoSharePtMemberCount", 8);
	s_pstPartyConfig->btMaxFreeForAllPtMemberCount = pReader->ReadInt(strPartySection, "MaxFreeForAllPtMemberCount", 4);
	s_pstPartyConfig->btBattleArenaPartyMemberReqCount = pReader->ReadInt(strPartySection, "BaPartyReqMemberCount", 5);

	//Pet
	pReader = new CIniReader(SM_PET_CONFIG_PATH);

	LOG_WRITE(LOG_NORMAL, "~~ READING [%s] @ [%s] ~~", strPetConfigSection.c_str(), SM_PET_CONFIG_PATH);
	
	LOG_WRITE(LOG_NORMAL, "---------------------------");
	s_pstPetConfig->btGrabPetMaxInventorySize = pReader->ReadInt(strPetConfigSection, "GrabPetMaxInventorySize", 140);
	LOG_WRITE(LOG_NORMAL, "---------------------------");

#endif

	return true;
}

SShardManagerConfig* CConfigMgr::GetShardManagerConfig()
{
	return s_pstShardManagerConfig;
}

SDbTriggerActionsConfig* CConfigMgr::GetDbTriggerActionsConfig()
{
	return s_pstDbTriggerActionsConfig;
}

SPartyConfig* CConfigMgr::GetPartyConfig()
{
	return s_pstPartyConfig;
}

SPetConfig* CConfigMgr::GetPetConfig()
{
	return s_pstPetConfig;
}