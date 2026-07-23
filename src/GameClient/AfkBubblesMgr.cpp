#include "pch.h"
#include "AfkBubblesMgr.h"
#include "MsgStreamBuffer.h"
#include "ICPlayer.h"
#include "GlobalDataManager.h"
#include "GInterface.h"
std::list<int> CAfkBubblesMgr::s_lstAfkGIDs;

#define WSTR_AFK_BUBBLE_EFFECT_NAME	        L"SYSTEM_HELPERMARK"

void CAfkBubblesMgr::Initialize()
{
	
}

void CAfkBubblesMgr::HandleMsg(CMsgStreamBuffer* pMsg)
{
    if (g_pCICPlayer == NULL || g_pCGInterface == NULL)
        return;


    BYTE btUpdateType = pMsg->Read<BYTE>();
    int nGID = pMsg->Read<int>();

    //add
    if (btUpdateType == 0)
    {
        s_lstAfkGIDs.push_back(nGID);
        CAfkBubblesMgr::SetBubblesEffect(nGID, true);
        return;
    }

    //remove
    if (btUpdateType == 1)
    {
        s_lstAfkGIDs.remove(nGID);
        CAfkBubblesMgr::SetBubblesEffect(nGID, false);
        return;
    }

}


void CAfkBubblesMgr::SetBubblesEffect(int nGID, bool bEnabled)
{
    try
    {
        int nEffectID = g_CGlobalDataManager->GetEffectIdByName(WSTR_AFK_BUBBLE_EFFECT_NAME);
        CICPlayer* pTargetPlayer = CICPlayer::GetPlayerByGameID(nGID);
        if (pTargetPlayer == NULL)
            return;

        if (bEnabled)
            pTargetPlayer->MakeEffect(nEffectID);
        else pTargetPlayer->RemoveEffect(nEffectID);
    }
    catch (...)
    {
        printf("%s - exception\n", __FUNCTION__);
    }
}