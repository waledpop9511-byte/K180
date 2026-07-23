#include "pch.h"
#include "CharSelectionMod.h"
#include "MemoryUtility.h"

CCharSelectionMod::FN_HANDLE_WND_MSG CCharSelectionMod::s_pfnHandleWndMsg;
int CCharSelectionMod::s_nLastCharModelClick;
CPSCharacterSelect* g_pCharacterSelect;

#define FN_CHARSELECT_HANDLE_WND_MSG_OFFSET		0x0085DDB0
#define CHAR_SELECT_HOVERED_CHAR_INDEX_OFFSET	0x00EC2D60

//0x858770

void CCharSelectionMod::Initialize()
{
	s_pfnHandleWndMsg = reinterpret_cast<FN_HANDLE_WND_MSG>(FN_CHARSELECT_HANDLE_WND_MSG_OFFSET);
	s_nLastCharModelClick = 0;

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnHandleWndMsg, CCharSelectionMod::MyHandleWndMsg);
	DetourTransactionCommit();
}

bool __fastcall CCharSelectionMod::MyHandleWndMsg(CPSCharacterSelect* pSelf, void* /* dummy edx */, MSG* pMsg)
{
	g_pCharacterSelect = pSelf;
#if 1 == 0
#ifdef ENABLE_CHARSELECT_DBLCLICK

	if (pMsg->message == WM_MBUTTONDBLCLK)
		printf("double click\n");

	if (pMsg->message == WM_LBUTTONDOWN)
	{
		printf("lbutton down\n");
		if (s_nLastCharModelClick == 0)
		{
			s_nLastCharModelClick = GetTickCount();
		}
		else
		{
			int nElapsed = GetTickCount() - s_nLastCharModelClick;
			printf("elapsed = %d ms\n", nElapsed);
			s_nLastCharModelClick = GetTickCount();
			if (nElapsed < 1500)
			{
				BYTE btCharIndex = *(BYTE*)(CHAR_SELECT_HOVERED_CHAR_INDEX_OFFSET);
				if (btCharIndex != -1)
				{
					printf("redirecting to entergame\n");
					reinterpret_cast<void(__thiscall*)(CPSCharacterSelect*)>(0x00858770)(pSelf);
					return true;
				}
			}
		}
	}
#endif
#endif
	return s_pfnHandleWndMsg(pSelf, pMsg);
}