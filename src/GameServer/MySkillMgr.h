#pragma once
#include "pch.h"

class CGObjPC;

class CMySkillMgr
{
private:
	static std::vector<int> vPartySingleCharSkills;
public:
	static void Initialize();

	static bool IsPartySingleCharSkill(int nSkillID);
	static void RemoveSinglePartyCharSkills(CGObjPC* pPC);
};