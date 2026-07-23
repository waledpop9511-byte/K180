#include "pch.h"
#include "MyJobMgr.h"
#include "IGObj.h"
#include "DbMgr.h"
#include "MiscDBSet.h"
#include "OldTrijobMgr.h"
#include "GObjPC.h"

CMyJobMgr g_MyJobMgr;

typedef void(__stdcall* FN_GIVE_JOB_EXP)(int nExpValue);
FN_GIVE_JOB_EXP pfnGiveJobExp = reinterpret_cast<FN_GIVE_JOB_EXP>(0x004E2830);

/*
	* return addresses:
	* 0x6196aa -> sell to npc (trader selling to NPC)					-> shared
	* 0x4e21f4 -> killing thief NPC (by trader/hunter)					-> shared
	* 0x4e20ce -> killing thief player (by trader) (also thief)			-> shared
	* 0x4e684f -> thief player diing by other player kill (also trader) -> shared
	*
*/

#define RET_ADDR_JOB_SELL_GOODS_TO_NPC	0x006196AA
#define RET_ADDR_JOB_KILL_NPC			0x004E21F4
#define RET_ADDR_JOB_KILL_PLAYER		0x004E20CE
#define RET_ADDR_JOB_DIE_LOSE_EXP		0x004E684F

IGObj* pTmpPC;

#if 0 
float GetRatioByRetAddrAndJobType(JOBSTATE eJobType, DWORD dwRetAddr, SLiveJobExpRatioConfig& config)
{
	float fResult = 1.0f;

	switch (eJobType)
	{
	case JOBSTATE_TRADER:
		if (dwRetAddr == RET_ADDR_JOB_KILL_NPC)
			fResult = config.fNpcKillByTraderRatio;
		else if (dwRetAddr == RET_ADDR_JOB_KILL_PLAYER)
			fResult = config.fCharKillByTraderRatio;
		break;
	case JOBSTATE_THIEF:
		if (dwRetAddr == RET_ADDR_JOB_KILL_NPC)
			fResult = config.fNpcKillByRobberRatio;
		else if (dwRetAddr == RET_ADDR_JOB_KILL_PLAYER)
			fResult = config.fCharKillByRobberRatio;
		break;
	case JOBSTATE_HUNTER:
		if (dwRetAddr == RET_ADDR_JOB_KILL_NPC)
			fResult = config.fNpcKillByHunterRatio;
		else if (dwRetAddr == RET_ADDR_JOB_KILL_PLAYER)
			fResult = config.fCharKillByHunterRatio;
		break;
	}

	LOG_WRITE(LOG_WARNING, "%s -> ratio %f", __FUNCTION__, fResult);

	return fResult;
}

#endif

void __stdcall MyGiveJobExp(int nExpValue)
{
	__asm mov pTmpPC, edi;
	pfnGiveJobExp(nExpValue);

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	LOG_WRITE(LOG_WARNING, "%s entered (give job exp)", __FUNCTION__);
	JOBSTATE eJobState = pTmpPC->GetJobState();

	if (pTmpPC->IsPC())
	{
		CGObjPC* pPC = (CGObjPC*)pTmpPC;
		//old trijob system - notify exp change ?
		g_OldTrijobMgr.UpdateOldTrijobData(pPC->GetDBID());
		g_OldTrijobMgr.SendJobExpInfoMsg(pPC);
	}
#if 0
	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();

	SLiveJobExpRatioConfig config;

	if (pDbSet->TryGetLiveJobExpRatioConfig(config))
	{
		switch (eJobState)
		{
		case JOBSTATE_TRADER:
			nExpValue *= config.fTraderRatio;
			LOG_WRITE(LOG_WARNING, "Use trader live exp ratio %f", config.fTraderRatio);
			break;
		case JOBSTATE_THIEF:
			nExpValue *= config.fRobberRatio;
			LOG_WRITE(LOG_WARNING, "Use thif live exp ratio %f", config.fRobberRatio);
			break;
		case JOBSTATE_HUNTER:
			nExpValue *= config.fHunterRatio;
			LOG_WRITE(LOG_WARNING, "Use hunter live exp ratio %f", config.fHunterRatio);
			break;
		default:break;
		}

		float fRatioByExpSource = GetRatioByRetAddrAndJobType(eJobState, dwRetAddr, config);
		nExpValue *= fRatioByExpSource;
		LOG_WRITE(LOG_WARNING, "Final exp value %d", nExpValue);
	}
	else LOG_WRITE(LOG_WARNING, "Failed to get %s data", __FUNCTION__);
#endif

	/*
	__asm mov edi, pTmpPC;
	pfnGiveJobExp(nExpValue);
	*/
}

void CMyJobMgr::Initialize()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnGiveJobExp, MyGiveJobExp);
	DetourTransactionCommit();
	LOG_WRITE(LOG_WARNING, "HOOKED GIV EXP");

}