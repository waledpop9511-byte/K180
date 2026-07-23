#include "pch.h"
#include "RegionAttackRestrictionsMgr.h"
#include "GObjPC.h"
#include "IGObj.h"
#include "RefDataManager.h"
//
#define ON_ATTACK_REQ_FN_OFFSET		0x005293A0
//#define ON_ATTACK_REQ_FN_OFFSET			0x0052BF90 //CGObjPC::
CRegionAttackRestrictionsMgr::FN_CGOBJPC_CAN_ATTACK CRegionAttackRestrictionsMgr::s_pfnCGObjPC_CanAttack;


void CRegionAttackRestrictionsMgr::Setup()
{
	s_pfnCGObjPC_CanAttack = reinterpret_cast<FN_CGOBJPC_CAN_ATTACK>(
		ON_ATTACK_REQ_FN_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjPC_CanAttack, CRegionAttackRestrictionsMgr::MyCGObjPC_CanAttack);
	DetourTransactionCommit();
}


BOOL __fastcall CRegionAttackRestrictionsMgr::MyCGObjPC_CanAttack(IGObj* pObjFirst, void* /* dummy edx */, IGObj* pObjSecond, int a3, WORD& pwResultCode)
{
#define RES_CODE_INVALID_TARGET 0x3006
#define ADHOC_JOB_STATE_NONE	4

	struct E_ATTACK_RESTRICT_REASON
	{
	public:
		enum Enum
		{
			NONE,
			ATTACKING_MOB,
			ATTACK_PC_NOT_ON_JOB,
			ATTACK_PC_ON_JOB,

			ATTACK_MOB_ON_JOB,
			ATTACK_MOB_NOT_ON_JOB,

			REQ_STR_CHAR,
			REQ_INT_CHAR
		};
	};

	//By default, no restriction applies.
	E_ATTACK_RESTRICT_REASON::Enum eBasicRestrictionReason = E_ATTACK_RESTRICT_REASON::NONE;
	E_ATTACK_RESTRICT_REASON::Enum eMobSpecificRestrictionReason = E_ATTACK_RESTRICT_REASON::NONE;

	IGObj* pAttacker = NULL;
	IGObj* pVictim = NULL;

	if(pObjFirst != NULL)
		pAttacker = (pObjFirst->IsCOS() ? pObjFirst->GetOwner() : pObjFirst);

	if(pObjSecond != NULL)
		pVictim = (pObjSecond->IsCOS() ? pObjSecond->GetOwner() : pObjSecond);


	//Dunno if this ever happens, just in case better check !
	if (pObjSecond == NULL)
		return s_pfnCGObjPC_CanAttack(pObjFirst, pObjSecond, a3, pwResultCode);

	SPosInfo posInfoVictim;
	pVictim->GetPosInfo(posInfoVictim);

	//===================================================================================================================
	//Basic restrictions, those are overriden by the mob-region ones.
	__DBSET_REGION_ATTACK_RESTRICTIONS_LST lstAttackRestrictions;

	CRefDataManager::GetRegionAttackRestrictionsByRegionID(posInfoVictim.wRegionID, lstAttackRestrictions);

	__DBSET_REGION_ATTACK_RESTRICTIONS_LST_IT itCurAttackRestriction = lstAttackRestrictions.begin();

	//Ah, region id on records will always match already..
	//At least one condition being met is enough.
	while (itCurAttackRestriction != lstAttackRestrictions.end())
	{
		SRegionAttackRestrictionsDbRecord record = *itCurAttackRestriction;

		//Attackign mobs here is restricted !
		if (!record.bCanAttackMob)
		{
			if (pVictim->IsMonster())
			{
				eBasicRestrictionReason = E_ATTACK_RESTRICT_REASON::ATTACKING_MOB;
				break;
			}
		}

		if (!record.bCanAttackOtherPcOffJob && pVictim->IsPC())
		{
			//The player is not on job, and he can not attack other players while not on job..
			if (pAttacker->GetJobState() == ADHOC_JOB_STATE_NONE)
			{
				eBasicRestrictionReason = E_ATTACK_RESTRICT_REASON::ATTACK_PC_NOT_ON_JOB;
				break;
			}
		}

		if (!record.bCanAttackOtherPcOnJob && pVictim->IsPC())
		{
			//The player is on job, and he can not attack other players while on job.
			if (!(pAttacker->GetJobState() == ADHOC_JOB_STATE_NONE))
			{
				eBasicRestrictionReason = E_ATTACK_RESTRICT_REASON::ATTACK_PC_ON_JOB;
				break;
			}
		}
		++itCurAttackRestriction;
	}

	//===================================================================================================================
	//Advanced per-monster restrictions.
	__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST lstAttackMobRestrictions;
	CRefDataManager::GetRegionMobAttackRestrictionsByRegionID(posInfoVictim.wRegionID, lstAttackMobRestrictions);

	__DBSET_REGION_MOB_ATTACK_RESTRICTIONS_LST_IT itCurMobAttackRestriction = lstAttackMobRestrictions.begin();

	while (itCurMobAttackRestriction != lstAttackMobRestrictions.end())
	{
		SRegionMobAttackRestrictionsDbRecord record = *itCurMobAttackRestriction;

		//The player is trying to attack a monster of this codename, logic here.
	
		if (strcmp(pVictim->GetCodeName(), record.szCodeName128) == 0)
		{
			//Override the previous restriction if it was applied because attacking a monster.
			if (eBasicRestrictionReason == E_ATTACK_RESTRICT_REASON::ATTACKING_MOB)
			{
				eBasicRestrictionReason = E_ATTACK_RESTRICT_REASON::NONE;

				bool bIsOnJob = (pAttacker->GetJobState() != ADHOC_JOB_STATE_NONE);

				if (!bIsOnJob && record.bOnlyOnJob)
					eMobSpecificRestrictionReason = E_ATTACK_RESTRICT_REASON::ATTACK_MOB_NOT_ON_JOB;

				if (bIsOnJob && !record.bOnlyOnJob)
					eMobSpecificRestrictionReason = E_ATTACK_RESTRICT_REASON::ATTACK_MOB_ON_JOB;

				if (pObjFirst->IsPC())
				{
					const int nMyStrength = ((CGObjPC*)pObjFirst)->GetStrength();
					const int nMyIntellect = ((CGObjPC*)pObjFirst)->GetIntellect();
					if (record.bOnlyStrChar && nMyStrength < nMyIntellect)
						eMobSpecificRestrictionReason = E_ATTACK_RESTRICT_REASON::REQ_STR_CHAR;

					if (record.bOnlyIntChar && nMyIntellect < nMyStrength)
						eMobSpecificRestrictionReason = E_ATTACK_RESTRICT_REASON::REQ_INT_CHAR;
				}
			}
		}

		++itCurMobAttackRestriction;
	}


	//This overrides the "original", "basic" restriction.
	if (eMobSpecificRestrictionReason != E_ATTACK_RESTRICT_REASON::NONE)
	{
		pwResultCode = RES_CODE_INVALID_TARGET;
		return FALSE;
	}


	//Only apply the "basic" restriction if its not overrriden for some reason.
	if (eBasicRestrictionReason != E_ATTACK_RESTRICT_REASON::NONE)
	{
		pwResultCode = RES_CODE_INVALID_TARGET;
		return FALSE;
	}

	return s_pfnCGObjPC_CanAttack(pObjFirst, pObjSecond, a3, pwResultCode);
}