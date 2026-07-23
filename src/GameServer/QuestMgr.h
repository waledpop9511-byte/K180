#pragma once
#include "pch.h"
#include "IGObj.h"

class CGObjPC;
class CQuest;

class CQuestMgr
{
private:
	typedef void(__thiscall* FN_CGObjPC_UpdateQuestStatus)(CGObjPC* pPC, int nQuestID, BYTE btStatus, int a4, int a5);
	typedef int(__thiscall* FN_CQuest_PayQuest)(CQuest* pQuest, CGObjPC* pPC, IGObj* pNPC, int a4);

	static FN_CGObjPC_UpdateQuestStatus s_pfnCGObjPC_UpdateQuestStatus;
	static FN_CQuest_PayQuest s_pfnCBasicQuest_PayQuest;

	static void __fastcall MyCGObjPC_UpdateQuestStatus(CGObjPC* pPC, void* /* dummy edx */, int nQuestID, BYTE btStatus, int a4, int a5);
	static int __fastcall MyCBasicQuest_PayQuest(CQuest* pQuest, void* /* dummy edx */, CGObjPC* pPC, IGObj* pNPC, int a4);

public:
	void Initialize();
	void ForceFinishQuest(CGObjPC* pPC, int nQuestID);
	std::vector<int> OnMobDead(IGObj* pObject, __CGOBJ_AGGRO_LIST_MAP* pAggroMap);
};


extern CQuestMgr g_QuestMgr;