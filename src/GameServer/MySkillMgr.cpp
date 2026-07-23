#include "pch.h"
#include "MySkillMgr.h"
#include "Skill.h"
#include "GObjPC.h"
#include "SkillManager.h"
#include "ObjMgr.h"

std::vector<int> CMySkillMgr::vPartySingleCharSkills;

void CMySkillMgr::Initialize()
{
	vPartySingleCharSkills.push_back(31201);
}

bool CMySkillMgr::IsPartySingleCharSkill(int nSkillID)
{
	std::vector<int>::iterator it = vPartySingleCharSkills.begin();
	for (; it != vPartySingleCharSkills.end(); it++)
	{
		int id = *it;
		if (id == nSkillID)
			return true;
	}
	return false;
}

void CMySkillMgr::RemoveSinglePartyCharSkills(CGObjPC* pPC)
{
	std::vector<CGObjPC*> lstNearbyPartyMembers = CObjMgr::GetPartyMembersNearby(pPC, 1000.0f);
	std::map<CGObjPC*, std::vector<int> > mapCharSinglePartySkills;

	std::vector<CGObjPC*>::iterator it = lstNearbyPartyMembers.begin();
	for (; it != lstNearbyPartyMembers.end(); ++it)
	{
		CGObjPC* pCurPC = *it;
		CSkillManager* pSkillMgr = pCurPC->GetSkillManager();
		if (pSkillMgr == NULL)
			continue;

		__SKILL_SKILL_ACTOR_LST lstActiveBuffs = pSkillMgr->GetActiveBuffSkills();
		__SKILL_SKILL_ACTOR_LST_IT itSkill = lstActiveBuffs.begin();
		for (; itSkill != lstActiveBuffs.end(); ++itSkill)
		{
			sSkillActor* pSkillActor = *itSkill;
			if (pSkillActor == NULL || pSkillActor->pPreEngageData == NULL)
				continue;

			int nSkillID = pSkillActor->pPreEngageData->nSkillID;
			if (IsPartySingleCharSkill(nSkillID))
				mapCharSinglePartySkills[pCurPC].push_back(nSkillID);
		}
	}

	if (mapCharSinglePartySkills.size() > 1)
	{
		std::map<CGObjPC*, std::vector<int> >::iterator itSkillKeeper = mapCharSinglePartySkills.begin();
		++itSkillKeeper; //allow first player to keep the skills

		for (; itSkillKeeper != mapCharSinglePartySkills.end(); ++itSkillKeeper)
		{
			std::vector<int>& vSkills = itSkillKeeper->second;
			std::vector<int>::iterator itSkillID = vSkills.begin();
			for (; itSkillID != vSkills.end(); ++itSkillID)
			{
				itSkillKeeper->first->CancelBuff(*itSkillID);
			}
		}
	}
}
