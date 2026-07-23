// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "MemPool.h"
#include "TextCustoms.h"
#include "MsgStreamBuffer.h"
#include "NetCustoms.h"
#include "MsgHandlerMgr.h"
//#include "GraphicsHook.h"
#include "GraphicsMgr.h"
#include "FormMgr.h"

#include "UniqueHistoryForm.h"
#include "TitleManagerForm.h"
#include "DynamicRankingForm.h"
#include "FortressGuildRankForm.h"
#include "FortressPlayerRankForm.h"
#include "UniqueDmgForm.h"
#include "PinHelper.h"
#include "HwidManager.h"
#include "PackFileMgr.h"
#include "IRMManager.h"
#include "GInterface.h"
#include "IFSystemMessage.h"
#include "IFNotify.h"
#include "StaticPatches.h"
#include "ProtectionMgr.h"
#include "InDev.h"
#include "MemoryUtility.h"
#include "SOItem.h"
#include "InterfaceBuilder.h"
#include "InstanceEdit.h"
#include "IFWholeChat.h"
#include "IFTextBox.h"
#include "IFSlotWithHelp.h"
#include "IFMainPopup.h"
#include "IFInventory.h"
#include "IFEquipment.h"
#include "IFChatWndCtrl.h"
#include "IFChatViewer.h"
#include "Controler.h"
#include "ChatItemLink.h"
#include "GlobalDataManager.h"
#include "TextStringManager.h"
#include "IFEdit.h"
#include "RefDataManager.h"
#include "HidePlayerInfo.h"
#include "PartyCustoms.h"
#include "DiscordManager.h"
#include "BasicPlayerInfo.h"
#include "CustomCharIcons.h"
#include "CustomScrolls.h"
#include "ItemChestForm.h"
#include "FortressCustoms.h"
#include "InDevNew.h"
#include "LibThreadWorker.h"
#include "GFXMainFrame.h"
#include "ProtectionHelper.h"
#include "ProcUtility.h"
#include "MapHider.h"
#include "CharSelectionMod.h"
#include "ICPlayer.h"
#include "GameObjMgr.h"
#include "MyNetProcessIn.h"
#include "UniqueMobTarget.h"
#include "GInterface.h"
#include "OldExpBar.h"
#include "N_InDev.h"
#include "ObjMgr.h"
#include "EventScheduleForm.h"
#include "AfkBubblesMgr.h"
#include "NetDef.h"
#include "GInterface.h"
#include "TextHelper.h"
#include "CrashStuff.h"
#include "n_string.h"
#include "ServerListCustoms.h"
#include "ItemInfoBubbleCustoms.h"
#include "IFStall.h"


#include "PinEntryForm.h"
#include "PinChangeForm.h"
#include "PinCreateForm.h"
#include "GEffSoundBody.h"


#include "MsgBoxWithConfirmation.h"

#include <d3d9.h>

bool bIsProtCheckWorkerRunning = false;


class CGWndBase;
using FN_CGWNDBASE_SET_SIZE_T = int(__thiscall*)(CGWndBase*, int width, int height);

FN_CGWNDBASE_SET_SIZE_T pfnOrigCGWndBase_SetSize = reinterpret_cast<FN_CGWNDBASE_SET_SIZE_T>(0x0064E320);


int __fastcall MyCGWndBase_SetSize(CGWndBase* pWnd, void* /* dummy edx */, int width, int height)
{

    printf("%s -> Ptr = 0x%p, width = %d, height = %d, vft = 0x%x, ret addr = 0x%x\n",
        __FUNCTION__, pWnd, width, height, *(DWORD*)(pWnd), REMODEL_GET_RETURN_ADDRESS());

    DWORD dwVftAddr = *(DWORD*)pWnd;
    width += 100;
    return pfnOrigCGWndBase_SetSize(pWnd, width, height);
}

DWORD WINAPI MyWorker(LPVOID lpParam)
{
    return 0;
#if 1 == 0
    while (true)
    {
        system("cls");

        if (g_pCGInterface)
        {

            BYTE btIndex1 = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            BYTE btIndex2 = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
            BYTE btIndex3 = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
            BYTE btIndex4 = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
            BYTE btIndex5 = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex();

            printf("%d %d %d %d %d\n",
                btIndex1, btIndex2, btIndex3, btIndex4, btIndex5);
        }
        Sleep(1000);
    }
#endif
}
DWORD WINAPI StartupWorker(LPVOID lpParam)
{
    CPackFileMgr::SetupFileManagers();

    CreateThread(NULL, 0, MyWorker, NULL, 0, NULL);

    return 0;
}

void DumpMsgInfo(CMsgStreamBuffer* pMsg)
{
    printf("pMsg = 0x%p\n", pMsg);
    printf("ID = 0x%04x\n", pMsg->GetID());
    printf("Offset = %d Length = %d Remain Read = %d\n",
        pMsg->GetOffset(), pMsg->GetLength(), pMsg->GetRemainRead());
    printf("Front node = 0x%p, CurNode = 0x%p\n", pMsg->GetFrontNode(), pMsg->GetCurrentNode());
    printf("Node count = %d\n", pMsg->GetNodeCount());
}

BYTE btGroupSpawnType = -1;
bool bIsMsgSender = false;




//pMsg-> at point where the item count is being read
std::list<SChatInfoRecord> CreateChatRecords(E_CHAT_TAB eTab, std::wstring str, CMsgStreamBuffer* pMsg)
{
    std::list<SChatInfoRecord> lstResult;

    std::vector<std::wstring> vecItemNames;
    std::vector<CMsgStreamBuffer*> vecItemData;


    //============================================================
    //Read item names & data
    auto nItemCount = pMsg->Read<int>();
    //printf("item count %d\n", nItemCount);

    for (int i = 0; i < nItemCount; i++)
    {
        vecItemNames.push_back(pMsg->ReadStringW());

        auto nItemDataLen = pMsg->Read<int>();

        auto pBuffer = new CMsgStreamBuffer(0xB034);
        for (int j = 0; j < nItemDataLen; j++)
            pBuffer->Write<BYTE>(pMsg->Read<BYTE>());

        vecItemData.push_back(pBuffer);
    }
    //============================================================

    const std::wstring strFontName(L"Times New Roman");
    const int nFontSize = 15;

    const int nFirstMsgPixels = 350;
    const int nNextMsgPixels = 350;

    std::wstring tmp(str);
    int x = 0;
    int nCurMsgSizePx = 0;
    std::vector<std::wstring> vMsgChunks;
    bool bIsSingleChunk = true;

    for (int i = 0; i < str.length(); i++)
    {
        SIZE stCharSize = CTextHelper::GetCharSize(strFontName, nFontSize, str[i]);

        int nPixels = (vMsgChunks.size() == 0) ? nFirstMsgPixels : nNextMsgPixels;

        if (nCurMsgSizePx + stCharSize.cx >= nPixels)
        {
            bIsSingleChunk = false;
            std::wstring chunk = tmp.substr(x, i - x);
            vMsgChunks.push_back(chunk);
            //wprintf(L"chunk %s\n", chunk.c_str());

            x = i;
            nCurMsgSizePx = 0;
        }

        nCurMsgSizePx += stCharSize.cx;
    }

    if (!bIsSingleChunk)
    {
        int nRemain = str.length() - x;
        if (nRemain > 0)
        {
            vMsgChunks.push_back(str.substr(str.length() - nRemain, nRemain));
            //wprintf(L"chunk %s\n", vMsgChunks[vMsgChunks.size() - 1].c_str());

        }
    }

    if (bIsSingleChunk)
        vMsgChunks.push_back(str);

   // printf("______________ chunks = %d ___________________\n", vMsgChunks.size());

    int nFullStrIndex = 0;

    int nCurMsgItemCount = 0;
    bool bHasPartialItemName = false;
    int nItemDataIdx = 0;

    for (int i = 0; i < vMsgChunks.size(); i++)
    {
        int nLeftArrowCount = CChatItemLink::GetCharCountW(vMsgChunks[i], L'<');
        int nRightArrowCount = CChatItemLink::GetCharCountW(vMsgChunks[i], L'>');

        if (nLeftArrowCount == 0 && nRightArrowCount == 0)
        {
            nCurMsgItemCount = 0;
            continue; //nothing to do with this message..
        }
        else
        {
            nCurMsgItemCount = (nLeftArrowCount + nRightArrowCount) / 2;
            if ((nLeftArrowCount + nRightArrowCount) % 2 != 0)
            {
                bHasPartialItemName = true;
                nCurMsgItemCount += 1;
            }
        }

       // printf("%s - items in cur msg [idx %d, count %d]\n",
        //    __FUNCTION__, i, nCurMsgItemCount);


        //In first message, just add all the items...
        if (i == 0)
        {
            SChatInfoRecord stRecord;
            stRecord.nIndex = 0;
            stRecord.strText = vMsgChunks[i];
            stRecord.bHasItem = true;

            int nItemIndex = 0;
            //nCurMsgItemCount for multi-item
            for (int nItemIdx = 0; nItemIdx < nItemCount; nItemIdx++)
            {
                stRecord.vItemNames.push_back(vecItemNames[nItemIdx]);
                stRecord.vBuffers.push_back(vecItemData[nItemIdx]);
            }

            nItemDataIdx += nCurMsgItemCount;
            if (bHasPartialItemName)
                --nItemDataIdx;

            //printf("set index for next msg to %d, has partial item name %d\n", nItemDataIdx, bHasPartialItemName);
            lstResult.push_back(stRecord);
        }
        else
        {
            SChatInfoRecord stRecord;
            stRecord.nIndex = 0;
            stRecord.strText = vMsgChunks[i];
            stRecord.bHasItem = true;

            //if starting with 1, idx + 2 = 3
            /* multi-item
            for (int nItemIdx = nItemDataIdx; nItemIdx < (nCurMsgItemCount + nItemDataIdx); nItemIdx++)
            {
                stRecord.vItemNames.push_back(vecItemNames[nItemIdx]);
                stRecord.vBuffers.push_back(vecItemData[nItemIdx]);
            }
            */

            int nItemIndex = 0;
            for (int nItemIdx = 0; nItemIdx < nItemCount; nItemIdx++)
            {
                stRecord.vItemNames.push_back(vecItemNames[nItemIdx]);
                stRecord.vBuffers.push_back(vecItemData[nItemIdx]);
            }
            nItemDataIdx += nCurMsgItemCount;
            if (bHasPartialItemName)
                --nItemDataIdx;

            lstResult.push_back(stRecord);
        }
    }

    return lstResult;
}

//NOTE: Only to demonstrate packet interception.
E_MSG_HANDLER_RESULT DefaultInMsgHandler(void* pSender, CMsgStreamBuffer* pMsg)
{
    //printf("g_pCICPlayer == 0x%x\n", g_pCICPlayer);

    //CLibThreadWorker::OnGameTick();

   // printf("in 0x%x\n", pMsg->GetID());

#ifdef ENABLE_UNIQUE_TARGET_SYS
    if (pMsg->GetID() == 0xB070)
    {
        return CMyNetProcessIn::On_SERVER_SKILL_CASTING_DATA(pMsg);
    }

    if (pMsg->GetID() == 0x3017)
    {
        btGroupSpawnType = pMsg->Read<BYTE>();
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    if (pMsg->GetID() == 0x3019)
    {
        if (btGroupSpawnType == 2)
        {
            for (int i = 0; i < pMsg->GetRemainRead() / sizeof(int); i++)
            {
                auto nObjGID = pMsg->Read<int>();
                CUniqueMobTarget::OnDespawnTargetObject(nObjGID);
            }
        }
    }

    if (pMsg->GetID() == 0x3016)
    {
        if (g_pCICPlayer)
        {
            auto nGameID = pMsg->Read<int>();
            CUniqueMobTarget::OnDespawnTargetObject(nGameID);
        }
    }
#endif

    if (pMsg->GetID() == 0x3305)
    {
    }

    if (pMsg->GetID() == 0xB021)
    {
        //CMapHider::SetVisible(false);

        //g_pCGInterface->ShowTopNoticeMsgWithDuration(L"Testing long showing msg", 60);

        if (!bIsProtCheckWorkerRunning)
        {
            VMProtectBeginUltra("CrashOnMovAckCheck");

            int count = 100000 + rand() % ((250000 + 1) - 100000);
            void* pData = malloc(count);
            MEMUTIL_WRITE_POINTER((DWORD)GetModuleHandle(NULL) + count, pData, count);

            VMProtectEnd();
            
        }
        //wchar_t* pwszMsg = const_cast<wchar_t*>(L"Countdown, %d secs remaining");
        //CLibThreadWorker::ShowBottomCountdownMsg(pwszMsg, 15);
    }

    //22.02.2022 hwid system update - char data msg
    if (pMsg->GetID() == 0x3013)
    {
        if (g_stHwidCharData.bGotData)
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        //BASIC_DATA_START
        g_stHwidCharData.dwServerTime = pMsg->Read<DWORD>();
        g_stHwidCharData.dwRefObjID = pMsg->Read<DWORD>();
        g_stHwidCharData.btScale = pMsg->Read<BYTE>();
        g_stHwidCharData.btCurLevel = pMsg->Read<BYTE>();
        g_stHwidCharData.btMaxLevel = pMsg->Read<BYTE>();
        g_stHwidCharData.qwExpOffset = pMsg->Read<DWORD64>();
        g_stHwidCharData.dwSExpOffset = pMsg->Read<DWORD>();
        g_stHwidCharData.qwGold = pMsg->Read<DWORD64>();
        g_stHwidCharData.dwSkillPoint = pMsg->Read<DWORD>();
        g_stHwidCharData.wRemainStatPoint = pMsg->Read<WORD>();
        g_stHwidCharData.btRemainHwanCount = pMsg->Read<BYTE>();
        g_stHwidCharData.dwGatheredExpPoint = pMsg->Read<DWORD>();
        g_stHwidCharData.dwHealth = pMsg->Read<DWORD>();
        g_stHwidCharData.dwMana = pMsg->Read<DWORD>();
        g_stHwidCharData.btAutoInvestExp = pMsg->Read<BYTE>();
        g_stHwidCharData.btDailyPK = pMsg->Read<BYTE>();
        g_stHwidCharData.wTotalPK = pMsg->Read<WORD>();
        g_stHwidCharData.dwPkPenaltyPoint = pMsg->Read<DWORD>();
        g_stHwidCharData.btHwanLevel = pMsg->Read<BYTE>();
        g_stHwidCharData.btFreePvpMode = pMsg->Read<BYTE>();

        //INVENTORY_DATA_START
        g_stHwidCharData.btInvSize = pMsg->Read<BYTE>();
        g_stHwidCharData.btInvItemCount = pMsg->Read<BYTE>();

        g_stHwidCharData.bGotData = true;
        CTextCustoms::ClearCharNameColorInfo();

        //printf("%s - char data read complete\n", __FUNCTION__);

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    //22.02.2022 hwid system update - char data end
    if (pMsg->GetID() == 0x34A6)
    {
        if (g_stHwidCharData.bGotData)
        {
            //printf("%s - char data end msg recv, hwid will be sent now\n", __FUNCTION__);
            CHwidManager::Exec();

            g_stHwidCharData.bGotData = false;
        }
        
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    if (pMsg->GetID() == 0x7007)
    {
        if (pMsg->Read<BYTE>() == 0x02)
        {
            g_stHwidCharData.bGotData = false;
        }

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }




    if (pMsg->GetID() == 0xFF2)
    {
        //hacky but works
        CGEffSoundBody::Initialize();

        CRefDataManager::ClearStallInfo();
        CRefDataManager::ClearPartyMatchInfo();
       
        /*
        CHidePlayerInfo::ResetClothData();
        //TODO: Do this from a message handler from filter, for ref data load for icons.
        CCustomCharIcons::MapIconIdWithPath(E_CHAR_ICON_TYPE::LEFT, 1, "icon\\stateodd\\s_stun_icon.ddj");
        CCustomCharIcons::MapIconIdWithPath(E_CHAR_ICON_TYPE::RIGHT, 2, "icon\\stateodd\\s_stun_icon.ddj");
        
        CCustomCharIcons::SetCharIconByCharName("Chernobyl", E_CHAR_ICON_TYPE::LEFT,
            CCustomCharIcons::GetIconPathByIconID(E_CHAR_ICON_TYPE::LEFT, 1)
        );
        */

        /*
        CHidePlayerInfo::ResetClothData();

        //This one needs to be called after the client actually started, after initializing pk2 and other stuff done.
        CRefDataManager::RegisterCharIcon(0x1337, n_string("icon\\stateodd\\s_stun_icon.ddj"));
        CRefDataManager::RegisterCharIcon(0x1338, n_string("icon\\stateodd\\s_panic_icon.ddj"));
        CRefDataManager::RegisterCharIcon(0x1339, n_string("icon\\stateodd\\s_burn_icon.ddj"));

        CCustomCharIcons::SetCharIconByCharName("Chernobyl", E_CHAR_ICON_TYPE::LEFT, 0x1337);
        CCustomCharIcons::SetCharIconByCharName("Chernobyl", E_CHAR_ICON_TYPE::RIGHT, 0x1338);

        CCustomCharIcons::SetCharIconByCharName("IconTest1", E_CHAR_ICON_TYPE::RIGHT, 0x1339);
        
        CHidePlayerInfo::SetCharClothByCharname("Chernobyl", 3);
        CHidePlayerInfo::SetCharClothByCharname("AmmoTest", 4);
        CHidePlayerInfo::SetCharClothByCharname("Cuty", 3);
        CHidePlayerInfo::SetCharClothByCharname("Squirrel", 4);
        CHidePlayerInfo::SetCharClothByCharname("Test_0x01", 4);
        CHidePlayerInfo::SetCharClothByCharname("Test_0x02", 4);

        //update old test
        CHidePlayerInfo::SetCharClothByCharname("Chernobyl", 4);
        CHidePlayerInfo::SetCharClothByCharname("Squirrel", 3);

        CHidePlayerInfo::SetCharClothByGameID(1234, 3);
        
        */

        //CHidePlayerInfo::SetCharClothByCharname("123123", 3);
       // CHidePlayerInfo::SetCharClothByCharname("A15", 4);
        CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::SERVER_SELECTION);
    }

    if (pMsg->GetID() == 0xB025)
    {
        //return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        printf("0xb025 - set bIsSender = false\n");

        auto btResCode = pMsg->Read<BYTE>();
        if (btResCode != 1)
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        auto btChatType = pMsg->Read<BYTE>();
        auto btChatIndex = pMsg->Read<BYTE>();

        if (btChatType != 2)
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        if (pMsg->GetRemainRead() == 0)
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;


#if 1 == 0

        SChatInfoRecord chat;
        chat.nIndex = 0;
        chat.strText = std::wstring(L"");
        //chat.pBuffer = NULL;
        chat.bHasItem = true;


        auto nItemCount = pMsg->Read<int>();
        //printf("item count %d\n", nItemCount);

        for (int i = 0; i < nItemCount; i++)
        {
            chat.vItemNames.push_back(pMsg->ReadStringW());

            auto nItemDataLen = pMsg->Read<int>();

            auto pBuffer = new CMsgStreamBuffer(0xB034);
            for (int j = 0; j < nItemDataLen; j++)
                pBuffer->Write<BYTE>(pMsg->Read<BYTE>());

            chat.vBuffers.push_back(pBuffer);
        }
#endif

        std::string strMsgText = pMsg->ReadStringA();
        std::wstring strCharName = g_pCICPlayer->GetCharName();
        std::string strCharNameA(strCharName.begin(), strCharName.end());

        char szMsgBuf[512] = { 0 };
        sprintf(szMsgBuf, "[%s](TO): %s", strCharName.c_str(), strMsgText.c_str());
        std::string finalMsg(szMsgBuf);
        std::wstring finalMsgW(finalMsg.begin(), finalMsg.end());
        //chat.strText = finalMsgW;

        std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, finalMsgW, pMsg);
        int nRelIndex = 0;


        BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
        BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
        BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
        BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
        BYTE btAcademyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex();

        for (auto& chat : lstRecords)
        {
            chat.eChatTab = E_CHAT_TAB::ANY_TAB;

            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex + nRelIndex;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex + nRelIndex;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex + nRelIndex;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex + nRelIndex;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = btAcademyIndex + nRelIndex;

            ++nRelIndex;
            CChatItemLink::AddToChatLog(chat);
        }

        printf("0xb025 - set issender = false\n");
        bIsMsgSender = false;


        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    if (pMsg->GetID() == 0x3026)
    {
        auto btChatType = pMsg->Read<BYTE>();

        //bot commands fix
        if (btChatType == 1 || btChatType == 2 || btChatType == 3 || btChatType == 4 || btChatType == 5 || btChatType == 6 || btChatType == 11 || btChatType == 16 || btChatType == 9)
            return E_MSG_HANDLER_RESULT::BLOCK;

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        printf("0x3026 - is msg sender = %d\n", bIsMsgSender);
       
        //auto btChatIndex = pMsg->Read<BYTE>();
        
        int nGameID = 0;
        std::string sender;
        std::string msgText;
        std::string fullMsgText;
  
        if (btChatType == 6)
            return E_MSG_HANDLER_RESULT::BLOCK;

        if (btChatType == 1 || btChatType == 3 || btChatType == 13)
        {
            nGameID = pMsg->Read<int>(); //sender gid
        }

        if (btChatType == 2 || btChatType == 4 || btChatType == 5 || btChatType == 6 || btChatType == 9 || btChatType == 11 || btChatType == 16)
            sender = pMsg->ReadStringA();
        msgText = pMsg->ReadStringA();


        CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetText();

        std::wstring wideMsg = pMsg->ReadStringW();
        g_pCGInterface->WriteChatW(5, wideMsg.c_str(), 0x00FF00FF, 1);

        return E_MSG_HANDLER_RESULT::BLOCK;

        //normal global with color (todo)
        if (pMsg->GetRemainRead() < 4 || pMsg->GetRemainRead() == 0)
        {
            bIsMsgSender = false;
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }
            

        if (btChatType == 1 || btChatType == 3 || btChatType == 13)
        {
            char szMsgBuf[512] = { 0 };

            CICPlayer* pSender = CICPlayer::GetPlayerByGameID(nGameID);
            if (pSender != NULL)
            {
                std::wstring tmpSenderNameW = pSender->GetCharName();
                std::string tmpSenderNameA = std::string(tmpSenderNameW.begin(), tmpSenderNameW.end());
                sprintf(szMsgBuf, "[%s]:%s", tmpSenderNameA.c_str(), msgText.c_str());
            }
            else
            {
                sprintf(szMsgBuf, "[Unknown]:%s", msgText.c_str());
            }
            fullMsgText = std::string(szMsgBuf);
        }


        if (btChatType == 2 || btChatType == 4 || btChatType == 5 || btChatType == 6 || btChatType == 9 || btChatType == 11 || btChatType == 16)
        {
            char szMsgBuf[512] = { 0 };

            std::string strChatType;
            switch (btChatType)
            {
            case 2:
                strChatType = "FROM";
                break;
            case 4:
                strChatType = "Party";
                break;
            case 5:
                strChatType = "Guild";
                break;
            case 6:
                strChatType = "";
                break;
            case 11:
                strChatType = "Union";
                break;
            case 16:
                strChatType = "Academy";
                break;
            }

            sprintf(szMsgBuf, "[%s](%s):%s", sender.c_str(), strChatType.c_str(), msgText.c_str());
            fullMsgText = std::string(szMsgBuf);
        }

#if 1 == 0
        printf("real msg len = %d\n", fullMsgText.length());
        std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);
        int nRelIndex = 0;

        for (auto& record : lstRecords)
        {
            record.eChatTab = E_CHAT_TAB::ANY;
            CIFTextBox* pMatchingBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
            record.nIndex = pMatchingBox->GetLastIndex(); //probably + 1

            record.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() + nRelIndex++;
            record.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
            record.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
            record.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
            record.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
            //printf("add chat \n");

            CChatItemLink::AddToChatLog(record);
        }

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
#endif

       // chat.strText = pMsg->ReadStringW();



        //local & local game master, "special" one - chat index does not get messed here
        if (btChatType == 1 || btChatType == 3)
        {
            std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

            pMsg->Seek(0);
            CNetCustoms::SendMsgToClient(pSender, pMsg);

            BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();

 
            if (bIsMsgSender)
            {
                btAnyIndex += lstRecords.size();

                if (btAnyIndex > 100)
                    btAnyIndex = 100 - (lstRecords.size());
            }


            for (auto& chat : lstRecords)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                chat.nIndex = btAnyIndex;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
  
                CChatItemLink::AddToChatLog(chat);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //global
        if (btChatType == 6)
        {
            printf("remain read = %d\n", pMsg->GetRemainRead());

            if (pMsg->GetRemainRead() > 4)
            {
                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

                pMsg->Seek(0);
                CNetCustoms::SendMsgToClient(pSender, pMsg);

                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    //chat.eChatTab = E_CHAT_TAB::ANY;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }

                if (pMsg->GetRemainRead() == 4)
                    DWORD dwColor = pMsg->Read<DWORD>();

                return E_MSG_HANDLER_RESULT::BLOCK;
            }
        }

        //private
        if (btChatType == 2)
        {
            std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

            pMsg->Seek(0);
            CNetCustoms::SendMsgToClient(pSender, pMsg);

            BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
            BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex() - lstRecords.size();
            BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex() - lstRecords.size();
            BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex() - lstRecords.size();
            BYTE btAcademyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex() - lstRecords.size();


            for (auto& chat : lstRecords)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = btAcademyIndex++;
                
                CChatItemLink::AddToChatLog(chat);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //guild
        if (btChatType == 5)
        {
            std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

            pMsg->Seek(0);
            CNetCustoms::SendMsgToClient(pSender, pMsg);
  

            //for ex, 98
            BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
            BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex() - lstRecords.size();

            for (auto& chat : lstRecords)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
 
                CChatItemLink::AddToChatLog(chat);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //union
        if (btChatType == 11)
        {
            std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

            pMsg->Seek(0);
            CNetCustoms::SendMsgToClient(pSender, pMsg);

            //for ex, 98
            BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
            BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex() - lstRecords.size();

     
            for (auto& chat : lstRecords)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                CChatItemLink::AddToChatLog(chat);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //party
        if (btChatType == 4)
        {
            std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(fullMsgText.begin(), fullMsgText.end()), pMsg);

            pMsg->Seek(0);
            CNetCustoms::SendMsgToClient(pSender, pMsg);

            //for ex, 98
            BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
            BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex() - lstRecords.size();

   
            for (auto& chat : lstRecords)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex++;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                CChatItemLink::AddToChatLog(chat);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        bIsMsgSender = false;
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;

        //COldExpBar::SetExpGaugeTextureID(150);
        //printf("squirrel change\n");
        //CHidePlayerInfo::SetCharClothByCharname("Squirrel", 4);
    }

    //19.11.2021 - Discord game SDK update
    if (pMsg->GetID() == 0xB007)
        CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::CHARACTER_SELECTION);

    //Celestial position
    if (pMsg->GetID() == 0x3020)
        CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::IN_GAME);

    //Lvl up
    if (pMsg->GetID() == 0x3054)
        CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::IN_GAME);

    if (pMsg->GetID() == 0x3305)
        CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::IN_GAME);


    if (pMsg->GetID() == 0xB021)
    {
        COldExpBar::SetExpGaugeTextureID(160);

#if 1 == 0
       // 
        //printf("ptr = 0x%x\n", ptr);
        //void* ptr = reinterpret_cast<void* (__thiscall*)()>(0x60AED0)();

        reinterpret_cast<void(__thiscall*)(CIRMManager*, const char*, void*, int)>(0x00469140)(
            g_pCGInterface->GetIRMManager(), 
            "res_ui\\nifundermenubar.2dt", 
            g_pCGInterface->GetIRMManager()->GetResObj<void>(25, 1), 0
                );

        void* ptr = reinterpret_cast<void* (__thiscall*)()>(0x60AED0)();
#endif
        int nGID = pMsg->Read<int>();
        if (nGID == CBasicPlayerInfo::nGameID)
            CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::IN_GAME);
    }
    //printf("MsgID = 0x%x\n", pMsg->GetID());
    //printf("msg id = 0x%x\n", pMsg->GetID());
#if 1 == 0
    if (pMsg->GetID() == 0x3026)
    {
        if (!bIsProtCheckWorkerRunning)
        {
            VMProtectBeginUltra("CrashOnChatResp");

            int count = 100000 + rand() % ((250000 + 1) - 100000);
            void* pData = malloc(count);
            MEMUTIL_WRITE_POINTER((DWORD)GetModuleHandle(NULL) + count, pData, count);

            VMProtectEnd();
        }


        auto btChatType = pMsg->Read<BYTE>();
        std::string strSender;
        std::string strMsg;

        //TODO: Clean this up a bit later, for now should be just fine.
        if (btChatType == 1 || btChatType == 3 || btChatType == 13)
        {
            int nGameID = pMsg->Read<int>();
        }

        if (btChatType == 2 || btChatType == 4 || btChatType == 5 || btChatType == 6 || btChatType == 9 || btChatType == 11 | btChatType == 16)
            strSender = pMsg->ReadStringA();

        strMsg = pMsg->ReadStringA();

        //Not a custom msg..
        if (pMsg->GetRemainRead() == 0)
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;

#ifdef __ENABLE_CHATITEMLINK_V1__OLD
        auto linkType = pMsg->Read<E_CHAT_LINK_CHAT_TYPE>();

        bool bHasItem = true;

        //Special case for globals.
        if (linkType == E_CHAT_LINK_CHAT_TYPE::GLOBAL || linkType == E_CHAT_LINK_CHAT_TYPE::PRIVATE)
            bHasItem = pMsg->Read<bool>();

        std::wstring strMsgW = pMsg->ReadStringW();

        SChatInfoRecord chat;
        chat.nIndex = 0;
        chat.strText = strMsgW;
        chat.pBuffer = NULL;
        chat.bHasItem = bHasItem;

        if (bHasItem)
        {
            chat.pBuffer = new CMsgStreamBuffer(0xB034);

            //RemainRead - 4 for color (24.08.2022 update)

            int remainItemData = pMsg->GetRemainRead();

            //Globals have additional 4 bytes of color after item data..
            if (linkType == E_CHAT_LINK_CHAT_TYPE::GLOBAL)
                remainItemData -= sizeof(DWORD); 

            for (int i = 0; i < remainItemData; i++)
            {
                auto byte = pMsg->Read<BYTE>();
                chat.pBuffer->Write<BYTE>(byte);
            }
        }


        CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
        CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1

        if (linkType == E_CHAT_LINK_CHAT_TYPE::GLOBAL)
        {
            DWORD dwColor = pMsg->Read<DWORD>();

            chat.eChatTab = E_CHAT_TAB::ANY;
            CIFTextBox* pMatchingBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
            chat.nIndex = pMatchingBox->GetLastIndex(); //probably + 1

            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(6, strMsgW.c_str(), dwColor, 1);
        }

        if (linkType == E_CHAT_LINK_CHAT_TYPE::LOCAL)
        {
            chat.eChatTab = E_CHAT_TAB::ANY;
            CIFTextBox* pMatchingBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
            chat.nIndex = pMatchingBox->GetLastIndex(); //probably + 1

            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(6, strMsgW.c_str(), 0xFFFFFFFF, 1);
        }

        if (linkType == E_CHAT_LINK_CHAT_TYPE::PRIVATE)
        {
            chat.eChatTab = E_CHAT_TAB::ANY_TAB;

            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex();

            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(2, strMsgW.c_str(), 0xFF9FFFFE, 1);
        }

        //Displayed at normal chat too :), need to add it like private chat custom index.
        if (linkType == E_CHAT_LINK_CHAT_TYPE::GUILD)
        {
            chat.eChatTab = E_CHAT_TAB::ANY_TAB;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(5, strMsgW.c_str(), 0xFFFFB541, 1);
        }

        if (linkType == E_CHAT_LINK_CHAT_TYPE::UNION)
        {
            chat.eChatTab = E_CHAT_TAB::ANY_TAB;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(11, strMsgW.c_str(), 0xFFC2F573, 1);
        }

        if (linkType == E_CHAT_LINK_CHAT_TYPE::PARTY)
        {
            chat.eChatTab = E_CHAT_TAB::ANY_TAB;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
            chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
            CChatItemLink::AddToChatLog(chat);

            g_pCGInterface->WriteChatW(4, strMsgW.c_str(), 0xFF9AFFD0, 1);
        }

        return E_MSG_HANDLER_RESULT::BLOCK;

#endif

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }
#endif
        //auto hasLinkedItem = pMsg->Read<bool>();
   
    //16.10.2021 - Global chat item link update experimental feature

   
    /*
    if (pMsg->GetID() == 0x1337)
    {
        __int8 btSlotIndex = pMsg->Read<__int8>();
        __int16 tid = pMsg->Read<__int16>();

        CMsgStreamBuffer* pUseItemMsg = new CMsgStreamBuffer(0x704C);
        pUseItemMsg->Write<__int8>(btSlotIndex);
        pUseItemMsg->Write<__int16>(tid);
        pUseItemMsg->Send();

        printf("Sent item use req on slot %d tid 0x%x\n", btSlotIndex, tid);

        
        CMsgStreamBuffer* pBodyChangeMsg = new CMsgStreamBuffer(0x70A7);
        pBodyChangeMsg->Write<BYTE>(0x01);
        pBodyChangeMsg->Send();
        printf("activating zerk..\n");
        

        return E_MSG_HANDLER_RESULT::BLOCK;
    }
    */
    /*
    if (pMsg->GetID() == 0x3038)
    {
        printf("Item effect apply\n");
        DWORD dwGameID = pMsg->Read<DWORD>();
        CICPlayer* pObj = CInDev::GetPlayerByGameID(dwGameID);
        

        CInDev::ApplyHideNameClothes(pObj);
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;

    }*/

    /*
    if (pMsg->GetID() == 0x3039)
    {
        printf("Item effect remove\n");
        DWORD dwGameID = pMsg->Read<DWORD>();
        CICPlayer* pObj = CInDev::GetPlayerByGameID(dwGameID);


        CInDev::ApplyHideNameClothes(pObj);
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }
    */

    
    /*
    if (pMsg->GetID() == 0x1338)
    {
        
        printf("Getting regions  by 0x1338\n");

        CInDev::ClearHideClothesRegions();

        int nRecordCount = pMsg->Read<int>();
        for (int i = 0; i < nRecordCount; i++)
        {
            WORD wRegionID = pMsg->Read<WORD>();
            CInDev::AddHideClothesRegion(wRegionID);
       
            printf("Added region %d\n", wRegionID);
        }


        return E_MSG_HANDLER_RESULT::BLOCK;
    }*/

#if TRUE == FALSE
    if (pMsg->GetID() == 0x1340)
    {
       
        /*
        printf("Setting by 0x1340\n");

        int nRecordCount = pMsg->Read<int>();
        for (int i = 0; i < nRecordCount; i++)
        {
            DWORD dwGameID = pMsg->Read<DWORD>();
            CICPlayer* pPlayer = CInDev::GetPlayerByGameID(dwGameID);
            if(pPlayer != NULL)
                CInDev::ApplyHideNameClothes(pPlayer);
        }
        */

        DWORD dwGameID = pMsg->Read<DWORD>();
        printf("0x1340 received gid = %d\n", dwGameID);
        CICPlayer* pPlayer = CInDev::GetPlayerByGameID(dwGameID);
        if (pPlayer != NULL)
            CInDev::ApplyHideNameClothes(pPlayer);

        printf("Applied cloth to 0x%p\n", pPlayer);
        return E_MSG_HANDLER_RESULT::BLOCK;
    }
#endif


    //TODO: Reset cloth after spawn (AFTER 0x3305).
    if (pMsg->GetID() == 0x3305)
    {
#ifdef ENABLE_GUI_SYSTEM

        std::shared_ptr<CUniqueHistoryForm> pUniqueHistoryForm = CFormMgr::GetForm<CUniqueHistoryForm>(
            E_FORM_TYPE::UNIQUE_HISTORY
            );

        pUniqueHistoryForm->SendRefreshReq();

        std::shared_ptr<CTitleManagerForm> pTitleMgrForm = CFormMgr::GetForm<CTitleManagerForm>(
            E_FORM_TYPE::TITLE_MANAGER
            );

        pTitleMgrForm->SendRefreshReq();

        std::shared_ptr<CDynamicRankingForm> pDynamicRankingForm = CFormMgr::GetForm<CDynamicRankingForm>(
            E_FORM_TYPE::DYNAMIC_RANKING
            );

        pDynamicRankingForm->SendRefreshAllReq();

        std::shared_ptr<CEventScheduleForm> pEventScheduleForm = CFormMgr::GetForm<CEventScheduleForm>(
            E_FORM_TYPE::EVENT_SCHEDULE
            );

        pEventScheduleForm->SendRefreshReq();

       // std::shared_ptr<CStaticMenuForm> pStaticMenuForm = CFormMgr::GetStaticMenuForm();
        CFormMgr::ToggleForm(E_FORM_TYPE::STATIC_MENU, true);
       // CFormMgr::ToggleForm(E_FORM_TYPE::EV_TIMER_SMALL, true);

        //CFormMgr::ToggleForm(E_FORM_TYPE::EXIT_GAME_QUESTION, true);
        printf("The static menu should be toggled\n");

        //CFormMgr::CloseAllForms();
#endif
    }

    if (pMsg->GetID() == 0x34B5)
    {
#ifdef ENABLE_GUI_SYSTEM
        CFormMgr::CloseAllForms();
#endif
        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

#if 1 == 0
    if (pMsg->GetID() == 0xB007)
    {
        //If char selection ack is char listing.
        if (pMsg->Read<uint8_t>() == 0x02)
        {
            //If success.
            if (pMsg->Read<uint8_t>() == 0x01)
            {
#ifdef ENABLE_GUI_SYSTEM
                //NOTE: Temporal, to be moved.
                auto pPlayerAssignedTitleReq = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
                pPlayerAssignedTitleReq->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::PLAYER_ASSIGNED_TITLE_LIST);
                pPlayerAssignedTitleReq->Send();
#endif

                //Send HWID here?
                CHwidManager::SendPacket();

                std::cout << "Sent HWID info (char sel) s->c list ack" << std::endl;
            }
        }
    }
#endif

    if (pMsg->GetID() == 0x300A)
    {
#ifdef ENABLE_GUI_SYSTEM
        CFormMgr::CloseAllForms();
#endif

    }

#ifdef ENABLE_GUI_SYSTEM

    //Chat item link update.
    if (pMsg->GetID() == 0xB007)
    {
        auto btType = pMsg->Read<BYTE>();
        if (btType == 0x02) //char list
        {
#ifdef __ENABLE_CHATITEMLINK_V1__
            CChatItemLink::ResetState();
            CChatItemLink::ClearChatLog();
#endif
        }
    }


#if 1 == 0

    //Coming from GS.. need 2 do smth about it
    if (pMsg->GetID() == MSGID_FILTER_OR_GS_TO_CLIENT) //0x5011
    {
        auto ackType = pMsg->Read<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE>();

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_CLOTH)
        {
            std::string strCharName = pMsg->ReadStringA();
            BYTE btClothID = pMsg->Read<BYTE>();

            printf("Set cloth %s -> %d\n", strCharName.c_str(), btClothID);
            CHidePlayerInfo::SetCharClothByCharname(strCharName, btClothID);
        }
        return E_MSG_HANDLER_RESULT::BLOCK;
    }
#endif

    //Stall talk response
    if (pMsg->GetID() == 0xB0B3)
    {
        //Execute handler so stall gets 'created' for visitor.
        CNetCustoms::SendMsgToClient(pMsg);
        pMsg->Seek(0);

        auto btResult = pMsg->Read<BYTE>();
        //Original msg sent already, block duplicate
        if (btResult != 1)
            return E_MSG_HANDLER_RESULT::BLOCK;

        auto nGameID = pMsg->Read<int>();

        CIFStall* pStall = CIFStall::GetInstance();

        if (pStall != NULL)
        {
            SStallInfoRecord stRecord;
            ZeroMemory(&stRecord, sizeof(SStallInfoRecord));

            if (CRefDataManager::TryGetStallInfoRecord(stRecord, nGameID))
            {
                CIFStall* pStall = CIFStall::GetInstance();
                if (pStall != NULL)
                {
                    if (pStall->GetOwnerGameID() == nGameID)
                        pStall->SetMessage(stRecord.strMessage.c_str());
                }
            }
        }

        return E_MSG_HANDLER_RESULT::BLOCK;
    }

    //FILTER_ACK_MSG
    if (pMsg->GetID() == MSGID_FILTER_OR_GS_TO_CLIENT)
    {
        auto ackType = pMsg->Read<E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::Enum>();
      
        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::TP_CONFIRM_SHOW_WND)
        {
            CFormMgr::ToggleForm(E_FORM_TYPE::TELEPORT_CONFIRM_BOX, true);
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_EVENT_TIMER)
        {

#if 1 == 0
            auto btType = pMsg->Read<BYTE>();
            auto nSeconds = pMsg->Read<int>();
#pragma pack(push, 1)
            struct STimerRelated
            {
                int unk1;
                int nSeconds;
            };
#pragma pack(pop)
            //CBattleArenaMgr*
            STimerRelated* ptr = reinterpret_cast<STimerRelated * (__thiscall*)(CGInterface*)>(0x007793C0)(g_pCGInterface);
            printf("timer ptr = 0x%x\n ", ptr);
            if (ptr == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

           // reinterpret_cast<void(__thiscall*)(void*)>(0x004DE5E0)(*(DWORD*)ptr);
            ptr->nSeconds = nSeconds;

            //CIFTimerWnd
            void* ptr2 = reinterpret_cast<void* (__thiscall*)(CGInterface*)>(0x00777A30)(g_pCGInterface);
            printf("ptr2 = 0x%x\n", ptr2);
            if (ptr2 != NULL)
            {
                //SetTimer?
                reinterpret_cast<void(__thiscall*)(void*, int, int)>(0x00566240)(ptr2, nSeconds, 0);
                reinterpret_cast <void(__thiscall*)(void*)>(0x00566970)(ptr2);
            }
#endif

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::ITEM_ASK_BEFORE_USE_LIST)
        {
            CRefDataManager::ClearAskItemBeforeUseRecords();

            auto nCount = pMsg->Read<int>();
            for (int i = 0; i < nCount; i++)
            {
                auto nRefItemID = pMsg->Read<int>();
                CRefDataManager::AddItemAskBeforeUseID(nRefItemID);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PIN_CREATE_RESULT)
        {
            auto btResult = pMsg->Read<BYTE>();
            if (btResult == 1)
            {
                printf("Pin create success, close form\n");
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
            }

            //Request to show the form.
            if (btResult == 2)
            {
                g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_OPEN_PATH, 1.0f);
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, true);

                auto form = CFormMgr::GetForm<CPinCreateForm>(E_FORM_TYPE::PIN_CREATE);
                form->FocusFirstInput();
                form->SetLocationDependingOnRes();
                form->HighlightDefaultInput();
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PIN_ENTER_RESPONSE)
        {
            auto btResult = pMsg->Read<BYTE>();

            if (btResult == 1)
            {
                printf("Pin entry success, close form\n");
               
                CIFStall::SetIsCreateLocked(false);
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
                CFormMgr::GetForm<CPinEntryForm>(E_FORM_TYPE::PIN_ENTRY)->SetLocationDependingOnRes();
            }

            //Request to show form.
            if (btResult == 2)
            {
                g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_OPEN_PATH, 1.0f);

                auto bLocked = pMsg->Read<bool>();

                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, true);
                auto form = CFormMgr::GetForm<CPinEntryForm>(E_FORM_TYPE::PIN_ENTRY);
                form->SetState(bLocked);
                form->SetLocationDependingOnRes();
                form->HighlightDefaultInput();
            }

            //When system gets disabled
            if (btResult == 3)
            {
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PIN_CHANGE_RESPONSE)
        {
            auto btResult = pMsg->Read<BYTE>();
            if (btResult == 1)
            {
                printf("Pin change success\n");
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
            }

            if (btResult == 2)
            {
                CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CHANGE, true);

                auto form = CFormMgr::GetForm<CPinChangeForm>(E_FORM_TYPE::PIN_CHANGE);
                form->SetLocationDependingOnRes();
                form->HighlightDefaultInput();
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }


        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PIN_LOCK_STATE)
        {
            auto btIsLocked = pMsg->Read<bool>();
            CIFStall::SetIsCreateLocked(btIsLocked);
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PINNED_TOP_MSG)
        {
            std::wstring strMsg = pMsg->ReadStringW();
            auto nDurationSecs = pMsg->Read<int>();

            if(g_pCICPlayer != NULL && g_CGInterface != NULL)
                g_CGInterface->ShowTopNoticeMsgWithDuration(strMsg.c_str(), nDurationSecs);

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PARTY_MATCH_INFO_LIST)
        {
            auto nCount = pMsg->Read<int>();

            for (int i = 0; i < nCount; i++)
            {
                auto nID = pMsg->Read<int>();
                std::wstring strTitle = pMsg->ReadStringW();

                CRefDataManager::AddOrUpdatePartyTitle(nID, strTitle);
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PARTY_MATCH_INFO_UPDATE)
        {
            auto nID = pMsg->Read<int>();
            std::wstring strTitle = pMsg->ReadStringW();

            CRefDataManager::AddOrUpdatePartyTitle(nID, strTitle);

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::STALL_INFO_LIST)
        {
            auto nCount = pMsg->Read<int>();

            for (int i = 0; i < nCount; i++)
            {
                auto nGID = pMsg->Read<int>();
                std::wstring strName = pMsg->ReadStringW();
                std::wstring strMsg = pMsg->ReadStringW();

                CRefDataManager::AddOrUpdateStallInfo(nGID, strName, strMsg);

                if (g_pCICPlayer != NULL && g_pCGInterface != NULL)
                {
                    //wprintf(L"Add stall info list %d - %s %s\n", nGID, strName.c_str(), strMsg.c_str());
                    //Update stall names around if they are in visible range
                    CICPlayer* pStallPlayer = CICPlayer::GetPlayerByGameID(nGID);
                    if (pStallPlayer != NULL)
                    {
                        pStallPlayer->SetStallName(strName.c_str());
                    }
                }
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::STALL_INFO_UPDATE)
        {
            auto eType = pMsg->Read<BYTE>();

            //UPDATE_TYPE_STALL_NAME
            if (eType == 0)
            {
                auto nGID = pMsg->Read<int>();
                std::wstring strText = pMsg->ReadStringW();

                CRefDataManager::AddOrUpdateStallName(nGID, strText);
                //wprintf(L"Stall info update %d - %s\n", nGID, strText.c_str());

                if (g_pCICPlayer != NULL && g_pCGInterface != NULL)
                {
                    CICPlayer* pStallPlayer = CICPlayer::GetPlayerByGameID(nGID);
                    if (pStallPlayer != NULL)
                    {
                        pStallPlayer->SetStallName(strText.c_str());

                        CIFStall* pStall = CIFStall::GetInstance();
                        if (pStall != NULL)
                        {
                            if (pStall->GetOwnerGameID() == nGID)
                                pStall->SetNameInsideStall(strText.c_str());
                        }
                    }
                }

                return E_MSG_HANDLER_RESULT::BLOCK;
            }

            //UPDATE_TYPE_STALL_MSG
            if (eType == 1)
            {
                auto nGID = pMsg->Read<int>();
                std::wstring strText = pMsg->ReadStringW();

                CRefDataManager::AddOrUpdateStallMsg(nGID, strText);

                if (g_pCICPlayer != NULL && g_pCGInterface != NULL)
                {
                    CIFStall* pStall = CIFStall::GetInstance();
                    if (pStall != NULL)
                    {
                        if (pStall->GetOwnerGameID() == nGID)
                            pStall->SetMessage(strText.c_str());
                    }
                }

                return E_MSG_HANDLER_RESULT::BLOCK;
            }
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::HIDE_PLAYER_INFO_REGION_LIST)
        {
            CHidePlayerInfo::Clear();

            int nCount = pMsg->Read<int>();
            for (int i = 0; i < nCount; i++)
            {
                WORD wRegionID = pMsg->Read<WORD>();
                CHidePlayerInfo::AddRegion(wRegionID);
            }
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAT_INFO_NEW)
        {
            if (g_pCICPlayer == NULL || g_pCGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            auto btChatType = pMsg->Read<BYTE>();
            //printf("recv chat type 0x%x\n", btChatType);

            if (btChatType == 9)
            {
                std::wstring text = pMsg->ReadStringW();
                //g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFFFFFFFF, 1);
                g_pCGInterface->WriteStallChatW(1, text.c_str(), 0xFFFFFFFF);
                return E_MSG_HANDLER_RESULT::BLOCK;
            }

            //Local & GameMaster chat (same kind)
            if (btChatType == 1)
            {
                std::wstring text = pMsg->ReadStringW();
                int nSenderGameID = pMsg->Read<int>();

                g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFFFFFFFF, 1);
                CICPlayer* pSender = CICPlayer::GetPlayerByGameID(nSenderGameID);
                if (pSender != NULL)
                {
                    auto name_soop_it = std::find(text.begin(), text.end(), L':');
                    if (name_soop_it != text.end())
                    {
                        ++name_soop_it; //skip ':'
                        text = text.substr(std::distance(text.begin(), name_soop_it), text.end() - name_soop_it);
                    }
                    o_wstring tmp(text.c_str());
                    pSender->ShowChatBubble(tmp, 0xFFFFFFFF);
                }

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                
                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, text, pMsg);
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                printf("created record count %d\n", lstRecords.size());


                if (btAnyIndex > 100)
                    btAnyIndex = 100 - (lstRecords.size());

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                    chat.nIndex = btAnyIndex;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }
            }


            //Game Master local chat
            if (btChatType == 3)
            {
                std::wstring text = pMsg->ReadStringW();
                int nSenderGameID = pMsg->Read<int>();

                g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFFFFAEC3, 1);
                CICPlayer* pSender = CICPlayer::GetPlayerByGameID(nSenderGameID);
                if (pSender != NULL)
                {
                    auto name_soop_it = std::find(text.begin(), text.end(), L':');
                    if (name_soop_it != text.end())
                    {
                        ++name_soop_it; //skip ':'
                        text = text.substr(std::distance(text.begin(), name_soop_it), text.end() - name_soop_it);
                    }
                    o_wstring tmp(text.c_str());
                    pSender->ShowChatBubble(tmp, 0xFFFFAEC3);
                }

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;


                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, text, pMsg);
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex() - lstRecords.size();
                BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex() - lstRecords.size();
                BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex() - lstRecords.size();
                BYTE btAcademyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex() - lstRecords.size();

                printf("created record count %d\n", lstRecords.size());


                if (btAnyIndex > 100)
                    btAnyIndex = 100 - (lstRecords.size());

                if (btPartyIndex > 100)
                    btPartyIndex = 100 - (lstRecords.size());

                if (btGuildIndex > 100)
                    btGuildIndex = 100 - (lstRecords.size());

                if (btUnionIndex > 100)
                    btUnionIndex = 100 - (lstRecords.size());

                if (btAcademyIndex > 100)
                    btAcademyIndex = 100 - (lstRecords.size());

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                    chat.nIndex = btAnyIndex;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = btAcademyIndex++;

                    CChatItemLink::AddToChatLog(chat);
                }
            }
            //Guild
            if (btChatType == 5)
            {
                std::wstring text = pMsg->ReadStringW();
                g_CGInterface->WriteChatW(btChatType, text.c_str(), 0xFFFFB541, 1);


                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);

                printf("created record count %d\n", lstRecords.size());
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex() - lstRecords.size();

                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                if (btGuildIndex > 100)
                    btGuildIndex = 100 - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            //Union
            if (btChatType == 11)
            {
                std::wstring text = pMsg->ReadStringW();
                g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFFC2F573, 1);

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);

                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex() - lstRecords.size();


                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                if (btUnionIndex > 100)
                    btUnionIndex = 100 - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            //Party
            if (btChatType == 4)
            {
                std::wstring text = pMsg->ReadStringW();
                g_CGInterface->WriteChatW(btChatType, text.c_str(), 0xFF9AFFD0, 1);

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex() - lstRecords.size();

                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                if (btPartyIndex > 100)
                    btPartyIndex = 100 - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            if (btChatType == 16)
            {
                std::wstring text = pMsg->ReadStringW();
                g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFF64C7FF, 1);

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btAcademyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex() - lstRecords.size();


                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                if (btAcademyIndex > 100)
                    btAcademyIndex = 100 - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = btAcademyIndex;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            //Private
            if (btChatType == 2)
            {
                std::wstring text = pMsg->ReadStringW();
                //wprintf(L"msg = %s\n", text.c_str());
                g_pCGInterface->WriteChatW(btChatType, text.c_str(), 0xFF9FFFFE, 1);

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);

                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();
                BYTE btPartyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex() - lstRecords.size();
                BYTE btGuildIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex() - lstRecords.size();
                BYTE btUnionIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex() - lstRecords.size();
                BYTE btAcademyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex() - lstRecords.size();


                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                if (btPartyIndex > 100)
                    btPartyIndex = 100 - lstRecords.size();

                if (btGuildIndex > 100)
                    btGuildIndex = 100 - lstRecords.size();

                if (btUnionIndex > 100)
                    btUnionIndex = 100 - lstRecords.size();

                if (btAcademyIndex > 100)
                    btAcademyIndex = 100 - lstRecords.size();


                for (auto& chat : lstRecords)
                {
                    chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = btPartyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = btGuildIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = btUnionIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = btAcademyIndex++;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            //Global
            if (btChatType == 6)
            {
                std::wstring text = pMsg->ReadStringW();
                int nSenderGameID = pMsg->Read<int>();
                DWORD dwColor = pMsg->Read<DWORD>();

                //orig color 0xFFFFFF00
                g_pCGInterface->WriteChatW(btChatType, text.c_str(), dwColor, 1);
                CICPlayer* pSender = CICPlayer::GetPlayerByGameID(nSenderGameID);
                if (pSender != NULL)
                {
                    //++name_soop_it to skip ':'
                    auto name_soop_it = std::find(text.begin(), text.end(), L':');
                    if (name_soop_it != text.end())
                    {
                        ++name_soop_it; //skip ':'
                        text = text.substr(std::distance(text.begin(), name_soop_it), text.end() - name_soop_it);
                    }

                    o_wstring tmp(text.c_str());
                    pSender->ShowChatBubble(tmp, dwColor);
                }

                if (pMsg->GetRemainRead() == 0)
                    return E_MSG_HANDLER_RESULT::BLOCK;

                std::list<SChatInfoRecord> lstRecords = CreateChatRecords(E_CHAT_TAB::ANY_TAB, std::wstring(text.begin(), text.end()), pMsg);
                BYTE btAnyIndex = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex() - lstRecords.size();

                if (btAnyIndex > 100)
                    btAnyIndex = 100 - lstRecords.size();

                for (auto& chat : lstRecords)
                {
                    //chat.eChatTab = E_CHAT_TAB::ANY;

                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = btAnyIndex++;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                    chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                    CChatItemLink::AddToChatLog(chat);
                }
            }

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_CLOTH)
        {
            std::string strCharName = pMsg->ReadStringA();
            BYTE btClothID = pMsg->Read<BYTE>();

            //CHidePlayerInfo::SetCharClothByCharname(strCharName, btClothID);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_BOTTOM_MSG)
        {
            std::wstring wmsg = pMsg->ReadStringW();

            if (g_pCICPlayer != NULL && g_pCGInterface != NULL)
                g_pCGInterface->WriteBottomMsg(wmsg.c_str());

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_BOTTOM_MSG_VISIBLE)
        {
            bool bVisible = pMsg->Read<bool>();

            if (g_pCICPlayer != NULL && g_pCGInterface != NULL)
                g_pCGInterface->SetBottomMsgVisible(bVisible);

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_BOTTOM_COOLDOWN_MSG)
        {
            if (g_pCICPlayer == NULL || g_pCGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            std::wstring msg = pMsg->ReadStringW();
            int nCooldownSec = pMsg->Read<int>();

            wchar_t* pwszNew = new wchar_t[msg.length() + 1];
            lstrcpyW(pwszNew, msg.c_str());

            CLibThreadWorker::ShowBottomCountdownMsg(pwszNew, nCooldownSec);
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //printf("Received ackType = %d\n", ackType);
        //Chat item link update 12.11.2021, move to 0x3026 to enable chat log visibility for bots.
        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAT_ITEM_INFO)
        {
            if (g_pCICPlayer == NULL || g_pCGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            auto linkType = pMsg->Read<E_CHAT_LINK_CHAT_TYPE>();
            auto bHasItem = pMsg->Read<bool>();
            std::wstring strMsgW = pMsg->ReadStringW();

            SChatInfoRecord chat;
            chat.nIndex = 0;
            chat.strText = strMsgW;
            //chat.pBuffer = NULL;
            chat.bHasItem = bHasItem;

            //wprintf(L"hasItem = %d, msg = %s\n", bHasItem, strMsgW.c_str());

            if (bHasItem)
            {
                auto nItemCount = pMsg->Read<int>();
                for (int i = 0; i < nItemCount; i++)
                {
                    chat.vItemNames.push_back(pMsg->ReadStringW());

                    auto nItemDataLen = pMsg->Read<int>();

                    auto pBuffer = new CMsgStreamBuffer(0xB034);
                    for (int j = 0; j < nItemDataLen; j++)
                        pBuffer->Write<BYTE>(pMsg->Read<BYTE>());

                    chat.vBuffers.push_back(pBuffer);
                }

#if 1 == 0
                chat.pBuffer = new CMsgStreamBuffer(0xB034);

                //RemainRead - 4 for color (24.08.2022 update)

                int remainItemData = pMsg->GetRemainRead();

                //Globals have additional 4 bytes of color after item data..
                if (linkType == E_CHAT_LINK_CHAT_TYPE::GLOBAL)
                    remainItemData -= sizeof(DWORD);

                for (int i = 0; i < remainItemData; i++)
                {
                    auto byte = pMsg->Read<BYTE>();
                    chat.pBuffer->Write<BYTE>(byte);
                }
#endif
            }


            CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
            CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1

            if (linkType == E_CHAT_LINK_CHAT_TYPE::GLOBAL)
            {
                DWORD dwColor = pMsg->Read<DWORD>();

                chat.eChatTab = E_CHAT_TAB::ANY;
                CIFTextBox* pMatchingBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
                chat.nIndex = pMatchingBox->GetLastIndex(); //probably + 1

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(6, strMsgW.c_str(), dwColor, 1);
            }

            if (linkType == E_CHAT_LINK_CHAT_TYPE::LOCAL)
            {
                chat.eChatTab = E_CHAT_TAB::ANY;
                CIFTextBox* pMatchingBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
                chat.nIndex = pMatchingBox->GetLastIndex(); //probably + 1

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;

                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(6, strMsgW.c_str(), 0xFFFFFFFF, 1);
            }

            if (linkType == E_CHAT_LINK_CHAT_TYPE::PRIVATE)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;

                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY)->GetLastIndex();

                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(2, strMsgW.c_str(), 0xFF9FFFFE, 1);
            }

            //Displayed at normal chat too :), need to add it like private chat custom index.
            if (linkType == E_CHAT_LINK_CHAT_TYPE::GUILD)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(5, strMsgW.c_str(), 0xFFFFB541, 1);
            }

            if (linkType == E_CHAT_LINK_CHAT_TYPE::UNION)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(11, strMsgW.c_str(), 0xFFC2F573, 1);
            }

            if (linkType == E_CHAT_LINK_CHAT_TYPE::PARTY)
            {
                chat.eChatTab = E_CHAT_TAB::ANY_TAB;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ANY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::PARTY] = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY)->GetLastIndex();
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::GUILD] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::UNION] = -1;
                chat.arrChatIndexes[(BYTE)E_CHAT_TAB::ACADEMY] = -1;
                CChatItemLink::AddToChatLog(chat);

                g_pCGInterface->WriteChatW(4, strMsgW.c_str(), 0xFF9AFFD0, 1);
            }
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::AFK_PLAYER_LIST)
        {
            if (g_pCICPlayer == NULL || g_CGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            int count = pMsg->Read<int>();
            for (int i = 0; i < count; i++)
            {
                int gid = pMsg->Read<int>();
                CAfkBubblesMgr::SetBubblesEffect(gid, true);
            }
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::AFK_PLAYER_LIST_UPDATE)
        {
           
            CAfkBubblesMgr::HandleMsg(pMsg);
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAT_ITEM_INFO_RESET_STATE)
        {
#ifdef __ENABLE_CHATITEMLINK_V1__
            CChatItemLink::ResetState();
#endif
        }


        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::LAST_UNIQUE_KILL_INFO)
        {
            std::shared_ptr<CUniqueHistoryForm> pForm = CFormMgr::GetForm<CUniqueHistoryForm>(
                E_FORM_TYPE::UNIQUE_HISTORY
                );

            return pForm->ReadMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::AVAILABLE_TITLE_LIST)
        {
            std::shared_ptr<CTitleManagerForm> pForm = CFormMgr::GetForm<CTitleManagerForm>(
                E_FORM_TYPE::TITLE_MANAGER
                );

            return pForm->ReadMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::UPDATE_TITLE)
        {
            printf("Title updated, block ack\n");
            pMsg->Read<bool>();
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::BROADCAST_PLAYER_ASSIGNED_TITLE_LIST)
        {
            if (g_pCICPlayer == NULL || g_CGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            printf("Player-assigned title list ack received.\n");

            //TODO: Read stuff, assign titles.
            int count = pMsg->Read<int>();

            for (int i = 0; i < count; i++)
            {
                std::string charname = pMsg->ReadStringA();
                std::string titleText = pMsg->ReadStringA();
                auto colorR = pMsg->Read<uint8_t>();
                auto colorG = pMsg->Read<uint8_t>();
                auto colorB = pMsg->Read<uint8_t>();

      
                DWORD color = D3DCOLOR_ARGB(0xFF, colorR, colorG, colorB);

                printf("Color = 0x%x\n", color);

                CTextCustoms::SetTitleColor(charname, color);
                CTextCustoms::SetTitleText(charname, titleText);
            }
        }


        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::BROADCAST_PLAYER_TITLE_CHANGE)
        {
            if (g_pCICPlayer == NULL || g_CGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;


            printf("Player updated title ack recv\n");

            std::string charname = pMsg->ReadStringA();
            std::string titleText = pMsg->ReadStringA();
            auto colorR = pMsg->Read<uint8_t>();
            auto colorG = pMsg->Read<uint8_t>();
            auto colorB = pMsg->Read<uint8_t>();

            DWORD color = D3DCOLOR_ARGB(0xFF, colorR, colorG, colorB);
            printf("Color = 0x%x\n", color);

            CTextCustoms::SetTitleColor(charname, color);
            CTextCustoms::SetTitleText(charname, titleText);
        }
        
        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAR_NAME_COLORS)
        {
            printf("Charname color list recv\n");
            
            auto nCount = pMsg->Read<int>();

            for (int i = 0; i < nCount; i++)
            {
                std::string charname = pMsg->ReadStringA();
                auto colorR = pMsg->Read<uint8_t>();
                auto colorG = pMsg->Read<uint8_t>();
                auto colorB = pMsg->Read<uint8_t>();

                DWORD color = D3DCOLOR_ARGB(0xFF, colorR, colorG, colorB);

                CTextCustoms::SetCharnameColor(charname, color);
                printf("set charname %s color 0x%x\n", charname.c_str(), color);
            }
        }
#
        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::HIDE_CLOTH_REGIONS_LIST)
        {
#if 1 == 0
            //return E_MSG_HANDLER_RESULT::BLOCK;

            //CRefDataManager::GetHideClothRegions().clear();

            int nCount = pMsg->Read<int>();
            for (int i = 0; i < nCount; i++)
                CRefDataManager::AddHideClothRegion(pMsg->Read<WORD>());

#define g_pCICPlayer (*((CICPlayer**)0x00EEF5EC))
            CHidePlayerInfo::ApplyClothForPlayer(g_pCICPlayer);
            printf("Hide cloth regions are set\n");
            //Save the region list to my ref data mgr.
#endif
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::GUI_EVENT_SCHEDULE)
        {
            auto form = CFormMgr::GetForm<CEventScheduleForm>(E_FORM_TYPE::EVENT_SCHEDULE);
            form->ReadMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::DYNAMIC_RANKING_INFO)
        {
            std::shared_ptr<CDynamicRankingForm> pDynamicRankingForm = CFormMgr::GetForm<CDynamicRankingForm>(
                E_FORM_TYPE::DYNAMIC_RANKING
                );
            pDynamicRankingForm->ReadRankingMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::DYNAMIC_RANKING_OWN_INFO)
        {
            std::shared_ptr<CDynamicRankingForm> pDynamicRankingForm = CFormMgr::GetForm<CDynamicRankingForm>(
                E_FORM_TYPE::DYNAMIC_RANKING
                );
            pDynamicRankingForm->ReadOwnRankMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::FORTRESS_KILL_RANK_INFO)
        {
            std::shared_ptr<CFortressGuildRankForm> pFortGuildRankForm = CFormMgr::GetForm<CFortressGuildRankForm>(
                E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO
                );

            std::shared_ptr<CFortressPlayerRankForm> pFortPlayerRankForm = CFormMgr::GetForm<CFortressPlayerRankForm>(
                E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO
                );

            pFortGuildRankForm->ReadMsg(pMsg);
            pFortPlayerRankForm->ReadMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::FORTRESS_KILL_RANK_FORM_VISIBILITY)
        {
            bool show = pMsg->Read<bool>();

            CFormMgr::GetForm<CFortressGuildRankForm>(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO)->ClearRows();
            CFormMgr::GetForm<CFortressPlayerRankForm>(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO)->ClearRows();

            CFormMgr::ToggleForm(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO, show);
            CFormMgr::ToggleForm(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO, show);
        }

        if(ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::UNIQUE_DAMAGE_INFO)
        {
            if (g_pCICPlayer == NULL || g_CGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;


            CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, true);
            auto form = CFormMgr::GetForm<CUniqueDmgForm>(E_FORM_TYPE::UNIQUE_DAMAGE);
            form->ReadMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::HIDE_UNIQUE_DAMAGE_FORM)
        {
            CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_PIN_CREATE_FORM)
        {
            //auto form = CFormMgr::GetPinCreateForm();
            CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, true);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::PIN_CREATE_RESULT)
        {
            CFormMgr::CloseAllForms();
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::HWID_REQUEST_INFO)
        {
            CHwidManager::Exec();
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SET_CHAR_ICON)
        {
            std::string strCharName = pMsg->ReadStringA();
            BYTE btIconType = pMsg->Read<BYTE>();
            int nRefIconID = pMsg->Read<int>();

            printf("Setting icon %s -> %d %d\n", strCharName.c_str(), btIconType, nRefIconID);

            CCustomCharIcons::SetCharIconByCharName(strCharName, (E_CHAR_ICON_TYPE)btIconType,
                CCustomCharIcons::GetIconPathByIconID((E_CHAR_ICON_TYPE)btIconType, nRefIconID)
            );
            //CCustomCharIcons::SetCharIconByCharName(strCharName, btIconType, )
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_TOP_MESSAGE)
        {
            if (g_pCICPlayer == NULL || g_CGInterface == NULL)
                return E_MSG_HANDLER_RESULT::BLOCK;

            std::wstring msgText = pMsg->ReadStringW();
            auto type = pMsg->Read<E_TOP_MSG_TYPE>();

 
            wstring05 wstr2k5(msgText.c_str());

            wchar_t wszTemp[512] = { 0 };


            swprintf(wszTemp, L"%s%s", L"(Notice):", wstr2k5.c_str());
            wstring05 str2(wszTemp);


            switch (type)
            {
            case E_TOP_MSG_TYPE::GAME_MASTER:
                g_pCGInterface->ShowTopMsg_Notice(wstr2k5);
                g_pCGInterface->WriteChatW(6, str2.c_str(), 0xFFFFAEC3, 1);
                break;
            case E_TOP_MSG_TYPE::WARNING:
                g_pCGInterface->ShowTopMsg_Warning(wstr2k5);
                break;
            case E_TOP_MSG_TYPE::QUEST:
                g_pCGInterface->ShowTopMsg_Quest(wstr2k5);
                break;
            }
        }

        //NOTE: Must be in a try-catch block with SEH enabled, temporaly solution.
        //Otherwise, players will crash if delivery is done while they are on char selection screen.
        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::SHOW_SYS_MESSAGE)
        {
            try
            {
                std::wstring msg = pMsg->ReadStringW();
                DWORD dwColor = pMsg->Read<DWORD>();
                int nFontSize = pMsg->Read<int>();

                CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
                CIFSystemMessage* pSysMsg = pMgr->GetResObj<CIFSystemMessage>(68, 1);
                pSysMsg->WriteMessage(dwColor, msg.c_str(), nFontSize);
            }
            catch (...)
            {
                //std::cout << "Exception on show sys msg" << std::endl;
            }
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::ITEM_CHEST_ITEM_LIST)
        {
            auto pForm = CFormMgr::GetForm<CItemChestForm>(E_FORM_TYPE::ITEM_CHEST);
            pForm->ReadItemListMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::ITEM_CHEST_TAKE_ITEM)
        {
            auto pForm = CFormMgr::GetForm<CItemChestForm>(E_FORM_TYPE::ITEM_CHEST);
            pForm->ReadItemTakeMsg(pMsg);
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAR_ICON_REF_MAPPINGS)
        {
            //We expect the remaining data (actual charname - icon bindings to be sent after this,
            //so it's ok to do this clearing in this place.
            CCustomCharIcons::ClearCharnameAssignedIcons();
            CCustomCharIcons::ClearIconIdPathMappings();

            auto nIconCount = pMsg->Read<int>();

            for (int i = 0; i < nIconCount; i++)
            {
                auto nIconID = pMsg->Read<int>();
                auto btIconType = pMsg->Read<BYTE>();
                auto strIconPath = pMsg->ReadStringA();

                auto eType = static_cast<E_CHAR_ICON_TYPE>(btIconType);
                CCustomCharIcons::MapIconIdWithPath(eType, nIconID, strIconPath);
            }
        }

        if (ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::CHAR_ICON_CHAR_MAPPINGS)
        {
            auto nCount = pMsg->Read<int>();

            for (int i = 0; i < nCount; i++)
            {
                auto strCharName = pMsg->ReadStringA();
                auto btIconType = pMsg->Read<BYTE>();
                auto nRefIconID = pMsg->Read<int>();

                auto eType = static_cast<E_CHAR_ICON_TYPE>(btIconType);

                CCustomCharIcons::SetCharIconByCharName(strCharName, eType,
                    CCustomCharIcons::GetIconPathByIconID(eType, nRefIconID)
                );
            }
        }

        if(ackType == E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE::HIDE_MAP_REGION_IDS)
            CMapHider::HandleFilterMsg(pMsg);


        return E_MSG_HANDLER_RESULT::BLOCK;
    }



#endif ENABLE_GUI_SYSTEM

    return E_MSG_HANDLER_RESULT::PASS_THROUGH;
}

//NOTE: Only to demonstrate packet interception.
E_MSG_HANDLER_RESULT DefaultOutMsgHandler(void* pDummy, CMsgStreamBuffer* pMsg)
{
    bIsMsgSender = false;
    //printf("out handler - set bIsSender = false\n");
    //CLibThreadWorker::OnGameTick();

#ifdef __ENABLE_FAST_LOGOUT__
    if (pMsg->GetID() == 0x7005)
    {
        auto btType = pMsg->Read<BYTE>();

        //Logout
        if (btType == 1)
        {
            ExitProcess(0);
            return E_MSG_HANDLER_RESULT::BLOCK;
        }
    }
#endif

    if (pMsg->GetID() == 0x70B1)
    {
        std::string strOrigText = pMsg->ReadStringA();

        CIFStall* pStall = CIFStall::GetInstance();
        if (pStall != NULL)
        {
            CIFEdit* pEdit = pStall->GetEdit();

            if (pEdit != NULL)
                pMsg->WriteStringW(pEdit->GetText());
        }

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    //Stall update request (03.03.2023)
    if (pMsg->GetID() == 0x70BA)
    {
        auto btUpdateType = pMsg->Read<BYTE>();

        //Update message
        if (btUpdateType == 6)
        {
            CIFStall* pStall = CIFStall::GetInstance();
            CIFEdit* pEdit = pStall->GetEdit();
            wprintf(L"text = %s\n", pEdit->GetText());

            auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::UPDATE_STALL_MSG);
            pMsg->Write<int>(g_pCICPlayer->GetGameID());
            pMsg->WriteStringW(pEdit->GetText());

            pMsg->Send();

            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        //Update name, broadcast to local members
        if (btUpdateType == 7)
        {
            CIFStall* pStall = CIFStall::GetInstance();
            CIFEdit* pEdit = pStall->GetEdit();
            wprintf(L"text = %s\n", pEdit->GetText());

            auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::UPDATE_STALL_NAME);
            pMsg->Write<int>(g_pCICPlayer->GetGameID());
            pMsg->WriteStringW(pEdit->GetText());

            pMsg->Send();

            return E_MSG_HANDLER_RESULT::BLOCK;
        }
    }

    //Party matchign unciode text update 21.03.2023
    if (pMsg->GetID() == 0x7069 || pMsg->GetID() == 0x706A)
    {
        auto nMatchingID = pMsg->Read<int>();
        auto nPartyID = pMsg->Read<int>();
        auto btSettingFlags = pMsg->Read<BYTE>();
        auto btPurpose = pMsg->Read<BYTE>();
        auto btLevelRangeMin = pMsg->Read<BYTE>();
        auto btLevelRangeMax = pMsg->Read<BYTE>();
        std::string strTitle = pMsg->ReadStringA();

        try
        {
            CIFPartyMatchRegister* pRegisterWnd = CPartyCustoms::GetMatchRegisterWnd();
            if (pRegisterWnd != NULL)
            {
                CIRMManager* pMgr = (CIRMManager*)MEMUTIL_ADD_PTR(pRegisterWnd, 0x1BC);
                if (pMgr != NULL)
                {
                    CIFEdit* pEdit = pMgr->GetResObj<CIFEdit>(49, 1);
                    pMsg->WriteStringW(pEdit->GetText());
                }
            }
        }
        catch (...)
        {
            printf("Exception on append title to party\n");
        }

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

    //26.10.2021 global chat item linking, should be ok /complete now.
    if (pMsg->GetID() == 0x704C)
    {
        auto btItemSlot = pMsg->Read<BYTE>();
        auto shItemBitmap = pMsg->Read<unsigned short>();
#ifdef __ENABLE_CHATITEMLINK_V1__
        //Global
        if (shItemBitmap == 0x29ED || shItemBitmap == 0x29EC)
        {
            //int nRefItemID = CInDevNew::GetGlobalRefItemID();
            //test getting ref item id...
            // 
            //Global TypeID match.
            //17.10.2021 update
            std::string text = pMsg->ReadStringA(); //why we don't care about the msg text ?

            CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
            CIFWholeChat* pWholeChat = pMgr->GetResObj<CIFWholeChat>(56, 0); //56
            CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1

            CIFEdit* pEdit = NULL;
            if (pWholeChat != NULL)
                pEdit = pWholeChat->GetEdit();
            else pEdit = pChatViewer->GetEdit();

            pMsg->WriteStringW(std::wstring(pEdit->GetText()));

            if (CChatItemLink::GetHasLinkedItem())
            {
                bIsMsgSender = true;

                std::list<SChatItemCurLinkItemRecord>& lstItems = CChatItemLink::GetCurLinkedItems();
                pMsg->Write<int>(lstItems.size());
                for (auto& item : lstItems)
                {
                    pMsg->WriteStringW(item.strItemName);
                    pMsg->Write<BYTE>(item.btSlotIndex);
                    pMsg->Write<bool>(item.bIsAvatar);
                }

                CChatItemLink::ResetState();
            }

          

            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }
#endif
    }


    //29.01.2023
    if (pMsg->GetID() == 0x7025)
    {
        //CFormMgr::ToggleForm(E_FORM_TYPE::TELEPORT_CONFIRM_BOX, true);
        bIsMsgSender = true;
        //printf("0x7025 - set bIsSender = true\n");

        auto btChatType = pMsg->Read<BYTE>();
        auto btChatIndex = pMsg->Read<BYTE>();
        std::string receiverName;
        std::string msgText;

        //FOR ACADEMY TEST
        E_CHAT_TAB eTab = CChatItemLink::GetSelectedChatTab();
        //printf("selected tab = %d\n", eTab);
        CIFTextBox* pAcademyBox = CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY);
       // printf("academy box = 0x%x\n", pAcademyBox);

        //Private msg has receiver name string
        if (btChatType == 2)
            receiverName = pMsg->ReadStringA();

        msgText = pMsg->ReadStringA();

        wprintf(L"real msg text = %s\n", CChatItemLink::lpLastWideCharStr);

        pMsg->WriteStringW(std::wstring(CChatItemLink::lpLastWideCharStr));

        
        //academy
        if (CChatItemLink::GetHasLinkedItem() && btChatType == 16)
        {
            auto pNotice = new CMsgStreamBuffer(0x3026);
            pNotice->Write<BYTE>(7);
            pNotice->WriteStringA("Can not link items in academy chat.");
            CNetCustoms::SendMsgToClient(pNotice);
            CChatItemLink::ResetState();
            return E_MSG_HANDLER_RESULT::BLOCK;
        }

        if (btChatType == 6)
        {
            CChatItemLink::ResetState();
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        if (CChatItemLink::GetHasLinkedItem())
        {
            bIsMsgSender = true;

            //item count (1 for test)

            std::list<SChatItemCurLinkItemRecord>& lstItems = CChatItemLink::GetCurLinkedItems();
            pMsg->Write<int>(lstItems.size());
            for (auto& item : lstItems)
            {
                pMsg->WriteStringW(item.strItemName);
                pMsg->Write<BYTE>(item.btSlotIndex);
                pMsg->Write<bool>(item.bIsAvatar);
            }

            CChatItemLink::ResetState();
        }


        return E_MSG_HANDLER_RESULT::PASS_THROUGH;



        E_CHAT_LINK_CHAT_TYPE eLinkType = E_CHAT_LINK_CHAT_TYPE::NONE;

        switch (btChatType)
        {
        case 1:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::LOCAL;
            break;
        case 2:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::PRIVATE;
            break;
        case 3:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::LOCAL;
            break;
        case 4:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::PARTY;
            break;
        case 5:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::GUILD;
            break;
        case 6:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::GLOBAL;
            break;
        case 11:
            eLinkType = E_CHAT_LINK_CHAT_TYPE::UNION;
            break;
        }

        if (eLinkType != E_CHAT_LINK_CHAT_TYPE::NONE && CChatItemLink::GetHasLinkedItem())
        {
            pMsg->Write<E_CHAT_LINK_CHAT_TYPE>(eLinkType);

            if (eLinkType == E_CHAT_LINK_CHAT_TYPE::PRIVATE)
            {
                pMsg->WriteStringA(receiverName);
                pMsg->WriteStringA(msgText);
            }

            std::list<SChatItemCurLinkItemRecord>& lstLinkedItems = CChatItemLink::GetCurLinkedItems();

            //item count (1 for test)
            pMsg->Write<int>(lstLinkedItems.size());

            for (auto& item : lstLinkedItems)
            {
                pMsg->WriteStringW(item.strItemName);
                pMsg->Write<BYTE>(item.btSlotIndex);
                pMsg->Write<bool>(item.bIsAvatar);
            }
        
            pMsg->WriteStringA(msgText);

            CChatItemLink::ResetState();
        }

        return E_MSG_HANDLER_RESULT::PASS_THROUGH;
    }

#if 1 == 0
    //05.11.2021 chat item link update (normal chats).
    if (pMsg->GetID() == 0x7025)
    {
        //CMapHider::SetVisible(true);


        auto btChatType = pMsg->Read<BYTE>();
        auto btChatIndex = pMsg->Read<BYTE>();

        std::string receiverName;

        if (btChatType == 2)
        {
            receiverName = pMsg->ReadStringA();
        }

        std::string text = pMsg->ReadStringA();
#ifdef __ENABLE_CHATITEMLINK_V1__

        //Local
        if ((btChatType == 1 || btChatType == 3) && CChatItemLink::GetHasLinkedItem())
        {
            auto pCustomMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pCustomMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHAT_ITEM_INFO);
            pCustomMsg->Write<E_CHAT_LINK_CHAT_TYPE>(E_CHAT_LINK_CHAT_TYPE::LOCAL);

            //item count (1 for test)
            pCustomMsg->Write<int>(1);

            pCustomMsg->WriteStringW(CChatItemLink::GetLinkedItemName());
            pCustomMsg->Write<BYTE>(CChatItemLink::GetLinkedItemSlotIdx());
            pCustomMsg->Write<bool>(CChatItemLink::GetIsAvatar());

            pCustomMsg->WriteStringA(text);
            pCustomMsg->Send();
            CChatItemLink::ResetState();

            g_pCGInterface->MarkChatMsgAsConsumed(btChatType, btChatIndex);

            //flag for block (block this 0x7025 to reach server by filter).
            pMsg->Write<bool>(true);

            //Filter will receive 0x7025 with special bool at end.
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        //Private
        if (btChatType == 2 && CChatItemLink::GetHasLinkedItem())
        {
            //return E_MSG_HANDLER_RESULT::PASS_THROUGH;

            auto pCustomMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pCustomMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHAT_ITEM_INFO);
            pCustomMsg->Write<E_CHAT_LINK_CHAT_TYPE>(E_CHAT_LINK_CHAT_TYPE::PRIVATE);


            //item count (1 for test)
            pCustomMsg->Write<int>(1);

            pCustomMsg->WriteStringW(CChatItemLink::GetLinkedItemName());
            pCustomMsg->Write<BYTE>(CChatItemLink::GetLinkedItemSlotIdx());
            pCustomMsg->Write<bool>(CChatItemLink::GetIsAvatar());

            pCustomMsg->WriteStringA(receiverName);
            pCustomMsg->WriteStringA(text);

            pCustomMsg->Send();
            CChatItemLink::ResetState();

            g_pCGInterface->MarkChatMsgAsConsumed(btChatType, btChatIndex);

            //flag for block (block this 0x7025 to reach server by filter).
            pMsg->Write<bool>(true);

            //Filter will receive 0x7025 with special bool at end.
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        //Guild
        if (btChatType == 5 && CChatItemLink::GetHasLinkedItem())
        {
            auto pCustomMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pCustomMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHAT_ITEM_INFO);
            pCustomMsg->Write<E_CHAT_LINK_CHAT_TYPE>(E_CHAT_LINK_CHAT_TYPE::GUILD);

            //item count (1 for test)
            pCustomMsg->Write<int>(1);

            pCustomMsg->WriteStringW(CChatItemLink::GetLinkedItemName());
            pCustomMsg->Write<BYTE>(CChatItemLink::GetLinkedItemSlotIdx());
            pCustomMsg->Write<bool>(CChatItemLink::GetIsAvatar());

            pCustomMsg->WriteStringA(text);


            pCustomMsg->Send();
            CChatItemLink::ResetState();

            g_pCGInterface->MarkChatMsgAsConsumed(btChatType, btChatIndex);

            //flag for block (block this 0x7025 to reach server by filter).
            pMsg->Write<bool>(true);

            //Filter will receive 0x7025 with special bool at end.
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        if (btChatType == 11 && CChatItemLink::GetHasLinkedItem())
        {
            auto pCustomMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pCustomMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHAT_ITEM_INFO);
            pCustomMsg->Write<E_CHAT_LINK_CHAT_TYPE>(E_CHAT_LINK_CHAT_TYPE::UNION);

            //item count (1 for test)
            pCustomMsg->Write<int>(1);

            pCustomMsg->WriteStringW(CChatItemLink::GetLinkedItemName());
            pCustomMsg->Write<BYTE>(CChatItemLink::GetLinkedItemSlotIdx());
            pCustomMsg->Write<bool>(CChatItemLink::GetIsAvatar());

            pCustomMsg->WriteStringA(text);

            pCustomMsg->Send();
            CChatItemLink::ResetState();


            g_pCGInterface->MarkChatMsgAsConsumed(btChatType, btChatIndex);

            //flag for block (block this 0x7025 to reach server by filter).
            pMsg->Write<bool>(true);

            //Filter will receive 0x7025 with special bool at end.
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        if (btChatType == 4 && CChatItemLink::GetHasLinkedItem())
        {
            auto pCustomMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pCustomMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHAT_ITEM_INFO);
            pCustomMsg->Write<E_CHAT_LINK_CHAT_TYPE>(E_CHAT_LINK_CHAT_TYPE::PARTY);

            //item count (1 for test)
            pCustomMsg->Write<int>(1);

            pCustomMsg->WriteStringW(CChatItemLink::GetLinkedItemName());
            pCustomMsg->Write<BYTE>(CChatItemLink::GetLinkedItemSlotIdx());
            pCustomMsg->Write<bool>(CChatItemLink::GetIsAvatar());

            pCustomMsg->WriteStringA(text);

            pCustomMsg->Send();
            CChatItemLink::ResetState();

            g_pCGInterface->MarkChatMsgAsConsumed(btChatType, btChatIndex);

            //flag for block (block this 0x7025 to reach server by filter).
            pMsg->Write<bool>(true);

            //Filter will receive 0x7025 with special bool at end.
            return E_MSG_HANDLER_RESULT::PASS_THROUGH;
        }

        CChatItemLink::ResetState();
#endif

    }
#endif


    if (pMsg->GetID() == 0x7007)
    {
        if (pMsg->Read<uint8_t>() == 0x02) // chat list
        {
            printf("Clearning title info\n");
            CTextCustoms::ClearTitleInfo();
            CTextCustoms::ClearCharNameColorInfo();
            
            //NOTE: Temporal, to be moved.
            auto pPlayerAssignedTitleReq = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
            pPlayerAssignedTitleReq->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::PLAYER_ASSIGNED_TITLE_LIST);
            pPlayerAssignedTitleReq->Send();

            printf("sent available title list req.\n");

            //CHwidManager::SendPacket();
            //CHwidManager::Exec();
        }
    }

    return E_MSG_HANDLER_RESULT::PASS_THROUGH;

#if 1 == 0
    if (pMsg->GetID() == 0x7025)
    {
        CGInterface* pInterface = g_pCGInterface;
        CIRMManager* pIRM = pInterface->GetIRMManager();
        auto pNotify = pIRM->GetResObj<CIFNotify>(35, 1);
        
        pNotify->SetColor(0, 255, 0);

        std::cout << "Now print msg.." << std::endl;

        pNotify->ShowMessage(L"This is a custom CIFNotify");

        printf("pNotify = 0x%p\n", pNotify);
        
        /*
        CGInterface* pInterface = g_pCGInterface;
        CIRMManager* pIRM = pInterface->GetIRMManager();
        
        //Test sys msg (the one on the right bottom corner).
        auto pSysMsg = pIRM->GetResObj<CIFSystemMessage>(68, 1);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size0 :)", 0);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size1 :)", 1);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size2", 2);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size3", 3);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size3", 4);
        pSysMsg->WriteMessage(0xFF00FF00FF, L"Custom sys msg,size3", 5);

        pInterface->ShowTopMsg_Quest(wstring05(L"Test msg"));
        */

        /*
        //Test top msgs..
        //pInterface->ShowTopMsg_Warning(new wstring05(L"Test msg"));
        pInterface->ShowTopMsg_Notice(msg);
       // pInterface->ShowTopMsg_Quest(new wstring05(L"Test msg"));
       */
    }
#endif

    return E_MSG_HANDLER_RESULT::PASS_THROUGH;
}

void OnConnectHookDetected(void)
{
    //MessageBoxA(0, 0, 0, 0);
    //printf("Connect hook has been detected !\n");
    //On production only
    //ExitProcess(0);
    //MessageBoxA(0, "Connection redir detected !", "Test", MB_OK);
}

class CICharactor;
typedef __int8(__thiscall* FN_GET_JOB_STATE)(CICharactor* pPlayer);
FN_GET_JOB_STATE pfnGetJobState = reinterpret_cast<FN_GET_JOB_STATE>(0x009C7A60);


__int8 __fastcall MyGetJobState(CICharactor* pPlayer, void* /* dummy edx*/)
{
    DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());
    if(dwRetAddr != 0x009DEC35 && dwRetAddr != 0x009DEC7F)
        printf("%s - ret addr 0x%p\n", __FUNCTION__, REMODEL_GET_RETURN_ADDRESS());
    return pfnGetJobState(pPlayer);
}



typedef short(__stdcall* FN_GETKEYSTATE)(int nVirtKey);
FN_GETKEYSTATE pfnGetKeyState;


short __stdcall MyGetKeyState(int nVirtKey)
{
    //if (nVirtKey == VK_LBUTTON)
    {
        printf("%s entered, ret addr = 0x%x\n", __FUNCTION__, (DWORD)REMODEL_GET_RETURN_ADDRESS());
    }
    return pfnGetKeyState(nVirtKey);
}


DWORD WINAPI MyProtectionCheckWorker(LPVOID lpParam)
{
    while (true)
    {
        Sleep(1000);

        //VMProtectBeginUltra("MyProtectionCheckWorker");

        bIsProtCheckWorkerRunning = true;

        if (CProtectionHelper::CheckIsRunning_iTools())
        {
            int count = 100000 + rand() % ((250000 + 1) - 100000);
            void* pData = malloc(count);
            MEMUTIL_WRITE_POINTER((DWORD)GetModuleHandle(NULL) + count, pData, count);
        }

       // VMProtectEnd();
    }

}

void InitializeLibrary()
{

#ifdef ENABLE_DEBUG_CONSOLE
    AllocConsole();
    freopen("CONOUT$", "w+", stdout);
    std::cout << "Library initialized" << std::endl;

#else
    //Used to break some tools like auto-attack 'keypresser' one.
    AllocConsole();

    
    HWND hWindow = FindWindowA("ConsoleWindowClass", NULL);
    if (IsWindowVisible(hWindow))
    {
        SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_NOACTIVATE);
        SetWindowPos(hWindow, NULL, -500, -500, -500, -500, 0);
        ShowWindow(hWindow, SW_HIDE);
    }


#endif

    //CRefDataManager::AddPartyPvpRegion(25000);
    srand(GetTickCount());

    MEMUTIL_WRITE_VALUE(BYTE, 0x00843217, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
    MEMUTIL_WRITE_VALUE(BYTE, 0x008ADEC9, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
    MEMUTIL_WRITE_VALUE(BYTE, 0x005061C9, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
    MEMUTIL_WRITE_VALUE(BYTE, 0x004F7230, MEMUTIL_ASM_OPCODE_SHORT_JUMP);

    /*
    HMODULE hModule = GetModuleHandleA("user32.dll");
    pfnGetKeyState =  (FN_GETKEYSTATE)GetProcAddress(hModule, "GetKeyState");

    printf("hModule = %x, pfnGetKeyState = 0x%x\n", hModule, pfnGetKeyState);
    
    DetourTransactionBegin();
    DetourAttach(&(PVOID&)pfnGetKeyState, MyGetKeyState);
    DetourTransactionCommit();
    */

    //DetourTransactionBegin();
    //DetourAttach(&(PVOID&)pfnGetJobState, MyGetJobState);
    //DetourTransactionCommit();


    Sleep(100);
    
    //Initialize basic systems (assign pointers, setup hooks etc).
    CRefDataManager::Setup();
    CCustomCharIcons::Setup();

    CTextCustoms::Initialize();
    CNetCustoms::Initialize();
    CMsgStreamBuffer::Initialize();

   // printf("sizeof cmsgstreambuffer = %d\n", sizeof(CMsgStreamBuffer));
    CGInterface::Initialize();
    CIRMManager::Initialize();
    CIFSystemMessage::Initialize();
    CPackFileMgr::Setup();
    //22.02.2022 - new hwid system, initialize random device
    CHwidManager::Initialize();
    //CPackFileMgr::SetupFileManagers();
    CreateThread(NULL, 0, StartupWorker, NULL, 0, NULL);

    //If you want to disable the IP restriction, you can also just comment the next line.
    CProtectionMgr::Setup();
    CICPlayer::Initialize();

    //!!!!
    std::list<std::string> lstValidIPs;

    /* When ENABLE_VMPROTECT
    lstValidIPs.push_back(VMProtectDecryptStringA("127.0.0.1"));
    lstValidIPs.push_back(VMProtectDecryptStringA("192.168.0.120"));
    lstValidIPs.push_back(VMProtectDecryptStringA("192.168.0.130"));
    */

    //For testing, wont dc just check for bot & other client.
    //lstValidIPs.push_back(("148.251.0.21"));
    //lstValidIPs.push_back(("192.168.0.130"));
    //lstValidIPs.push_back("127.0.0.1");
    
    //filter ip
    
    lstValidIPs.push_back("148.251.0.21");
    lstValidIPs.push_back("148.251.232.150");
    lstValidIPs.push_back("148.251.232.152");
    lstValidIPs.push_back("148.251.232.153");
    lstValidIPs.push_back("148.251.232.145");
    
    lstValidIPs.push_back("192.168.0.130");
    lstValidIPs.push_back("192.168.0.120");
    lstValidIPs.push_back("144.99.97.222");

    for (auto it = lstValidIPs.begin(); it != lstValidIPs.end(); it++)
        CProtectionMgr::RegisterValidConnectIP(*it);

    CProtectionMgr::SetOnConnectHookDetectedHandler(OnConnectHookDetected);

    //CIFNotify::Setup();
    CStaticPatches::Setup();
#ifdef ENABLE_GUI_SYSTEM
    CGraphicsMgr::Setup();
#endif

    //Set default handlers for net msgs.
    CMsgHandlerMgr::SetDefaultInMsgHandler(DefaultInMsgHandler);
    CMsgHandlerMgr::SetDefaultOutMsgHandler(DefaultOutMsgHandler);

    //Test the custom charname color, title color and custom title text backend logic.
    //CTextCustoms::SetCharnameColor("One", 0xFF0000CC);
    //CTextCustoms::SetTitleColor("One", 0xFFFF0000);
    //CTextCustoms::SetTitleText("One", "Fat fluffy squirrel");

    //Experimental.
    CInDev::Setup();

    //ApplyNpcPriceCommaPatch();
    //CTextCustoms::ApplyNpcPriceCommaPatch();

    CInterfaceBuilder::Setup();
    CIFSlotWithHelp::Setup();
    CIFMainPopup::Setup();
    CIFInventory::Setup();
    CGlobalDataManager::Setup();
    CIFEdit::Setup();

    //12.11.2021 chat item link update
    CIFInventory::Setup();
    //CIFMainPopup::Setup();

#ifdef __ENABLE_CHATITEMLINK_V1__
    CChatItemLink::Setup();
#endif

    //16.11.2021 update
    CHidePlayerInfo::Initialize();
   // CDiscordManager::Setup();

   // CCustomScrolls::Setup();

    //22.01.2022 update for fortress items etc.. for now. Leo stuff.
   // CFortressCustoms::Setup();

    //CInDevNew::Setup();
    CGFXMainFrame::Setup();
    CLibThreadWorker::Start();

    CProtectionHelper::Setup();

    CMapHider::Initialize();
    CCharSelectionMod::Initialize();

    CGameObjMgr::Initialize();
    CUniqueMobTarget::Initialize();

    CIFStall::Initialize();

    //21.03.2023
    CPartyCustoms::Initialize();



    //N_InDev::Initialize();

    CCrashStuff::Initialize();

    CIFChatViewer::Initialize();

    //Unity server annoying msg on char selection 
   //'removal' fix
    MEMUTIL_WRITE_VALUE(BYTE, 0x0085F7F2, 0xEB);



    //CreateThread(NULL, 0, MyProtectionCheckWorker, NULL, 0, 0);
}

__declspec(dllexport) void EntryPoint()
{
    InitializeLibrary();
}

class CICPlayer;
typedef BYTE(__thiscall* FN_CICPlayer_GetLevel)(CICPlayer* pSelf);
FN_CICPlayer_GetLevel pfnCICPlayer_GetLevel = reinterpret_cast<FN_CICPlayer_GetLevel>(0x009D4D70);

BYTE __fastcall MyCICPlayer_GetLevel(CICPlayer* pSelf, void* /* dummy edx */)
{
#define RET_ADDR_1 0x0074E243 //once opening small window when dragging item to transport pet inv
#define RET_ADDR_2 0x0074FD0F //once selecting 'stars' in small wnd

    DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
    BYTE btResult = pfnCICPlayer_GetLevel(pSelf);
 
    if (dwRetAddr == RET_ADDR_1 || dwRetAddr == 0x0074FD0F)
        return 140;

    return btResult;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        AllocConsole();
        freopen("CONOUT$", "w+", stdout);

        DetourTransactionBegin();
        DetourAttach(&(PVOID&)pfnCICPlayer_GetLevel, MyCICPlayer_GetLevel);
        DetourTransactionCommit();

#define CH_MAX_MASTERY_LVL_VALUE_OFFSET_1		(0x006AA4C3 + 1)
#define CH_MAX_MASTERY_LVL_VALUE_OFFSET_2		(0x006A51BC + 1)
#define CH_MAX_MASTERY_PAGE_LVL_OFFSET          (0x0069C7C8 + 1)

        MEMUTIL_WRITE_VALUE(int, CH_MAX_MASTERY_LVL_VALUE_OFFSET_1, 450);
        MEMUTIL_WRITE_VALUE(int, CH_MAX_MASTERY_LVL_VALUE_OFFSET_2, 450);
        MEMUTIL_WRITE_VALUE(BYTE, CH_MAX_MASTERY_PAGE_LVL_OFFSET, 150);


#define EU_MASTERY_LEVEL_PATCH_OFFSET_1			(0x006A5197 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_2			(0x006A51A2 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_3			(0x006AA498 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_4			(0x006AA4A3 + 1)


        MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_1, 300);
        MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_2, 300);
        MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_3, 300);
        MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_4, 300);

        break;

        setlocale(LC_ALL, "en-US");
        DisableThreadLibraryCalls(hModule);

        
        CServerListCustoms::Initialize();
        //CItemInfoBubbleCustoms::Initialize();

        InitializeLibrary();
        
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

