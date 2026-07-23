#include "pch.h"
#include "KillCounter.h"
#include "GObjPC.h"
#include "IGObj.h"
#include "RefDataManager.h"
#include "ObjMgr.h"
#include "MsgStreamBuffer.h"
#include "ConfigMgr.h"
#include "ConsignmentCaravanMgr.h"
#include "DbMgr.h"
#include "FilterContentDBSet.h"
#include "NetCmdMgr.h"
#include "Game.h"
#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/RemodelUtility.h"

//TODO: Add default game world context controller fn too
#define FN_CGOBJPC_HANDLE_DMG_NORMAL_WORLD_FN_OFFSET						0x0052AA30
#define FN_CGOBJPC_HANDLE_DMG_SPECIAL_WORLD_FN_OFFSET						0x0052D860

//Guess this one is particularry for CGObjStruct or smth like that

#define FN_CGOBJ_HANDLE_DMG_SIEGE_WORLD_FN_OFFSET							0x0052D920

CKillCounter::FN_CGOBJ_HANDLE_DMG CKillCounter::s_pfnCGObjPC_HandleDmg_DefaultWorld;
CKillCounter::FN_CGOBJ_HANDLE_DMG CKillCounter::s_pfnCGObjPC_HandleDmg_SpecialWorld;

//Guess this one is particularry for CGObjStruct or smth like that
CKillCounter::FN_CGOBJ_HANDLE_DMG CKillCounter::s_pfnCGObj_HandleDmg_SiegeWorld;

void CKillCounter::Setup()
{
	s_pfnCGObjPC_HandleDmg_DefaultWorld = reinterpret_cast<FN_CGOBJ_HANDLE_DMG>(FN_CGOBJPC_HANDLE_DMG_NORMAL_WORLD_FN_OFFSET);
	s_pfnCGObjPC_HandleDmg_SpecialWorld = reinterpret_cast<FN_CGOBJ_HANDLE_DMG>(FN_CGOBJPC_HANDLE_DMG_SPECIAL_WORLD_FN_OFFSET);
	s_pfnCGObj_HandleDmg_SiegeWorld = reinterpret_cast<FN_CGOBJ_HANDLE_DMG>(FN_CGOBJ_HANDLE_DMG_SIEGE_WORLD_FN_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjPC_HandleDmg_DefaultWorld, CKillCounter::MyCGObjPC_NormalWorld_HandleDmg);
	DetourAttach(&(PVOID&)s_pfnCGObjPC_HandleDmg_SpecialWorld, CKillCounter::MyCGObjPC_SpecialWorld_HandleDmg);
	DetourAttach(&(PVOID&)s_pfnCGObj_HandleDmg_SiegeWorld, CKillCounter::MyCGObj_SiegeWorld_HandleDmg);
	DetourTransactionCommit();
}

void __fastcall CKillCounter::MyCGObjPC_NormalWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2)
{
	if (pAttacker == NULL)
		return s_pfnCGObjPC_HandleDmg_DefaultWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	if (!pTarget->IsPC() || !pAttacker->IsPC())
		return s_pfnCGObjPC_HandleDmg_DefaultWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	bool bIsFatalHit = (pTarget->GetHealth() - nHpConsumption) <= 0;

	//This is not the final hit, we don't really care about it.
	if (!bIsFatalHit)
		return s_pfnCGObjPC_HandleDmg_DefaultWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	CKillCounter::ReportPlayerKill((CGObjPC*)pAttacker, pTarget);

	if (g_ConsignmentCaravanMgr.bIsEventRunning)
		CKillCounter::ReportPlayerKill_ConsignmentCaravan((CGObjPC*)pAttacker, (CGObjPC*)pTarget);

	s_pfnCGObjPC_HandleDmg_DefaultWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);
}



void __fastcall CKillCounter::MyCGObjPC_SpecialWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2)
{
	if (pAttacker == NULL)
		return s_pfnCGObjPC_HandleDmg_SpecialWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	if (!pTarget->IsPC() || !pAttacker->IsPC())
		return s_pfnCGObjPC_HandleDmg_SpecialWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	bool bIsFatalHit = (pTarget->GetHealth() - nHpConsumption) <= 0;

	//This is not the final hit, we don't really care about it.
	if (!bIsFatalHit)
		return s_pfnCGObjPC_HandleDmg_SpecialWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	CKillCounter::ReportPlayerKill((CGObjPC*)pAttacker, pTarget);

	if (g_ConsignmentCaravanMgr.bIsEventRunning)
		CKillCounter::ReportPlayerKill_ConsignmentCaravan((CGObjPC*)pAttacker, (CGObjPC*)pTarget);

	s_pfnCGObjPC_HandleDmg_SpecialWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);
}


//Guess this one is particularry for CGObjStruct or smth like that
void __fastcall CKillCounter::MyCGObj_SiegeWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2)
{
	if (pAttacker == NULL)
		return s_pfnCGObj_HandleDmg_SiegeWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	if (!pTarget->IsPC() || !pAttacker->IsPC())
		return s_pfnCGObj_HandleDmg_SiegeWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);


	bool bIsFatalHit = (pTarget->GetHealth() - nHpConsumption) <= 0;

	//This is not the final hit, we don't really care about it.
	if (!bIsFatalHit)
		return s_pfnCGObj_HandleDmg_SiegeWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	CKillCounter::ReportPlayerKill((CGObjPC*)pAttacker, pTarget);

	if (g_ConsignmentCaravanMgr.bIsEventRunning)
		CKillCounter::ReportPlayerKill_ConsignmentCaravan((CGObjPC*)pAttacker, (CGObjPC*)pTarget);

	s_pfnCGObj_HandleDmg_SiegeWorld(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);
}

void CKillCounter::ReportPlayerKill(CGObjPC* pKiller, CGObjPC* pVictim)
{
	if (pKiller == NULL || pVictim == NULL)
	{
		LOG_WRITE(LOG_ERROR, "%s - WTF, pKiller or pVictim is NULL !", __FUNCTION__);
		return;
	}

	if (!pKiller->IsPC() || !pVictim->IsPC())
	{
		LOG_WRITE(LOG_ERROR, "%s - WTF, pKiller or pVictim is not a PC GObj", __FUNCTION__);
		return;
	}


	SPosInfo killPos;
	pVictim->GetPosInfo(killPos);

	char szQuery[256] = { 0 };

	sprintf(szQuery, "EXEC _OnCharKillPvP %d, %d, %d", pKiller->GetDBID(), pVictim->GetDBID(), killPos.wRegionID);
	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	pDbSet->TryExecNonQuery(szQuery);

	SFilterDependent* pstFilterDep = CConfigMgr::GetFilterDepConfig();

	if (pstFilterDep->bEnableFortKillCountMsg)
	{
		if (CRefDataManager::IsInFortressRegion(pVictim))
		{
			SPosInfo victimPos;
			pVictim->GetPosInfo(victimPos);

			//FILTER_GS_ACK_MSG
			CMsgStreamBuffer* pMsg = pKiller->AllocMsgForPeer(MSGID_GS_TO_FILTER);
			pMsg->Write<E_FILTER_GS_ACK_MSG_TYPE::Enum>(E_FILTER_GS_ACK_MSG_TYPE::REPORT_PLAYER_KILL);
			pMsg->Write<WORD>(victimPos.wRegionID);
			pMsg->Write<int>(pKiller->GetGameID());
			pKiller->SendMsgToPeer(pMsg);
		}
	}
}

void CKillCounter::ReportPlayerKill_ConsignmentCaravan(CGObjPC* pKiller, CGObjPC* pVictim)
{
	if (!g_ConsignmentCaravanMgr.bIsEventRunning)
		return;

	bool bIsKillerValidJobMode = pKiller->GetJobState() == JOBSTATE_THIEF || pKiller->GetJobState() == JOBSTATE_HUNTER;
	bool bIsVictimValidJobMode = pVictim->GetJobState() == JOBSTATE_THIEF || pVictim->GetJobState() == JOBSTATE_HUNTER;

	if (!bIsKillerValidJobMode || !bIsVictimValidJobMode)
		return;

	SConsignmentCaravanEventDefDbRecord eventDef;
	if (!CRefDataManager::TryGetConsignmentCaravanEventDef(eventDef, g_ConsignmentCaravanMgr.nRunningEventID))
	{
		LOG_WRITE(LOG_WARNING, "[%s][%s] - Failed to get consignment caravan event def record by ID [%d]",
			__FILE__, __FUNCTION__, g_ConsignmentCaravanMgr.nRunningEventID);
		return;
	}

	float fMaxDistance = 1000.0f;
	JOBSTATE eJobState = pKiller->GetJobState();

	switch (eJobState)
	{
	case JOBSTATE_THIEF:
		fMaxDistance = eventDef.nMaxRangeThief;
		break;
	case JOBSTATE_HUNTER:
		fMaxDistance = eventDef.nMaxRangeHunter;
		break;
	default:
		LOG_WRITE(LOG_WARNING, "[%s][%s] wtf - wrong job type [%d]", __FILE__, __FUNCTION__, eJobState);
		return;
	}

	float fActualDistance = 1000.0f;
	if (!g_ConsignmentCaravanMgr.TryGetDistanceToWalkingMob(fActualDistance, pKiller->GetDBID()))
		return;

	bool bOutOfRange = fActualDistance > fMaxDistance;

	const int nAttackerDBID = pKiller->GetDBID();
	const int nVictimDBID = pVictim->GetDBID();
	const int nTimeoutSeconds = std::max<int>(eventDef.nThiefAllowedTimeout, eventDef.nHunterAllowedTimeout);

	SConsignmentCaravanRangeTimeoutRecord rangeTimeout;
	bool bCanRegisterKill = false;

	if (g_ConsignmentCaravanMgr.TryGetRangeTimeoutRecord(rangeTimeout, nAttackerDBID))
	{
		if (!bOutOfRange || rangeTimeout.nOutOfRangeSeconds < nTimeoutSeconds)
			bCanRegisterKill = true;
	}
	else
	{
		if (!bOutOfRange)
			bCanRegisterKill = true;
	}

	if (!bCanRegisterKill)
		return;

	LOG_WRITE(LOG_WARNING, "[%s][%s] Killer = [%s], Victim = [%s]",
		__FILE__, __FUNCTION__, pKiller->GetCharName(), pVictim->GetCharName());

	CFilterContentDBSet* pDbSet = CDbMgr::GetFilterContentDbSet();
	pDbSet->CallConsignmentCaravan_RegisterKill(
		g_ConsignmentCaravanMgr.nRunningEventID,
		nAttackerDBID, pKiller->GetJobState(),
		nVictimDBID, pVictim->GetJobState(), !bOutOfRange
	);

	CMsgStreamBuffer* pMsg = pKiller->AllocMsgForPeer(MSGID_GS_TO_FILTER);
	pMsg->Write(E_FILTER_GS_ACK_MSG_TYPE::CONSIGNMENT_CARAVAN_UPDATE);

	pMsg->Write<BYTE>(0);	//type

	pMsg->Write<int>(nAttackerDBID);
	pMsg->Write<JOBSTATE>(pKiller->GetJobState());
	pMsg->Write<int>(nVictimDBID);
	pMsg->Write<JOBSTATE>(pVictim->GetJobState());

	pKiller->SendMsgToPeer(pMsg);
}
