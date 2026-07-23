#pragma once
#include "pch.h"

struct E_INSTANT_DELIVERY_RECORD_TYPE
{
	enum Enum
	{
		Damage,
		Item,
		Gold,
		Teleport,
		SkillPoint,
		Experience,
		CharReload,
		PvpState,
		StatPoint,
		HwanLevel,
		MobSpawnNearPlayer,
		MobSpawnAtPos,
		Buffs,
		Berserker,
		Silk,
		ItemMutation,
		TeleportToTown,
		TeleportAllToTown,
		DeleteItem,
		ItemPlus,
		ItemAddMagParam,
		ItemAddRandomMagParams,
		ItemRandomizeMagParamValues,
		GrantName,
		Disconnect,
		ResetStatPoints,
		Cloth,
		CharIcon,
		InvExpand
	};
};

struct SInstantDmgDbRecord
{
	int nID;
	int nCharID;
	int nReasonMask;
	int nAmount;
};

struct SInstantItemDbRecord
{
	int nID;
	int nCharID;
	BYTE btStorageType;
	char szCodename[128];
	int nItemCount;
	BYTE btPlusValue;
	bool bVarianceRand;
	bool bAddMagParams;
	//32*12 == ~ 400
	char szMagParams[512];
};

struct SInstantGoldDbRecord
{
	int nID;
	int nCharID;
	int nAmount;
	bool bShowDeliveryMsg;
};

struct SInstantTeleportDbRecord
{
	int nID;
	int nCharID;
	WORD wWorldLayerID;
	WORD wWorldID;
	WORD wRegionID;
	float fltPosX;
	float fltPosY;
	float fltPosZ;
};

struct SInstantSkillPointDbRecord
{
	int nID;
	int nCharID;
	int nAmount;
};

struct SInstantExperienceDbRecord
{
	int nID;
	int nCharID;
	DWORD64 qwLevelExperience;
	DWORD64 qwSkillExperience;
};

struct SInstantCharReloadDbRecord
{
	int nID;
	int nCharID;
};

struct SInstantPvpStateDbRecord
{
	int nID;
	int nCharID;
	BYTE btState;
};

struct SInstantStatPointDbRecord
{
	int nID;
	int nCharID;
	WORD wFreeStatPoints;
	WORD wStr;
	WORD wInt;
};

struct SInstantHwanLevelDbRecord
{
	int nID;
	int nCharID;
	BYTE btLevel;
};

struct SInstantMobSpawnNearPlayerDbRecord
{
	int nID;
	int nCharID;
	BYTE btType;
	float fltRange;
	DWORD dwRefObjID;
};

struct SInstantMobSpawnAtPosDbRecord
{
	int nID;
	int nServerID;

	WORD wWorldLayerID;
	WORD wWorldID;

	WORD wRegionID;
	float fltPosX;
	float fltPosY;
	float fltPosZ;

	BYTE btMobType;
	float fltRange;
	DWORD dwRefObjID;
};

struct SInstantBuffsDbRecord
{
	int nID;
	int nCharID;
	char szCodeName128[128];
};

struct SInstantZerkDbRecord
{
	int nID;
	int nCharID;
	int nPoints;
};

struct SInstantSilkDbRecord
{
	int nID;
	int nCharID;
	int nSilk;
	int nSilkGift;
	int nSilkPoint;
	bool bSendPacket;
};

struct SInstantItemMutationDbRecord
{
	int nID;
	int nCharID;
	int nSlotIndex;
	char szNewCodeName[128];
};

struct SInstantTeleportToTownDbRecord
{
	int nID;
	int nCharID;
};

struct SInstantTeleportAllToTownDbRecord
{
	int nID;
	WORD wRegionID;
};

struct SInstantDeleteItemDbRecord
{
	int nID;
	int nCharID;
	char szCodeName128[128];
	int nCount;
};

struct SInstantItemPlusDeliveryDbRecord
{
	int nID;
	int nCharID;
	long long nItemID64;
	bool bAppend;
	BYTE btValue;
};

struct SInstantItemAddMagParamDbRecord
{
	int nID;
	int nCharID;
	long long nItemID64;
	int nParamValue;
	int nParamType;
};

struct SInstantItemAddRandomMagOptsDbRecord
{
	int nID;
	int nCharID;
	long long nItemID64;
	int nCount;
};

struct SInstantItemRandomizeMagParamValuesDbRecord
{
	int nID;
	int nCharID;
	long long nItemID64;
};

struct SInstantGrantNameDbRecord
{
	int nID;
	int nCharID;
	char szGrantName12[12];
};

struct SInstantDisconnectDbRecord
{
	int nID;
	int nCharID;
};


struct SInstantStatPointResetDbRecord
{
	int nID;
	int nCharID;
};

struct SInstantClothDbRecord
{
	int nID;
	char szCharName[64];
	BYTE btClothID;
};

struct SInstantCharIconDbRecord
{
	int nID;
	char szCharName[64];
	BYTE btIconType;
	int nRefIconID;
};

struct SInstantInvExpandDbRecord
{
public:
	int nID;
	int nCharID;
	BYTE btExpandBy;
};

//Queues to be consumed by the main process - definitions.
#define __QUEUE_INSTANT_DMG_RECORD							std::deque<SInstantDmgDbRecord>
#define __QUEUE_INSTANT_ITEM_RECORD							std::deque<SInstantItemDbRecord>
#define __QUEUE_INSTANT_GOLD_RECORD							std::deque<SInstantGoldDbRecord>
#define __QUEUE_INSTANT_TELEPORT_RECORD						std::deque<SInstantTeleportDbRecord>
#define __QUEUE_INSTANT_SKILL_POINT_RECORD					std::deque<SInstantSkillPointDbRecord>
#define __QUEUE_INSTANT_EXPERIENCE_RECORD					std::deque<SInstantExperienceDbRecord>
#define __QUEUE_INSTANT_CHAR_RELOAD_RECORD					std::deque<SInstantCharReloadDbRecord>
#define __QUEUE_INSTANT_PVP_STATE_RECORD					std::deque<SInstantPvpStateDbRecord>
#define __QUEUE_INSTANT_STAT_POINT_RECORD					std::deque<SInstantStatPointDbRecord>
#define __QUEUE_INSTANT_HWAN_LEVEL_RECORD					std::deque<SInstantHwanLevelDbRecord>
#define __QUEUE_INSTANT_MOB_SPAWN_NEAR_PLAYER_RECORD		std::deque<SInstantMobSpawnNearPlayerDbRecord>
#define __QUEUE_INSTANT_MOB_SPAWN_AT_POS_RECORD				std::deque<SInstantMobSpawnAtPosDbRecord>
#define __QUEUE_INSTANT_BUFFS_RECORD						std::deque<SInstantBuffsDbRecord>
#define __QUEUE_INSTANT_ZERK_RECORD							std::deque<SInstantZerkDbRecord>
#define __QUEUE_INSTANT_SILK_RECORD							std::deque<SInstantSilkDbRecord>
#define __QUEUE_INSTANT_ITEM_MUTATION_RECORD				std::deque<SInstantItemMutationDbRecord>
#define __QUEUE_INSTANT_TELEPORT_TO_TOWN_RECORD				std::deque<SInstantTeleportToTownDbRecord>
#define __QUEUE_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD			std::deque<SInstantTeleportAllToTownDbRecord>
#define __QUEUE_INSTANT_ITEM_DELETE_RECORD					std::deque<SInstantDeleteItemDbRecord>
#define __QUEUE_INSTANT_ITEM_SET_PLUS_RECORD				std::deque<SInstantItemPlusDeliveryDbRecord>
#define __QUEUE_INSTANT_ITEM_ADD_MAG_PARAM_RECORD			std::deque<SInstantItemAddMagParamDbRecord>
#define __QUEUE_INSTANT_ITEM_ADD_RANDOM_MAG_OPTS_RECORD		std::deque<SInstantItemAddRandomMagOptsDbRecord>
#define __QUEUE_INSTANT_ITEM_RAND_MAG_PARAM_VALUES_RECORD	std::deque<SInstantItemRandomizeMagParamValuesDbRecord>
#define __QUEUE_INSTANT_GRANT_NAME_RECORD					std::deque<SInstantGrantNameDbRecord>
#define __QUEUE_INSTANT_DISCONNECT_RECORD					std::deque<SInstantDisconnectDbRecord>
#define __QUEUE_INSTANT_RESET_STAT_POINTS_RECORD			std::deque<SInstantStatPointResetDbRecord>
#define __QUEUE_INSTANT_CLOTH_RECORD						std::deque<SInstantClothDbRecord>
#define __QUEUE_INSTANT_CHAR_ICONS_RECORD					std::deque<SInstantCharIconDbRecord>
#define __QUEUE_INSTANT_INV_EXPAND_RECORD					std::deque<SInstantInvExpandDbRecord>


//Queues to be consumed by the main process - iterators.
#define __QUEUE_INSTANT_DMG_RECORD_IT							__QUEUE_INSTANT_DMG_RECORD::iterator						
#define __QUEUE_INSTANT_ITEM_RECORD_IT							__QUEUE_INSTANT_ITEM_RECORD::iterator						
#define __QUEUE_INSTANT_GOLD_RECORD_IT							__QUEUE_INSTANT_GOLD_RECORD::iterator						
#define __QUEUE_INSTANT_TELEPORT_RECORD_IT						__QUEUE_INSTANT_TELEPORT_RECORD::iterator					
#define __QUEUE_INSTANT_SKILL_POINT_RECORD_IT					__QUEUE_INSTANT_SKILL_POINT_RECORD::iterator				
#define __QUEUE_INSTANT_EXPERIENCE_RECORD_IT					__QUEUE_INSTANT_EXPERIENCE_RECORD::iterator					
#define __QUEUE_INSTANT_CHAR_RELOAD_RECORD_IT					__QUEUE_INSTANT_CHAR_RELOAD_RECORD::iterator				
#define __QUEUE_INSTANT_PVP_STATE_RECORD_IT						__QUEUE_INSTANT_PVP_STATE_RECORD::iterator					
#define __QUEUE_INSTANT_STAT_POINT_RECORD_IT					__QUEUE_INSTANT_STAT_POINT_RECORD::iterator					
#define __QUEUE_INSTANT_HWAN_LEVEL_RECORD_IT					__QUEUE_INSTANT_HWAN_LEVEL_RECORD::iterator					
#define __QUEUE_INSTANT_MOB_SPAWN_NEAR_PLAYER_RECORD_IT			__QUEUE_INSTANT_MOB_SPAWN_NEAR_PLAYER_RECORD::iterator		
#define __QUEUE_INSTANT_MOB_SPAWN_AT_POS_RECORD_IT				__QUEUE_INSTANT_MOB_SPAWN_AT_POS_RECORD::iterator			
#define __QUEUE_INSTANT_BUFFS_RECORD_IT							__QUEUE_INSTANT_BUFFS_RECORD::iterator						
#define __QUEUE_INSTANT_ZERK_RECORD_IT							__QUEUE_INSTANT_ZERK_RECORD::iterator						
#define __QUEUE_INSTANT_SILK_RECORD_IT							__QUEUE_INSTANT_SILK_RECORD::iterator						
#define __QUEUE_INSTANT_ITEM_MUTATION_RECORD_IT					__QUEUE_INSTANT_ITEM_MUTATION_RECORD::iterator				
#define __QUEUE_INSTANT_TELEPORT_TO_TOWN_RECORD_IT				__QUEUE_INSTANT_TELEPORT_TO_TOWN_RECORD::iterator			
#define __QUEUE_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_IT			__QUEUE_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD::iterator		
#define __QUEUE_INSTANT_ITEM_DELETE_RECORD_IT					__QUEUE_INSTANT_ITEM_DELETE_RECORD::iterator				
#define __QUEUE_INSTANT_ITEM_SET_PLUS_RECORD_IT					__QUEUE_INSTANT_ITEM_SET_PLUS_RECORD::iterator				
#define __QUEUE_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_IT			__QUEUE_INSTANT_ITEM_ADD_MAG_PARAM_RECORD::iterator			
#define __QUEUE_INSTANT_ITEM_ADD_RANDOM_MAG_OPTS_RECORD_IT		__QUEUE_INSTANT_ITEM_ADD_RANDOM_MAG_OPTS_RECORD::iterator	
#define __QUEUE_INSTANT_ITEM_RAND_MAG_PARAM_VALUES_RECORD_IT	__QUEUE_INSTANT_ITEM_RAND_MAG_PARAM_VALUES_RECORD::iterator	
#define __QUEUE_INSTANT_GRANT_NAME_RECORD_IT					__QUEUE_INSTANT_GRANT_NAME_RECORD::iterator					
#define __QUEUE_INSTANT_DISCONNECT_RECORD_IT					__QUEUE_INSTANT_DISCONNECT_RECORD::iterator
#define __QUEUE_INSTANT_RESET_STAT_POINTS_RECORD_IT				__QUEUE_INSTANT_RESET_STAT_POINTS_RECORD::iterator
#define __QUEUE_INSTANT_CLOTH_RECORD_IT							__QUEUE_INSTANT_CLOTH_RECORD::iterator
#define __QUEUE_INSTANT_CHAR_ICONS_IT							__QUEUE_INSTANT_CHAR_ICONS_RECORD::iterator
#define __QUEUE_INSTANT_INV_EXPAND_RECORD_IT					__QUEUE_INSTANT_INV_EXPAND_RECORD::iterator
