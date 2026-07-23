#pragma once
#include "pch.h"
#include "DbTriggerActionDBSet.h"
#include "../SilkAddonLib/DbTriggerActionsDef.h"

class CMsgStreamBuffer;

class CDbTriggerActions
{
private:
	static bool s_bIsRunning;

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

	static DWORD WINAPI DbPullThreadWorker(LPVOID lpParam);

	static CMsgStreamBuffer* BuildGameServerMsg(E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType, void* pDTO);

	//Database -> Delivery queue pump (slow), done by own thread.
	static bool GetDeliveryDamage();
	static bool GetDeliveryItems();
	static bool GetDeliveryGold();
	static bool GetDeliveryTeleports();
	static bool GetDeliverySkillPoints();
	static bool GetDeliveryExperience();
	static bool GetDeliveryCharReload();
	static bool GetDeliveryPvpState();
	static bool GetDeliveryStatPoints();
	static bool GetDeliveryHwanLevel();
	static bool GetDeliveryMobSpawnsNearPlayer();
	static bool GetDeliveryMobSpawnsAtPos();
	static bool GetDeliveryBuffs();
	static bool GetDeliveryBerserker();
	static bool GetDeliverySilk();
	static bool GetDeliveryItemMutation();
	static bool GetDeliveryTeleportToTown();
	static bool GetDeliveryTeleportAllToTown();
	static bool GetDeliveryDeleteItem();
	static bool GetDeliveryItemPlus();
	static bool GetDeliveryItemAddMagParam();
	static bool GetDeliveryItemAddRandMagOpt();
	static bool GetDeliveryItemRandMagOptValues();
	static bool GetDeliveryGrantNames();
	static bool GetDeliveryDisconnect();
	static bool GetDeliveryResetStatPoints();
	static bool GetDeliveryCloth();
	static bool GetDeliveryCharIcons();
	static bool GetDeliveryInvExpand();

	template<typename TRecord>
	static bool BroadcastToGsAndClearFromFromDb(E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType, TRecord stRecord)
	{
		CMsgStreamBuffer* pMsg = BuildGameServerMsg(eType, &stRecord);
		CShardNetManager::BroadcastMsgToGameServers(pMsg);

		CDbTriggerActionDBSet* pDbTriggerActionsDbSet = CDbMgr::GetDbTriggerActionDbSet();
		pDbTriggerActionsDbSet->DeleteInstantDeliveryRecords(eType, stRecord.nID);
		return true;
	}
public:

	static void Setup();
};