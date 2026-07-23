#include "pch.h"
#include "TrijobCustoms.h"
#include "DbMgr.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "ConfigMgr.h"
#include "IGObj.h"

CTrijobCustoms::FN_TRADE_PREPARE_AND_GET_RISK CTrijobCustoms::s_pfnTradePrepareAndGetRisk;
CTrijobCustoms::FN_ON_GOBJ_DEATH_PVP CTrijobCustoms::s_pfnOnCGObj_DeathPvp;

#define FN_TRADE_PREPARE_AND_GET_RISK_OFFSET			0x0060C330
//On NPC wnd close
#define FN_TRADE_PREPARE_AND_GET_RISK_REG_TRADE_RET_ADDR 0x0051087E


void CTrijobCustoms::Setup()
{
	//s_pfnTradePrepareAndGetRisk = reinterpret_cast<FN_TRADE_PREPARE_AND_GET_RISK>(
	//	FN_TRADE_PREPARE_AND_GET_RISK_OFFSET
	//	);
	s_pfnOnCGObj_DeathPvp = reinterpret_cast<FN_ON_GOBJ_DEATH_PVP>(0x004E27C0);
	MEMUTIL_HOOK_FN(s_pfnOnCGObj_DeathPvp, CTrijobCustoms::MyOnDeathPvp);
}

//UNUSED
BYTE __fastcall CTrijobCustoms::MyTradePrepareAndGetRisk(CGObjPC* pPC, void* /* dummy edx */)
{
#if 1 == 0
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (dwRetAddr != FN_TRADE_PREPARE_AND_GET_RISK_REG_TRADE_RET_ADDR)
		return s_pfnTradePrepareAndGetRisk(pPC);

	LOG_WRITE(LOG_WARNING, "%s entered, ret addr match !\n", __FUNCTION__);

	
	CPcInstanceState* pPcState = g_pIDM->GetStateForPC(pPC);

	if (pPcState == NULL)
	{
		LOG_WRITE(LOG_WARNING, "%s - entered, but pPcState == NULL !!!\n", __FUNCTION__);
		return s_pfnTradePrepareAndGetRisk(pPC);
	}

	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();
	int nDailyTradeCountLimit = CConfigMgr::GetJobConfig()->nDailyTradeCountLimit;

	const std::string& strHwid = pPcState->GetString(E_PC_INSTANCE_STATE_STRING::HWID);

	int nTodayTradeCount = pDbSet->GetTodayTradeCount(strHwid.c_str());
	LOG_WRITE(LOG_WARNING, "%s - entered, query daily trade count for hwid %s, result = %d, limit = %d\n", 
		__FUNCTION__, strHwid.c_str(), nTodayTradeCount, nDailyTradeCountLimit
	);

#endif

	//todo.. 13.05.2022
}

void __fastcall CTrijobCustoms::MyOnDeathPvp(IGObj* pAttacker, void* /* dummy edx */, IGObj* pTarget, int a3, int a4)
{
	SJobCustomConfig* pstJobConfig = CConfigMgr::GetJobConfig();
	if (!pstJobConfig->bDisableJobFriendlyFirePkPenalty)
	{
		s_pfnOnCGObj_DeathPvp(pAttacker, pTarget, a3, a4);
		return;
	}

	//pObj = pAttacker
	//pOther = pVictim

	//Emulate original code
	if (pTarget->IsCOS())
		pTarget = pTarget->GetOwner();

	if (pTarget == NULL)
		return;

	DWORD dwCallFor_Fn1 = 0x004E1F60;
	DWORD dwCallFor_Fn2 = 0x004E25C0;
	DWORD dwCallFor_Fn3 = 0x004E2910;

	if (a3)
	{
		bool bBothInJob = pAttacker->GetJobState() != 4 && pTarget->GetJobState() != 4;
		bool bBothSameJobType = pAttacker->GetJobState() == pTarget->GetJobState();
		
		if ((bBothInJob && bBothSameJobType) == false && pstJobConfig->bDisableJobFriendlyFirePkPenalty)
		{
			//PK penalty stuff etc
			__asm pushad;
			__asm pushfd;

			__asm push pTarget;
			__asm push pTarget;
			__asm push pAttacker;
			__asm mov eax, a4;
			__asm call dwCallFor_Fn1;

			__asm popfd;
			__asm popad;
		}
	}

	if (pTarget->IsPC())
	{
		//Enter battle
		__asm pushad;
		__asm pushfd;
		__asm push 1;
		__asm push pTarget;
		__asm mov eax, pAttacker;
		__asm call dwCallFor_Fn2;
		__asm popfd;
		__asm popad;
	}

	//Set cooldown

	__asm pushad;
	__asm pushfd;
	__asm mov cl, 1;
	__asm mov eax, pAttacker;
	__asm call dwCallFor_Fn3;
	__asm popfd;
	__asm popad;

	BYTE* pObjStateFlags = MEMUTIL_READ_BY_PTR_OFFSET(pAttacker, 0x30, BYTE*);
	if (pObjStateFlags[0x13])
	{
		reinterpret_cast<void(__stdcall*)(IGObj*, BYTE)>(0x004E0C60)(pAttacker, 0);
	}
}