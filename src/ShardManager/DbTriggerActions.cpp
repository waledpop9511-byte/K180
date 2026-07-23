#include "pch.h"
#include "DbTriggerActions.h"
#include "ShardNetManager.h"
#include "MsgStreamBuffer.h"
#include "DbTriggerActionDBSet.h"
#include "DbMgr.h"
#include "MiscDBSet.h"
#include "ConfigMgr.h"
#include "ShardManager.h"
#include "ClientManager.h"

#include "../SilkAddonLib/DbTriggerActionsHelper.h"

__QUEUE_INSTANT_DMG_RECORD							CDbTriggerActions::s_qInstantDmg;
__QUEUE_INSTANT_ITEM_RECORD							CDbTriggerActions::s_qInstantItems;
__QUEUE_INSTANT_GOLD_RECORD							CDbTriggerActions::s_qInstantGold;
__QUEUE_INSTANT_TELEPORT_RECORD						CDbTriggerActions::s_qInstantTeleport;
__QUEUE_INSTANT_SKILL_POINT_RECORD					CDbTriggerActions::s_qInstantSkillPoint;
__QUEUE_INSTANT_EXPERIENCE_RECORD					CDbTriggerActions::s_qInstantExperience;
__QUEUE_INSTANT_CHAR_RELOAD_RECORD					CDbTriggerActions::s_qInstantCharReload;
__QUEUE_INSTANT_PVP_STATE_RECORD					CDbTriggerActions::s_qInstantPvpState;
__QUEUE_INSTANT_STAT_POINT_RECORD					CDbTriggerActions::s_qInstantStatPoint;
__QUEUE_INSTANT_HWAN_LEVEL_RECORD					CDbTriggerActions::s_qInstantHwan;
__QUEUE_INSTANT_MOB_SPAWN_NEAR_PLAYER_RECORD		CDbTriggerActions::s_qInstantMobSpawnNearPlayer;
__QUEUE_INSTANT_MOB_SPAWN_AT_POS_RECORD				CDbTriggerActions::s_qInstantMobSpawnAtPos;
__QUEUE_INSTANT_BUFFS_RECORD						CDbTriggerActions::s_qInstantBuffs;
__QUEUE_INSTANT_ZERK_RECORD							CDbTriggerActions::s_qInstantZerk;
__QUEUE_INSTANT_SILK_RECORD							CDbTriggerActions::s_qInstantSilk;
__QUEUE_INSTANT_ITEM_MUTATION_RECORD				CDbTriggerActions::s_qInstantItemMutation;
__QUEUE_INSTANT_TELEPORT_TO_TOWN_RECORD				CDbTriggerActions::s_qInstantTeleportToTown;
__QUEUE_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD			CDbTriggerActions::s_qInstantTeleportAllToTown;
__QUEUE_INSTANT_ITEM_DELETE_RECORD					CDbTriggerActions::s_qInstantItemDelete;
__QUEUE_INSTANT_ITEM_SET_PLUS_RECORD				CDbTriggerActions::s_qInstantItemSetPlus;
__QUEUE_INSTANT_ITEM_ADD_MAG_PARAM_RECORD			CDbTriggerActions::s_qInstantItemAddMagParam;
__QUEUE_INSTANT_ITEM_ADD_RANDOM_MAG_OPTS_RECORD		CDbTriggerActions::s_qInstantItemAddRandomMagOpts;
__QUEUE_INSTANT_ITEM_RAND_MAG_PARAM_VALUES_RECORD	CDbTriggerActions::s_qInstantItemRandMagParamValues;
__QUEUE_INSTANT_GRANT_NAME_RECORD					CDbTriggerActions::s_qInstantGrantName;
__QUEUE_INSTANT_DISCONNECT_RECORD					CDbTriggerActions::s_qInstantDisconnect;
__QUEUE_INSTANT_RESET_STAT_POINTS_RECORD			CDbTriggerActions::s_qInstantResetStatPoints;
__QUEUE_INSTANT_CLOTH_RECORD						CDbTriggerActions::s_qInstantCloth;
__QUEUE_INSTANT_CHAR_ICONS_RECORD					CDbTriggerActions::s_qInstantCharIcons;
__QUEUE_INSTANT_INV_EXPAND_RECORD					CDbTriggerActions::s_qInstantInvExpand;

bool CDbTriggerActions::s_bIsRunning;

void CDbTriggerActions::Setup()
{
	s_bIsRunning = true;
	CreateThread(NULL, 0, CDbTriggerActions::DbPullThreadWorker, NULL, 0, NULL);

	LOG_WRITE(LOG_NORMAL, "%s - db pull thread created\n", __FUNCTION__);
}



//TODO: add config (copy from cfg mgr of gs)
DWORD WINAPI CDbTriggerActions::DbPullThreadWorker(LPVOID lpParam)
{
	SDbTriggerActionsConfig* pstCfg = CConfigMgr::GetDbTriggerActionsConfig();
	CMiscDBSet* pMiscDbSet = CDbMgr::GetMiscDbSet();
	CDbTriggerActionDBSet* pDbTriggerActionsDbSet = CDbMgr::GetDbTriggerActionDbSet();

	while (s_bIsRunning)
	{
		Sleep(pstCfg->nDbPollInterval);

		//Can only deliver when all gameserver server cords are active.
		if (!CShardManager::IsAllGameServerCordActive())
			continue;

		if (pstCfg->bDeliverDamage)
		{
			try
			{
				CDbTriggerActions::GetDeliveryDamage();

				while (s_qInstantDmg.size() > 0)
				{
					SInstantDmgDbRecord stRecord = s_qInstantDmg.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantDmgDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Damage, stRecord);
					}

					s_qInstantDmg.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on dmg delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItems)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItems();

				while (s_qInstantItems.size() > 0)
				{
					SInstantItemDbRecord stRecord = s_qInstantItems.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Item, stRecord);
					}

					s_qInstantItems.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverGold)
		{
			try
			{
				CDbTriggerActions::GetDeliveryGold();

				while (s_qInstantGold.size() > 0)
				{
					SInstantGoldDbRecord stRecord = s_qInstantGold.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantGoldDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Gold, stRecord);
					}

					s_qInstantGold.pop_front();
				}

			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on gold delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverTeleports)
		{
			try
			{
				CDbTriggerActions::GetDeliveryTeleports();

				while (s_qInstantTeleport.size() > 0)
				{
					SInstantTeleportDbRecord stRecord = s_qInstantTeleport.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantTeleportDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Teleport, stRecord);
					}

					s_qInstantTeleport.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on teleports delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverSkillPoints)
		{
			try
			{
				CDbTriggerActions::GetDeliverySkillPoints();
				while (s_qInstantSkillPoint.size() > 0)
				{
					SInstantSkillPointDbRecord stRecord = s_qInstantSkillPoint.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantSkillPointDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::SkillPoint, stRecord);
					}

					s_qInstantSkillPoint.pop_front();
				}
	
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on skill point delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverExperience)
		{
			try
			{
				CDbTriggerActions::GetDeliveryExperience();

				while (s_qInstantExperience.size() > 0)
				{
					SInstantExperienceDbRecord stRecord = s_qInstantExperience.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantExperienceDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Experience, stRecord);
					}

					s_qInstantExperience.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on experience delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverCharReload)
		{
			try
			{
				CDbTriggerActions::GetDeliveryCharReload();

				while (s_qInstantCharReload.size() > 0)
				{
					SInstantCharReloadDbRecord stRecord = s_qInstantCharReload.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantCharReloadDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::CharReload, stRecord);
					}

					s_qInstantCharReload.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on char reload delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverPvpState)
		{
			try
			{
				CDbTriggerActions::GetDeliveryPvpState();

				while (s_qInstantPvpState.size() > 0)
				{
					SInstantPvpStateDbRecord stRecord = s_qInstantPvpState.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantPvpStateDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::PvpState, stRecord);
					}

					s_qInstantPvpState.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on pvp state delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverStatPoints)
		{
			try
			{
				CDbTriggerActions::GetDeliveryStatPoints();

				while (s_qInstantStatPoint.size() > 0)
				{
					SInstantStatPointDbRecord stRecord = s_qInstantStatPoint.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantStatPointDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::StatPoint, stRecord);
					}

					s_qInstantStatPoint.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on stat points delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverHwanLevel)
		{
			try
			{
				CDbTriggerActions::GetDeliveryHwanLevel();
	
				while (s_qInstantHwan.size() > 0)
				{
					SInstantHwanLevelDbRecord stRecord = s_qInstantHwan.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantHwanLevelDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::HwanLevel, stRecord);
					}

					s_qInstantHwan.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on hwan level delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverMobSpawnNearPlayer)
		{
			try
			{
				CDbTriggerActions::GetDeliveryMobSpawnsNearPlayer();

				while (s_qInstantMobSpawnNearPlayer.size() > 0)
				{
					SInstantMobSpawnNearPlayerDbRecord stRecord = s_qInstantMobSpawnNearPlayer.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantMobSpawnNearPlayerDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnNearPlayer, stRecord);
					}

					s_qInstantMobSpawnNearPlayer.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on mob spawn near player delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverMobSpawnAtPos)
		{
			try
			{
				CDbTriggerActions::GetDeliveryMobSpawnsAtPos();

				while (s_qInstantMobSpawnAtPos.size() > 0)
				{
					SInstantMobSpawnAtPosDbRecord stRecord = s_qInstantMobSpawnAtPos.front();

					CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantMobSpawnAtPosDbRecord>(
						E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnAtPos, stRecord);

					s_qInstantMobSpawnAtPos.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on mob spawn at pos delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverBuffs)
		{
			try
			{
				CDbTriggerActions::GetDeliveryBuffs();

				while (s_qInstantBuffs.size() > 0)
				{
					SInstantBuffsDbRecord stRecord = s_qInstantBuffs.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantBuffsDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Buffs, stRecord);
					}

					s_qInstantBuffs.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on buffs delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverZerk)
		{
			try
			{
				CDbTriggerActions::GetDeliveryBerserker();
				while (s_qInstantZerk.size() > 0)
				{
					SInstantZerkDbRecord stRecord = s_qInstantZerk.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantZerkDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Berserker, stRecord);
					}

					s_qInstantZerk.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on zerk delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverSilk)
		{
			try
			{
				CDbTriggerActions::GetDeliverySilk();

				while (s_qInstantSilk.size() > 0)
				{
					SInstantSilkDbRecord stRecord = s_qInstantSilk.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantSilkDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Silk, stRecord);
					}

					s_qInstantSilk.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on silk delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItemMutation)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItemMutation();

				while (s_qInstantItemMutation.size() > 0)
				{
					SInstantItemMutationDbRecord stRecord = s_qInstantItemMutation.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemMutationDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ItemMutation, stRecord);
					}

					s_qInstantItemMutation.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item mutation delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverTeleportToTown)
		{
			try
			{
				CDbTriggerActions::GetDeliveryTeleportToTown();

				while (s_qInstantTeleportToTown.size() > 0)
				{
					SInstantTeleportToTownDbRecord stRecord = s_qInstantTeleportToTown.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantTeleportToTownDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::TeleportToTown, stRecord);
					}

					s_qInstantTeleportToTown.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on teleport to town delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverTeleportAllToTown)
		{
			try
			{
				CDbTriggerActions::GetDeliveryTeleportAllToTown();

				while (s_qInstantTeleportAllToTown.size() > 0)
				{
					SInstantTeleportAllToTownDbRecord stRecord = s_qInstantTeleportAllToTown.front();

					CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantTeleportAllToTownDbRecord>(
						E_INSTANT_DELIVERY_RECORD_TYPE::TeleportAllToTown, stRecord);

					s_qInstantTeleportAllToTown.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on teleport all to town delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverDeleteItem)
		{
			try
			{
				CDbTriggerActions::GetDeliveryDeleteItem();
	
				while (s_qInstantItemDelete.size() > 0)
				{
					SInstantDeleteItemDbRecord stRecord = s_qInstantItemDelete.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantDeleteItemDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::DeleteItem, stRecord);
					}

					s_qInstantItemDelete.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on delete item delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItemPlus)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItemPlus();

				while (s_qInstantItemSetPlus.size() > 0)
				{
					SInstantItemPlusDeliveryDbRecord stRecord = s_qInstantItemSetPlus.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemPlusDeliveryDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ItemPlus, stRecord);
					}

					s_qInstantItemSetPlus.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item plus delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItemAddMagParam)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItemAddMagParam();

				while (s_qInstantItemAddMagParam.size() > 0)
				{
					SInstantItemAddMagParamDbRecord stRecord = s_qInstantItemAddMagParam.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemAddMagParamDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddMagParam, stRecord);
					}

					s_qInstantItemAddMagParam.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item add mag param delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItemAddRandomMagParams)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItemAddRandMagOpt();
	
				while (s_qInstantItemAddRandomMagOpts.size() > 0)
				{
					SInstantItemAddRandomMagOptsDbRecord stRecord = s_qInstantItemAddRandomMagOpts.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemAddRandomMagOptsDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddRandomMagParams, stRecord);
					}

					s_qInstantItemAddRandomMagOpts.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item add rand mag params delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverItemRandomizeMagParamValues)
		{
			try
			{
				CDbTriggerActions::GetDeliveryItemRandMagOptValues();

				while (s_qInstantItemRandMagParamValues.size() > 0)
				{
					SInstantItemRandomizeMagParamValuesDbRecord stRecord = s_qInstantItemRandMagParamValues.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantItemRandomizeMagParamValuesDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ItemRandomizeMagParamValues, stRecord);
					}

					s_qInstantItemRandMagParamValues.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on item randomize mag param values delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverGrantName)
		{
			try
			{
				CDbTriggerActions::GetDeliveryGrantNames();

				while (s_qInstantGrantName.size() > 0)
				{
					SInstantGrantNameDbRecord stRecord = s_qInstantGrantName.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantGrantNameDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::GrantName, stRecord);
					}

					s_qInstantGrantName.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on grant name delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverDisconnect)
		{
			try
			{
				CDbTriggerActions::GetDeliveryDisconnect();

				while (s_qInstantDisconnect.size() > 0)
				{
					SInstantDisconnectDbRecord stRecord = s_qInstantDisconnect.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantDisconnectDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::Disconnect, stRecord);
					}

					s_qInstantDisconnect.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on disconnect delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverResetStatPoints)
		{
			try
			{
				CDbTriggerActions::GetDeliveryResetStatPoints();

				while (s_qInstantResetStatPoints.size() > 0)
				{
					SInstantStatPointResetDbRecord stRecord = s_qInstantResetStatPoints.front();

					if (g_pCClientManager->IsCharOnlineByCharID(stRecord.nCharID))
					{
						CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantStatPointResetDbRecord>(
							E_INSTANT_DELIVERY_RECORD_TYPE::ResetStatPoints, stRecord);
					}

					s_qInstantResetStatPoints.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on stat points reset delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverCloth)
		{
			try
			{
				CDbTriggerActions::GetDeliveryCloth();

				while (s_qInstantCloth.size() > 0)
				{
					SInstantClothDbRecord stRecord = s_qInstantCloth.front();

					CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantClothDbRecord>(
						E_INSTANT_DELIVERY_RECORD_TYPE::Cloth , stRecord);

					s_qInstantCloth.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on cloth delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverCharIcons)
		{
			try
			{
				CDbTriggerActions::GetDeliveryCharIcons();

				while (s_qInstantCharIcons.size() > 0)
				{
					SInstantCharIconDbRecord stRecord = s_qInstantCharIcons.front();

					CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantCharIconDbRecord>(
						E_INSTANT_DELIVERY_RECORD_TYPE::CharIcon, stRecord);

					s_qInstantCharIcons.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on char icon delivery\n", __FUNCTION__);
			}
		}

		if (pstCfg->bDeliverInvExpand)
		{
			try
			{
				CDbTriggerActions::GetDeliveryInvExpand();

				while (s_qInstantInvExpand.size() > 0)
				{
					SInstantInvExpandDbRecord stRecord = s_qInstantInvExpand.front();

					CDbTriggerActions::BroadcastToGsAndClearFromFromDb<SInstantInvExpandDbRecord>(
						E_INSTANT_DELIVERY_RECORD_TYPE::InvExpand, stRecord
					);

					s_qInstantInvExpand.pop_front();
				}
			}
			catch (...)
			{
				LOG_WRITE(LOG_ERROR, "%s - exception on inv expand delivery", __FUNCTION__);
			}
		}
	}

	return 0;
}

CMsgStreamBuffer* CDbTriggerActions::BuildGameServerMsg(E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType, void* pDTO)
{
	CMsgStreamBuffer* pMsg = CShardNetManager::AllocMsgForGS();
	pMsg->SetMsgID(MSGID_SM_TO_GS);

	pMsg->Write<BYTE>(0x05);
	pMsg->Write<E_INSTANT_DELIVERY_RECORD_TYPE::Enum>(eType);
	
	int nSize = CDbTriggerActionsHelper::GetDtoSize(eType);
	pMsg->Write((BYTE*)pDTO, nSize);

	return pMsg;
}

bool CDbTriggerActions::GetDeliveryDamage()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_DMG_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantDmgRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_DMG_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_DMG_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantDmgDbRecord stItem = *itCur;

			s_qInstantDmg.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}



bool CDbTriggerActions::GetDeliveryItems()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantItemRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ITEM_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemDbRecord stItem = *itCur;

			s_qInstantItems.push_back(stItem);
			
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryGold()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_GOLD_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantGoldRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_GOLD_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_GOLD_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantGoldDbRecord stItem = *itCur;

			s_qInstantGold.push_back(stItem);
			
			++itCur;
		}

	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryTeleports()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_TELEPORT_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantTeleportRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_TELEPORT_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_TELEPORT_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantTeleportDbRecord stItem = *itCur;

			s_qInstantTeleport.push_back(stItem);
			
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliverySkillPoints()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantSkillPointRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_SKILL_POINT_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantSkillPointDbRecord stItem = *itCur;

			s_qInstantSkillPoint.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryExperience()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantExperienceRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_EXPERIENCE_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantExperienceDbRecord stItem = *itCur;

			s_qInstantExperience.push_back(stItem);
			
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryCharReload()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantCharReloadRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_CHAR_RELOAD_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantCharReloadDbRecord stItem = *itCur;

			s_qInstantCharReload.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}


bool CDbTriggerActions::GetDeliveryPvpState()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST lstRecords;
	if (!pDbSet->GetInstantPvpStateRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_PVP_STATE_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantPvpStateDbRecord stItem = *itCur;

			s_qInstantPvpState.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryStatPoints()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantStatPointRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_STAT_POINT_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantStatPointDbRecord stItem = *itCur;

			s_qInstantStatPoint.push_back(stItem);
	
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryHwanLevel()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantHwanLevelRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_HWAN_LEVEL_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantHwanLevelDbRecord stItem = *itCur;

			s_qInstantHwan.push_back(stItem);
			
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryMobSpawnsNearPlayer()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantMobSpawnNearPlayerRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_MOB_SPAWN_NEAR_PLAYER_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantMobSpawnNearPlayerDbRecord stItem = *itCur;

			s_qInstantMobSpawnNearPlayer.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryMobSpawnsAtPos()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantMobSpawnAtPosRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_MOB_SPAWN_AT_POS_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantMobSpawnAtPosDbRecord stItem = *itCur;

			s_qInstantMobSpawnAtPos.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryBuffs()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_BUFFS_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantBuffsRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_BUFFS_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_BUFFS_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantBuffsDbRecord stItem = *itCur;

			s_qInstantBuffs.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryBerserker()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ZERK_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantZerkRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ZERK_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ZERK_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantZerkDbRecord stItem = *itCur;

			s_qInstantZerk.push_back(stItem);
			
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliverySilk()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_SILK_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantSilkRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_SILK_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_SILK_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantSilkDbRecord stItem = *itCur;

			s_qInstantSilk.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}

bool CDbTriggerActions::GetDeliveryItemMutation()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantItemMutationRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_MUTATION_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemMutationDbRecord stItem = *itCur;

			s_qInstantItemMutation.push_back(stItem);
		
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryTeleportToTown()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantTeleportToTownRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_TELEPORT_TO_TOWN_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantTeleportToTownDbRecord stItem = *itCur;

			s_qInstantTeleportToTown.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryTeleportAllToTown()
{
#define CGOBJPC_LST_IT std::list<CGObjPC*>::iterator

	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantTeleportAllToTownRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_TELEPORT_ALL_TO_TOWN_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantTeleportAllToTownDbRecord stItem = *itCur;

			s_qInstantTeleportAllToTown.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	return true;
}

bool CDbTriggerActions::GetDeliveryDeleteItem()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_DELETE_ITEM_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantDeleteItemRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_DELETE_ITEM_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_DELETE_ITEM_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantDeleteItemDbRecord stItem = *itCur;

			s_qInstantItemDelete.push_back(stItem);
	
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}

bool CDbTriggerActions::GetDeliveryItemPlus()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_PLUS_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantItemPlusRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ITEM_PLUS_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_PLUS_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemPlusDeliveryDbRecord stItem = *itCur;

			s_qInstantItemSetPlus.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}

bool CDbTriggerActions::GetDeliveryItemAddMagParam()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantItemAddMagParamRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_ADD_MAG_PARAM_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemAddMagParamDbRecord stItem = *itCur;

			s_qInstantItemAddMagParam.push_back(stItem);
	
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}


bool CDbTriggerActions::GetDeliveryItemAddRandMagOpt()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantItemAddRandMagOptsRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{

		__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_ADD_RAND_MAG_OPTS_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemAddRandomMagOptsDbRecord stItem = *itCur;

			s_qInstantItemAddRandomMagOpts.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}

bool CDbTriggerActions::GetDeliveryItemRandMagOptValues()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantItemRandMagOptValuesRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_ITEM_RAND_MAG_OPT_VALUES_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantItemRandomizeMagParamValuesDbRecord stItem = *itCur;

			s_qInstantItemRandMagParamValues.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}


bool CDbTriggerActions::GetDeliveryGrantNames()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantGrantNameRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_GRANT_NAME_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantGrantNameDbRecord stItem = *itCur;

			s_qInstantGrantName.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}

bool CDbTriggerActions::GetDeliveryDisconnect()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantDisconnectRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	

	try
	{
		__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_DISCONNECT_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantDisconnectDbRecord stItem = *itCur;

			s_qInstantDisconnect.push_back(stItem);
			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}


	return true;
}


bool CDbTriggerActions::GetDeliveryResetStatPoints()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantStatPointResetRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_STAT_POINT_RESET_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantStatPointResetDbRecord stItem = *itCur;

			s_qInstantResetStatPoints.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}

	

	return true;
}


bool CDbTriggerActions::GetDeliveryCloth()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_CLOTH_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantClothDbRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_CLOTH_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_CLOTH_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantClothDbRecord stItem = *itCur;

			s_qInstantCloth.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}



	return true;
}

bool CDbTriggerActions::GetDeliveryCharIcons()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantCharIconsDbRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_CHAR_ICONS_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantCharIconDbRecord stItem = *itCur;

			s_qInstantCharIcons.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}



	return true;
}

bool CDbTriggerActions::GetDeliveryInvExpand()
{
	CDbTriggerActionDBSet* pDbSet = CDbMgr::GetDbTriggerActionDbSet();

	__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetInstantInvExpandDbRecords(lstRecords))
	{
		LOG_WRITE(LOG_ERROR, "%s - failed to obtain records from DB", __FUNCTION__);
		return false;
	}

	try
	{
		__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST_IT itCur = lstRecords.begin();
		__DBSET_INSTANT_INV_EXPAND_DB_RECORD_LST_IT itEnd = lstRecords.end();

		while (itCur != itEnd)
		{
			SInstantInvExpandDbRecord stItem = *itCur;

			s_qInstantInvExpand.push_back(stItem);

			++itCur;
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - exception on top level", __FUNCTION__);
	}


	return true;
}


