#include "pch.h"
#include "TJ_PenaltyKeeper.h"
#include "IGObj.h"
#include "ConfigMgr.h"

#include <time.h>

CTJ_PenaltyKeeper::FN_CREATE CTJ_PenaltyKeeper::s_pfnCreate;

#define FN_CREATE_OFFSET		0x00651B20

void CTJ_PenaltyKeeper::Setup()
{
	s_pfnCreate = reinterpret_cast<FN_CREATE>(FN_CREATE_OFFSET);
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCreate, CTJ_PenaltyKeeper::MyCreate);
	DetourTransactionCommit();
}

BOOL __fastcall CTJ_PenaltyKeeper::MyCreate(CTJ_PenaltyKeeper* pSelf, void* /* dummy edx */, void* a2, IGObj* pObj, DWORD a4, DWORD a5)
{
	BOOL bRes = s_pfnCreate(pSelf, a2, pObj, a4, a5);

	CInstanceTimedJob* pInstTimedJob = pSelf->GetInstanceTimedJob();

	if(pInstTimedJob != NULL)
	{
		DWORD dwType = MEMUTIL_READ_BY_PTR_OFFSET(pInstTimedJob, 0x24, DWORD);

		//custom.. temporal timed job id patched by StaticPatches sys
		if (dwType == 25)
		{
			SJobCustomConfig* pstJobCfg = CConfigMgr::GetJobConfig();

			time_t tm = time(0);
			tm += pstJobCfg->nJobLeavePenaltySec;

			//TODO: Move to CInstanceTimedJob class.
			MEMUTIL_WRITE_BY_PTR_OFFSET(pInstTimedJob, 0x28, DWORD, tm);
			MEMUTIL_WRITE_BY_PTR_OFFSET(pInstTimedJob, 0x24, DWORD, 2);

			bRes = TRUE;
			return bRes;
		}
	}
	

	return bRes;
}

//TODO: Use VFT funcs?
IGObj* CTJ_PenaltyKeeper::GetGameObj() const
{
	return this->m_pObject;
}

CInstanceTimedJob* CTJ_PenaltyKeeper::GetInstanceTimedJob() const
{
	return this->m_pInstTimedJob;
}

CTimedJobManager* CTJ_PenaltyKeeper::GetTimedJobMgr() const
{
	return this->m_pTimedJobMgr;
}