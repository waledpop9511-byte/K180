#include "pch.h"
#include "ConfigMgr.h"
#include "../SilkCommonLib/IniReader.h"
#include "RefDataManager.h"

#define GS_CONFIG_PATH									".\\Phoenix\\GameServer\\GameServer.ini"
#define GS_DB_TRIGGER_ACTIONS_CONFIG_PATH				".\\Phoenix\\GameServer\\DbTriggerActions.ini"
#define GS_FLAG_WORLD_CONFIG_PATH						".\\Phoenix\\GameServer\\FlagWorld.ini"
#define GS_BATTLE_ARENA_CONFIG_PATH						".\\Phoenix\\GameServer\\BattleArena.ini"
#define GS_PK_CONFIG_PATH								".\\Phoenix\\GameServer\\PK.ini"
#define GS_JOB_CONFIG_PATH								".\\Phoenix\\GameServer\\Job.ini"
#define GS_GUILD_CONFIG_PATH							".\\Phoenix\\GameServer\\Guild.ini"
#define GS_ALCHEMY_CONFIG_PATH							".\\Phoenix\\GameServer\\Alchemy.ini"
#define GS_ACADEMY_CONFIG_PATH							".\\Phoenix\\GameServer\\Academy.ini"
#define GS_REGION_RESTRICTION_CONFIG_PATH				".\\Phoenix\\GameServer\\RegionRestriction.ini"
#define GS_MONSTER_CONFIG_PATH							".\\Phoenix\\GameServer\\Monster.ini"
#define GS_DEBUG_CONFIG_PATH							".\\Phoenix\\GameServer\\Debug.ini"
#define GS_NPC_CONFIG_PATH								".\\Phoenix\\GameServer\\NPC.ini"
#define GS_MISC_CONFIG_PATH								".\\Phoenix\\GameServer\\Misc.ini"
#define GS_PET_CONFIG_PATH								".\\Phoenix\\GameServer\\Pet.ini"
#define GS_FILTER_DEP_CONFIG_PATH						".\\Phoenix\\GameServer\\FilterDependent.ini"
#define GS_WINTER_EVENT_CONFIG_PATH						".\\Phoenix\\GameServer\\WinterEvent.ini"
#define GS_DW_CAVE_CONFIG_PATH							".\\Phoenix\\GameServer\\DwCave.ini"
#define GS_DROP_CONFIG_PATH								".\\Phoenix\\GameServer\\Drop.ini"

const std::string& strGsSection = "GameServer";
const std::string& strDbTriggerActionsSection = "DbTriggerActions";
const std::string& strFlagWorldSection = "FlagWorld";
const std::string& strBattleArenaSection = "BattleArena";
const std::string& strPKSection = "PK";
const std::string& strJobSection = "Job";
const std::string& strGuildSection = "Guild";
const std::string& strAlchemySection = "Alchemy";
const std::string& strAcademySection = "Academy";
const std::string& strRegionRestrictionSection = "RegionRestriction";
const std::string& strMonsterSection = "Monster";
const std::string& strDebugConfigSection = "Debug";
const std::string& strNpcConfigSection = "NPC";
const std::string& strMiscConfigSection = "Misc";
const std::string& strPetConfigSection = "Pet";
const std::string& strFilterDepSection = "FilterDependent";
const std::string& strWinterEventConfigSection = "WinterEvent";
const std::string& strDwCaveConfigSection = "DwCave";
const std::string& strDropConfigSection = "Drop";

SGameServerConfig* CConfigMgr::s_pstGameServerConfig = NULL;
SFlagWorldCustomConfig* CConfigMgr::s_pstFlagWorldConfig = NULL;
SBattleArenaCustomConfig* CConfigMgr::s_pstBattleArenaConfig = NULL;
SPKCustomConfig* CConfigMgr::s_pstPKConfig = NULL;
SJobCustomConfig* CConfigMgr::s_pstJobConfig = NULL;
SGuildCustomConfig* CConfigMgr::s_pstGuildConfig = NULL;
SAlchemyCustomConfig* CConfigMgr::s_pstAlchemyConfig = NULL;
SAcademyCustomConfig* CConfigMgr::s_pstAcademyConfig = NULL;
SRegionRestrictionCustomConfig* CConfigMgr::s_pstRegionRestrictionConfig = NULL;
SMonsterCustomConfig* CConfigMgr::s_pstMonsterConfig = NULL;
SDebugConfig* CConfigMgr::s_pstDebugConfig = NULL;
SNPCConfig* CConfigMgr::s_pstNpcConfig = NULL;
SMiscConfig* CConfigMgr::s_pstMiscConfig = NULL;
SPetConfig* CConfigMgr::s_pstPetConfig = NULL;
SFilterDependent* CConfigMgr::s_pstFilterDepConfig = NULL;
SWinterEventConfig* CConfigMgr::s_pstWinterEventConfig = NULL;
SDwCaveConfig* CConfigMgr::s_pstDwCaveConfig = NULL;
SDropConfig* CConfigMgr::s_pstDropConfig = NULL;

__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST CConfigMgr::s_CustomNpcInteractions;

void CConfigMgr::Initialize()
{
	s_pstGameServerConfig = new SGameServerConfig;
	s_pstFlagWorldConfig = new SFlagWorldCustomConfig;
	s_pstBattleArenaConfig = new SBattleArenaCustomConfig;
	s_pstPKConfig = new SPKCustomConfig;
	s_pstJobConfig = new SJobCustomConfig;
	s_pstGuildConfig = new SGuildCustomConfig;
	s_pstAlchemyConfig = new SAlchemyCustomConfig;
	s_pstAcademyConfig = new SAcademyCustomConfig;
	s_pstRegionRestrictionConfig = new SRegionRestrictionCustomConfig;
	s_pstMonsterConfig = new SMonsterCustomConfig;
	s_pstDebugConfig = new SDebugConfig;
	s_pstNpcConfig = new SNPCConfig;
	s_pstMiscConfig = new SMiscConfig;
	s_pstPetConfig = new SPetConfig;
	s_pstFilterDepConfig = new SFilterDependent;
	s_pstWinterEventConfig = new SWinterEventConfig;
	s_pstDwCaveConfig = new SDwCaveConfig;
	s_pstDropConfig = new SDropConfig;
}

bool CConfigMgr::LoadBasicConfigSettings()
{
	//gs
	s_pstGameServerConfig->nServerID = CRefDataManager::GetBasicConfigInt("SERVER_ID");
	s_pstGameServerConfig->btMaxCharLevel = CRefDataManager::GetBasicConfigInt("MAX_CHAR_LVL");
	s_pstGameServerConfig->btMaxPetLevel = CRefDataManager::GetBasicConfigInt("MAX_PET_LVL");
	s_pstGameServerConfig->dwMaxChinaMasteryLevel = CRefDataManager::GetBasicConfigInt("MAX_CH_MASTERY_LVL");
	s_pstGameServerConfig->dwMaxEuropeMasteryLevel = CRefDataManager::GetBasicConfigInt("MAX_EU_MASTERY_LVL");
	s_pstGameServerConfig->bBypassRatesLimit = CRefDataManager::GetBasicConfigBool("BYPASS_RATES_LIMIT");
	s_pstGameServerConfig->bEnableNullInstanceFix = CRefDataManager::GetBasicConfigBool("ENABLE_NULL_INSTANCE_FIX");
	s_pstGameServerConfig->bRedirectMsgBoxes = CRefDataManager::GetBasicConfigBool("REDIR_MSG_BOXES");
	s_pstGameServerConfig->bDisableQuestRaiseEventMsg = CRefDataManager::GetBasicConfigBool("DISABLE_QUEST_RAISE_EVENT_MSG");
	s_pstGameServerConfig->bDisableRefDungeonNotFoundMsg = CRefDataManager::GetBasicConfigBool("DISABLE_REF_DUNGEON_NOT_FOUND_MSG");
	s_pstGameServerConfig->bDisableGreenBook = CRefDataManager::GetBasicConfigInt("DISABLE_GREEN_BOOK");

	//ctf
	s_pstFlagWorldConfig->strFlagWorldKillRewardCodename = CRefDataManager::GetBasicConfigString("CTF_KILL_REWARD_CODENAME");
	s_pstFlagWorldConfig->btFlagWorldKillRewardCount = CRefDataManager::GetBasicConfigInt("CTF_KILL_REWARD_COUNT");
	s_pstFlagWorldConfig->strFlagWorldWinRewardCodename = CRefDataManager::GetBasicConfigString("CTF_WIN_REWARD_CODENAME");
	s_pstFlagWorldConfig->btFlagWorldWinRewardCount = CRefDataManager::GetBasicConfigInt("CTF_WIN_REWARD_COUNT");

	//arena
	s_pstBattleArenaConfig->strBattleArenaRewardCodename = CRefDataManager::GetBasicConfigString("ARENA_REWARD_CODENAME");
	s_pstBattleArenaConfig->btBattleArenaGuildAndJobWinRewardCount = CRefDataManager::GetBasicConfigInt("ARENA_GUILD_AND_JOB_WIN_REWARD_COUNT");
	s_pstBattleArenaConfig->btBattleArenaGuildAndJobLoseRewardCount = CRefDataManager::GetBasicConfigInt("ARENA_GUILD_AND_JOB_LOSE_REWARD_COUNT");
	s_pstBattleArenaConfig->btBattleArenaPartyAndRandomWinRewardCount = CRefDataManager::GetBasicConfigInt("ARENA_PARTY_AND_RANDOM_WIN_REWARD_COUNT");
	s_pstBattleArenaConfig->btBattleArenaPartyAndRandomLoseRewardCount = CRefDataManager::GetBasicConfigInt("ARENA_PARTY_AND_RANDOM_LOSE_REWARD_COUNT");

	//pk
	s_pstPKConfig->btMinLevel = CRefDataManager::GetBasicConfigBool("PK_MIN_LEVEL");
	s_pstPKConfig->btMinLevelForItemDrop = CRefDataManager::GetBasicConfigBool("PK_MIN_LVL_FOR_ITEM_DROP");
	s_pstPKConfig->bDisablePkAttack = CRefDataManager::GetBasicConfigBool("PK_DISABLE_ATTACK");

	//job
	s_pstJobConfig->btMaxLevel = CRefDataManager::GetBasicConfigInt("JOB_MAX_LVL");
	s_pstJobConfig->bDisableJobNpcSpawn = CRefDataManager::GetBasicConfigBool("JOB_DISABLE_JOB_NPC_SPAWN");
	s_pstJobConfig->btJobCaveApLevel = CRefDataManager::GetBasicConfigInt("JOB_CAVE_AP_LVL");
	s_pstJobConfig->bEnableJobFriendlyFire = CRefDataManager::GetBasicConfigBool("JOB_ENABLE_FF");
	s_pstJobConfig->bDisableJobFriendlyFirePkPenalty = CRefDataManager::GetBasicConfigBool("JOB_DISABLE_FF_PENALTY");
	s_pstJobConfig->bEnableTradeCountLimit = CRefDataManager::GetBasicConfigBool("JOB_ENABLE_DAILY_TRADE_COUNT_LIMIT");
	s_pstJobConfig->nDailyTradeCountLimitHwid = CRefDataManager::GetBasicConfigInt("JOB_TRADE_COUNT_LIMIT_HWID");
	s_pstJobConfig->nDailyTradeCountLimitCharID = CRefDataManager::GetBasicConfigInt("JOB_TRADE_COUNT_LIMIT_CHARID");
	s_pstJobConfig->btLogoutDelaySecs = CRefDataManager::GetBasicConfigInt("JOB_LOGOUT_DELAY_SEC");
	s_pstJobConfig->bEnableInstanceTradeGoodsDropOnDc = CRefDataManager::GetBasicConfigInt("JOB_ENABLE_INSTANT_TRADE_GOODS_DROP_ON_DC");
	s_pstJobConfig->nJobLeavePenaltySec = CRefDataManager::GetBasicConfigInt("JOB_LEAVE_PENALTY_SEC");

	//guild
	s_pstGuildConfig->btMaxUnionChatPlayers = CRefDataManager::GetBasicConfigInt("GUILD_MAX_UNION_CHAT_PLAYERS");
	s_pstGuildConfig->btMinGuildLevelForMercenarySpawn = CRefDataManager::GetBasicConfigInt("GUILD_MIN_LVL_FOR_MERCENARY_SPAWN");
	s_pstGuildConfig->bAllowNonGmMercenarySpawn = CRefDataManager::GetBasicConfigBool("GUILD_ALLOW_NON_GM_MERCENARY_SPAWN");
	s_pstGuildConfig->bDisableGrantNameRestriction = CRefDataManager::GetBasicConfigBool("GUILD_DISABLE_GRANT_NAME_RESTRICTION");
	s_pstGuildConfig->bDisableLeaveTimePenalty = CRefDataManager::GetBasicConfigInt("GUILD_DISABLE_LEAVE_TIME_PENALTY");
	s_pstGuildConfig->bDisableDisbandTimePenalty = CRefDataManager::GetBasicConfigInt("GUILD_DISABLE_DISBAND_TIME_PENALTY");

	//alchemy
	s_pstAlchemyConfig->btMinItemLevelForAstralToTakeEffect = CRefDataManager::GetBasicConfigInt("ALCHEMY_MIN_ITEM_LVL_FOR_ASTRAL_EFFECT");
	s_pstAlchemyConfig->btItemLevelForAstralRecovery = CRefDataManager::GetBasicConfigInt("ALCHEMY_ITEM_LVL_FOR_ASTRAL_RECOVERY");

	//academy
	s_pstAcademyConfig->btCreationLevelRequirement = CRefDataManager::GetBasicConfigInt("ACADEMY_CREATE_LVL_REQ");
	s_pstAcademyConfig->dwCreationGoldRequirement = CRefDataManager::GetBasicConfigInt("ACADEMY_CREATE_GOLD_REQ");
	s_pstAcademyConfig->btMaxSubMentors = CRefDataManager::GetBasicConfigInt("ACADEMY_MAX_SUB_MENTORS");
	s_pstAcademyConfig->btMaxApprentices = CRefDataManager::GetBasicConfigInt("ACADEMY_MAX_APPRENTICES");
	s_pstAcademyConfig->btSubMentorLevelRequirement = CRefDataManager::GetBasicConfigInt("ACADEMY_SUB_MENTOR_LVL_REQ");
	s_pstAcademyConfig->btApprenticeLevelRequirement = CRefDataManager::GetBasicConfigInt("ACADEMY_APPRENTICE_LVL_REQ");
	s_pstAcademyConfig->dwDisbandPenaltySeconds = CRefDataManager::GetBasicConfigInt("ACADEMY_DISBAND_PENALTY_SEC");

	//region restrictions
	s_pstRegionRestrictionConfig->bEnableHideNameRegions = CRefDataManager::GetBasicConfigBool("ENABLE_HIDE_NAME_REGIONS");

	//mob
	s_pstMonsterConfig->bDisableGiantSpawn = CRefDataManager::GetBasicConfigBool("MOB_DISABLE_GIANT_SPAWN");
	s_pstMonsterConfig->bEnableUniqueKillHook = CRefDataManager::GetBasicConfigBool("MOB_ENABLE_UNIQUE_KILL_HOOK");

	//debug
	s_pstDebugConfig->bDebugPrivilege = CRefDataManager::GetBasicConfigBool("DEBUG_ENABLE_DEBUG_PRIV");
	s_pstDebugConfig->bDebuggerPresent = CRefDataManager::GetBasicConfigBool("DEBUG_ENABLE_DEBUGGER_PRESENT");
	s_pstDebugConfig->bTopLevelExceptionHook = CRefDataManager::GetBasicConfigBool("DEBUG_ENABLE_TOP_LVL_EX_FILTER_HOOK");
	s_pstDebugConfig->bMinidumpOnTopLevelException = CRefDataManager::GetBasicConfigBool("DEBUG_ENABLE_MINIDUMP_ON_TOP_LVL_EX");
	s_pstDebugConfig->bDisableEndlessLoopChecker = CRefDataManager::GetBasicConfigBool("DEBUG_DISABLE_ENDLESS_LOOP_CHECKER");
	s_pstDebugConfig->bLogLastNetMsgs = CRefDataManager::GetBasicConfigBool("DEBUG_ENABLE_LOG_LAST_NET_MSGS");

	//npc
	s_pstNpcConfig->btMaxLevelForTeleportAtDeathPosOrRecallPoint = CRefDataManager::GetBasicConfigInt("NPC_MAX_LVL_FOR_TP_AT_DEATH_POS_OR_RECALL_POINT");

	//misc
	s_pstMiscConfig->btMaxLevelForRessurectAtSamePos = CRefDataManager::GetBasicConfigBool("MAX_LVL_FOR_RES_AT_SAME_POS");
	s_pstMiscConfig->bDisableAmmoConsumption = CRefDataManager::GetBasicConfigBool("DISABLE_AMMO_CONSUME");
	s_pstMiscConfig->bAutoRepairHammerEnable = CRefDataManager::GetBasicConfigBool("ENABLE_AUTO_REPAIR_HAMMER");
	s_pstMiscConfig->strAutoRepairHammerCodeName = CRefDataManager::GetBasicConfigString("AUTO_REPAIR_HAMMER_CODENAME");
	s_pstMiscConfig->nAutoRepairHammerMinItemDur = CRefDataManager::GetBasicConfigBool("AUTO_REPAIR_HAMMER_MIN_ITEM_DUR");
	s_pstMiscConfig->bAutoRepairHammerRequirePremium = CRefDataManager::GetBasicConfigBool("AUTO_REPAIR_HAMMER_REQ_PREM");
	s_pstMiscConfig->bEnableStaticWeatherTime = CRefDataManager::GetBasicConfigBool("ENABLE_STATIC_WEATHER");
	s_pstMiscConfig->wStaticWeatherTimeMoonPhase = CRefDataManager::GetBasicConfigInt("STATIC_WEATHER_MOON_PHASE");
	s_pstMiscConfig->btStaticWeatherTimeHour = CRefDataManager::GetBasicConfigInt("STATIC_WEATHER_TIME_HOUR");
	s_pstMiscConfig->btStaticWeatherTimeMinute = CRefDataManager::GetBasicConfigInt("STATIC_WEATHER_TIME_MIN");
	s_pstMiscConfig->bEnableStaticWeatherCond = CRefDataManager::GetBasicConfigBool("ENABLE_STATIC_WEATHER_COND");
	s_pstMiscConfig->btStaticWeatherCondType = CRefDataManager::GetBasicConfigInt("STATIC_WEATHER_COND_TYPE");
	s_pstMiscConfig->btStaticWeatherCondIntensity = CRefDataManager::GetBasicConfigInt("STATIC_WEATHER_COND_INTENSITY");
	s_pstMiscConfig->nMaxGoldReward = CRefDataManager::GetBasicConfigInt("MAX_GOLD_REWARD");
	s_pstMiscConfig->fSamePartyHwidExpModForCH = CRefDataManager::GetBasicConfigFloat("SAME_PT_HWID_EXP_MOD_FOR_CH");
	s_pstMiscConfig->fSamePartyHwidExpModForEU = CRefDataManager::GetBasicConfigFloat("SAME_PT_HWID_EXP_MOD_FOR_EU");
	s_pstMiscConfig->nSamePartyHwidExpModMaxLvlDiff = CRefDataManager::GetBasicConfigInt("SAME_PT_HWID_EXP_MOD_MAX_LVL_DIFF");
	std::string strGlobalChatShardTag = CRefDataManager::GetBasicConfigString("MULTI_SHARD_GLOBAL_TAG_NAME");
	std::wstring wstrGlobalChatShardTag(strGlobalChatShardTag.begin(), strGlobalChatShardTag.end());
	s_pstMiscConfig->strMultiShardSrvTag = wstrGlobalChatShardTag;
	
	//pet
	s_pstPetConfig->btGrabPetInventorySize = CRefDataManager::GetBasicConfigInt("PET_GRAB_PET_INV_SIZE");
	s_pstPetConfig->btGrabPetMaxInventorySize = CRefDataManager::GetBasicConfigInt("PET_GRAB_PET_MAX_INV_SIZE");

	//filter dep
	s_pstFilterDepConfig->bEnableFortKillCountMsg = CRefDataManager::GetBasicConfigBool("FILTER_DEP_ENABLE_FORT_KILL_RANK_MSG");

	//drop
	s_pstDropConfig->btAlchemyTabletProbGroupCount = CRefDataManager::GetBasicConfigBool("DROP_ALCHEMY_TABLET_PROB_GROUP_COUNT");
	s_pstDropConfig->btAlchemyMagicStoneProbGroupCount = CRefDataManager::GetBasicConfigBool("DROP_ALCHEMY_MAGIC_STONE_PROB_GROUP_COUNT");
	s_pstDropConfig->btAlchemyAttrStoneProbGroupCount = CRefDataManager::GetBasicConfigBool("DROP_ALCHEMY_ATTR_STONE_PROB_GROUP_COUNT");
	s_pstDropConfig->fEuroDropRateMod = CRefDataManager::GetBasicConfigFloat("DROP_EU_DROP_RATE_MOD");
	s_pstDropConfig->fChGoldDropAmountMul = CRefDataManager::GetBasicConfigFloat("CH_GOLD_DROP_AMOUNT_MUL");
	s_pstDropConfig->fEuGoldDropAmountMul = CRefDataManager::GetBasicConfigFloat("EU_GOLD_DROP_AMOUNT_MUL");
}

bool CConfigMgr::LoadIniSettings()
{
	CIniReader* pReader = NULL;

	//==============================================================================================================================
	//GameServer common
	pReader = new CIniReader(GS_CONFIG_PATH);
	LOG_WRITE(LOG_WARNING, "READING [%s] @ [%s] ~~", strGsSection.c_str(), GS_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstGameServerConfig->strAddonDbConn = pReader->ReadStringA(strGsSection, "AddonDbConnStr", "[None]", false);
	s_pstGameServerConfig->strFilterContentDbConn = pReader->ReadStringA(strGsSection, "FilterDbConnStr", "[None]", false);
	s_pstGameServerConfig->strShardDbConn = pReader->ReadStringA(strGsSection, "ShardDbConnStr", "[None]", false);

	s_pstGameServerConfig->nServerID = pReader->ReadInt(strGsSection, "ServerID", 1);
#ifdef CFG_USE_DB_CONFIG
	return true;
#endif
	s_pstGameServerConfig->btMaxCharLevel = pReader->ReadInt(strGsSection, "MaxCharLevel", 110);
	s_pstGameServerConfig->btMaxPetLevel = pReader->ReadInt(strGsSection, "MaxPetLevel", 110);
	s_pstGameServerConfig->dwMaxChinaMasteryLevel = pReader->ReadInt(strGsSection, "MaxChinaMasteryLevel", 330);
	s_pstGameServerConfig->dwMaxEuropeMasteryLevel = pReader->ReadInt(strGsSection, "MaxEuropeMasteryLevel", 240);
	s_pstGameServerConfig->bBypassRatesLimit = pReader->ReadBool(strGsSection, "BypassRatesLimit", true);
	s_pstGameServerConfig->bEnableNullInstanceFix = pReader->ReadBool(strGsSection, "EnableNullInstanceFix", true);
	s_pstGameServerConfig->bDisableGreenBook = pReader->ReadBool(strGsSection, "DisableGreenBook", true);
	s_pstGameServerConfig->bRedirectMsgBoxes = pReader->ReadBool(strGsSection, "RedirectMessageBoxes", false);
	s_pstGameServerConfig->bDisableQuestRaiseEventMsg = pReader->ReadBool(strGsSection, "DisableQuestRaiseEventMsg", false);
	s_pstGameServerConfig->bDisableRefDungeonNotFoundMsg = pReader->ReadBool(strGsSection, "DisableRefDungeonNotFoundMsg", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");


	//==============================================================================================================================
	//Flag world
	pReader = new CIniReader(GS_FLAG_WORLD_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strFlagWorldSection.c_str(), GS_FLAG_WORLD_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstFlagWorldConfig->strFlagWorldKillRewardCodename = pReader->ReadStringA(strFlagWorldSection, "KillRewardCodename", "ITEM_ETC_E080723_ICETROPHY");
	s_pstFlagWorldConfig->btFlagWorldKillRewardCount = pReader->ReadInt(strFlagWorldSection, "KillRewardCount", 1);
	s_pstFlagWorldConfig->strFlagWorldWinRewardCodename = pReader->ReadStringA(strFlagWorldSection, "WinRewardCodename", "ITEM_ETC_E080723_ICETROPHY");
	s_pstFlagWorldConfig->btFlagWorldWinRewardCount = pReader->ReadInt(strFlagWorldSection, "WinRewardCount", 1);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Battle arena
	pReader = new CIniReader(GS_BATTLE_ARENA_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strBattleArenaSection.c_str(), GS_BATTLE_ARENA_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstBattleArenaConfig->strBattleArenaRewardCodename = pReader->ReadStringA(strBattleArenaSection, "RewardCodename", "ITEM_ETC_ARENA_COIN");
	s_pstBattleArenaConfig->btBattleArenaGuildAndJobWinRewardCount = pReader->ReadInt(strBattleArenaSection, "GuildAndJobWinRewardCount", 7);
	s_pstBattleArenaConfig->btBattleArenaGuildAndJobLoseRewardCount = pReader->ReadInt(strBattleArenaSection, "GuildAndJobLoseRewardCount", 2);
	s_pstBattleArenaConfig->btBattleArenaPartyAndRandomWinRewardCount = pReader->ReadInt(strBattleArenaSection, "PartyAndRandomWinRewardCount", 5);
	s_pstBattleArenaConfig->btBattleArenaPartyAndRandomLoseRewardCount = pReader->ReadInt(strBattleArenaSection, "PartyAndRandomLoseRewardCount", 1);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//PK
	pReader = new CIniReader(GS_PK_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strPKSection.c_str(), GS_PK_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstPKConfig->btMinLevel = pReader->ReadInt(strPKSection, "MinLevel", 20);
	s_pstPKConfig->btMinLevelForItemDrop = pReader->ReadInt(strPKSection, "MinLevelForItemDrop", 10);
	s_pstPKConfig->bDisablePkAttack = pReader->ReadBool(strPKSection, "DisablePkAttack", false);

	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Job
	pReader = new CIniReader(GS_JOB_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~READING[% s] @[% s] ~~", strJobSection.c_str(), GS_JOB_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstJobConfig->btMaxLevel = pReader->ReadInt(strJobSection, "MaxLevel", 7);
	s_pstJobConfig->bDisableJobNpcSpawn = pReader->ReadBool(strJobSection, "DisableJobNpcSpawn", false);
	s_pstJobConfig->btJobCaveApLevel = pReader->ReadInt(strJobSection, "JobCaveAPLevel", 105);
	s_pstJobConfig->bEnableJobFriendlyFire = pReader->ReadBool(strJobSection, "EnableJobFriendlyFire", false);
	s_pstJobConfig->bDisableJobFriendlyFirePkPenalty = pReader->ReadBool(strJobSection, "DisableJobFriendlyFirePkPenalty", false);
	s_pstJobConfig->bEnableTradeCountLimit = pReader->ReadBool(strJobSection, "EnableDailyTradeCountLimit", false);
	s_pstJobConfig->nDailyTradeCountLimitHwid = pReader->ReadInt(strJobSection, "DailyTradeCountLimitHwid", 100);
	s_pstJobConfig->nDailyTradeCountLimitCharID = pReader->ReadInt(strJobSection, "DailyTradeCountLimitCharID", 100);
	s_pstJobConfig->btLogoutDelaySecs = pReader->ReadInt(strJobSection, "JobLogoutDelaySecs", 60);
	s_pstJobConfig->bEnableInstanceTradeGoodsDropOnDc = pReader->ReadBool(strJobSection, "EnableInstantTradeGoodsDropOnDc", false);
	s_pstJobConfig->nJobLeavePenaltySec = pReader->ReadInt(strJobSection, "JobLeavePenaltySec", 604800);

	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Guild
	pReader = new CIniReader(GS_GUILD_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strGuildSection.c_str(), GS_GUILD_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstGuildConfig->btMaxUnionChatPlayers = pReader->ReadInt(strGuildSection, "MaxUnionChatPlayers", 12);
	s_pstGuildConfig->btMinGuildLevelForMercenarySpawn = pReader->ReadInt(strGuildSection, "MinGuildLevelForMercenarySpawn", 3);
	s_pstGuildConfig->bAllowNonGmMercenarySpawn = pReader->ReadBool(strGuildSection, "AllowNonGmMercenarySpawn", false);
	s_pstGuildConfig->bDisableGrantNameRestriction = pReader->ReadBool(strGuildSection, "DisableGrantNameRestriction", false);
	s_pstGuildConfig->bDisableLeaveTimePenalty = pReader->ReadBool(strGuildSection, "DisableLeaveTimePenalty", false);
	s_pstGuildConfig->bDisableDisbandTimePenalty = pReader->ReadBool(strGuildSection, "DisableDisbandTimePenalty", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Alchemy
	pReader = new CIniReader(GS_ALCHEMY_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strAlchemySection.c_str(), GS_ALCHEMY_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstAlchemyConfig->btMinItemLevelForAstralToTakeEffect = pReader->ReadInt(strAlchemySection, "MinItemLevelForAstralToTakeEffect", 4);
	s_pstAlchemyConfig->btItemLevelForAstralRecovery = pReader->ReadInt(strAlchemySection, "ItemLevelForAstralRecovery", 4);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Academy
	pReader = new CIniReader(GS_ACADEMY_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strAcademySection.c_str(), GS_ACADEMY_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstAcademyConfig->btCreationLevelRequirement = pReader->ReadInt(strAcademySection, "CreationLevelRequirement", 60);
	s_pstAcademyConfig->dwCreationGoldRequirement = pReader->ReadInt(strAcademySection, "CreationGoldRequirement", 100000);
	s_pstAcademyConfig->btMaxSubMentors = pReader->ReadInt(strAcademySection, "MaxSubMentors", 2);
	s_pstAcademyConfig->btMaxApprentices = pReader->ReadInt(strAcademySection, "MaxApprentices", 5);
	s_pstAcademyConfig->btSubMentorLevelRequirement = pReader->ReadInt(strAcademySection, "SubMentorLevelRequirement", 60);
	s_pstAcademyConfig->btApprenticeLevelRequirement = pReader->ReadInt(strAcademySection, "ApprenticeLevelRequirement", 40);
	s_pstAcademyConfig->dwDisbandPenaltySeconds = pReader->ReadInt(strAcademySection, "DisbandPenaltySeconds", 604800);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Region restriction
	pReader = new CIniReader(GS_REGION_RESTRICTION_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strRegionRestrictionSection.c_str(), GS_REGION_RESTRICTION_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstRegionRestrictionConfig->bEnableHideNameRegions = pReader->ReadBool(strRegionRestrictionSection, "EnableHideNameRegions", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Monsters
	pReader = new CIniReader(GS_MONSTER_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strMonsterSection.c_str(), GS_MONSTER_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstMonsterConfig->bDisableGiantSpawn = pReader->ReadBool(strMonsterSection, "DisableGiantMonsterSpawn", false);
	s_pstMonsterConfig->bEnableUniqueKillHook = pReader->ReadBool(strMonsterSection, "EnableUniqueKillHook", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Debug
	pReader = new CIniReader(GS_DEBUG_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strDebugConfigSection.c_str(), GS_DEBUG_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstDebugConfig->bDebugPrivilege = pReader->ReadBool(strDebugConfigSection, "EnableDebugPrivilege", false);
	s_pstDebugConfig->bDebuggerPresent = pReader->ReadBool(strDebugConfigSection, "EnableDebuggerPresent", false);
	s_pstDebugConfig->bTopLevelExceptionHook = pReader->ReadBool(strDebugConfigSection, "EnableTopLevelExceptionFilterHook", false);
	s_pstDebugConfig->bMinidumpOnTopLevelException = pReader->ReadBool(strDebugConfigSection, "EnableMinidumpOnTopLevelException", false);
	s_pstDebugConfig->bDisableEndlessLoopChecker = pReader->ReadBool(strDebugConfigSection, "DisableEndlessLoopChecker", false);
	s_pstDebugConfig->bLogLastNetMsgs = pReader->ReadBool(strDebugConfigSection, "EnableLogLastNetMsgs", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//NPC
	pReader = new CIniReader(GS_NPC_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strNpcConfigSection.c_str(), GS_NPC_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstNpcConfig->btMaxLevelForTeleportAtDeathPosOrRecallPoint = pReader->ReadInt(strNpcConfigSection, "MaxLevelForTeleportAtDeathPosOrRecallPoint", 20);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	//==============================================================================================================================
	//Misc
	pReader = new CIniReader(GS_MISC_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strMiscConfigSection.c_str(), GS_MISC_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstMiscConfig->btMaxLevelForRessurectAtSamePos = pReader->ReadInt(strMiscConfigSection, "MaxLevelForRessurectAtSamePos", 10);
	s_pstMiscConfig->bDisableAmmoConsumption = pReader->ReadBool(strMiscConfigSection, "DisableAmmoConsumption", false);

	//25.01.2022
	s_pstMiscConfig->bAutoRepairHammerEnable = pReader->ReadBool(strMiscConfigSection, "AutoRepairHammerEnable", false);
	s_pstMiscConfig->strAutoRepairHammerCodeName = pReader->ReadStringA(strMiscConfigSection, "AutoRepairHammerCodeName", "ITEM_MALL_REPAIR_HAMMER", false);
	s_pstMiscConfig->nAutoRepairHammerMinItemDur = pReader->ReadInt(strMiscConfigSection, "AutoRepairHammerMinItemDurability", 6);
	s_pstMiscConfig->bAutoRepairHammerRequirePremium = pReader->ReadBool(strMiscConfigSection, "AutoRepairHammerRequirePremium", false);

	//Misc - static weather
	s_pstMiscConfig->bEnableStaticWeatherTime = pReader->ReadBool(strMiscConfigSection, "EnableStaticWeatherTime", false);
	s_pstMiscConfig->wStaticWeatherTimeMoonPhase = pReader->ReadInt(strMiscConfigSection, "StaticWeatherTimeMoonPhase", 0);
	s_pstMiscConfig->btStaticWeatherTimeHour = pReader->ReadInt(strMiscConfigSection, "StaticWeatherTimeHour", 3);
	s_pstMiscConfig->btStaticWeatherTimeMinute = pReader->ReadInt(strMiscConfigSection, "StaticWeatherTimeMinute", 0);

	s_pstMiscConfig->bEnableStaticWeatherCond = pReader->ReadBool(strMiscConfigSection, "EnableStaticWeatherCond", false);
	s_pstMiscConfig->btStaticWeatherCondType = pReader->ReadInt(strMiscConfigSection, "StaticWeatherCondType", 1);
	s_pstMiscConfig->btStaticWeatherCondIntensity = pReader->ReadInt(strMiscConfigSection, "StaticWeatherCondIntensity", 255);

	//27.11.2022
	s_pstMiscConfig->nMaxGoldReward = pReader->ReadInt(strMiscConfigSection, "MaxGoldReward", 10000000);

	s_pstMiscConfig->fSamePartyHwidExpModForCH = pReader->ReadFloat(strMiscConfigSection, "SamePartyHwidExpModForCH", 1.0f);
	s_pstMiscConfig->fSamePartyHwidExpModForEU = pReader->ReadFloat(strMiscConfigSection, "SamePartyHwidExpModForEU", 1.0f);
	s_pstMiscConfig->nSamePartyHwidExpModMaxLvlDiff = pReader->ReadInt(strMiscConfigSection, "SamePartyHwidExpModMaxLvlDiff", 10);
	s_pstMiscConfig->strMultiShardSrvTag = pReader->ReadStringW(strMiscConfigSection, "MultiShardGlobalTagName", L"Shard1");
	LOG_WRITE(LOG_WARNING, "---------------------------");



	//Pet
	pReader = new CIniReader(GS_PET_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strPetConfigSection.c_str(), GS_PET_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	s_pstPetConfig->btGrabPetInventorySize = pReader->ReadInt(strPetConfigSection, "GrabPetInventorySize", 28);
	s_pstPetConfig->btGrabPetMaxInventorySize = pReader->ReadInt(strPetConfigSection, "GrabPetMaxInventorySize", 140);
	LOG_WRITE(LOG_WARNING, "---------------------------");


	pReader = new CIniReader(GS_FILTER_DEP_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strFilterDepSection.c_str(), GS_FILTER_DEP_CONFIG_PATH);
	s_pstFilterDepConfig->bEnableFortKillCountMsg = pReader->ReadBool(strFilterDepSection, "EnableFortKillRankMsg", false);
	LOG_WRITE(LOG_WARNING, "---------------------------");

	pReader = new CIniReader(GS_WINTER_EVENT_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strWinterEventConfigSection.c_str(), GS_WINTER_EVENT_CONFIG_PATH);


	const int nRewardItemCount = 35;
	char szKeyNameBuf[64] = { 0 };

	for (int i = 1; i <= nRewardItemCount; i++)
	{
		ZeroMemory(szKeyNameBuf, sizeof(szKeyNameBuf));
		sprintf(szKeyNameBuf, "RewardItemCodeName_%d", i);

		s_pstWinterEventConfig->rngStrEventRewards[i - 1] = pReader->ReadStringA(strWinterEventConfigSection, szKeyNameBuf, "DEFAULT", true);
	}


	pReader = new CIniReader(GS_DW_CAVE_CONFIG_PATH);

	LOG_WRITE(LOG_WARNING, "---------------------------");
	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strDwCaveConfigSection.c_str(), GS_DW_CAVE_CONFIG_PATH);

	s_pstDwCaveConfig->bRequireJob = pReader->ReadBool(strDwCaveConfigSection, "RequireJob", false);
	s_pstDwCaveConfig->btRequireLevel = pReader->ReadInt(strDwCaveConfigSection, "RequireLevel", 1);
	s_pstDwCaveConfig->bEnableTimeRestriction = pReader->ReadBool(strDwCaveConfigSection, "EnableTimeRestriction", false);
	s_pstDwCaveConfig->strJobSuitRequiredToEnter = pReader->ReadStringA(strDwCaveConfigSection, "JobSuitRequiredToEnterMsg", "Job suit is required to enter this region.");
	s_pstDwCaveConfig->strLevelTooLowToEnter = pReader->ReadStringA(strDwCaveConfigSection, "LevelTooLowToEnterMsg", "Your level is too low to enter this region.");
	s_pstDwCaveConfig->strCannotEnterAtThisTime = pReader->ReadStringA(strDwCaveConfigSection, "CannotEnterAtThisTimeMsg", "You cannot enter this region at this time.");

	if (s_pstDwCaveConfig->bEnableTimeRestriction)
	{
		char szKeyNameBuf[64] = { 0 };
		int nCount = pReader->ReadInt(strDwCaveConfigSection, "OpenTimeCount", 0);

		for (int i = 1; i <= nCount; i++)
		{
			ZeroMemory(szKeyNameBuf, sizeof(szKeyNameBuf));
			sprintf(szKeyNameBuf, "Time_%d", i);

			SDwCaveEntryTimeConfig cur;
			cur.nOpenHour = pReader->ReadInt(szKeyNameBuf, "OpenHour", -1);
			cur.nOpenMinute = pReader->ReadInt(szKeyNameBuf, "OpenMinute", -1);
			cur.nCloseHour = pReader->ReadInt(szKeyNameBuf, "CloseHour", -1);
			cur.nCloseMinute = pReader->ReadInt(szKeyNameBuf, "CloseMinute", -1);

			s_pstDwCaveConfig->lstEntryTimes.push_back(cur);

			LOG_WRITE(LOG_WARNING, "Registered dw cave entry time %02d:%02d - %02d:%02d",
				cur.nOpenHour, cur.nOpenMinute, cur.nCloseHour, cur.nCloseMinute
			);
		}
	}


	pReader = new CIniReader(GS_DROP_CONFIG_PATH);
	LOG_WRITE(LOG_WARNING, "---------------------------");
	LOG_WRITE(LOG_WARNING, "~~ READING [%s] @ [%s] ~~", strDropConfigSection.c_str(), GS_DROP_CONFIG_PATH);

	s_pstDropConfig->btAlchemyTabletProbGroupCount = pReader->ReadInt(strDropConfigSection, "AlchemyTabletProbGroupCount", 12);
	s_pstDropConfig->btAlchemyMagicStoneProbGroupCount = pReader->ReadInt(strDropConfigSection, "AlchemyMagicStoneProbGroupCount", 12);
	s_pstDropConfig->btAlchemyAttrStoneProbGroupCount = pReader->ReadInt(strDropConfigSection, "AlchemyAttrStoneProbGroupCount", 12);
	s_pstDropConfig->fEuroDropRateMod = pReader->ReadFloat(strDropConfigSection, "EuroDropRateMod", 1.0f);
	s_pstDropConfig->fChGoldDropAmountMul = pReader->ReadFloat(strDropConfigSection, "ChGoldDropAmountMul", 1.0f);
	s_pstDropConfig->fEuGoldDropAmountMul = pReader->ReadFloat(strDropConfigSection, "EuGoldDropAmountMul", 1.0f);

	LOG_WRITE(LOG_WARNING, "---------------------------");

	return true;
}

bool CConfigMgr::LoadDbSettings()
{
	CSettingsDBSet* pSettingsDbSet = CDbMgr::GetSettingsDbSet();
	pSettingsDbSet->GetCustomNpcInteractionRecords(s_CustomNpcInteractions);

	return true;
}

SGameServerConfig* CConfigMgr::GetGameServerConfig()
{
	return s_pstGameServerConfig;
}

SFlagWorldCustomConfig* CConfigMgr::GetFlagWorldConfig()
{
	return s_pstFlagWorldConfig;
}

SBattleArenaCustomConfig* CConfigMgr::GetBattleArenaConfig()
{
	return s_pstBattleArenaConfig;
}

SPKCustomConfig* CConfigMgr::GetPKConfig()
{
	return s_pstPKConfig;
}

SJobCustomConfig* CConfigMgr::GetJobConfig()
{
	return s_pstJobConfig;
}

SGuildCustomConfig* CConfigMgr::GetGuildConfig()
{
	return s_pstGuildConfig;
}

SAlchemyCustomConfig* CConfigMgr::GetAlchemyConfig()
{
	return s_pstAlchemyConfig;
}

SAcademyCustomConfig* CConfigMgr::GetAcademyConfig()
{
	return s_pstAcademyConfig;
}

SRegionRestrictionCustomConfig* CConfigMgr::GetRegionRestrictionConfig()
{
	return s_pstRegionRestrictionConfig;
}

SMonsterCustomConfig* CConfigMgr::GetMonsterConfig()
{
	return s_pstMonsterConfig;
}

SDebugConfig* CConfigMgr::GetDebugConfig()
{
	return s_pstDebugConfig;
}

SNPCConfig* CConfigMgr::GetNpcConfig()
{
	return s_pstNpcConfig;
}

SMiscConfig* CConfigMgr::GetMiscConfig()
{
	return s_pstMiscConfig;
}

SPetConfig* CConfigMgr::GetPetConfig()
{
	return s_pstPetConfig;
}

SFilterDependent* CConfigMgr::GetFilterDepConfig()
{
	return s_pstFilterDepConfig;
}

__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST& CConfigMgr::GetCustomNpcInteractions()
{
	return s_CustomNpcInteractions;
}

SWinterEventConfig* CConfigMgr::GetWinterEventConfig()
{
	return s_pstWinterEventConfig;
}

SDwCaveConfig* CConfigMgr::GetDwCaveConfig()
{
	return s_pstDwCaveConfig;
}

SDropConfig* CConfigMgr::GetDropConfig()
{
	return s_pstDropConfig;
}