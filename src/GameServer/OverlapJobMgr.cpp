#include "pch.h"
#include "OverlapJobMgr.h"
#include "AutoCharActionManager.h"
#include "ObjMgr.h"
#include "GObjPC.h"
#include "AutoRegionActionManager.h"
#include "AutoPotManager.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"

HANDLE COverlapJobMgr::s_hAutoActionsThread;
bool COverlapJobMgr::s_bIsRunning;

#define AUTO_CHAR_ACTIONS_THREAD_ITER_INTERVAL_MS	100

void COverlapJobMgr::Setup()
{
	s_bIsRunning = false;
	s_hAutoActionsThread = INVALID_HANDLE_VALUE;
}


void COverlapJobMgr::Start()
{
	//Needs to be set before the thread is spawned because there 
	//is a check for this inside the thread loop.
	s_bIsRunning = true;

	s_hAutoActionsThread = CreateThread(
		NULL, 0, COverlapJobMgr::AutoActionsThreadWorker, NULL, 0, NULL
	);

	LOG_WRITE(LOG_NORMAL, "%s - overlap job mgr threads spawned\n", __FUNCTION__);
}


void COverlapJobMgr::Shutdown()
{
	s_bIsRunning = false;

	if(s_hAutoActionsThread != INVALID_HANDLE_VALUE)
		TerminateThread(s_hAutoActionsThread, 0);
}


DWORD WINAPI COverlapJobMgr::AutoActionsThreadWorker(LPVOID lpParam)
{
	while (s_bIsRunning)
	{
		Sleep(AUTO_CHAR_ACTIONS_THREAD_ITER_INTERVAL_MS);


		CObjMgr::GetPlayerListACS()->Enter();

		__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

		while (it != lstAllPlayers.end())
		{
			CGObjPC* pPC = *it;
			CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);

			if (pPC->CanSendMessage())
			{
				CAutoCharActionManager::UseRepairHammer(pPC);

				//01.05.2022 update
				CAutoRegionActionManager::ExecuteForAll();

				#ifdef ENABLE_SERVER_AUTOPOT_SYSTEM_UPDATE

				//31.05.2022 update
				CAutoPotManager* pAutoPotMgr = pState->GetAutoPotManager();
				if (pAutoPotMgr != NULL)
					pAutoPotMgr->Execute();

				#endif
			}

			++it;
		}
	
		CObjMgr::GetPlayerListACS()->Leave();
	}

	return 0;
}