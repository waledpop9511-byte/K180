#include "pch.h"
#include "NChatItemLink.h"
#include "MemoryUtility.h"
#include "IFSlotWithHelp.h"
#include "GInterface.h"
#include "o_wstring.h"
#include "IFInventory.h"
#include "UiCommon.h"
#include "IFTextBox.h"
#include "IFMainPopup.h"
#include "multibyte.h"
#include "MsgStreamBuffer.h"
#include "ICPlayer.h"
#include "TextStringManager.h"
#include "IFChatViewer.h"
#include "GraphicsMgr.h"
#include "IRMManager.h"

#if 1 == 0
class CGWndBase { };
#define g_CurrentIfUnderCursor (*(CGWndBase**)0x0110F608)

std::map<std::string, SChatItemLinkInfo> CNChatItemLink::s_mapItemInfo;
BYTE btLastEmptySlot = -1;
BYTE btStatus = -1;
BYTE btAction = -1;

CIFSlotWithHelp* Slot;
CIFSlotWithHelp* Slot2;

const DWORD call1_addr = 0x008B4750;
const DWORD cdwOnIndexHover = 0x0063A1A3;
const DWORD cdwOnIndexHoverJmpback = 0x0063A1A8;

__declspec (naked) void ASM_OnIndexHover()
{
    __asm
    {
        PUSHAD;
        PUSHFD;
        PUSH EBP;
        PUSH EDX;
        CALL NChatItemLink::OnIndexHovered;
        POPFD;
        POPAD;
        CALL call1_addr;
        JMP cdwOnIndexHoverJmpback;
    }
}

void CNChatItemLink::Setup()
{
    MEMUTIL_SETUP_HOOK(E_MEMUTIL_HOOK_TYPE::LONG_JUMP, cdwOnIndexHover, (DWORD)ASM_OnIndexHover);
}

void CNChatItemLink::OnIndexHovered(DWORD EDX, DWORD EBP)
{
    /////////////////////
    try
    {
        class CIFChatWndCtrl;
        class CIFListCtrl;
        CIFChatWndCtrl* checker = 0;
        __asm mov checker, ebx;

        CIFChatViewer* pChatViewer = g_pCGInterface->GetIRMManager()->GetResObj<CIFChatViewer>(1, 1);

        if (checker && *(DWORD*)checker == 0xD9E37C && g_pCICPlayer && CUiCommon::GetUniqueID(g_CurrentIfUnderCursor) == 16 && CUiCommon::IsVisible(pChatViewer))
        {
            RECT rect = { 0,0, 0x28,0x28 };
            if (!Slot) {
                Slot = (CIFSlotWithHelp*)g_pCGInterface->CreateInstance(g_pCGInterface, GFX_RUNTIME_CLASS(CIFSlotWithHelp), rect, 5000, 0);
                Slot->ShowGWnd(false);
            }
            if (!Slot2) {
                Slot2 = (CIFSlotWithHelp*)g_pCGInterface->CreateInstance(g_pCGInterface, GFX_RUNTIME_CLASS(CIFSlotWithHelp), rect, 5001, 0);
                Slot2->ShowGWnd(false);
            }

            CIFChatViewer* chatView = g_pCGInterface->GetIRMManager()->GetResObj<CIFChatViewer>(1, 1);
            CIFTextBox* pCurTextBox = chatView->GetCurTextBox();
            SLineOfText* line;
            std::n_wstring str;
            std::n_wstring fullStr = L"";
            int indexOffset = 0;
            //get the message that conatains the name of the player
            do
            {
                line = pList->GetTextByIndex(EDX - indexOffset);
                if (!line)
                    break;
                line->m_font->GetText(&str);
                if (str.empty())
                    break;
                if (str.find(L":") == std::n_wstring::npos)
                    indexOffset++;
                else
                    break;
            } while (true);

            for (int i = indexOffset; i >= 0; i--)
            {
                line = pList->GetTextByIndex(EDX - i);
                if (line)
                {
                    line->m_font->GetText(&str);
                    fullStr = fullStr + str;
                }
            }

            RECT r1;
            GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &r1);
            POINT mMouse;
            GetCursorPos(&mMouse);

            std::wstring tc = L"(";
            tc += g_pTextStrMgr->GetString(L"UIIT_CTL_TC_TRAININGCAMP");
            tc += L")";

            std::wstring whisper_from = L"(";
            whisper_from += g_pTextStrMgr->GetString(L"UIIT_CHATERR_WHISPER_FROM_MESSAGE");
            whisper_from += L")";

            std::wstring whisper_to = L"(";
            whisper_to += g_pTextStrMgr->GetString(L"UIIT_CHATERR_WHISPER_TO_MESSAGE");
            whisper_to += L")";

            std::wstring guild = L"(";
            guild += g_pTextStrMgr->GetString(L"UIIT_CTL_GUILD");
            guild += L")";

            std::wstring party = L"(";
            party += g_pTextStrMgr->GetString(L"UIIT_CTL_PARTY");
            party += L")";

            std::wstring ally = L"(";
            ally += g_pTextStrMgr->GetString(L"UIIT_STT_GUILD_RESPECT_ALLY");
            ally += L")";


            std::string CharName;
            if (fullStr.find(whisper_from.c_str()) != std::string::npos)
                CharName = acp_encode(fullStr.substr(0, fullStr.find_first_of(L"(")));
            else if (fullStr.find(party.c_str()) != std::string::npos)
                CharName = acp_encode(fullStr.substr(0, fullStr.find_first_of(L"(")));
            else if (fullStr.find(guild.c_str()) != std::string::npos)
                CharName = acp_encode(fullStr.substr(0, fullStr.find_first_of(L"(")));
            else if (fullStr.find(tc.c_str()) != std::string::npos)
                CharName = acp_encode(fullStr.substr(0, fullStr.find_first_of(L"(")));
            else if (fullStr.find(whisper_to.c_str()) != std::string::npos)
                CharName = TO_STRING(g_pCICPlayer->GetCharName());
            else
                CharName = acp_encode(fullStr.substr(0, fullStr.find_first_of(L":")));


            std::string fullStrA = acp_encode(fullStr);
            size_t start_pos2 = 0;
            const std::string& from2 = "_";
            const std::string& to2 = "";
            while ((start_pos2 = fullStrA.find(from2, start_pos2)) != std::string::npos) {
                fullStrA.replace(start_pos2, from2.length(), to2);
                start_pos2 += to2.length(); // Handles case where 'to' is a substring of 'from'
            }

            int mStartX = mMouse.x - (r1.left + 29);
            int clickIndex = (mStartX + (indexOffset * 350)) / 6;
            int startIndex = fullStrA.rfind("<", clickIndex);
            int endIndex = fullStrA.find_first_of(">", clickIndex);
            int errorStartIndex = fullStrA.rfind(">", clickIndex);
            int errorEndIndex = fullStrA.find_first_of("<", clickIndex);

            if (startIndex > errorStartIndex && endIndex < errorEndIndex || errorStartIndex == std::string::npos || errorEndIndex == std::string::npos) {
                if (startIndex != std::string::npos && endIndex != std::string::npos) {
                    std::string ItemLinkName = fullStrA.substr(startIndex, endIndex - startIndex + 1);
                    // printf("%s,%d,%d,%p\r\n", (CharName + fullStrA.substr(startIndex, endIndex - startIndex + 1)).c_str(), startIndex, endIndex, Slot);

                    std::string nameinfo = CharName + ItemLinkName;
                    size_t start_pos = 0;
                    const std::string& from = "     ";
                    const std::string& to = "";
                    while ((start_pos = nameinfo.find(from, start_pos)) != std::string::npos) {
                        nameinfo.replace(start_pos, from.length(), to);
                        start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
                    }
                    //printf("%s\r\n",nameinfo.c_str());
                    if (s_mapItemInfo.find(nameinfo) != s_mapItemInfo.end()) //item found
                    {

                        CIFInventory* pInventory = g_pCGInterface->GetMainPopup()->GetInventory();
                        CIFSlotWithHelp* pEmptySlot;
                        bool isFound = false;
                        for (int i = 0; i < g_pCICPlayer->GetInventorySize(); i++)
                        {
                            CIFSlotWithHelp* pSlot = *reinterpret_cast<CIFSlotWithHelp**>(pInventory->pSlots + (i * 4));
                            if (!pSlot->GetCSOItem() || pSlot->GetCSOItem() == 0)
                            {
                                pEmptySlot = pSlot;
                                isFound = true;
                                break;
                            }
                        }
                        if (isFound && pEmptySlot && !pEmptySlot->GetCSOItem())
                        {

                            Slot = pEmptySlot;

                            btLastEmptySlot = CUiCommon::GetUniqueID(pEmptySlot) - 100 + 0xD;
                            if (pEmptySlot->GetCSOItem() == NULL && pEmptySlot->GetCSOItem() == 0)
                            {
                                btStatus = 0x1;
                                btAction = 0x6;
                                CMsgStreamBuffer* pBuffer = new CMsgStreamBuffer(0xB034);
                                pBuffer->Write(&btStatus, 1);
                                pBuffer->Write(&btAction, 1);
                                pBuffer->Write(&btLastEmptySlot, 1);
                                for (size_t i = 0; i < ItemLinkInfoList[nameinfo].buffer->GetLength(); ++i)
                                {
                                    UINT8 strLens;
                                    ItemLinkInfoList[nameinfo].buffer->Read(&strLens, 1);
                                    pBuffer->Write(&strLens, 1);
                                }
                                ItemLinkInfoList[nameinfo].buffer->m_currentReadBytes = 0;
                                //firstly get rid of the annoying message (we should hide it xd)
                                g_MemoryHelper->UnProtect(reinterpret_cast<void*>(0x0087C1F0), 2);
                                *(BYTE*)(0x0087C1F0) = 0xEB;
                                *(BYTE*)(0x0087C1F0 + 1) = 0x37;
                                g_MemoryHelper->ReProtect();
                                g_MemoryHelper->UnProtect(reinterpret_cast<void*>(0x0087C15B), 1);
                                *(BYTE*)(0x0087C15B) = 0x75;
                                g_MemoryHelper->ReProtect();
                                //first of all make a copy of original item
                                p_CNetProcessIn->ProcessItemMovementResult(pBuffer);
                                //after giving the item, rollback the item gained msg so player will keep seeing it
                                g_MemoryHelper->UnProtect(reinterpret_cast<void*>(0x0087C1F0), 2);
                                *(BYTE*)(0x0087C1F0) = 0x72;
                                *(BYTE*)(0x0087C1F0 + 1) = 0x05;
                                g_MemoryHelper->ReProtect();
                                g_MemoryHelper->UnProtect(reinterpret_cast<void*>(0x0087C15B), 1);
                                *(BYTE*)(0x0087C15B) = 0x74;
                                g_MemoryHelper->ReProtect();

                                Slot->ItemInfo = pEmptySlot->ItemInfo;
                                //pEmptySlot->m_bVisible = false;
                                if (Slot->ItemInfo)
                                {
                                    POINT m_show_point;
                                    m_show_point.x = mMouse.x - (r1.left + 165);
                                    m_show_point.y = mMouse.y - r1.top;
                                    CUiCommon::SetVisible((CNIFWnd*)g_pCGInterface->GetHelperWindow(), true);
                                    (*(void(__thiscall**)(CIFTextBox*, int, int))(*(DWORD32*)(g_pCGInterface->m_helperWindow->m_textBox) + 0x54))(g_pCGInterface->m_helperWindow->m_textBox, 0xC8, 1);

                                    g_pCGInterface->m_helperWindow->m_ownerWindow = Slot;
                                    g_pCGInterface->m_helperWindow->Reset();
                                    g_pCGInterface->N00002717->Reset();
                                    Slot->HelperBubbleInventoryAndEquipment(g_pCGInterface->m_helperWindow);

                                    g_pCGInterface->m_helperWindow->sub_777020();
                                    g_pCGInterface->m_helperWindow->MoveGWnd(m_show_point.x, m_show_point.y);
                                    g_pCGInterface->m_helperWindow->sub_776C00(&g_pCGInterface->m_helperWindow->GetBounds(), g_pCGInterface->m_helperWindow->N00000618);
                                    g_pCGInterface->m_helperWindow->BringToFront();

                                    g_pCGInterface->N00002717->sub_777020();
                                    g_pCGInterface->N00002717->MoveGWnd(m_show_point.x, m_show_point.y);
                                    g_pCGInterface->N00002717->sub_776C00(&g_pCGInterface->N00002717->GetBounds(), g_pCGInterface->N00002717->N00000618);
                                    g_pCGInterface->N00002717->BringToFront();
                                }
                            }
                        }
                        else
                        {
                           // g_pCGInterface->ShowMessage_Quest(TSM_GETTEXTPTR("UIIT_ST_CHATITEMLINK_NOTICE"));

                            wstring05 msg(L"UIIT_ST_CHATITEMLINK_NOTICE");
                            g_pCGInterface->ShowTopMsg_Quest(msg);
                        }
                        if (btLastEmptySlot > 0)
                        {
                            CMsgStreamBuffer* pBuffers = new CMsgStreamBuffer(0xB034);
                            UINT8 Statuss = 0x1;
                            UINT8 Actions = 0x7;
                            pBuffers->Write(&Statuss, 1);
                            pBuffers->Write(&Actions, 1);
                            pBuffers->Write(&btLastEmptySlot, 1);
                            p_CNetProcessIn->ProcessItemMovementResult(pBuffers);
                            btLastEmptySlot = 0;
                            Slot->ItemInfo = NULL;
                            pEmptySlot->SetCSOItem(NULL);
                        }
                    }
                    if (s_mapItemInfo.find(nameinfo) != s_mapItemInfo.end()) //item found
                    {
                        Slot2->ItemInfo = NULL;
                        Slot2->ItemInfo = &s_mapItemInfo[nameinfo].stItemInfo;
                        if (Slot2->ItemInfo && Slot2->ItemInfo != 0 && Slot2->ItemInfo != NULL) {

                            *((DWORD*)Slot2->ItemInfo + 0x16) = 7;
                            *((DWORD*)Slot2->ItemInfo + 0x15) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x11) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x30) = 7;
                            *((DWORD*)Slot2->ItemInfo + 0x2f) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x2b) = 0;
                            int v2 = reinterpret_cast<DWORD(__stdcall*)()>(0x5CED70)();

                            *((DWORD*)Slot2->ItemInfo + 0x32) = v2;
                            *(BYTE*)(v2 + 0x15) = 1;
                            *(DWORD*)(*((DWORD*)Slot2->ItemInfo + 0x32) + 4) = *((DWORD*)Slot2->ItemInfo + 0x32);
                            **((DWORD**)Slot2->ItemInfo + 0x32) = *((DWORD*)Slot2->ItemInfo + 0x32);
                            *(DWORD*)(*((DWORD*)Slot2->ItemInfo + 0x32) + 8) = *((DWORD*)Slot2->ItemInfo + 0x32);

                            *((DWORD*)Slot2->ItemInfo + 0x33) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x35) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x36) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x37) = 0;
                            // reinterpret_cast<void(__thiscall *)(DWORD*)>(0x008ba3d0)(((DWORD*)Slot->ItemInfo + 0x38));//show hide chi so
                            *((DWORD*)Slot2->ItemInfo + 0x52) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x53) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x54) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x56) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x57) = 0;
                            *((DWORD*)Slot2->ItemInfo + 0x58) = 0;

                            POINT m_show_point;
                            m_show_point.x = mMouse.x - (r1.left + 100);
                            m_show_point.y = mMouse.y - r1.top;

                            CUiCommon::SetVisible((CNIFWnd*)g_pCGInterface->GetHelperWindow(), true);
     


                            (*(void(__thiscall**)(CIFTextBox*, int, int))(*(DWORD32*)(g_pCGInterface->m_helperWindow->m_textBox) + 0x54))(g_pCGInterface->m_helperWindow->m_textBox, 0xC8, 1);

                            g_pCGInterface->m_helperWindow->m_ownerWindow = Slot2;
                            g_pCGInterface->m_helperWindow->Reset();
                            g_pCGInterface->N00002717->Reset();
                            Slot2->HelperBubbleInventoryAndEquipment(g_pCGInterface->m_helperWindow);

                            g_pCGInterface->m_helperWindow->sub_777020();
                            g_pCGInterface->m_helperWindow->MoveGWnd(m_show_point.x, m_show_point.y);
                            g_pCGInterface->m_helperWindow->sub_776C00(&g_pCGInterface->m_helperWindow->GetBounds(), g_pCGInterface->m_helperWindow->N00000618);
                            g_pCGInterface->m_helperWindow->BringToFront();

                            g_pCGInterface->N00002717->sub_777020();
                            g_pCGInterface->N00002717->MoveGWnd(m_show_point.x, m_show_point.y);
                            g_pCGInterface->N00002717->sub_776C00(&g_pCGInterface->N00002717->GetBounds(), g_pCGInterface->N00002717->N00000618);
                            g_pCGInterface->N00002717->BringToFront();


                        }
                    }

                }
            }
        }
    }
    catch (const std::exception& ex)
    {

    }
    catch (...)
    {

    }


}
#endif