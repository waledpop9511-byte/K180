#include "pch.h"
#include "CustomTimedJobManager.h"
#include "ObjMgr.h"
#include "GItem.h"
#include "MsgStreamBuffer.h"
#include "DbMgr.h"
#include <math.h>
#include <time.h>

__DBSET_TIMED_ITEM_PLUS_LST CCustomTimedJobManager::s_lstTimedItemPlus;
__LST_TIMED_ITEM_PLUS_APPLIED CCustomTimedJobManager::s_lstTimedItemPlusApplied;

//TODO: Need to store a pair of player ptr and item id, to find out if plus applied because
//of respawns.

void CCustomTimedJobManager::Setup()
{
}

void CCustomTimedJobManager::ConsumeTimedItemPlusRecords()
{
#define ADHOC_MAX_SLOTS (13 + 96)
#define ADHOC_MAX_PLUS 250

	while (s_lstTimedItemPlus.size() > 0)
	{
		STimedItemPlusDbRecord* pRecord = s_lstTimedItemPlus.front();

		
		CObjMgr::GetPlayerListACS()->Enter();

		__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
		__OBJ_MGR_PLAYER_LST_IT itCurPlayer = lstPlayers.begin();

		bool bItemFound = false;

		while (itCurPlayer != lstPlayers.end())
		{
			CGObjPC* pPC = *itCurPlayer;

			for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
			{
				CGItem* pItem = (CGItem*)pPC->GetItemAtStorageSlot(i);
				if (pItem == NULL)
					continue;

				CInstanceItem* pInstItem = pItem->GetInstance();
				if (pInstItem == NULL)
					continue;

				
				if (pInstItem->GetItemID64() == pRecord->dwItemID64)
				{
					bItemFound = true;

					//Item found, apply the plus if the time is OK.
					time_t tm = time(0);
					int nCurTimeStamp = tm;

					LOG_WRITE(LOG_WARNING, "nCurTimeStamp = %d, nEndTime = %d", nCurTimeStamp, pRecord->nEndTime);

					//Check if the item plus period expired. If so, remove the 
					//plus boost and send player item info update packet.
					if (nCurTimeStamp > pRecord->nEndTime)
					{
						BYTE btCurPlus = pInstItem->GetPlus();

						/*
						int nDummy = btCurPlus - pRecord->btAddPlus;
						if (nDummy < 0)
						{
							LOG_WRITE(LOG_ERROR, "%s - trying to set negative item plus !", __FUNCTION__);
							continue;
						}
						*/

						BYTE btNewPlus = btCurPlus - pRecord->btAddPlus;
						btNewPlus = max(btNewPlus, 0);

						pInstItem->SetPlus(btNewPlus);
						pItem->RefreshItemStats();

						CMiscDBSet* pMiscDbSet = CDbMgr::GetMiscDbSet();
						char szQuery[256] = { 0 };

						sprintf(szQuery, "DELETE FROM _TimedItemPlus WHERE ItemID64=%lld",
							pInstItem->GetItemID64());

						if (!pMiscDbSet->TryExecNonQuery(szQuery))
							LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
								__FUNCTION__, szQuery);
						

						CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

						ZeroMemory(szQuery, sizeof(szQuery));
						sprintf(szQuery, "UPDATE _Items SET OptLevel = %d WHERE ID64 = %lld",
							btNewPlus, pRecord->dwItemID64);

						if (!pShardDbSet->TryExecNonQuery(szQuery))
							LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
								__FUNCTION__, szQuery);


						CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
						pMsg->Write<BYTE>(i); //slot index
						pMsg->Write<BYTE>(2); //flag opt lvl
						pMsg->Write<BYTE>(btNewPlus);
						pPC->SendMsgToPeer(pMsg);

						//Remove this record, we no longer have plus added to this item.
						s_lstTimedItemPlusApplied.remove(pInstItem->GetItemID64());

						LOG_WRITE(LOG_NORMAL, "%s [debug] - time period expired, removed item plus", __FUNCTION__);
						

						break;
					}

					//The plus is already applied for this item, no need to do this again lol.
					if (CCustomTimedJobManager::IsTimedPlusAppliedOnThisItem(pItem))
						continue;

					BYTE btCurPlus = pInstItem->GetPlus();
					BYTE btNewPlus = btCurPlus + pRecord->btAddPlus;

					int nDummy = btCurPlus + pRecord->btAddPlus;

					if (nDummy > ADHOC_MAX_PLUS)
					{
						LOG_WRITE(LOG_ERROR, "%s - trying to set item plus over ADHOC_MAX_PLUS !", __FUNCTION__);
						continue;
					}

					//The item is found and we can apply timed plus on that one.

					pInstItem->SetPlus(btNewPlus);

					CShardDBSet* pShardDbSet = CDbMgr::GetShardDbSet();

					char szQuery[256] = { 0 };
					sprintf(szQuery, "UPDATE _Items SET OptLevel = %d WHERE ID64 = %lld",
						btNewPlus, pRecord->dwItemID64);

					if (!pShardDbSet->TryExecNonQuery(szQuery))
						LOG_WRITE(LOG_ERROR, "%s - What the fuck ?! Query failed, query = %s",
							__FUNCTION__, szQuery);


					CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3040);
					pMsg->Write<BYTE>(i); //slot index
					pMsg->Write<BYTE>(2); //flag opt lvl
					pMsg->Write<BYTE>(btNewPlus);
					pPC->SendMsgToPeer(pMsg);

					//Register that we have plus applied on this item.
					s_lstTimedItemPlusApplied.push_back(pInstItem->GetItemID64());

					LOG_WRITE(LOG_NORMAL, "%s [debug] - timed period in effect, added item plus", __FUNCTION__);
				}

				if (bItemFound)
					break;
			}

			if (bItemFound)
				break;

			++itCurPlayer;
		}

		CObjMgr::GetPlayerListACS()->Leave();

		//Cleanup after iteration.
		s_lstTimedItemPlus.pop_front();
		delete pRecord;
	}
}


bool CCustomTimedJobManager::IsTimedPlusAppliedOnThisItem(CGItem* pItem)
{
	if (pItem == NULL)
		return false;

	if (pItem->GetInstance() == NULL)
		return false;

	return std::find(s_lstTimedItemPlusApplied.begin(), s_lstTimedItemPlusApplied.end(),
		pItem->GetInstance()->GetItemID64()) != s_lstTimedItemPlusApplied.end();
}

void CCustomTimedJobManager::ConsumeAll()
{
	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();

	pDbSet->GetTimedItemPlusDbRecords(s_lstTimedItemPlus);
	CCustomTimedJobManager::ConsumeTimedItemPlusRecords();
	s_lstTimedItemPlus.clear();
}

void CCustomTimedJobManager::CreateConsumeThread()
{
	CreateThread(NULL, 0, CCustomTimedJobManager::ConsumeThreadWorker, NULL, 0, 0);
	LOG_WRITE(LOG_NORMAL, "%s - Consumer thread created", __FUNCTION__);
}

DWORD WINAPI CCustomTimedJobManager::ConsumeThreadWorker(LPVOID lpParam)
{
	while (true)
	{
		Sleep(500);
		CCustomTimedJobManager::ConsumeAll();
	}

	return 0;
}