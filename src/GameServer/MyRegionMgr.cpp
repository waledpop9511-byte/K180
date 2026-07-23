#include "pch.h"
#include "MyRegionMgr.h"
#include "ObjMgr.h"


CMyRegionMgr g_MyRegionMgr;

void CMyRegionMgr::RessurectAllInRegion(WORD wRegionID)
{
	const DWORD dwRessurectCallAddr = 0x004DF290;

	std::list<WORD> lstRegions;
	lstRegions.push_back(wRegionID);

	__OBJ_MGR_PLAYER_LST lstPlayers = CObjMgr::GetPlayersByRegionIDs(lstRegions);

	__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();

	for (; it != lstPlayers.end(); it++)
	{
		CGObjPC* pPC = *it;

		__asm pushad;
		__asm pushfd;

		__asm push 1; //ressurect type (1 = same positon)
		__asm mov eax, pPC;
		__asm call dwRessurectCallAddr;

		//Update health / mana
		reinterpret_cast<void(__stdcall*)(CGObjPC*, int, int, WORD)>(0x004A86A0)(pPC, pPC->GetMaxHealth() / 10, pPC -> GetMaxMana() / 10, 8);

		__asm popfd;
		__asm popad;

		//LOG_WRITE(LOG_WARNING, "Player [%s] ressurected", pPC->GetCharName());
	}
}