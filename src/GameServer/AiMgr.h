#pragma once
#include "pch.h"

class CAiMgr
{
private:
	typedef int(__thiscall* FN_CTACTICS_FN7)(void* pTactics, int a2, int a3, int a4);
	static FN_CTACTICS_FN7 s_pfnCTactics_FN7;
	static int __fastcall MyCTactics_Fn7(void* pTactics, void* /* dummy edx */, int a2, int a3, int a4);

public:
	void Initialize();
};

extern CAiMgr g_AiMgr;
