#include "pch.h"
#include "QuestMgr.h"
#include "GObjPC.h"
#include "ObjMgr.h"
#include "DbMgr.h"
#include "MiscDBSet.h"
#include "MsgStreamBuffer.h"


CQuestMgr g_QuestMgr;

//Inventory expansion for test
#define ADHOC_QUEST_ID		220 //CQSP_CH_EXINVENTORY_1 : CBasicQuest : CQuestBase : IQuest

class CQuest
{
	std::string strName;
	int nQuestID;
	///

};

CQuestMgr::FN_CGObjPC_UpdateQuestStatus CQuestMgr::s_pfnCGObjPC_UpdateQuestStatus;
CQuestMgr::FN_CQuest_PayQuest CQuestMgr::s_pfnCBasicQuest_PayQuest;

struct E_QUEST_STATUS
{
	enum Enum : BYTE
	{
		NOT_TAKEN = 4,
		IN_PROGRESS = 7,
		READY_TO_REPORT = 8,
	};
};

void __fastcall CQuestMgr::MyCGObjPC_UpdateQuestStatus(CGObjPC* pPC, void* /* dummy edx */, int nQuestID, BYTE btStatus, int a4, int a5)
{
	LOG_WRITE(LOG_WARNING, "pPC = 0x%x, QuestID = %d, btStatus = 0x%x, a4 = 0x%x, a5 = 0x%x from 0x%x",
		pPC, nQuestID, btStatus, a4, a5, REMODEL_GET_RETURN_ADDRESS());


	s_pfnCGObjPC_UpdateQuestStatus(pPC, nQuestID, btStatus, a4, a5);
}

void CQuestMgr::Initialize()
{
	s_pfnCGObjPC_UpdateQuestStatus = reinterpret_cast<FN_CGObjPC_UpdateQuestStatus>(0x004ECF50);
	s_pfnCBasicQuest_PayQuest = reinterpret_cast<FN_CQuest_PayQuest>(0x00924250);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjPC_UpdateQuestStatus, MyCGObjPC_UpdateQuestStatus);
	DetourAttach(&(PVOID&)s_pfnCBasicQuest_PayQuest, MyCBasicQuest_PayQuest);
	DetourTransactionCommit();
}

void CQuestMgr::ForceFinishQuest(CGObjPC* pPC, int nQuestID)
{
	pPC->UpdateQuestStatus(nQuestID, 6, 0, 1);
	pPC->UpdateQuestStatus(nQuestID, 4, 1, 1);
	pPC->SaveQuestNow(ADHOC_QUEST_ID);

	LOG_WRITE(LOG_WARNING, "Quest status updated");
}

std::vector<int> CQuestMgr::OnMobDead(IGObj* pObject, __CGOBJ_AGGRO_LIST_MAP* pAggroMap)
{
	std::vector<int> vGameIdsToRemove;

#define ADHOC_MANGNYANG_REF_OBJ_ID 1933

	if (pObject->GetRefObjID() != ADHOC_MANGNYANG_REF_OBJ_ID)
		return vGameIdsToRemove;

	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();

	//We only interested in mangnyang and specific quest for test...
	__CGOBJ_AGGRO_LIST_MAP_IT it = pAggroMap->begin();
	for (; it != pAggroMap->end(); it++)
	{
		int nPlayerGameID = it->first;
		SAggroMapSecondPairItem data = it->second;

		//Check quest status by player ID
		CGObjPC* pPC = CObjMgr::GetPlayerByGameID(nPlayerGameID);
		if (pPC == NULL)
			continue;

		E_QUEST_STATUS::Enum eQuestStatus = (E_QUEST_STATUS::Enum)pPC->GetQuestStatus(ADHOC_QUEST_ID);
		LOG_WRITE(LOG_WARNING, "Quest status = %d", eQuestStatus);

		if (eQuestStatus == E_QUEST_STATUS::IN_PROGRESS || eQuestStatus == E_QUEST_STATUS::READY_TO_REPORT)
		{
			pDbSet->UpdateOrInsertQuestStatus(pPC->GetDBID(), ADHOC_QUEST_ID, true);

			/*
			bool bIsCompletedAlready = pDbSet->IsQuestCompleted(pPC->GetDBID(), ADHOC_QUEST_ID);
			if (bIsCompletedAlready)
			{
				LOG_WRITE(LOG_WARNING, "Quest already completed -> mark it as finished.");
				g_QuestMgr.ForceFinishQuest(pPC, ADHOC_QUEST_ID);
				vGameIdsToRemove.push_back(pPC->GetGameID());
			}
			else
			{
				//Mark quest as completed, nothing has to be done with aggro map
				pDbSet->UpdateOrInsertQuestStatus(pPC->GetDBID(), ADHOC_QUEST_ID, true);
			}
			*/
		}
	}

	return vGameIdsToRemove;
}

int __fastcall CQuestMgr::MyCBasicQuest_PayQuest(CQuest* pQuest, void* /* dummy edx */, CGObjPC* pPC, IGObj* pNPC, int a4)
{
	int res = s_pfnCBasicQuest_PayQuest(pQuest, pPC, pNPC, a4);
	LOG_WRITE(LOG_WARNING, "PayQuest res %d, pQuest = 0x%x, pPC = 0x%x, pNPC = 0x%x, a4 = 0x%x from 0x%x",
		res, pQuest, pPC, pNPC, a4, REMODEL_GET_RETURN_ADDRESS());
	return res;
}