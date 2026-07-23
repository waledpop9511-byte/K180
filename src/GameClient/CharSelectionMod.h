#pragma once
#include "pch.h"

class CPSCharacterSelect;

class CCharSelectionMod
{
private:
	typedef bool(__thiscall* FN_HANDLE_WND_MSG)(CPSCharacterSelect* pSelf, MSG* pMsg);
	
	static FN_HANDLE_WND_MSG s_pfnHandleWndMsg;

	static int s_nLastCharModelClick;

	static bool __fastcall MyHandleWndMsg(CPSCharacterSelect* pSelf, void* /* dummy edx */, MSG* pMsg);

public:
	static void Initialize();
};

extern CPSCharacterSelect* g_pCharacterSelect;