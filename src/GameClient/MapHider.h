#pragma once
#include "pch.h"

class CIFWorldMap;
class CMsgStreamBuffer;
class CICCharactor;

class CMapHider
{
private:
	typedef int(__thiscall* FN_CNIFWORLDMAP_TOGGLE)(CIFWorldMap* pSelf);
	typedef int(__thiscall* FN_CICHARACTER_UPDATE_POS)(CICCharactor* pSelf, int a2);

	static FN_CNIFWORLDMAP_TOGGLE s_pfnCNIFWorldMap_Toggle;
	static FN_CICHARACTER_UPDATE_POS s_pfnCICCharactor_UpdatePos;

	static int __fastcall MyCNIFWorldMap_Toggle(CIFWorldMap* pSelf, void* /* dummy edx */);
	static int __fastcall MyCICCharactor_UpdatePos(CICCharactor* pSelf, void* /* dummy edx */, int a2);

public:
	static bool s_bMakeVisible;
	static bool s_bIsSpawn;

	static void Initialize();
	static void SetVisible(bool bVisible, bool bForce);
	static void HandleFilterMsg(CMsgStreamBuffer* pMsg);
};