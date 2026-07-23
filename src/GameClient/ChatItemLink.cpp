#include "pch.h"
#include "ChatItemLink.h"
#include "MemoryUtility.h"
#include "MsgStreamBuffer.h"
#include "NetCustoms.h"
#include "IFSlotWithHelp.h"
#include "GInterface.h"
#include "InstanceEdit.h"
#include "InterfaceBuilder.h"
#include "IFInventory.h"
#include "IFEquipment.h"
#include "IFChatWndCtrl.h"
#include "IFEdit.h"
#include "SOItem.h"
#include "IFSlotWithHelp.h"
#include "IFWholeChat.h"
#include "IFMainPopup.h"
#include "IFTextBox.h"
#include "n_string.h"
#include "IFChatViewer.h"
#include "Controler.h"
#include "IRMManager.h"
#include "GlobalDataManager.h"
#include "IFStatic.h"
#include "GraphicsMgr.h"
#include "UiCommon.h"
#include "ICPlayer.h"
#include "TextHelper.h"
#include <cstddef>
#include <iostream>



#ifdef __ENABLE_CHATITEMLINK_V1__

#define GDR_CIFWHOLECHAT_ID						56
#define GDR_CIFCHATVIEWER_ID					1
#define MAX_ITEMS_PER_MSG						1

typedef void(__thiscall* FN_WRITE_MESSAGE_W)(void* pSelf, LPCWSTR lpMsg, int a3, int a4);
FN_WRITE_MESSAGE_W pfnWriteMessageW = reinterpret_cast<FN_WRITE_MESSAGE_W>(0x007AAA50);

void __fastcall MyWriteMessageW(void* pSelf, void* /* dummy edx */, LPCWSTR lpMsg, int a3, int a4)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	if (dwRetAddr == 0x007AD97E)
	{
		CChatItemLink::ResetState();
		printf("reset state for link (illegal words)\n");
	}
	pfnWriteMessageW(pSelf, lpMsg, a3, a4);
}

BYTE CChatItemLink::GetLinkedItemBeginPos()
{
	return s_btLinkedItemBeginPos;
}

BYTE CChatItemLink::GetLinkedItemEndPos()
{
	return s_btLinkedItemEndPos;
}

void CChatItemLink::SetLinkedItemBeginPos(BYTE btPos)
{
	s_btLinkedItemBeginPos = btPos;
}

void CChatItemLink::SetLinkedItemEndPos(BYTE btValue)
{
	s_btLinkedItemEndPos = btValue;
}

void CChatItemLink::SetLinkedItemName(std::wstring str)
{
	s_strLinkedItemName = str;
}

std::wstring CChatItemLink::GetLinkedItemName()
{
	return s_strLinkedItemName;
}

void CChatItemLink::SetLinkedItemSlotIdx(BYTE btSlotIdx)
{
	s_btLinkedItemSlotIdx = btSlotIdx;
}

BYTE CChatItemLink::GetLinkedItemSlotIdx()
{
	return s_btLinkedItemSlotIdx;
}

void CChatItemLink::SetLastFoundEmptySlot(CIFSlotWithHelp* pSlot)
{
	s_pLastFoundEmptySlot = pSlot;
}

BYTE CChatItemLink::GetLastFoundEmptySlotIdx()
{
	return s_btLastFoundEmptySlotIdx;
}

void CChatItemLink::SetLastFoundEmptySlotIdx(BYTE btIdx)
{
	s_btLastFoundEmptySlotIdx = btIdx;
}

CIFSlotWithHelp* CChatItemLink::GetLastFoundEmptySlot()
{
	return s_pLastFoundEmptySlot;
}


bool CChatItemLink::GetHasLinkedItem()
{
	return s_lstCurLinkedItems.size() > 0;
}

void CChatItemLink::SetHasLinkedItem(bool bHasItem)
{
	s_bHasLinkedItem = bHasItem;
}

void CChatItemLink::SetIsAvatar(bool bIsAvatar)
{
	s_bIsAvatar = bIsAvatar;
}

bool CChatItemLink::GetIsAvatar()
{
	return s_bIsAvatar;
}

void CChatItemLink::AddToChatLog(SChatInfoRecord chat)
{
	s_lstChatLogs.push_back(chat);
}

void CChatItemLink::DumpChatLog()
{
	for (auto& log : s_lstChatLogs)
	{
		printf("------------------------------------\n");
		printf("chatTab = %d\n", log.eChatTab);
		for (int i = 0; i < E_SELECTED_CHAT_TYPE_COUNT; i++)
		{
			printf("idx %x -> %d\n", i, log.arrChatIndexes[i]);
		}
		printf("------------------------------------\n");
	}
}


//just remove oldest records ?
void CChatItemLink::RealignChatRecordIndexes(E_CHAT_TAB eTab)
{

	//printf("Realigning %d tab\n", eTab);
	//find what to realign
#define ADHOC_MAX_REAL_LAST_INDEX 100

	for (auto& log : s_lstChatLogs)
	{
		if (log.eChatTab == eTab || log.eChatTab == E_CHAT_TAB::ANY_TAB)
		{
			log.arrChatIndexes[(BYTE)eTab]--;
			log.nIndex--;
		}
	}
}


void CChatItemLink::ResetState()
{
	//TODO: Prolly free-up vector contents.
	s_bHasLinkedItem = false;
	s_btLinkedItemSlotIdx = 0;
	s_btLinkedItemBeginPos = 0;
	s_btLinkedItemEndPos = 0;
	s_strLinkedItemName = std::wstring();
	//s_lstChatLogs = std::list<SChatInfoRecord>();
	s_pLastFoundEmptySlot = NULL;
	s_btLastFoundEmptySlotIdx = 0;

	s_lstCurLinkedItems.clear();
}

void CChatItemLink::ClearChatLog()
{
	s_lstChatLogs.clear();
}

//temporaly can be disabled (chat cursor checks)
//TODO: Make non-static for it to be __thiscall
void CChatItemLink::Apply(CIFEdit* pCIFEdit)
{
	try
	{
		if (g_CGInterface == NULL)
			return;

		return;

		CIRMManager* pIRMManager = g_CGInterface->GetIRMManager();
		CIFWholeChat* pWholeChat = pIRMManager->GetResObj<CIFWholeChat>(CIFWHOLECHAT_UI_ELEM_ID, 1);
		CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
		CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(GDR_CIFCHATVIEWER_ID, 0);

		CIFEdit* pEdit = NULL;

		if (pWholeChat != NULL)
			pEdit = pWholeChat->GetEdit();
		else pEdit = pChatViewer->GetEdit();

		if (pEdit == NULL || pEdit->GetInstance() == NULL || GetLinkedItemName().empty())
			return;

		short shBackState = GetKeyState(VK_BACK);
		short shDeleteState = GetKeyState(VK_DELETE);
		short shLeftArrowState = GetKeyState(VK_LEFT);
		short shRightArrowState = GetKeyState(VK_RIGHT);
		short shSpaceBarState = GetKeyState(VK_SPACE);

		bool isBackspaceDown = shBackState == -127 || shBackState == -128;
		bool isDeleteDown = shDeleteState == -127 || shDeleteState == -128;
		bool isLeftArrowDown = shLeftArrowState == -127 || shLeftArrowState == -128;
		bool isRightArrowDown = shRightArrowState == -127 || shRightArrowState == -128;
		bool isSpaceDown = shSpaceBarState == -127 || shSpaceBarState == -128;

		short shEnterState = GetKeyState(VK_RETURN);
		bool isEnterDown = shEnterState == -127 || shEnterState == -128;

		int nCurIndex = pEdit->GetCurIndex();
		std::wstring strCurText = pEdit->GetText();

		//Some size customizations
		//Custom
		if (pEdit->GetTextAreaSize() == 100 && GetLinkedItemBeginPos() != 0)
			pEdit->SetTextAreaSize(100 + GetLinkedItemName().length());

		//Normal
		if (pEdit->GetTextAreaSize() != 100 && GetLinkedItemEndPos() == 0)
			pEdit->SetTextAreaSize(100);

		if (strCurText.empty())
		{
			CChatItemLink::ResetState();
			return;
		}

		std::wstring itemName = CChatItemLink::GetLinkedItemName();
		int nBeginPos = strCurText.find(itemName.c_str());
		if (nBeginPos != std::wstring::npos)
			SetLinkedItemBeginPos(nBeginPos);

		int nEndPos = strCurText.find(itemName.c_str()) + itemName.length();
		if (nEndPos != std::wstring::npos)
			SetLinkedItemEndPos(nEndPos - 1);

		//OK
		if (isLeftArrowDown)
		{
			int nExpectedPos = nCurIndex - 1;

			//The target pos goes inside the chat item link last letter !
			if (nExpectedPos == GetLinkedItemEndPos())
				pEdit->SetCurIndex(GetLinkedItemBeginPos());
		}

		//OK
		if (isRightArrowDown)
		{
			int nExpectedPos = nCurIndex + 1;

			//The target pos is the start pos of chat item link text
			if (nExpectedPos == GetLinkedItemBeginPos())
				pEdit->SetCurIndex(GetLinkedItemEndPos());
		}


		//OK
		if (isBackspaceDown)
		{
			int nExpectedPos = nCurIndex - 1;

			//printf("expected pos = %d, chat item link end = %d\n", nExpectedPos, s_nChatItemLinkItemEnd);

			//The target pos goes inside the chat item link last letter !
			if (nExpectedPos < GetLinkedItemEndPos() + 1)
			{
				std::wstring curStr = pCIFEdit->GetText();

				curStr.erase(GetLinkedItemBeginPos(), GetLinkedItemName().size());

				pEdit->SetText(curStr.c_str());
				pEdit->SetCurIndex(curStr.length() > 0 ? CChatItemLink::GetLinkedItemBeginPos() : 0);
				CChatItemLink::ResetState();
			}
		}

		//OK
		if (isDeleteDown)
		{
			int nExpectedPos = nCurIndex + 1;

			if(nExpectedPos == GetLinkedItemBeginPos())
			{
				std::wstring curStr = pEdit->GetText();
				curStr.erase(GetLinkedItemBeginPos(), CChatItemLink::GetLinkedItemName().size());

				pEdit->SetText(curStr.c_str());
				pEdit->SetCurIndex(curStr.length());
				CChatItemLink::ResetState();
			}
		}

		if (isSpaceDown)
		{
			if (nCurIndex + 1 >= GetLinkedItemBeginPos() && nCurIndex + 1 <= GetLinkedItemEndPos())
			{
				SetLinkedItemBeginPos(GetLinkedItemBeginPos() + 1);
				SetLinkedItemEndPos(GetLinkedItemEndPos() + 1);
			}
		}
		
	}
	catch (...)
	{
		std::cout << __FUNCTION__ << " - ex" << std::endl;
	}
}

//maybe just do the realignment here ? 

void  CChatItemLink::OnChatIndexHovered(DWORD edx, DWORD ebp)
{
#define ADHOC_CHATVIEWER_PTR	0xDBBA44
	//Max slots to search empty slot in player inv.
#define ADHOC_MAX_SLOTS			96
#define ADHOC_SLOT_ID_ALIGN		87

	try
	{
		CIFChatWndCtrl* pWndCtrl = NULL;
		__asm mov pWndCtrl, ebx;


		if (pWndCtrl == NULL || !pWndCtrl->CheckIsChatLinkBox())
			return;

		//!snSelectedChatType
		if (((DWORD)(pWndCtrl->GetChatViewer()->GetPtr()) == 0xDBBA44) == false)
			return;

		std::wstring strNone = L"none";

		//Can be either a "simple" (single tab record) or a multi-tab more complex one
		//as the "pm" one.
		SChatInfoRecord record;

		std::list<SChatInfoRecord> lstAnyChatRecords = CChatItemLink::GetChatInfoForAllChat();
		CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
		CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0);
		//printf("pChatViewer = 0x%x\n", pChatViewer);

		//ensure the index matches
		int nHoveredIndex = pChatViewer->GetCurTextBox()->GetHoveredIndex();
		CIFTextBox* pCurTextBox = pChatViewer->GetCurTextBox();

		//printf("hovered index %d\n", nHoveredIndex);
		bool bFoundRecord = false;

		//printf("nHoveredIndex = %d, chattype = %d\n", nHoveredIndex, GetSelectedChatTab());

		bFoundRecord = CChatItemLink::GetSingleTabChatInfoByCurSelectedChatMode(record);

		//No "simple" single-tab record found, search for "any" tab records.
		if (!bFoundRecord)
		{
			for (auto& acRec : lstAnyChatRecords)
			{
				E_CHAT_TAB eSelectedChatType = GetSelectedChatTab();
				if (acRec.arrChatIndexes[(BYTE)eSelectedChatType] == nHoveredIndex)
				{
					record = acRec;
					record.nIndex = nHoveredIndex;
					bFoundRecord = true;
					//printf("found record by anyChatRecords\n");
					break;
				}
			}
		}

		if (!bFoundRecord)
			return;

		//We have required data to show the item info, so proceed.
		strNone = record.strText;
		//===========================================================================================
		if (ebp == 1)
		{
			//printf("ebp == 1\n");
			CIRMManager* pIRMManager = g_CGInterface->GetIRMManager();
			//TODO: Add custom ID to media !
			CIFSlotWithHelp* pMyCustomSlot = pIRMManager->GetResObj<CIFSlotWithHelp>(399, 0);

			if (pMyCustomSlot->GetCSOItem() == NULL)
			{
				CIFMainPopup* pCIFMainPopup = g_CGInterface->GetMainPopup();
				CIFInventory* pInventory = pCIFMainPopup->GetInventory();

				CIFSlotWithHelp* pEmptySlot = NULL;
				bool bFoundEmptySlot = false;


				//NOTE: seems like the ADHOC_MAX_SLOTS isnt actually correct, making the fn throw ex.
				for (int i = 0; i < ADHOC_MAX_SLOTS; i++)
				{
					CIFSlotWithHelp* pTmpSlot = *reinterpret_cast<CIFSlotWithHelp**>(pInventory->pSlots + (i * 4));
					if (pTmpSlot->GetCSOItem() == NULL)
					{
						pEmptySlot = pTmpSlot;
						bFoundEmptySlot = true;
						break;
					}
				}


				if (bFoundEmptySlot)
				{
					SetLastFoundEmptySlot(pEmptySlot);
					SetLastFoundEmptySlotIdx(pEmptySlot->GetSlotID() - ADHOC_SLOT_ID_ALIGN); //??

					//todo: find exact hovered item
					if (bFoundEmptySlot && GetLastFoundEmptySlot()->GetCSOItem() == NULL)
					{
						RECT wndRect;
						GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &wndRect);

						POINT mousePos;
						GetCursorPos(&mousePos);
						ScreenToClient(CGraphicsMgr::GetActiveWindowHandle(), &mousePos);

		
						int nStartX = mousePos.x;
						int clickIndex = (nStartX / 6) - 5;
						//clickIndex -= 47;
						//printf("pos x %d\n", nStartX);

						//30 if first msg
						clickIndex = CTextHelper::GetCharOnPixel(L"Times New Roman", 15, mousePos.x - 30, record.strText);
						int nItemIndex = CChatItemLink::FindItemIndexInStringW(clickIndex, record.strText);

						//start mouse pos x -> 30
						//CTextHelper::GetCharSize(L"Times New Roman", 15, )
						
						//printf("click index = %d textbox = 0x%x\n", clickIndex, pCurTextBox);
						//wprintf(L"str = %s\n", record.strText.c_str());
						//printf("item index = %d\n", nItemIndex);

#ifdef __MULTI__ITEM__
						if (nItemIndex < 0 || nItemIndex >= record.vBuffers.size())// || clickIndex > 60 || clickIndex < 0)
						{
							printf("return here\n");
							return;
						}
#endif
						//Single-item
						nItemIndex = 0;

						GetLastFoundEmptySlot()->SetVisible(false);

						CMsgStreamBuffer* pBuffer = new CMsgStreamBuffer(0xB034);
						pBuffer->Write<BYTE>(0x01);
						pBuffer->Write<BYTE>(0x06);
						pBuffer->Write<BYTE>(GetLastFoundEmptySlotIdx());

						record.vBuffers[nItemIndex]->Seek(0);

						for (int i = 0; i < record.vBuffers[nItemIndex]->GetLength(); i++)
							pBuffer->Write<BYTE>(record.vBuffers[nItemIndex]->Read<BYTE>());

						record.vBuffers[nItemIndex]->Seek(0);

						CIFTextBox* pTextBox = pChatViewer->GetCurTextBox();
	

					

						//=======================================================================
						//Patch shit.
						DWORD dwOldProtect = 0;
						VirtualProtect((LPVOID)0x0087C1F0, 2, PAGE_EXECUTE_READWRITE, &dwOldProtect);
						*(BYTE*)(0x0087C1F0) = 0xEB;
						*(BYTE*)(0x0087C1F0 + 1) = 0x37;

						VirtualProtect((LPVOID)0x0087C15B, 1, PAGE_EXECUTE_READWRITE, &dwOldProtect);
						*(BYTE*)(0x0087C15B) = 0x75;


						CNetCustoms::SendMsgToClient(pBuffer);


						//Restore patch shit.
						VirtualProtect((LPVOID)0x0087C1F0, 2, PAGE_EXECUTE_READWRITE, &dwOldProtect);
						*(BYTE*)(0x0087C1F0) = 0x72;
						*(BYTE*)(0x0087C1F0 + 1) = 0x05;

						VirtualProtect((LPVOID)0x0087C15B, 1, PAGE_EXECUTE_READWRITE, &dwOldProtect);
						*(BYTE*)(0x0087C15B) = 0x74;

						//=======================================================================

						pMyCustomSlot->SetCSOItem(pEmptySlot->GetCSOItem());

						GetLastFoundEmptySlot()->SetIsIconVisible(false);

						if (pMyCustomSlot->GetCSOItem())
						{
							if (pMyCustomSlot->GetSlotTypeFirst() == 0)
							{
								pMyCustomSlot->SetSlotTypeFirst(70);
							}

							pMyCustomSlot->GetCSOItem()->SetActiveShit(true);
							//???
							try
							{
								pMyCustomSlot->UpdateLocation(g_Controler->cursorPosX, g_Controler->cursorPosY);
							}
							catch (...)
							{
								printf("ex updating location\n");
							}
							pMyCustomSlot->MakeBubble();
						}
					}
				}
#if 1 == 1
				else
				{
					printf("no empty slot found\n");
					//
					if (!GetLastFoundEmptySlot()->GetIsVisible())
						GetLastFoundEmptySlot()->SetVisible(true);
					/*
					auto pNotice = new CMsgStreamBuffer(0x3026);
					pNotice->Write<BYTE>(7);
					pNotice->WriteStringA("You need an empty slot in your inventory in order to use global item linking system.");
					CNetCustoms::SendMsgToClient(pNotice);
					*/
				}
#endif

			}
		}
		//===========================================================================================
		if (ebp == 0)
		{
			if (GetLastFoundEmptySlot() != NULL)
			{
				if (GetLastFoundEmptySlotIdx() > 0)
				{
					CMsgStreamBuffer* pBuffer = new CMsgStreamBuffer(0xB034);
					pBuffer->Write<BYTE>(1);
					pBuffer->Write<BYTE>(7);
					pBuffer->Write<BYTE>(GetLastFoundEmptySlotIdx());
					CNetCustoms::SendMsgToClient(pBuffer);
					SetLastFoundEmptySlotIdx(0);
					//Fix empty bugged slot
					s_pLastFoundEmptySlot->SetVisible(true);
				}
				
			}


			if (GetLastFoundEmptySlot() && !s_pLastFoundEmptySlot->GetIsVisible())
				GetLastFoundEmptySlot()->SetVisible(true);

			CIRMManager* pIRMManager = g_CGInterface->GetIRMManager();
			CIFSlotWithHelp* pMyCustomSlot = pIRMManager->GetResObj<CIFSlotWithHelp>(399, 0);

			if (pMyCustomSlot != NULL && pMyCustomSlot->GetCSOItem() != NULL)
			{
				pMyCustomSlot->UpdateLocation(9999, 0);

				if (pMyCustomSlot->GetCSOItem() != NULL)
				{
					pMyCustomSlot->SetVisible(false);
					pMyCustomSlot->SetCSOItem(NULL);
					GetLastFoundEmptySlot()->MakeBubble();
					SetLastFoundEmptySlot(NULL);
				}
			}
		}
		
	}
	catch (...)
	{
		std::cout << __FUNCTION__ << " - ex" << std::endl;

		try
		{
			GetLastFoundEmptySlot()->SetVisible(false);
		}
		catch (...)
		{

		}
	}
}

std::list<SChatInfoRecord>& CChatItemLink::GetChatRecords(E_CHAT_TAB eTab)
{
	return s_lstChatLogs;
}

DWORD dwCIFEdit_WndProcHandleAddr = 0x00637A50;
DWORD dwCIFEdit_WndProcHandleAddr_Jumpback = 0x00637A55;
DWORD dwCIFEdit_WndProcHandleAddr_OrigCall = 0x00636CD0;

__declspec(naked) void ASM_OnCIFEdit_WndProc()
{
	__asm pushad;
	__asm pushfd;
	__asm push eax;
	__asm call CChatItemLink::Apply;
	__asm popfd;
	__asm popad;
	__asm call dwCIFEdit_WndProcHandleAddr_OrigCall;
	__asm jmp dwCIFEdit_WndProcHandleAddr_Jumpback;
}

DWORD dwOnChatIndexHoverAddr = 0x0063A1A3;
DWORD dwOnChatIndexHoverAddr_Jumpback = 0x0063A1A8;
DWORD dwOnChatIndexHoverCallAddr = 0x008B4750;

__declspec(naked) void ASM_OnChatIndexHover()
{
	__asm pushad;
	__asm pushfd;
	__asm push ebp;
	__asm push edx;
	__asm call CChatItemLink::OnChatIndexHovered;
	__asm popfd;
	__asm popad;

	__asm call dwOnChatIndexHoverCallAddr;
	__asm jmp dwOnChatIndexHoverAddr_Jumpback;
}


//This one could be hooked with detour.. later !
DWORD dwCIFEdit_WndProcHookAddr = 0x00637A50;
DWORD dwCIFEdit_WndProcHookAddr_Jumpback = 0x00637A55;
DWORD dwCIFEdit_WndProcCallAddr = 0x00636CD0;


//TRUE = discard, FALSE = keep.
LRESULT CALLBACK CChatItemLink::HandleWndProcMain(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	

#define ADHOC_ADDR_FIRST					0xDA18E4
#define ADHOC_ADDR_SECOND					0xD9E0FC
#define ADHOC_ADDR_THIRD					0xD9E0FC
#define ADHOC_ADDR_FOURTH					0xDA775C
#define ADHOC_SLOTS_MIN						13
#define ADHOC_SLOTS_MAX						108

#define ADHOC_REAL_SLOT_ID_ALIGN_NORMAL_INV	87
#define ADHOC_REAL_SLOT_ID_ALIGN_EQUIP_INV	100

	class CGWndBase;

#define g_CurrentIfUnderCursor (*(CGWndBase**)0x0110F608)
#define CIFSLOTWITHHELP_VFT_1 0xDA18E4
#define CIFSLOTWITHHELP_VFT_2 0xD9E0FC
#define CIFSLOTWITHHELP_VFT_3 0xD9E0FC

	if (g_pCGInterface != NULL && uMsg == WM_LBUTTONDOWN)
	{
		short shAltState = GetKeyState(VK_MENU);
		auto shMouseState = GetKeyState(VK_LBUTTON);
		bool bIsAltPressed = (shAltState == -127 || shAltState == -128);
		bool bIsMouseLbPressed = (shMouseState == -127 || shMouseState == -128);

		CIFSlotWithHelp* pSlot = (CIFSlotWithHelp*)g_CurrentIfUnderCursor;

		//This one goes for the chat preparation wnd (one open after u right click on the globla chat item).
		if (pSlot != NULL && bIsAltPressed && bIsMouseLbPressed)
		{
			if (*(DWORD*)(pSlot) == ADHOC_ADDR_FIRST || *(DWORD*)(pSlot) == ADHOC_ADDR_SECOND)
			{
				if (*(DWORD*)(pSlot) == ADHOC_ADDR_SECOND)
				{
					CIFStatic* pStatic = (CIFStatic*)(pSlot);
					if (pStatic != NULL)
					{
						pSlot = pStatic->pSlot;
					}
				}

				int nSlotID = -1;

				//Normal (store)
				if (pSlot->GetSlotTypeFirst() == 70)
					nSlotID = pSlot->GetSlotID() - ADHOC_REAL_SLOT_ID_ALIGN_NORMAL_INV;
				/*
				//Equiped
				else if (pSlot->GetSlotTypeFirst() == 71)
					nSlotID = pSlot->GetSlotID() - ADHOC_REAL_SLOT_ID_ALIGN_EQUIP_INV;
				*/
#if 1 == 0
				//Avatar
				else if (pSlot->GetSlotTypeFirst() == 78)
				{
					int nSlotOrig = pSlot->GetSlotID();
				
					//Fucking inconsistency lel
					switch (nSlotOrig)
					{
					case 113:
						nSlotID = 3;
						break;
					case 114:
						nSlotID = 0;
						break;
					case 115:
						nSlotID = 1;
						break;
					case 116:
						nSlotID = 2;
						break;
					case 117:
						nSlotID = 4;
						break;
					default:
						nSlotID = -1;
					}
				}

				if (pSlot->GetSlotTypeFirst() == 78)
					SetIsAvatar(true);
				else SetIsAvatar(false);
#endif
				SetIsAvatar(false);

				//printf("before checks on slot, slot id = %d, type = %d\n", nSlotID, pSlot->GetSlotTypeFirst());

				//auto nSlotID = (pSlot->GetSlotID() - ADHOC_REAL_SLOT_ID_ALIGN);

				if ((*(DWORD*)(pSlot) == ADHOC_ADDR_FOURTH || (*(DWORD*)pSlot) == ADHOC_ADDR_FIRST) && nSlotID != -1) // && (nSlotID >= ADHOC_SLOTS_MIN && nSlotID <= ADHOC_SLOTS_MAX))
				{
					//printf("slot id = %d\n", pSlot->GetSlotID());
					//printf("slot type1 %d type2 %d\n", pSlot->GetSlotTypeFirst(), pSlot->GetSlotTypeSecond());

					if (pSlot->GetCSOItem() != NULL)
					{
						CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
						CIFWholeChat* pWholeChat = pMgr->GetResObj<CIFWholeChat>(GDR_CIFWHOLECHAT_ID, 0); //56
						CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1
						//printf("pChatViewer = 0x%p\n", pChatViewer);

						//pWholeChat == NULL when window closed for global chat .. so use normal chat (selected type )..
						CIFEdit* pEdit = NULL;
						if (pWholeChat != NULL)
							pEdit = pWholeChat->GetEdit();
						else pEdit = pChatViewer->GetEdit();

						if (pEdit != NULL)
						{
							if (s_lstCurLinkedItems.size() >= MAX_ITEMS_PER_MSG)
							{
#if 1 == 0
								auto pNotice = new CMsgStreamBuffer(0x3026);
								pNotice->Write<BYTE>(7);
								pNotice->WriteStringA("Can not link any more items in this message.");
								CNetCustoms::SendMsgToClient(pNotice);
#endif
								return TRUE;
							}

							auto curStr = std::wstring(pEdit->GetText());
							SGenericObjectData* pObject = g_CGlobalDataManager->GetGenericObjectDataByID(pSlot->GetCSOItem()->GetObjectID());
							if (pObject == NULL)
							{
								auto pNotice = new CMsgStreamBuffer(0x3026);
								pNotice->Write<BYTE>(7);
								pNotice->WriteStringA("Can't get item data.");
								CNetCustoms::SendMsgToClient(pNotice);
								return TRUE;
							}
							
							std::wstring strItemName = L"<" + g_CGlobalDataManager->GetObjectName(pObject) + L">";

							int nTotalMsgLenWithItem = wcslen(curStr.c_str()) + strItemName.length();
		
							if (nTotalMsgLenWithItem > 100)
							{
								auto pNotice = new CMsgStreamBuffer(0x3026);
								pNotice->Write<BYTE>(7);
								pNotice->WriteStringA("Cannot add item - message would be too long.");
								CNetCustoms::SendMsgToClient(pNotice);
								return TRUE;
							}

							if (GetSelectedChatTab() == E_CHAT_TAB::ACADEMY)
							{
								auto pNotice = new CMsgStreamBuffer(0x3026);
								pNotice->Write<BYTE>(7);
								pNotice->WriteStringA("Cannot link items on academy chat.");
								CNetCustoms::SendMsgToClient(pNotice);
								return TRUE;
							}

							/*
							if (GetHasLinkedItem())
							{
#ifdef __CHAT_ITEM_LINK_ENABLE_NOTIFY_ONLY_ONE_ITEM_PER_MSG__
								//TODO: Tell player he can only link one item probably
								auto pNotice = new CMsgStreamBuffer(0x3026);
								pNotice->Write<BYTE>(7);
								pNotice->WriteStringA("Only one item can be linked per message.");
								CNetCustoms::SendMsgToClient(pNotice);
#endif
								return TRUE;
							}
							*/
							curStr.append(L" ");
							SetLinkedItemBeginPos(curStr.length());
#if 1 == 1
							//02.11.2021 : Put underline, but remove it before sending to server !
							std::wstring strUnderLine = L"\u035F";

							
							//Internal item name.
							std::wstring strItemNameFinal;

							//TODO: Find out why adding underscore here fucks everything up..
							
							
							for (auto& ch : strItemName)
							{
								std::wstring bkp(1, ch);
								//do not underscore '<' and '>'
								if(ch != L'<' && ch != L'>')
									strItemNameFinal.append(strUnderLine);

								strItemNameFinal.append(bkp);
							}
							
#endif
							pEdit->SetText(std::wstring(curStr).append(strItemNameFinal.append(L" ")).c_str());
							SetLinkedItemEndPos(std::wstring(pEdit->GetText()).length());
							SetLinkedItemName(strItemName);
							SetLinkedItemSlotIdx(nSlotID);

							SChatItemCurLinkItemRecord stRecord(strItemNameFinal, nSlotID, false);
							s_lstCurLinkedItems.push_back(stRecord);

							SetHasLinkedItem(true);
							//SetIsAvatar(true);
						}
						
					}
				}
			}
		}
	}

	return FALSE;
}

bool __fastcall CChatItemLink::MyCIFTextBox_RemoveLastMsg(CIFTextBox* pTextBox, void* /* dummy edx */, int a2)
{
	//printf("*** after this point, the chat would get messed before the update ***\n");

	
	if (g_pCGInterface != NULL && g_pCICPlayer != NULL)
	{
		CIFTextBox* pAnyBox = GetTextBoxBySelectedChatTab(E_CHAT_TAB::ANY);
		CIFTextBox* pPartyBox = GetTextBoxBySelectedChatTab(E_CHAT_TAB::PARTY);
		CIFTextBox* pGuildBox = GetTextBoxBySelectedChatTab(E_CHAT_TAB::GUILD);
		CIFTextBox* pUnionBox = GetTextBoxBySelectedChatTab(E_CHAT_TAB::UNION);
		CIFTextBox* pAcademyBox = GetTextBoxBySelectedChatTab(E_CHAT_TAB::ACADEMY);

		E_CHAT_TAB eTab;

		if (pTextBox == pAnyBox)
		{
			eTab = E_CHAT_TAB::ANY;
		}
		else if (pTextBox == pPartyBox)
		{
			eTab = E_CHAT_TAB::PARTY;
		}
		else if (pTextBox == pGuildBox)
		{
			eTab = E_CHAT_TAB::GUILD;
		}
		else if (pTextBox == pUnionBox)
		{
			eTab = E_CHAT_TAB::UNION;
		}
		else if (pTextBox == pAcademyBox)
		{
			eTab = E_CHAT_TAB::ACADEMY;
		}
		else
		{
			//printf("unknown chat tab\n");
			return s_pfnCIFTextBox_RemoveOldestMsg(pTextBox, a2);
		}

		//printf("Will now realign.. tab %d\n", eTab);

		CChatItemLink::RealignChatRecordIndexes(eTab);
	}

	return s_pfnCIFTextBox_RemoveOldestMsg(pTextBox, a2);
}

void CChatItemLink::Setup()
{
	s_bHasLinkedItem = 0;
	s_btLinkedItemSlotIdx = 0;
	s_btLinkedItemBeginPos = 0;
	s_btLinkedItemEndPos = 0;
	s_strLinkedItemName = std::wstring();
	s_pLastFoundEmptySlot = NULL;
	s_btLastFoundEmptySlotIdx = 0;


	CMemoryUtility::SetupHook(E_MEMUTIL_HOOK_TYPE::LONG_JUMP, dwCIFEdit_WndProcHandleAddr, reinterpret_cast<uintptr_t>(ASM_OnCIFEdit_WndProc));

	CMemoryUtility::SetupHook(
		E_MEMUTIL_HOOK_TYPE::LONG_JUMP, dwOnChatIndexHoverAddr, reinterpret_cast<uintptr_t>(ASM_OnChatIndexHover)
	);

	s_pfnCIFTextBox_RemoveOldestMsg = reinterpret_cast<FN_TEXTBOX_REMOVE_OLDEST_MSG>(
		CIFTEXTBOX_REMOVE_OLDEST_MSG_FN_OFFSET
		);

	s_pfnWideCharToMultiByte = reinterpret_cast<FN_WIDE_CHAR_TO_MULTIBYTE>(
		FN_WIDE_CHAR_TO_MULTIBYTE_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCIFTextBox_RemoveOldestMsg, CChatItemLink::MyCIFTextBox_RemoveLastMsg);
	DetourAttach(&(PVOID&)pfnWriteMessageW, MyWriteMessageW);
	DetourAttach(&(PVOID&)s_pfnWideCharToMultiByte, MyWideCharToMultiByte);

	DetourTransactionCommit();
	//s_lstChatLogs = std::list<SChatInfoRecord>();
}

//Partially OK, need to support multiple chat types & indexes (prolly list of pairs)
bool CChatItemLink::GetSingleTabChatInfoByCurSelectedChatMode(SChatInfoRecord& res)
{
	E_CHAT_TAB eSelectedType = CChatItemLink::GetSelectedChatTab();

	CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
	CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1

	//Currently active textbox (aka chat type).
	CIFTextBox* pTextBox = pChatViewer->GetCurTextBox();

	bool bFound = false;

	for (auto& chat : s_lstChatLogs)
	{
		if (chat.eChatTab == eSelectedType && chat.arrChatIndexes[(BYTE)chat.eChatTab] == pTextBox->GetHoveredIndex())
		{
			bFound = true;
			res = chat;
			break;
		}
	}

	return bFound;
}

E_CHAT_TAB CChatItemLink::GetSelectedChatTab()
{
	CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
	CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1
	E_CHAT_TAB eSelectedType;

	CIFTextBox* pTextBox = pChatViewer->GetCurTextBox();

	
	if (pTextBox == pChatViewer->GetAllChatTextBox())
		eSelectedType = E_CHAT_TAB::ANY;
	else
	if (pTextBox == pChatViewer->GetPartyChatTextBox())
		eSelectedType = E_CHAT_TAB::PARTY;
	else
	if (pTextBox == pChatViewer->GetGuildChatTextBox())
		eSelectedType = E_CHAT_TAB::GUILD;
	else
	if (pTextBox == pChatViewer->GetUnionChatTextBox())
		eSelectedType = E_CHAT_TAB::UNION;
	else
	if (pTextBox == pChatViewer->GetAcademyChatTextBox())
		eSelectedType = E_CHAT_TAB::ACADEMY;

	return eSelectedType;
}

CIFTextBox* CChatItemLink::GetTextBoxBySelectedChatTab(E_CHAT_TAB eTab)
{
	CIFTextBox* pTextBox = NULL;

	CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
	CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); 

	switch (eTab)
	{
	case E_CHAT_TAB::ANY:
		pTextBox = pChatViewer->GetAllChatTextBox();
		break;
	case E_CHAT_TAB::PARTY:
		pTextBox = pChatViewer->GetPartyChatTextBox();
		break;
	case E_CHAT_TAB::GUILD:
		pTextBox = pChatViewer->GetGuildChatTextBox();
		break;
	case E_CHAT_TAB::UNION:
		pTextBox = pChatViewer->GetUnionChatTextBox();
		break;
	case E_CHAT_TAB::ACADEMY:
		pTextBox = pChatViewer->GetAcademyChatTextBox();
		break;
	}

	return pTextBox;
}

std::list<SChatInfoRecord> CChatItemLink::GetChatInfoForAllChat()
{
	std::list<SChatInfoRecord> res;

	for (auto& record : s_lstChatLogs)
	{
		if (record.eChatTab == E_CHAT_TAB::ANY_TAB)
		{
			SChatInfoRecord stRecord;
			ZeroMemory(&stRecord, sizeof(SChatInfoRecord));

			stRecord.nIndex = record.nIndex;
			stRecord.strText = record.strText;
			stRecord.bHasItem = record.bHasItem;
			stRecord.eChatTab = record.eChatTab;
			stRecord.vBuffers = record.vBuffers;
			stRecord.vItemNames = record.vItemNames;

			//i know i can use memcpy.. but meh :D
			for (int i = 0; i < 6; i++)
				stRecord.arrChatIndexes[i] = record.arrChatIndexes[i];

			res.push_back(stRecord);
		}
	}
	return res;
}


BYTE CChatItemLink::GetLastChatIndex()
{
	CIRMManager* pMgr = g_pCGInterface->GetIRMManager();
	CIFChatViewer* pChatViewer = pMgr->GetResObj<CIFChatViewer>(1, 0); //1
	E_CHAT_TAB eSelectedType;

	CIFTextBox* pTextBox = pChatViewer->GetCurTextBox();
	
	return pTextBox->GetLastIndex();
}

std::list<SChatItemCurLinkItemRecord>& CChatItemLink::GetCurLinkedItems()
{
	return s_lstCurLinkedItems;
}

int CChatItemLink::GetCharCountW(std::wstring& str, wchar_t ch)
{
	int nResult = 0;
	for (auto& cur : str)
	{
		if (cur == ch)
			++nResult;
	}
	return nResult;
}

int CChatItemLink::FindItemIndexInStringW(int nHoverPos, std::wstring str)
{
	int nResult = 0;
#if 1 == 1
	try
	{

		std::wstring left = str.substr(0, nHoverPos);
		std::wstring right = str.substr(nHoverPos, str.length() - nHoverPos);

		int nLeftArrowCount = GetCharCountW(left, L'<');
		int nRightArrowCount = GetCharCountW(right, L'>');

		bool bFoundLeft = false;
		bool bFoundRight = false;
		for (int i = 0; i < left.length(); i++)
		{
			if (left[i] == L'<')
				bFoundLeft = true;

			if (left[i] == L'>')
				bFoundRight = true;

			if (bFoundLeft && bFoundRight)
			{
				nResult++;
				bFoundLeft = false;
				bFoundRight = false;
			}
		}

		int nIndex = nResult;
		bool bHasPartialItemName = false;

		if ((nLeftArrowCount + nRightArrowCount) % 2 != 0)
		{
			bHasPartialItemName = true;
		}

		

	}
		catch (...)
		{
			printf("ex in %s\n", __FUNCTION__);
		}
		return nResult;
		//return nResult = nItemCount - 1;
#endif
}

n_string* __cdecl CChatItemLink::MyWideCharToMultiByte(LPCWSTR lpwszSrc, n_string* res)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	n_string* pRes = s_pfnWideCharToMultiByte(lpwszSrc, res);
	if(dwRetAddr != 0x004FC9B4)
		CChatItemLink::lpLastWideCharStr = lpwszSrc;
	return pRes;
}

//Defs for CChatItemLink
//CIFEdit* CChatItemLink::pEdit;
bool CChatItemLink::s_bHasLinkedItem;
BYTE CChatItemLink::s_btLinkedItemBeginPos;
BYTE CChatItemLink::s_btLinkedItemEndPos;
std::wstring CChatItemLink::s_strLinkedItemName;
std::list<SChatInfoRecord> CChatItemLink::s_lstChatLogs;
std::list<SChatItemCurLinkItemRecord> CChatItemLink::s_lstCurLinkedItems;
CIFSlotWithHelp* CChatItemLink::s_pLastFoundEmptySlot;
BYTE CChatItemLink::s_btLastFoundEmptySlotIdx;
BYTE CChatItemLink::s_btLinkedItemSlotIdx;
bool CChatItemLink::s_bIsAvatar;
CChatItemLink::FN_TEXTBOX_REMOVE_OLDEST_MSG CChatItemLink::s_pfnCIFTextBox_RemoveOldestMsg;
CChatItemLink::FN_WIDE_CHAR_TO_MULTIBYTE CChatItemLink::s_pfnWideCharToMultiByte;

LPCWSTR CChatItemLink::lpLastWideCharStr = NULL;
#endif