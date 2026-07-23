#include "pch.h"
#include "DbTriggerActions.h"
#include "DbMgr.h"
#include "GObjPC.h"
#include "ObjMgr.h"
#include "ObjMgr.h"
#include "GStorage.h"
#include "GItem.h"
#include "InstanceItem.h"
#include "MsgStreamBuffer.h"
#include "RefDataManager.h"
#include "NetHelper.h"
#include "NetMsgBuilder.h"
#include "MyRegionMgr.h"


#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkAddonLib/DbTriggerActionsHelper.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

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

CAutoCriticalSection* CDbTriggerActions::s_pQueueLock;

template<typename TRecord>
TRecord ParseInstantDeliveryDTO(E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType, CMsgStreamBuffer* pMsg)
{
	int nSize = CDbTriggerActionsHelper::GetDtoSize(eType);

	char* buf = new char[nSize];
	ZeroMemory(buf, nSize);

	pMsg->Read(buf, nSize);

	TRecord stRecord;
	memcpy(&stRecord, buf, nSize);

	delete[] buf;

	return stRecord;
}


bool CDbTriggerActions::Initialize()
{
	s_pQueueLock = new CAutoCriticalSection();
	return true;
}

void CDbTriggerActions::ConsumeAll()
{
	s_pQueueLock->Enter();

	CDbTriggerActions::ConsumeDamageQueue();
	CDbTriggerActions::ConsumeItemQueue();
	CDbTriggerActions::ConsumeGoldQueue();
	CDbTriggerActions::ConsumeTeleportQueue();
	CDbTriggerActions::ConsumeSkillPointQueue();
	CDbTriggerActions::ConsumeExperienceQueue();
	CDbTriggerActions::ConsumeCharReloadQueue();
	CDbTriggerActions::ConsumePvpStateQueue();
	CDbTriggerActions::ConsumeStatPointsQueue();
	CDbTriggerActions::ConsumeHwanLevelQueue();
	CDbTriggerActions::ConsumeMobSpawnNearPlayerQueue();
	CDbTriggerActions::ConsumeMobSpawnAtPosQueue();
	CDbTriggerActions::ConsumeBuffsQueue();
	CDbTriggerActions::ConsumeZerkQueue();
	CDbTriggerActions::ConsumeSilkQueue();
	CDbTriggerActions::ConsumeItemMutationQueue();
	CDbTriggerActions::ConsumeTeleportToTownQueue();
	CDbTriggerActions::ConsumeTeleportAllToTownQueue();
	CDbTriggerActions::ConsumeItemDeleteQueue();
	CDbTriggerActions::ConsumeItemPlusQueue();
	CDbTriggerActions::ConsumeItemAddMagParamQueue();
	CDbTriggerActions::ConsumeItemAddRandomMagParamValuesQueue();
	CDbTriggerActions::ConsumeItemRandomizeMagParamValuesQueue();
	CDbTriggerActions::ConsumeGrantNameQueue();
	CDbTriggerActions::ConsumeDisconnectQueue();
	CDbTriggerActions::ConsumeResetStatPointsQueue();
	CDbTriggerActions::ConsumeClothQueue();
	CDbTriggerActions::ConsumeCharIconsQueue();
	CDbTriggerActions::ConsumeInvExpandQueue();

	s_pQueueLock->Leave();
}

void CDbTriggerActions::StartPumpDbRecords()
{
}


void CDbTriggerActions::HandleSmDtoMsg(CMsgStreamBuffer* pMsg)
{
	E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType = pMsg->Read<E_INSTANT_DELIVERY_RECORD_TYPE::Enum>();

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Damage)
	{
		SInstantDmgDbRecord stRecord = ParseInstantDeliveryDTO<SInstantDmgDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryDamage(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Item)
	{
		SInstantItemDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItem(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Gold)
	{
		SInstantGoldDbRecord stRecord = ParseInstantDeliveryDTO<SInstantGoldDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryGold(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Teleport)
	{
		SInstantTeleportDbRecord stRecord = ParseInstantDeliveryDTO<SInstantTeleportDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryTeleport(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::SkillPoint)
	{
		SInstantSkillPointDbRecord stRecord = ParseInstantDeliveryDTO<SInstantSkillPointDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliverySkillPoint(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Experience)
	{
		SInstantExperienceDbRecord stRecord = ParseInstantDeliveryDTO<SInstantExperienceDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryExperience(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::CharReload)
	{
		SInstantCharReloadDbRecord stRecord = ParseInstantDeliveryDTO<SInstantCharReloadDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryCharReload(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::PvpState)
	{
		SInstantPvpStateDbRecord stRecord = ParseInstantDeliveryDTO<SInstantPvpStateDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryPvpState(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::StatPoint)
	{
		SInstantStatPointDbRecord stRecord = ParseInstantDeliveryDTO<SInstantStatPointDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryStatPoint(stRecord);
		return;
	}


	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::HwanLevel)
	{
		SInstantHwanLevelDbRecord stRecord = ParseInstantDeliveryDTO<SInstantHwanLevelDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryHwanLevel(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnNearPlayer)
	{
		SInstantMobSpawnNearPlayerDbRecord stRecord = ParseInstantDeliveryDTO<SInstantMobSpawnNearPlayerDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryMobSpawnNearPlayer(stRecord);
		return;
	}


	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnAtPos)
	{
		SInstantMobSpawnAtPosDbRecord stRecord = ParseInstantDeliveryDTO<SInstantMobSpawnAtPosDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryMobSpawnAtPos(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Buffs)
	{
		SInstantBuffsDbRecord stRecord = ParseInstantDeliveryDTO<SInstantBuffsDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryBuff(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Berserker)
	{
		SInstantZerkDbRecord stRecord = ParseInstantDeliveryDTO<SInstantZerkDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryZerk(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Silk)
	{
		SInstantSilkDbRecord stRecord = ParseInstantDeliveryDTO<SInstantSilkDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliverySilk(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ItemMutation)
	{
		SInstantItemMutationDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemMutationDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemMutation(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::TeleportToTown)
	{
		SInstantTeleportToTownDbRecord stRecord = ParseInstantDeliveryDTO<SInstantTeleportToTownDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryTeleportToTown(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::TeleportAllToTown)
	{
		SInstantTeleportAllToTownDbRecord stRecord = ParseInstantDeliveryDTO<SInstantTeleportAllToTownDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryTeleportAllToTown(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::DeleteItem)
	{
		SInstantDeleteItemDbRecord stRecord = ParseInstantDeliveryDTO<SInstantDeleteItemDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemDelete(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ItemPlus)
	{
		SInstantItemPlusDeliveryDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemPlusDeliveryDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemSetPlus(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddMagParam)
	{
		SInstantItemAddMagParamDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemAddMagParamDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemAddMagParam(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddRandomMagParams)
	{
		SInstantItemAddRandomMagOptsDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemAddRandomMagOptsDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemRandMagOpts(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ItemRandomizeMagParamValues)
	{
		SInstantItemRandomizeMagParamValuesDbRecord stRecord = ParseInstantDeliveryDTO<SInstantItemRandomizeMagParamValuesDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryItemRandMagParamValues(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::GrantName)
	{
		SInstantGrantNameDbRecord stRecord = ParseInstantDeliveryDTO<SInstantGrantNameDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryGrantName(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Disconnect)
	{
		SInstantDisconnectDbRecord stRecord = ParseInstantDeliveryDTO<SInstantDisconnectDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryDisconnect(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::ResetStatPoints)
	{
		SInstantStatPointResetDbRecord stRecord = ParseInstantDeliveryDTO<SInstantStatPointResetDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryResetStatPoints(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::Cloth)
	{
		SInstantClothDbRecord stRecord = ParseInstantDeliveryDTO<SInstantClothDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryCloth(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::CharIcon)
	{
		SInstantCharIconDbRecord stRecord = ParseInstantDeliveryDTO<SInstantCharIconDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryCharIcons(stRecord);
		return;
	}

	if (eType == E_INSTANT_DELIVERY_RECORD_TYPE::InvExpand)
	{
		SInstantInvExpandDbRecord stRecord = ParseInstantDeliveryDTO<SInstantInvExpandDbRecord>(eType, pMsg);
		CDbTriggerActions::PushDeliveryInvExpand(stRecord);
	}
}

void CDbTriggerActions::PushDeliveryDamage(SInstantDmgDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantDmg.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItem(SInstantItemDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItems.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryGold(SInstantGoldDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantGold.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryTeleport(SInstantTeleportDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantTeleport.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliverySkillPoint(SInstantSkillPointDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantSkillPoint.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryExperience(SInstantExperienceDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantExperience.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryCharReload(SInstantCharReloadDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantCharReload.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryPvpState(SInstantPvpStateDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantPvpState.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryStatPoint(SInstantStatPointDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantStatPoint.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryHwanLevel(SInstantHwanLevelDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantHwan.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryMobSpawnNearPlayer(SInstantMobSpawnNearPlayerDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantMobSpawnNearPlayer.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryMobSpawnAtPos(SInstantMobSpawnAtPosDbRecord stRecord)
{
	s_pQueueLock->Enter();
	s_qInstantMobSpawnAtPos.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryBuff(SInstantBuffsDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantBuffs.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryZerk(SInstantZerkDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantZerk.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliverySilk(SInstantSilkDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantSilk.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemMutation(SInstantItemMutationDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemMutation.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryTeleportToTown(SInstantTeleportToTownDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantTeleportToTown.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryTeleportAllToTown(SInstantTeleportAllToTownDbRecord stRecord)
{
	s_pQueueLock->Enter();
	s_qInstantTeleportAllToTown.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemDelete(SInstantDeleteItemDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemDelete.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemSetPlus(SInstantItemPlusDeliveryDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemSetPlus.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemAddMagParam(SInstantItemAddMagParamDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemAddMagParam.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemRandMagOpts(SInstantItemAddRandomMagOptsDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemAddRandomMagOpts.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryItemRandMagParamValues(SInstantItemRandomizeMagParamValuesDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantItemRandMagParamValues.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryGrantName(SInstantGrantNameDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantGrantName.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryDisconnect(SInstantDisconnectDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantDisconnect.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryResetStatPoints(SInstantStatPointResetDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantResetStatPoints.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryCloth(SInstantClothDbRecord stRecord)
{
	s_pQueueLock->Enter();
	s_qInstantCloth.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::PushDeliveryCharIcons(SInstantCharIconDbRecord stRecord)
{
	s_pQueueLock->Enter();
	s_qInstantCharIcons.push_back(stRecord);
	s_pQueueLock->Leave();
}


void CDbTriggerActions::PushDeliveryInvExpand(SInstantInvExpandDbRecord stRecord)
{
	CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

	if (pPC == NULL)
		return;

	s_pQueueLock->Enter();
	s_qInstantInvExpand.push_back(stRecord);
	s_pQueueLock->Leave();
}

void CDbTriggerActions::ConsumeDamageQueue()
{
	while (s_qInstantDmg.size() > 0)
	{
		SInstantDmgDbRecord stRecord = s_qInstantDmg.front();


		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->DealDamage(stRecord.nReasonMask, stRecord.nAmount);
			}
		}

		//Cleanup.
		s_qInstantDmg.pop_front();
	}
}

void CDbTriggerActions::ConsumeItemQueue()
{
	while (s_qInstantItems.size() > 0)
	{
		SInstantItemDbRecord stRecord = s_qInstantItems.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL && pPC->CanSendMessage())
		{
			//Now parse the mag param values.. dont try too hard, can be surely messed up :)

			std::list<SMagParamAddInfo> lstMagParams;

			//MATTR_STR 3, MATTR_INT 5, MATTR_OTHER 13 
			if (stRecord.bAddMagParams)
			{
				std::stringstream ss(stRecord.szMagParams);

				std::string strLine;
				while (std::getline(ss, strLine, ','))
				{
					std::stringstream ssLine(strLine);

					std::string strParamName;
					int nParamValue;

					ssLine >> strParamName;
					ssLine >> nParamValue;

					SMagParamAddInfo param;
					param.strName = strParamName;
					param.nParamValue = nParamValue;
					param.bUseValue = TRUE;

					lstMagParams.push_back(param);
					//printf("ParamName = %s, Param Value = %d", strParamName.c_str(), nParamValue);
				}
			}

			/* was used for test
			CGStorage* pPcStorage = pPC->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
			CGStorage* pAvatarStorage = pPC->GetStorage(E_STORAGE_TYPE::AVATAR_INVENTORY);
			CGStorage* pChestStorage = pPC->GetStorage(E_STORAGE_TYPE::CHEST);
			printf("pPcStorage = 0x%x, pAvatarStorage = 0x%x, pChestStorage = 0x%x",
				pPcStorage, pAvatarStorage, pChestStorage
			);
			*/
			//need a actual BOOL because of some weird compiler optimizations to use AH instead of AL for bool
			//62789F6D | 0FB6C4                   | MOVZX EAX, AH                           | instead of AL when bool->BOOL ?!
			DWORD dwItemAddResult = pPC->AddItem(stRecord.btStorageType, stRecord.szCodename, stRecord.nItemCount, stRecord.btPlusValue, (BOOL)stRecord.bVarianceRand, lstMagParams);

			if(dwItemAddResult != 1)
				LOG_WRITE(LOG_WARNING, "%s - failed to give item %s to player dbid %d", __FUNCTION__, stRecord.szCodename, stRecord.nCharID);
			
		}

		//Cleanup.
		
		s_qInstantItems.pop_front();
	}
}

void CDbTriggerActions::ConsumeGoldQueue()
{
	while (s_qInstantGold.size() > 0)
	{
		SInstantGoldDbRecord stRecord = s_qInstantGold.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->AddGold(stRecord.nAmount, stRecord.bShowDeliveryMsg);

				//std::vector<CGObjPC*> vNearbyPlayers = CObjMgr::GetPartyMembersNearby(pPC, 1000.0f);
			}
		}

		//Cleanup.
		
		s_qInstantGold.pop_front();
	}
}

void CDbTriggerActions::ConsumeTeleportQueue()
{
	while (s_qInstantTeleport.size() > 0)
	{
		SInstantTeleportDbRecord stRecord = s_qInstantTeleport.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				SPosInfo stPosInfo(stRecord.wRegionID, stRecord.fltPosX, stRecord.fltPosY, stRecord.fltPosZ);
				SWorldID stWorldID(stRecord.wWorldLayerID, stRecord.wWorldID);

				pPC->TeleportTo(stWorldID, stPosInfo);
			}
		}

		//Cleanup.
		
		s_qInstantTeleport.pop_front();
	}
}

void CDbTriggerActions::ConsumeSkillPointQueue()
{
	while (s_qInstantSkillPoint.size() > 0)
	{
		SInstantSkillPointDbRecord stRecord = s_qInstantSkillPoint.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->AddSkillPoints(stRecord.nAmount);
			}
		}

		//Cleanup.
		
		s_qInstantSkillPoint.pop_front();
	}
}

void CDbTriggerActions::ConsumeExperienceQueue()
{
	while (s_qInstantExperience.size() > 0)
	{
		SInstantExperienceDbRecord stRecord = s_qInstantExperience.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->AddExpPoints(stRecord.qwLevelExperience, stRecord.qwSkillExperience);
			}
		}

		//Cleanup.
		
		s_qInstantExperience.pop_front();
	}
}

void CDbTriggerActions::ConsumeCharReloadQueue()
{
	while (s_qInstantCharReload.size() > 0)
	{
		SInstantCharReloadDbRecord stRecord = s_qInstantCharReload.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->TeleportToOwnPos();
			}
		}

		//Cleanup.
		
		s_qInstantCharReload.pop_front();
	}
}

void CDbTriggerActions::ConsumePvpStateQueue()
{
	while (s_qInstantPvpState.size() > 0)
	{
		//g_MyRegionMgr.RessurectAllInRegion(24744);

		SInstantPvpStateDbRecord stRecord = s_qInstantPvpState.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->SetPvpState(stRecord.btState);
			}
		}

		//Cleanup.
		
		s_qInstantPvpState.pop_front();
	}
}

void CDbTriggerActions::ConsumeStatPointsQueue()
{
	while (s_qInstantStatPoint.size() > 0)
	{
		SInstantStatPointDbRecord stRecord = s_qInstantStatPoint.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				//Strength and int can be delivered instantly, without a 'char reload'.
				if (stRecord.wStr > 0 || stRecord.wInt > 0)
					pPC->AddStrInt(stRecord.wStr, stRecord.wInt);

				if (stRecord.wFreeStatPoints > 0)
				{
					WORD wCurFreeStatPoints = pPC->GetCurFreeStatPoints();
					pPC->SetCurFreeStatPoints(wCurFreeStatPoints + stRecord.wFreeStatPoints);
				}
			}
		}

		//Cleanup.
		
		s_qInstantStatPoint.pop_front();
	}
}

void CDbTriggerActions::ConsumeHwanLevelQueue()
{
	while (s_qInstantHwan.size() > 0)
	{
		SInstantHwanLevelDbRecord stRecord = s_qInstantHwan.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->UpdateHwanLevel(stRecord.btLevel);
			}
		}

		//Cleanup.
		
		s_qInstantHwan.pop_front();
	}
}

void CDbTriggerActions::ConsumeMobSpawnNearPlayerQueue()
{
	while (s_qInstantMobSpawnNearPlayer.size() > 0)
	{
		SInstantMobSpawnNearPlayerDbRecord stRecord = s_qInstantMobSpawnNearPlayer.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				CObjMgr::SpawnMonsterNearPlayer(pPC, stRecord.btType, stRecord.fltRange, stRecord.dwRefObjID);
			}
		}

		//Cleanup.
		
		s_qInstantMobSpawnNearPlayer.pop_front();
	}
}

void CDbTriggerActions::ConsumeMobSpawnAtPosQueue()
{
	while (s_qInstantMobSpawnAtPos.size() > 0)
	{
		SInstantMobSpawnAtPosDbRecord stRecord = s_qInstantMobSpawnAtPos.front();

		SPosInfoForMobSpawn* pPosInfo = new SPosInfoForMobSpawn(
			stRecord.wRegionID, stRecord.fltPosX, stRecord.fltPosY, stRecord.fltPosZ
		);

		SWorldID stWorldID(stRecord.wWorldLayerID, stRecord.wWorldID);


		CObjMgr::SpawnMonster(pPosInfo, stRecord.btMobType, stRecord.fltRange, stRecord.dwRefObjID, stWorldID);

		//Cleanup.
		s_qInstantMobSpawnAtPos.pop_front();
	}
}

void CDbTriggerActions::ConsumeBuffsQueue()
{
	while (s_qInstantBuffs.size() > 0)
	{
		SInstantBuffsDbRecord stRecord = s_qInstantBuffs.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				CObjMgr::EngageBuffSkill(pPC, stRecord.szCodeName128);

			}
		}

		//Cleanup.
		
		s_qInstantBuffs.pop_front();
	}
}

void CDbTriggerActions::ConsumeZerkQueue()
{
	while (s_qInstantZerk.size() > 0)
	{
		SInstantZerkDbRecord stRecord = s_qInstantZerk.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->UpdateZerkLevel(stRecord.nPoints, 0);
			}
		}

		//Cleanup.
		
		s_qInstantZerk.pop_front();
	}
}

void CDbTriggerActions::ConsumeSilkQueue()
{
	while (s_qInstantSilk.size() > 0)
	{
		SInstantSilkDbRecord stRecord = s_qInstantSilk.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->UpdateSilk(stRecord.nSilk, stRecord.nSilkGift, stRecord.nSilkPoint, stRecord.bSendPacket);

			}
		}

		//Cleanup.
		
		s_qInstantSilk.pop_front();
	}
}

void CDbTriggerActions::ConsumeItemMutationQueue()
{
	while (s_qInstantItemMutation.size() > 0)
	{
		SInstantItemMutationDbRecord stRecord = s_qInstantItemMutation.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->MutateItemAt(stRecord.nSlotIndex, stRecord.szNewCodeName);

			}
		}

		//Cleanup.
		
		s_qInstantItemMutation.pop_front();
	}
}

void CDbTriggerActions::ConsumeTeleportToTownQueue()
{
	while (s_qInstantTeleportToTown.size() > 0)
	{
		SInstantTeleportToTownDbRecord stRecord = s_qInstantTeleportToTown.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->TeleportToTown();
			}
		}

		//Cleanup.
		
		s_qInstantTeleportToTown.pop_front();
	}
}

void CDbTriggerActions::ConsumeTeleportAllToTownQueue()
{
	while (s_qInstantTeleportAllToTown.size() > 0)
	{
		SInstantTeleportAllToTownDbRecord stRecord = s_qInstantTeleportAllToTown.front();

		std::list<CGObjPC*>& lstAllPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT itCurPlayer = lstAllPlayers.begin();

		std::queue<CGObjPC*> qPlayersToTeleport;

		while (itCurPlayer != lstAllPlayers.end())
		{
			CGObjPC* pPC = (CGObjPC*)*itCurPlayer;

			if (pPC != NULL && pPC->GetInstance() != NULL)
			{
				if (pPC->CanSendMessage())
				{
					SPosInfo stPosInfo;
					pPC->GetPosInfo(stPosInfo);

					if(stPosInfo.wRegionID == stRecord.wRegionID)
						qPlayersToTeleport.push(pPC);
				}
			}

			++itCurPlayer;
		}

		while (qPlayersToTeleport.size() > 0)
		{
			CGObjPC* pPC = qPlayersToTeleport.front();

			if(pPC->GetInstance() != NULL && pPC->CanSendMessage())
				pPC->TeleportToTown();

			qPlayersToTeleport.pop();
		}

		//Cleanup.
		
		s_qInstantTeleportAllToTown.pop_front();
	}
}

void CDbTriggerActions::ConsumeItemDeleteQueue()
{
	while (s_qInstantItemDelete.size() > 0)
	{
		SInstantDeleteItemDbRecord stRecord = s_qInstantItemDelete.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				CGStorage::DeleteOrConsumeItem(pPC, stRecord.szCodeName128, stRecord.nCount);
			}
		}

		//Cleanup.
		
		s_qInstantItemDelete.pop_front();
	}
}

void CDbTriggerActions::ConsumeItemPlusQueue()
{
#define ADHOC_MAX_SLOTS (13 + 96)
#define ADHOC_MAX_PLUS 250

	while (s_qInstantItemSetPlus.size() > 0)
	{
		SInstantItemPlusDeliveryDbRecord stRecord = s_qInstantItemSetPlus.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
				{
					CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
					if (pItem == NULL)
						continue;

					CInstanceItem* pInstance = pItem->GetInstance();
					if (pInstance == NULL)
						continue;

					//int so we can check >= <= properly
					int nNewPlus = 0;

					if (stRecord.bAppend)
						nNewPlus = pInstance->GetPlus() + stRecord.btValue;
					else nNewPlus = stRecord.btValue;

					//wtf u doing?
					if (nNewPlus >= ADHOC_MAX_PLUS || nNewPlus < 0)
						nNewPlus = ADHOC_MAX_PLUS;

					if (pInstance->GetItemID64() == stRecord.nItemID64)
					{
						pInstance->SetPlus((BYTE)nNewPlus);
						pItem->RefreshItemStats();

						CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
						pMsg->Write<BYTE>(i);
						pMsg->Write<BYTE>(2); //flag opt lvl
						pMsg->Write<BYTE>((BYTE)nNewPlus);
						pPC->SendMsgToPeer(pMsg);

						CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

						char szQuery[256] = { 0 };
						sprintf(szQuery, "UPDATE _Items SET OptLevel = %d WHERE ID64 = %lld",
							nNewPlus, stRecord.nItemID64);

						if (!pShardDbSet->TryExecNonQuery(szQuery))
							LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
								__FUNCTION__, szQuery);



						break;
					}
				}
			}
		}

		//Cleanup.
		
		s_qInstantItemSetPlus.pop_front();
		
	}
}

void CDbTriggerActions::ConsumeItemAddMagParamQueue()
{
#define ADHOC_MAX_SLOTS (13 + 96)

	while (s_qInstantItemAddMagParam.size() > 0)
	{
		SInstantItemAddMagParamDbRecord stRecord = s_qInstantItemAddMagParam.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
				{
					CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
					if (pItem == NULL)
						continue;

					CInstanceItem* pInstance = pItem->GetInstance();
					if (pInstance == NULL)
						continue;

					if (pInstance->GetItemID64() == stRecord.nItemID64)
					{
						if (pInstance->CanAddMagParam())
						{
							int nParamCount = pInstance->GetMagParamCount();
							pInstance->AddMagParam(stRecord.nParamType, stRecord.nParamValue);

							//Notify player about the params update.
							CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
							pMsg->Write<BYTE>(i);
							pMsg->Write<BYTE>(32);

							//The param count gets updated on AddMagParam call.
							int nNewParamCount = pInstance->GetMagParamCount();
							pMsg->Write<BYTE>(nNewParamCount);

							SItemMagParam* arrParams = pInstance->GetMagParams();

							for (int i = 0; i < nNewParamCount; i++)
							{
								SItemMagParam& param = arrParams[i];
								pMsg->Write<int>(param.nParamType);
								pMsg->Write<int>(param.nParamValue);

							}

							pPC->SendMsgToPeer(pMsg);

							char szQuery[2048] = { 0 };

							CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

							SItemMagParam param;
							param.nParamValue = stRecord.nParamValue;
							param.nParamType = stRecord.nParamType;


							sprintf(szQuery, "UPDATE _Items SET MagParamNum = %d, MagParam%d = %llu WHERE ID64 = %llu",
								pInstance->GetMagParamCount(), pInstance->GetMagParamCount(), param.lParam, stRecord.nItemID64);

							if (!pShardDbSet->TryExecNonQuery(szQuery))
								LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
									__FUNCTION__, szQuery);

						}
						break;
					}
				}

			}
		}

		//Cleanup.
		
		s_qInstantItemAddMagParam.pop_front();
		
	}
}

void CDbTriggerActions::ConsumeItemAddRandomMagParamValuesQueue()
{
#define ADHOC_MAX_SLOTS (13 + 96)

	while (s_qInstantItemAddRandomMagOpts.size() > 0)
	{
		SInstantItemAddRandomMagOptsDbRecord stRecord = s_qInstantItemAddRandomMagOpts.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
				{
					CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
					if (pItem == NULL)
						continue;

					CInstanceItem* pInstance = pItem->GetInstance();
					if (pInstance == NULL)
						continue;

					//printf("pItem = 0x%p");

					if (pInstance->GetItemID64() == stRecord.nItemID64)
					{
						pInstance->ResetMagParams();
						CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

						char szSetMagParamsQuery[2048] =
							"UPDATE _Items SET MagParamNum = %d, MagParam1 = %llu, MagParam2 = %llu, MagParam3 = %llu, MagParam4 = %llu, MagParam5 = %llu, MagParam6 = %llu, MagParam7 = %llu, " \
							"MagParam8 = %llu, MagParam9 = %llu, MagParam10 = %llu, MagParam11 = %llu, MagParam12 = %llu " \
							"WHERE ID64 = %llu";

						char szQueryBuf[2048] = { 0 };

						sprintf(szQueryBuf, szSetMagParamsQuery,
							0 //Mag param count
							, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull //Params 1 - 6
							, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull,//Params 7- 12
							stRecord.nItemID64);

						//Reset mag params to 0s
						pShardDbSet->TryExecNonQuery(szQueryBuf);

						__REFDATA_ITEM_MAGICOPTION_LST lstRandParams;

						//NOTE: Will be different for csro-r, they store them as DWORD i think and soop bytes so calculate that bs.
						STypeID stItemTID((WORD)pItem->GetTypeID());
						//For csror it would be (DWORD)pItem->GetTypeID() .. coz its 4 bytes as far as i remember.. should be 4 bytes too here :)
						CRefDataManager::GetRandomBlues(lstRandParams, stItemTID, stRecord.nCount);


						__REFDATA_ITEM_MAGICOPTION_LST_IT itCurRndBlue = lstRandParams.begin();

						long long newParams[12] = { 0 };

						int nIndex = 0;
						while (itCurRndBlue != lstRandParams.end())
						{
							SItemMagParam param = *itCurRndBlue;
							pInstance->AddMagParam(param.nParamType, param.nParamValue);
							newParams[nIndex++] = param.lParam;
							++itCurRndBlue;
						}

						ZeroMemory(szQueryBuf, sizeof(szQueryBuf));
						sprintf(szQueryBuf, szSetMagParamsQuery,
							lstRandParams.size(),
							newParams[0], newParams[1], newParams[2],
							newParams[3], newParams[4], newParams[5],
							newParams[6], newParams[7], newParams[8],
							newParams[9], newParams[10], newParams[11],
							stRecord.nItemID64);

						pShardDbSet->TryExecNonQuery(szQueryBuf);

						//Now, notify player about the change.
						CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
						pMsg->Write<BYTE>(i);
						pMsg->Write<BYTE>(32);

						int nParamCount = pInstance->GetMagParamCount();
						pMsg->Write<BYTE>((BYTE)nParamCount);
						itCurRndBlue = lstRandParams.begin();
						while (itCurRndBlue != lstRandParams.end())
						{
							SItemMagParam param = *itCurRndBlue;
							pMsg->Write<int>(param.nParamType);
							pMsg->Write<int>(param.nParamValue);
							++itCurRndBlue;
						}
						pPC->SendMsgToPeer(pMsg);

						break;
					}
				}
			}
		}

		//Cleanup.
		
		s_qInstantItemAddRandomMagOpts.pop_front();
		
	}
}

void CDbTriggerActions::ConsumeItemRandomizeMagParamValuesQueue()
{
#define ADHOC_MAX_SLOTS (13 + 96)

	while (s_qInstantItemRandMagParamValues.size() > 0)
	{
		SInstantItemRandomizeMagParamValuesDbRecord stRecord = s_qInstantItemRandMagParamValues.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
				{
					CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
					if (pItem == NULL)
						continue;

					CInstanceItem* pInstance = pItem->GetInstance();
					if (pInstance == NULL)
						continue;

					int nParamCount = pInstance->GetMagParamCount();
					SItemMagParam* pMagParams = pInstance->GetMagParams();

					unsigned long long newParams[12] = { 0 };

					for (int i = 0; i < nParamCount; i++)
					{
						SItemMagParam& curParam = pMagParams[i];
						SRefMagicOptDbRecord sRefMagOpt;
						CRefDataManager::TryGetRefItemMagicOptionByID(sRefMagOpt, curParam.nParamType);

						curParam.nParamValue = rand() % (sRefMagOpt.Param4.wMaxValue - sRefMagOpt.Param4.wMinValue + 1) + sRefMagOpt.Param4.wMinValue;
						newParams[i] = curParam.lParam;
					}

					CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

					char szSetMagParamsQuery[2048] =
						"UPDATE _Items SET MagParamNum = %d, MagParam1 = %llu, MagParam2 = %llu, MagParam3 = %llu, MagParam4 = %llu, MagParam5 = %llu, MagParam6 = %llu, MagParam7 = %llu, " \
						"MagParam8 = %llu, MagParam9 = %llu, MagParam10 = %llu, MagParam11 = %llu, MagParam12 = %llu " \
						"WHERE ID64 = %llu";

					char szQueryBuf[2048] = { 0 };
					ZeroMemory(szQueryBuf, sizeof(szQueryBuf));

					sprintf(szQueryBuf, szSetMagParamsQuery,
						nParamCount,
						newParams[0], newParams[1], newParams[2],
						newParams[3], newParams[4], newParams[5],
						newParams[6], newParams[7], newParams[8],
						newParams[9], newParams[10], newParams[11],
						stRecord.nItemID64);

					pShardDbSet->TryExecNonQuery(szQueryBuf);

					//Now, notify player about the change.
					CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
					pMsg->Write<BYTE>(i);
					pMsg->Write<BYTE>(32);
					pMsg->Write<BYTE>((BYTE)nParamCount);
					for (int i = 0; i < nParamCount; i++)
					{
						pMsg->Write<int>(pMagParams[i].nParamType);
						pMsg->Write<int>(pMagParams[i].nParamValue);
					}
					pPC->SendMsgToPeer(pMsg);
					break;
				}

			}
		}

		//Cleanup.
		
		s_qInstantItemRandMagParamValues.pop_front();
		
	}
}

void CDbTriggerActions::ConsumeGrantNameQueue()
{
	while (s_qInstantGrantName.size() > 0)
	{
		SInstantGrantNameDbRecord stRecord = s_qInstantGrantName.front();

		//TODO: Do stuff..

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);
		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				std::string strName = std::string(stRecord.szGrantName12);

				//TODO: Move to CGObjPC
				reinterpret_cast<void(__fastcall*)(int, void*, CGObjPC*, int, std::string & name)>(0x005C80A0)
					(pPC->GetDBID(), NULL, pPC, 37, strName);

			}
		}

		//Cleanup.
		s_qInstantGrantName.pop_front();
	}
}

void CDbTriggerActions::ConsumeDisconnectQueue()
{
#define ADHOC_FN_LOGOUT_USER_FN_CALL_OFFSET		0x0050EF70

	while (s_qInstantDisconnect.size() > 0)
	{
		SInstantDisconnectDbRecord stRecord = s_qInstantDisconnect.front();

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				pPC->ForceDisconnect();
			}
		}


		//Cleanup.
		s_qInstantDisconnect.pop_front();
		
	}
}



void CDbTriggerActions::ConsumeResetStatPointsQueue()
{
#define ADHOC_POINTS_PER_LVL					3
#define ADHOC_DEFAULT_INIT_STAT_POINTS			19
//In-memory, needs to be like this because otherwise stat point bug occours.
#define ADHOC_UPDATE_STRENGTH_CALL_ADDR			0x0051DC00
#define ADHOC_UPDATE_INTELLECT_CALL_ADDR		0x0051DBD0

	while (s_qInstantResetStatPoints.size() > 0)
	{
		SInstantStatPointResetDbRecord stRecord = s_qInstantResetStatPoints.front();

		CGObjPC* pPC = CObjMgr::GetPlayerByDBID(stRecord.nCharID);

		if (pPC != NULL)
		{
			if (pPC->CanSendMessage())
			{
				BYTE btCurLevel = pPC->GetLevel();
				CInstancePC* pInstance = pPC->GetInstance();

				pPC->SetCurFreeStatPoints((btCurLevel - 1) * ADHOC_POINTS_PER_LVL);
				
				//asm code
				const DWORD dwUpdateStrengthCallAddr = ADHOC_UPDATE_STRENGTH_CALL_ADDR;
				const DWORD dwUpdateIntellectCallAddr = ADHOC_UPDATE_INTELLECT_CALL_ADDR;

				WORD wNewStrInt = (btCurLevel + ADHOC_DEFAULT_INIT_STAT_POINTS);

				//update strength part
				__asm mov cx, wNewStrInt;
				__asm mov eax, pInstance;
				__asm call dwUpdateStrengthCallAddr;

				//update intellect part
				__asm mov cx, wNewStrInt;
				__asm mov eax, pInstance;
				__asm call dwUpdateIntellectCallAddr;

				pPC->TeleportToOwnPos();
			}
		}

		//Cleanup.
		s_qInstantResetStatPoints.pop_front();
		
	}
}

void CDbTriggerActions::ConsumeClothQueue()
{
	while (s_qInstantCloth.size() > 0)
	{
		SInstantClothDbRecord stRecord = s_qInstantCloth.front();
		CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

		pACS->Enter();

		__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();

		for (; it != lstPlayers.end(); it++)
		{
			CGObjPC* pPC = (CGObjPC*)*it;

			CMsgStreamBuffer* pMsg = CNetMsgBuilder::BuildSetClothesMsg(
				pPC,
				std::string(stRecord.szCharName), stRecord.btClothID
			);

			pPC->SendMsgToPeer(pMsg);
		}

		pACS->Leave();
		
		s_qInstantCloth.pop_front();
	}
}

void CDbTriggerActions::ConsumeCharIconsQueue()
{
	while (s_qInstantCharIcons.size() > 0)
	{
		SInstantCharIconDbRecord stRecord = s_qInstantCharIcons.front();
		CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

		pACS->Enter();

		__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();

		for (; it != lstPlayers.end(); it++)
		{
			CGObjPC* pPC = (CGObjPC*)*it;

			CMsgStreamBuffer* pMsg = CNetMsgBuilder::BuildSetIconMsg(
				pPC,
				stRecord
			);

			pPC->SendMsgToPeer(pMsg);
		}

		pACS->Leave();

		s_qInstantCharIcons.pop_front();
	}
}

void CDbTriggerActions::ConsumeInvExpandQueue()
{
	while (s_qInstantInvExpand.size() > 0)
	{
		SInstantInvExpandDbRecord stRecord = s_qInstantInvExpand.front();
		CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

		pACS->Enter();

		__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();

		for (; it != lstPlayers.end(); it++)
		{
			CGObjPC* pPC = (CGObjPC*)*it;
			pPC->ExpandInventory(stRecord.btExpandBy);

			//funcs reverted when vft generated by arg override
			//why wrong vft?
			//reinterpret_cast<void(__thiscall*)(CGObjPC*, BYTE)>(0x004E19D0)(pPC, stRecord.btExpandBy);
		}

		pACS->Leave();

		s_qInstantInvExpand.pop_front();
	}
}