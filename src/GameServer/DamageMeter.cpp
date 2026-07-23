#include "pch.h"
#include "DamageMeter.h"
#include "MsgStreamBuffer.h"
#include "Game.h"
#include "GObjPC.h"
#include "RefDataManager.h"
#include "QuestMgr.h"
#include "NinjaMgr.h"
#include "ObjMgr.h"

#define CGOBJNPC_AGGRO_MAP_FN_OFFSET		            0x004C44A0

#define MAX_RECORDS_IN_PACKET                           15

CDamageMeter::FN_CGOBJNPC_AGGRO_MAP CDamageMeter::s_pfnCGObjNpcAggroMap;

void CDamageMeter::Initialize()
{
    //return;

    s_pfnCGObjNpcAggroMap = reinterpret_cast<FN_CGOBJNPC_AGGRO_MAP>(
        CGOBJNPC_AGGRO_MAP_FN_OFFSET
        );

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjNpcAggroMap, CDamageMeter::MyCGObjNPC_HandleAggroMap);
	DetourTransactionCommit();
}

void* __fastcall CDamageMeter::MyCGObjNPC_HandleAggroMap(IGObj* pObj, void* /* dummy edx */, int a2)
{
    //printf("%s entered, codename = %s", __FUNCTION__, pObj->GetCodeName());

    __CGOBJ_AGGRO_LIST_MAP* aggro_map = &MEMUTIL_READ_BY_PTR_OFFSET(pObj, 0x1CA0, __CGOBJ_AGGRO_LIST_MAP);

    std::vector<int> vToRemove = g_QuestMgr.OnMobDead(pObj, aggro_map);
    for (std::vector<int>::iterator it = vToRemove.begin(); it != vToRemove.end(); ++it)
    {
        int gid = *it;

        aggro_map->erase(*it);
    }

    if (aggro_map->size() == 0)
        return NULL;

    void* res = s_pfnCGObjNpcAggroMap(pObj, a2);

    try
    {
        //for test
        //bool isUniqueMonster = CRefDataManager::IsUniqueMonster(pObj->GetRefObjID());

        //if (!isUniqueMonster)
        //    return res;

        __CGOBJ_AGGRO_LIST_MAP_IT itCur = aggro_map->begin();
        __CGOBJ_AGGRO_LIST_MAP_IT itEnd = aggro_map->end();

        if (itCur == itEnd)
            return res;

        CGObjPC* pObjForSendingFilterMsg = NULL;

        while (itCur != itEnd)
        {
            __CGOBJ_AGGRO_LIST_MAP_SECOND_ELEM_PAIR aggro_info = *itCur;

            SAggroMapSecondPairItem gid_dmg_pair = aggro_info.second;
            
            IGObj* pTmpObj = CGame::GetObjByGameID(gid_dmg_pair.dwPlayerGID);

            if (pTmpObj != NULL && pTmpObj->IsPC())
            {
                pObjForSendingFilterMsg = reinterpret_cast<CGObjPC*>(pTmpObj);
                break;
            }

            ++itCur;
        }

        //Reset itCur so it can be used in second loop for writing unique dmg info packet loop.
        itCur = aggro_map->begin();

        if (pObjForSendingFilterMsg == NULL)
        {
            LOG_WRITE(LOG_ERROR, "%s aggro map handled, but no CGObjPC to send msg to filter found on CGame", __FUNCTION__);

            g_NinjaMgr.RemoveObjForDmgMonitor(pObj->GetGameID());
            return res;
        }

        SPosInfo pos;
        pObjForSendingFilterMsg->GetPosInfo(pos);

        CMsgStreamBuffer* pMsg = pObjForSendingFilterMsg->AllocMsgForPeer(MSGID_GS_TO_FILTER);
        pMsg->Write<E_FILTER_GS_ACK_MSG_TYPE::Enum>(E_FILTER_GS_ACK_MSG_TYPE::UNIQUE_DMG_INFO);

        std::wstring uniqueName = CRefDataManager::GetUniqueMonsterInfoByRefObjID(
            pObj->GetRefObjID()).wszName;

        pMsg->WriteStringW(uniqueName);
        pMsg->Write<short>(pos.wRegionID);
        pMsg->Write<int>(std::min<int>(aggro_map->size(), MAX_RECORDS_IN_PACKET));

        int idx = 0;
        std::list<SDmgCritIgnoreInfo> lstCritIgnoreInfo;
        g_NinjaMgr.TryGetCritIgnoreDmgInfo(lstCritIgnoreInfo, pObj->GetGameID());

        while (itCur != itEnd && idx != MAX_RECORDS_IN_PACKET)
        {
            __CGOBJ_AGGRO_LIST_MAP_SECOND_ELEM_PAIR aggro_info = *itCur;

            SAggroMapSecondPairItem gid_dmg_pair = aggro_info.second;
            pMsg->Write<int>(gid_dmg_pair.dwPlayerGID);
            pMsg->Write<int>(gid_dmg_pair.dwDamage);


            int nCharDBID = -1;
            CGObjPC* pCurPC = CObjMgr::GetPlayerByGameID(gid_dmg_pair.dwPlayerGID);
            if (pCurPC != NULL)
                nCharDBID = pCurPC->GetDBID();

            //todo: send crit count etc here
            SDmgCritIgnoreInfo critIgnoreInfo;

            if (g_NinjaMgr.TryGetCritIgnoreDmgInfo(critIgnoreInfo, lstCritIgnoreInfo, nCharDBID))
            {
                pMsg->Write<int>(critIgnoreInfo.nCritCount);
                pMsg->Write<int>(critIgnoreInfo.nIgnoreCount);

                LOG_WRITE(LOG_WARNING, "DmgList [%d] [%d], [char %d] [zerk %d, ignore %d]",
                    gid_dmg_pair.dwPlayerGID, gid_dmg_pair.dwDamage,
                    critIgnoreInfo.nCharDBID, critIgnoreInfo.nCritCount, critIgnoreInfo.nIgnoreCount);

            }
            else
            {
                pMsg->Write<int>(0);
                pMsg->Write<int>(0);
            }

            ++itCur;
            ++idx;
        }

        //pObjForSendingFilterMsg->SendMsgToPeer(pMsg);
    }
    catch (...)
    {
        LOG_WRITE(LOG_ERROR, "%s - exception occoured", __FUNCTION__);
    }

    g_NinjaMgr.RemoveObjForDmgMonitor(pObj->GetGameID());
    return res;
}