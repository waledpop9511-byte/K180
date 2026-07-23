#pragma once
#include "pch.h"

class CGFXMainFrame
{
private:
	typedef bool(__thiscall* FN_RENDER)(CGFXMainFrame* pSelf);

	static FN_RENDER s_pfnRender;

	static bool __fastcall MyRender(CGFXMainFrame* pSelf, void* /* dummy edx */);
public:
	static void Setup();
};