#pragma once
#include "pch.h"
#include "../SilkCommonLib/IniReader.h"
#include "DbMgr.h"

struct SShardManagerConfig
{
	std::string strAddonDbConn;
	std::string strFilterContentDbConn;
	std::string strShardDbConn;
	int nServerID;
	bool bEnablePartyMatchingDcFix;

	BYTE btMaxCharsPerAccount;
};

struct SDbTriggerActionsConfig
{
	int nDbPollInterval;
	bool bDeliverDamage;
	bool bDeliverItems;
	bool bDeliverGold;
	bool bDeliverTeleports;
	bool bDeliverSkillPoints;
	bool bDeliverExperience;
	bool bDeliverCharReload;
	bool bDeliverPvpState;
	bool bDeliverStatPoints;
	bool bDeliverHwanLevel;
	bool bDeliverMobSpawnNearPlayer;
	bool bDeliverMobSpawnAtPos;
	bool bDeliverBuffs;
	bool bDeliverZerk;
	bool bDeliverSilk;
	bool bDeliverItemMutation;
	bool bDeliverTeleportToTown;
	bool bDeliverTeleportAllToTown;
	bool bDeliverDeleteItem;
	bool bDeliverItemPlus;
	bool bDeliverItemAddMagParam;
	bool bDeliverItemAddRandomMagParams;
	bool bDeliverItemRandomizeMagParamValues;
	bool bDeliverGrantName;
	bool bDeliverDisconnect;
	bool bDeliverResetStatPoints;
	bool bDeliverCloth;
	bool bDeliverCharIcons;
	bool bDeliverInvExpand;

	bool bEnableDelayReportMsg;
};

struct SPartyConfig
{
	BYTE btMaxAutoSharePtMemberCount;
	BYTE btMaxFreeForAllPtMemberCount;
	BYTE btBattleArenaPartyMemberReqCount;
};

struct SPetConfig
{
	BYTE btGrabPetMaxInventorySize;
};



class CConfigMgr
{
private:
	CConfigMgr();

	static SShardManagerConfig* s_pstShardManagerConfig;
	static SDbTriggerActionsConfig* s_pstDbTriggerActionsConfig;
	static SPartyConfig* s_pstPartyConfig;
	static SPetConfig* s_pstPetConfig;

public:
	static void Initialize();
	static bool LoadIniSettings();

	static SShardManagerConfig* GetShardManagerConfig();
	static SDbTriggerActionsConfig* GetDbTriggerActionsConfig();
	static SPartyConfig* GetPartyConfig();
	static SPetConfig* GetPetConfig();
};