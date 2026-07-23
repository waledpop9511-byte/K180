#include "pch.h"
#include "AutoRegionActionManager.h"
#include "RefDataManager.h"
#include "ObjMgr.h"
#include "ConfigMgr.h"

#define ENABLE_AUTO_PVP_REGIONS

#define RANDOMIZE_PVP_MODE_DBVAL		255
#define PVPMODE_NONE					0
#define PVPMODE_MIN						1
#define PVPMODE_MAX						5



void CAutoRegionActionManager::Setup()
{

}

void CAutoRegionActionManager::ExecuteForAll()
{
#ifdef ENABLE_AUTO_PVP_REGIONS
	CAutoRegionActionManager::ExecuteAutoPvpRegionsForAll();
#endif
}


void CAutoRegionActionManager::ExecuteAutoPvpRegionsForAll()
{
	CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

	pACS->Enter();

	__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT itCurPlayer = lstPlayers.begin();

	while (itCurPlayer != lstPlayers.end())
	{
		CGObjPC* pPC = *itCurPlayer;

		//TODO: Rename this CanSendMessage() to something more appropriate maybe..
		if (pPC->CanSendMessage())
		{
			bool bIsInJobMode = pPC->GetJobState() != 4;

			if (bIsInJobMode)
			{
				++itCurPlayer;
				continue;
			}

			SPosInfo stPosInfo;
			pPC->GetPosInfo(stPosInfo);

			SAutoPvpStateRegionDbRecord stDbRecord;
			ZeroMemory(&stDbRecord, sizeof(SAutoPvpStateRegionDbRecord));

			bool bIsPvpRegion = CRefDataManager::TryFindPvpStateRegionRecord(stPosInfo.wRegionID, stDbRecord);

			if (bIsPvpRegion)
			{
				BYTE btOldMode = pPC->GetPvpMode();
				BYTE btNewMode = stDbRecord.btPvpMode;

				bool bRandomizeMode = (stDbRecord.btPvpMode == RANDOMIZE_PVP_MODE_DBVAL);

				if (bRandomizeMode)
				{
					if (btOldMode == PVPMODE_NONE)
					{
						btNewMode = (rand() % PVPMODE_MAX) + PVPMODE_MIN;
						pPC->SetPvpState(btNewMode);
					}
				}
				else
				{
					if (btOldMode != btNewMode)
					{
						pPC->SetPvpState(btNewMode);
					}
				}

			}
		}
		++itCurPlayer;
	}

	pACS->Leave();
}