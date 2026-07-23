#pragma once
#include "pch.h"
#include "DbMgr.h"
#include "../SilkCommonLib/IniReader.h"

struct SGameServerConfig
{
	std::string strAddonDbConn;
	std::string strFilterContentDbConn;
	std::string strShardDbConn;

	int nServerID;

	BYTE btMaxCharLevel;
	BYTE btMaxPetLevel;
	DWORD dwMaxChinaMasteryLevel;
	DWORD dwMaxEuropeMasteryLevel;

	bool bBypassRatesLimit;
	bool bEnableNullInstanceFix;
	bool bDisableGreenBook;
	bool bRedirectMsgBoxes;
	bool bDisableQuestRaiseEventMsg;
	bool bDisableRefDungeonNotFoundMsg;
};


struct SFlagWorldCustomConfig
{
	std::string strFlagWorldKillRewardCodename;
	BYTE btFlagWorldKillRewardCount;

	std::string strFlagWorldWinRewardCodename;
	BYTE btFlagWorldWinRewardCount;
};

struct SBattleArenaCustomConfig
{
	std::string strBattleArenaRewardCodename;

	//Guild & job - win
	BYTE btBattleArenaGuildAndJobWinRewardCount;
	//Guild & job - lose
	BYTE btBattleArenaGuildAndJobLoseRewardCount;
	//Party & random - win
	BYTE btBattleArenaPartyAndRandomWinRewardCount;
	//Party & random - lose
	BYTE btBattleArenaPartyAndRandomLoseRewardCount;
};

struct SPKCustomConfig
{
	BYTE btMinLevel;
	BYTE btMinLevelForItemDrop;
	bool bDisablePkAttack;

};

struct SJobCustomConfig
{
	BYTE btMaxLevel;
	bool bDisableJobNpcSpawn;
	BYTE btJobCaveApLevel;
	bool bEnableJobFriendlyFire;
	bool bDisableJobFriendlyFirePkPenalty;
	bool bEnableTradeCountLimit;
	int nDailyTradeCountLimitHwid;
	int nDailyTradeCountLimitCharID;
	BYTE btLogoutDelaySecs;
	bool bEnableInstanceTradeGoodsDropOnDc;
	int nJobLeavePenaltySec;
};

struct SGuildCustomConfig
{
	BYTE btMaxUnionChatPlayers;
	BYTE btMinGuildLevelForMercenarySpawn;
	bool bAllowNonGmMercenarySpawn;
	bool bDisableGrantNameRestriction;
	bool bDisableLeaveTimePenalty;
	bool bDisableDisbandTimePenalty;
};

struct SAlchemyCustomConfig
{
	BYTE btMinItemLevelForAstralToTakeEffect;
	BYTE btItemLevelForAstralRecovery;
};

struct SAcademyCustomConfig
{
	BYTE btCreationLevelRequirement;
	DWORD dwCreationGoldRequirement;
	BYTE btMaxSubMentors;
	BYTE btMaxApprentices;
	BYTE btSubMentorLevelRequirement;
	BYTE btApprenticeLevelRequirement;
	DWORD dwDisbandPenaltySeconds;
};

struct SRegionRestrictionCustomConfig
{
	bool bEnableHideNameRegions;
};

struct SMonsterCustomConfig
{
	bool bDisableGiantSpawn;
	bool bEnableUniqueKillHook;
};

struct SDebugConfig
{
	bool bDebugPrivilege;
	bool bDebuggerPresent;
	bool bTopLevelExceptionHook;
	bool bMinidumpOnTopLevelException;
	bool bDisableEndlessLoopChecker;
	bool bLogLastNetMsgs;
};

struct SNPCConfig
{
	BYTE btMaxLevelForTeleportAtDeathPosOrRecallPoint;
};

struct SMiscConfig
{
	BYTE btMaxLevelForRessurectAtSamePos;
	bool bDisableAmmoConsumption;

	//25.01.2022
	bool bAutoRepairHammerEnable;
	std::string strAutoRepairHammerCodeName;
	int nAutoRepairHammerMinItemDur;
	bool bAutoRepairHammerRequirePremium;

	bool bEnableStaticWeatherTime;
	WORD wStaticWeatherTimeMoonPhase;
	BYTE btStaticWeatherTimeHour;
	BYTE btStaticWeatherTimeMinute;

	bool bEnableStaticWeatherType;

	bool bEnableStaticWeatherCond;
	BYTE btStaticWeatherCondType;
	BYTE btStaticWeatherCondIntensity;

	int nMaxGoldReward;
	float fSamePartyHwidExpModForCH;
	float fSamePartyHwidExpModForEU;
	int nSamePartyHwidExpModMaxLvlDiff;

	std::wstring strMultiShardSrvTag;


};

struct SPetConfig
{
	BYTE btGrabPetInventorySize;
	BYTE btGrabPetMaxInventorySize;
};

struct SFilterDependent
{
	bool bEnableFortKillCountMsg;
};

struct SWinterEventConfig
{
	std::string rngStrEventRewards[35];
};

struct SDwCaveEntryTimeConfig
{
public:
	int nOpenHour;
	int nOpenMinute;
	int nCloseHour;
	int nCloseMinute;
};

struct SDwCaveConfig
{
public:
	
	bool bRequireJob;
	BYTE btRequireLevel;
	bool bEnableTimeRestriction;
	std::string strJobSuitRequiredToEnter;
	std::string strLevelTooLowToEnter;
	std::string strCannotEnterAtThisTime;

	std::list<SDwCaveEntryTimeConfig> lstEntryTimes;
	
};

struct SDropConfig
{
public:
	BYTE btAlchemyTabletProbGroupCount;
	BYTE btAlchemyMagicStoneProbGroupCount;
	BYTE btAlchemyAttrStoneProbGroupCount;
	float fEuroDropRateMod;
	float fChGoldDropAmountMul;
	float fEuGoldDropAmountMul;
};


class CConfigMgr
{
private:
	CConfigMgr();

	static SGameServerConfig* s_pstGameServerConfig;
	static SFlagWorldCustomConfig* s_pstFlagWorldConfig;
	static SBattleArenaCustomConfig* s_pstBattleArenaConfig;
	static SPKCustomConfig* s_pstPKConfig;
	static SJobCustomConfig* s_pstJobConfig;
	static SGuildCustomConfig* s_pstGuildConfig;
	static SAlchemyCustomConfig* s_pstAlchemyConfig;
	static SAcademyCustomConfig* s_pstAcademyConfig;
	static SRegionRestrictionCustomConfig* s_pstRegionRestrictionConfig;
	static SMonsterCustomConfig* s_pstMonsterConfig;
	static SDebugConfig* s_pstDebugConfig;
	static SNPCConfig* s_pstNpcConfig;
	static SMiscConfig* s_pstMiscConfig;
	static SPetConfig* s_pstPetConfig;
	static SFilterDependent* s_pstFilterDepConfig;
	static SWinterEventConfig* s_pstWinterEventConfig;
	static SDwCaveConfig* s_pstDwCaveConfig;
	static SDropConfig* s_pstDropConfig;

	static __DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST s_CustomNpcInteractions;

public:
	static void Initialize();
	static bool LoadIniSettings();
	static bool LoadBasicConfigSettings();
	static bool LoadDbSettings();

	static SGameServerConfig* GetGameServerConfig();
	static SFlagWorldCustomConfig* GetFlagWorldConfig();
	static SBattleArenaCustomConfig* GetBattleArenaConfig();
	static SPKCustomConfig* GetPKConfig();
	static SJobCustomConfig* GetJobConfig();
	static SGuildCustomConfig* GetGuildConfig();
	static SAlchemyCustomConfig* GetAlchemyConfig();
	static SAcademyCustomConfig* GetAcademyConfig();
	static SRegionRestrictionCustomConfig* GetRegionRestrictionConfig();
	static SMonsterCustomConfig* GetMonsterConfig();
	static SDebugConfig* GetDebugConfig();
	static SNPCConfig* GetNpcConfig();
	static SMiscConfig* GetMiscConfig();
	static SPetConfig* GetPetConfig();
	static SFilterDependent* GetFilterDepConfig();
	static SWinterEventConfig* GetWinterEventConfig();
	static SDwCaveConfig* GetDwCaveConfig();
	static SDropConfig* GetDropConfig();

	static __DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST& GetCustomNpcInteractions();
};