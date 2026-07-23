#pragma once
#include "pch.h"
#include "ConfigMgr.h"
#include "../SilkAddonLib/DbTriggerActionsDef.h"

class CAutoCriticalSection;
class CMsgStreamBuffer;

class CDbTriggerActions
{
private:
	//Queues to be consumed by the main process.
	static __QUEUE_INSTANT_DMG_RECORD							s_qInstantDmg;
	static __QUEUE_INSTANT_ITEM_RECORD							s_qInstantItems;
	static __QUEUE_INSTANT_GOLD_RECORD							s_qInstantGold;
	static __QUEUE_INSTANT_TELEPORT_RECORD						s_qInstantTeleport;
	static __QUEUE_INSTANT_SKILL_POINT_RECORD					s_qInstantSkillPoint;
	static __QUEUE_INSTANT_EXPERIENCE_RECORD					s_qInstantExperience;
	static __QUEUE_INSTANT_CHAR_RELOAD_RECORD					s_qInstantCharReload;
	static __QUEUE_INSTANT_PVP_STATE_RECORD						s_qInstantPvpState;
	static __QUEUE_INSTANT_STAT_POINT_RECORD					s_qInstantStatPoint;
	static __QUEUE_INSTANT_HWAN_LEVEL_RECORD					s_qInstantHwan;
	static __QUEUE_INSTANT_MOB_SPAWN_NEAR_PLAYER_RECORD			s_qInstantMobSpawnNearPlayer;
	static __QUEUE_INSTANT_MOB_SPAWN_AT_POS_RECORD				s_qInstantMobSpawnAtPos;
	static __QUEUE_INSTANT_BUFFS_RECORD							s_qInstantBuffs;
	static __QUEUE_INSTANT_ZERK_RECORD							s_qInstantZerk;
	static __QUEUE_INSTANT_SILK_RECORD							s_qInstantSilk;
	static __QUEUE_INSTANT_ITEM_MUTATION_RECORD					s_qInstantItemMutation;
	static __QUEUE_INSTANT_TELEPORT_TO_TOWN_RECORD				s_qInstantTeleportToTown;
	static __QUEUE_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD			s_qInstantTeleportAllToTown;
	static __QUEUE_INSTANT_ITEM_DELETE_RECORD					s_qInstantItemDelete;
	static __QUEUE_INSTANT_ITEM_SET_PLUS_RECORD					s_qInstantItemSetPlus;
	static __QUEUE_INSTANT_ITEM_ADD_MAG_PARAM_RECORD			s_qInstantItemAddMagParam;
	static __QUEUE_INSTANT_ITEM_ADD_RANDOM_MAG_OPTS_RECORD		s_qInstantItemAddRandomMagOpts;
	static __QUEUE_INSTANT_ITEM_RAND_MAG_PARAM_VALUES_RECORD	s_qInstantItemRandMagParamValues;
	static __QUEUE_INSTANT_GRANT_NAME_RECORD					s_qInstantGrantName;
	static __QUEUE_INSTANT_DISCONNECT_RECORD					s_qInstantDisconnect;
	static __QUEUE_INSTANT_RESET_STAT_POINTS_RECORD				s_qInstantResetStatPoints;
	static __QUEUE_INSTANT_CLOTH_RECORD							s_qInstantCloth;
	static __QUEUE_INSTANT_CHAR_ICONS_RECORD					s_qInstantCharIcons;
	static __QUEUE_INSTANT_INV_EXPAND_RECORD					s_qInstantInvExpand;

	static CAutoCriticalSection* s_pQueueLock;

	//Consumption of db records pumped (fast). Done from GS main thread.
	static void ConsumeDamageQueue();
	static void ConsumeItemQueue();
	static void ConsumeGoldQueue();
	static void ConsumeTeleportQueue();
	static void ConsumeSkillPointQueue();
	static void ConsumeExperienceQueue();
	static void ConsumeCharReloadQueue();
	static void ConsumePvpStateQueue();
	static void ConsumeStatPointsQueue();
	static void ConsumeHwanLevelQueue();
	static void ConsumeMobSpawnNearPlayerQueue();
	static void ConsumeMobSpawnAtPosQueue();
	static void ConsumeBuffsQueue();
	static void ConsumeZerkQueue();
	static void ConsumeSilkQueue();
	static void ConsumeItemMutationQueue();
	static void ConsumeTeleportToTownQueue();
	static void ConsumeTeleportAllToTownQueue();
	static void ConsumeItemDeleteQueue();
	static void ConsumeItemPlusQueue();
	static void ConsumeItemAddMagParamQueue();
	static void ConsumeItemAddRandomMagParamValuesQueue();
	static void ConsumeItemRandomizeMagParamValuesQueue();
	static void ConsumeGrantNameQueue();
	static void ConsumeDisconnectQueue();
	static void ConsumeResetStatPointsQueue();
	static void ConsumeClothQueue();
	static void ConsumeCharIconsQueue();
	static void ConsumeInvExpandQueue();
	
public:
	static bool Initialize();

	//NOTE: Creates a db record pump thread to pump data from db into queues.
	static void StartPumpDbRecords();

	//NOTE: Called from the server main process.
	static void ConsumeAll();

	static void PushDeliveryDamage(SInstantDmgDbRecord stRecord);
	static void PushDeliveryItem(SInstantItemDbRecord stRecord);
	static void PushDeliveryGold(SInstantGoldDbRecord stRecord);
	static void PushDeliveryTeleport(SInstantTeleportDbRecord stRecord);
	static void PushDeliverySkillPoint(SInstantSkillPointDbRecord stRecord);
	static void PushDeliveryExperience(SInstantExperienceDbRecord stRecord);
	static void PushDeliveryCharReload(SInstantCharReloadDbRecord stRecord);
	static void PushDeliveryPvpState(SInstantPvpStateDbRecord stRecord);
	static void PushDeliveryStatPoint(SInstantStatPointDbRecord stRecord);
	static void PushDeliveryHwanLevel(SInstantHwanLevelDbRecord stRecord);
	static void PushDeliveryMobSpawnNearPlayer(SInstantMobSpawnNearPlayerDbRecord stRecord);
	static void PushDeliveryMobSpawnAtPos(SInstantMobSpawnAtPosDbRecord stRecord);
	static void PushDeliveryBuff(SInstantBuffsDbRecord stRecord);
	static void PushDeliveryZerk(SInstantZerkDbRecord stRecord);
	static void PushDeliverySilk(SInstantSilkDbRecord stRecord);
	static void PushDeliveryItemMutation(SInstantItemMutationDbRecord stRecord);
	static void PushDeliveryTeleportToTown(SInstantTeleportToTownDbRecord stRecord);
	static void PushDeliveryTeleportAllToTown(SInstantTeleportAllToTownDbRecord stRecord);
	static void PushDeliveryItemDelete(SInstantDeleteItemDbRecord stRecord);
	static void PushDeliveryItemSetPlus(SInstantItemPlusDeliveryDbRecord stRecord);
	static void PushDeliveryItemAddMagParam(SInstantItemAddMagParamDbRecord stRecord);
	static void PushDeliveryItemRandMagOpts(SInstantItemAddRandomMagOptsDbRecord stRecord);
	static void PushDeliveryItemRandMagParamValues(SInstantItemRandomizeMagParamValuesDbRecord stRecord);
	static void PushDeliveryGrantName(SInstantGrantNameDbRecord stRecord);
	static void PushDeliveryDisconnect(SInstantDisconnectDbRecord stRecord);
	static void PushDeliveryResetStatPoints(SInstantStatPointResetDbRecord stRecord);
	static void PushDeliveryCloth(SInstantClothDbRecord stRecord);
	static void PushDeliveryCharIcons(SInstantCharIconDbRecord stRecord);
	static void PushDeliveryInvExpand(SInstantInvExpandDbRecord stRecord);
	static void HandleSmDtoMsg(CMsgStreamBuffer* pMsg);

};