#include "pch.h"
#include "MobMgr.h"
#include "IGObj.h"
#include "MsgStreamBuffer.h"
#include "NetHelper.h"
#include "ObjMgr.h"
#include "NetCmdMgr.h"
#include "ConsignmentCaravanMgr.h"
#include "RefDataManager.h"


CMobMgr g_MobMgr;

CMobMgr::FN_CGOBJPC_CAN_ATTACK CMobMgr::s_pfnCanAttack;

typedef void(__thiscall* FN_CGOBJCHAR_HANDLE_MSG)(IGObj* pObject, CMsgStreamBuffer* pMsg);
FN_CGOBJCHAR_HANDLE_MSG pfnHandleMsg;

void __fastcall MyCGObjChar_HandleMsg(IGObj* pObject, void* /* dummy edx */, CMsgStreamBuffer* pMsg)
{
	//by ai / tactics
#define ADHOC_NORMAL_RET_ADDR 0x4A8B91

	if (pObject->IsMonster())
	{
		if (pMsg->GetID() == 0x7021)
		{
			DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
			if (dwRetAddr == ADHOC_NORMAL_RET_ADDR)
			{
				bool bIsCustomWalkMob = g_NetCmdMgr.IsSpecialWalkModeMob(pObject->GetGameID());
				if (!bIsCustomWalkMob)
					return pfnHandleMsg(pObject, pMsg);

				LOG_WRITE(LOG_WARNING, "Disable walk for special walk mob");
				pMsg->SetReadPos(pMsg->GetWritePos());
				CNetHelper::FreeMsg(pMsg);
				return;
			}
		}


	}
	return pfnHandleMsg(pObject, pMsg);
}

void CMobMgr::Initialize()
{
	pfnHandleMsg = reinterpret_cast<FN_CGOBJCHAR_HANDLE_MSG>(0x004B0D70);
	s_pfnCanAttack = reinterpret_cast<FN_CGOBJPC_CAN_ATTACK>(0x005293A0);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnHandleMsg, MyCGObjChar_HandleMsg);
	DetourAttach(&(PVOID&)s_pfnCanAttack, MyCanAttack);
	DetourTransactionCommit();
}

void CMobMgr::InvokeHandleMsg(IGObj* pObject, CMsgStreamBuffer* pMsg)
{
	MyCGObjChar_HandleMsg(pObject, NULL, pMsg); //yes, hooked one, not original one !
}

BOOL __fastcall CMobMgr::MyCanAttack(IGObj* pAttacker, void* /* dummy edx */, IGObj* pVictim, int a3, WORD& wResultCode)
{
#define RES_CODE_INVALID_TARGET 0x3006

	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return s_pfnCanAttack(pAttacker, pVictim, a3, wResultCode);

	int nTagID = g_NetCmdMgr.GetNetCmdMobTagIdByGameID(pVictim->GetGameID());
	if (nTagID != g_ConsignmentCaravanMgr.nRunningMobTagID)
		return s_pfnCanAttack(pAttacker, pVictim, a3, wResultCode);
	
	//At this point we know that yes its a consignment caravan mob, 
	//but attacker job is not thief.. 
	if (pAttacker->GetJobState() != JOBSTATE_THIEF)
	{
		wResultCode = RES_CODE_INVALID_TARGET;
		return FALSE;
	}

	//Check caravan range condition
	SConsignmentCaravanEventDefDbRecord eventDef;
	if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] Could not get event def for %d",
			__FILE__, __FUNCTION__, g_ConsignmentCaravanMgr.nRunningEventID);
		return s_pfnCanAttack(pAttacker, pVictim, a3, wResultCode);
	}

	//pVictim = mob in this case
	int nCurrentHpPercent = (pVictim->GetHealth() * 100) / pVictim->GetMaxHealth();
	LOG_WRITE(LOG_WARNING, "Consignment caravan mob HP = %d%%, nCur %d,lowest %d", 
		nCurrentHpPercent, nCurrentHpPercent, g_ConsignmentCaravanMgr.nRunningMobLowestHpPercent
	);

	//we know mob hp % got lower now
	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST lstDrops = CRefDataManager::GetConsignmentCaravanDropsByMobHpPercent(
		g_ConsignmentCaravanMgr.nRunningEventID, nCurrentHpPercent
	);

	__DBSET_CONSIGNMENT_CARAVAN_DROP_LST_IT itDrop = lstDrops.begin();
	for (; itDrop != lstDrops.end(); itDrop++)
	{
		SConsignmentCaravanDropDbRecord record = *itDrop;

		//LOG_WRITE(LOG_WARNING, "[%s] dropping [%s]", __FUNCTION__, record.strCodeName128.c_str());

		for (int i = 0; i < record.nCountOnGround; i++)
			pVictim->ForceDropItem(record.strCodeName128.c_str(), record.nCountInStack, 0, 0, 0, 0, 0, 0);
	}

	if (nCurrentHpPercent <= eventDef.btHealAtPercent)
	{
		//LOG_WRITE(LOG_WARNING, "Healing (cur %d, max %d)", nCurrentHpPercent, pVictim->GetMaxHealth());

		CGObjChar* pVictimChar = (CGObjChar*)pVictim;
		pVictimChar->SetHealth(pVictimChar->GetMaxHealth());
		pVictimChar->RefreshHealthMana();
	}
	
	g_ConsignmentCaravanMgr.nRunningMobLowestHpPercent = std::min<int>(
		nCurrentHpPercent, g_ConsignmentCaravanMgr.nRunningMobLowestHpPercent
	);

	return s_pfnCanAttack(pAttacker, pVictim, a3, wResultCode);
}
