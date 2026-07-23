//WARNING ! THIS FILE IS DOOMED !!!!
#include "pch.h"
#include "MiscCustoms.h"
#include "GObjPC.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "SettingsDBSet.h"
#include "RefDataManager.h"
#include "GItem.h"
#include "MsgStreamBuffer.h"
#include "GStorage.h"
#include "AutoPotManager.h"
#include "Game.h"
#include "ConfigMgr.h"

CMiscCustoms::FN_CGOBJPC_ALLOC_MSG_FOR_PEER CMiscCustoms::s_pfnCGObjPC_AllocMsgForPeer;
CMiscCustoms::FN_SEND_MSG_TO_PEER CMiscCustoms::s_pfnCGObjPC_SendMsgToPeer;
CGObjPC* CMiscCustoms::spLastMobKiller = NULL;

#define CGOBJPC_ALLOC_MSG_FOR_PEER_FN_OFFSET			0x004E0830
#define CGOBJ_IS_GOLD_FN_OFFSET							0x00483120
#define GOLD_DROP_IS_GOLD_CHECK_RET_ADDR				0x004C416B
#define CGOBJNPC_ONDEAD_DROP_ITEMS_FN_OFFSET			0x004C3F60
#define CGOBJPC_SENDMSGTOPEER_FN_OFFSET					0x004E0860

void CMiscCustoms::Setup()
{
	s_pfnCGObjPC_AllocMsgForPeer = reinterpret_cast<FN_CGOBJPC_ALLOC_MSG_FOR_PEER>(
		CGOBJPC_ALLOC_MSG_FOR_PEER_FN_OFFSET
		);

	//DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnCGObjPC_AllocMsgForPeer, MyCGObjPC_AllocMsgForPeer);
	//DetourTransactionCommit();

	s_pfnCGObjPC_SendMsgToPeer = reinterpret_cast<FN_SEND_MSG_TO_PEER>(
		CGOBJPC_SENDMSGTOPEER_FN_OFFSET
		);
}

CMsgStreamBuffer* __fastcall CMiscCustoms::MyCGObjPC_AllocMsgForPeer(CGObjPC* pPC, void* /* dummy edx */, WORD wMsgID)
{
	if (wMsgID == 0x3305)
	{
		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);

		if (pState != NULL)
			pState->SetInt(E_PC_INSTANCE_STATE_INT::CREATE_TIME_STAMP, GetTickCount());

		//demo
#ifdef ENABLE_SERVER_AUTOPOT_SYSTEM_UPDATE

		//TODO: Ensure delays, even tho server should block item use attempts bla bla .. 
		//but there are some bugs with it iirc
		CAutoPotManager* pAutoPot = new CAutoPotManager(pPC);

		/*
		//4	ITEM_ETC_HP_POTION_01
		SAutoPotItemUseDef stUseHpDef(true, 4, 1550, 65);
		//11	ITEM_ETC_MP_POTION_01
		SAutoPotItemUseDef stUseMpDef(true, 11, 1550, 35);
		//55	ITEM_ETC_CURE_ALL_01
		SAutoPotItemUseDef stUseStatusPill(true, 55, 1550, -1);
		*/

		//4	ITEM_ETC_HP_POTION_01
		pAutoPot->SetUseDef(E_AUTOPOT_PILL_TYPE::HEALTH, true, 4, 1550, 65);
		//11	ITEM_ETC_MP_POTION_01
		pAutoPot->SetUseDef(E_AUTOPOT_PILL_TYPE::MANA, true, 11, 1550, 35);
		//55	ITEM_ETC_CURE_ALL_01
		pAutoPot->SetUseDef(E_AUTOPOT_PILL_TYPE::ABNORMAL_STATUS, true, 55, 1550, -1);

		pState->SetAutoPotManager(pAutoPot);
#endif
	}

	return s_pfnCGObjPC_AllocMsgForPeer(pPC, wMsgID);
}

