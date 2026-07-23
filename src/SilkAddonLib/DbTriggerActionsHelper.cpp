#include "pch.h"
#include "DbTriggerActionsHelper.h"


int CDbTriggerActionsHelper::GetDtoSize(E_INSTANT_DELIVERY_RECORD_TYPE::Enum eType)
{
	int nSize = -1;

	switch (eType)
	{
	case E_INSTANT_DELIVERY_RECORD_TYPE::Damage:
		nSize = sizeof(SInstantDmgDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Item:
		nSize = sizeof(SInstantItemDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Gold:
		nSize = sizeof(SInstantGoldDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Teleport:
		nSize = sizeof(SInstantTeleportDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::SkillPoint:
		nSize = sizeof(SInstantSkillPointDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Experience:
		nSize = sizeof(SInstantExperienceDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::CharReload:
		nSize = sizeof(SInstantCharReloadDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::PvpState:
		nSize = sizeof(SInstantPvpStateDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::StatPoint:
		nSize = sizeof(SInstantStatPointDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::HwanLevel:
		nSize = sizeof(SInstantHwanLevelDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnNearPlayer:
		nSize = sizeof(SInstantMobSpawnNearPlayerDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::MobSpawnAtPos:
		nSize = sizeof(SInstantMobSpawnAtPosDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Buffs:
		nSize = sizeof(SInstantBuffsDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Berserker:
		nSize = sizeof(SInstantZerkDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Silk:
		nSize = sizeof(SInstantSilkDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemMutation:
		nSize = sizeof(SInstantItemMutationDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::TeleportToTown:
		nSize = sizeof(SInstantTeleportToTownDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::TeleportAllToTown:
		nSize = sizeof(SInstantTeleportAllToTownDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::DeleteItem:
		nSize = sizeof(SInstantDeleteItemDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemPlus:
		nSize = sizeof(SInstantItemPlusDeliveryDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddMagParam:
		nSize = sizeof(SInstantItemAddMagParamDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemAddRandomMagParams:
		nSize = sizeof(SInstantItemAddRandomMagOptsDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ItemRandomizeMagParamValues:
		nSize = sizeof(SInstantItemRandomizeMagParamValuesDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::GrantName:
		nSize = sizeof(SInstantGrantNameDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Disconnect:
		nSize = sizeof(SInstantDisconnectDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::ResetStatPoints:
		nSize = sizeof(SInstantStatPointResetDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::Cloth:
		nSize = sizeof(SInstantClothDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::CharIcon:
		nSize = sizeof(SInstantCharIconDbRecord);
		break;
	case E_INSTANT_DELIVERY_RECORD_TYPE::InvExpand:
		nSize = sizeof(SInstantInvExpandDbRecord);
		break;
	}

	return nSize;
}
