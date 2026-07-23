#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;
class CGObjChar;

//Contains game object related uncatergorized code.
class CGObjMisc
{
private:
	typedef int(__thiscall* FN_CGOBJCOS_DROP_ALL_ITEMS)(IGObj* pCOS, IGObj* pKiller);
	typedef BOOL(__thiscall* FN_CGOBJCOS_IHAVETRADEITEM)(IGObj* pCOS);
	typedef BYTE(__thiscall* FN_CGOBJPC_TIMER_SEC_TICK)(CGObjPC* pPC);
	typedef void(__thiscall* FN_CGOBJCHAR_CHANGEMOTIONSTATE)(CGObjChar* pSelf, BYTE btNewMotionState, BYTE btUnk1, float fUnk2);
	typedef int(__thiscall* FN_CGOBJ_UPDATE_STUN)(void* pSelf, BYTE btType, int a3);
	typedef int(__thiscall* FN_CGOBJ_ONDEAD_DROP_RANDOM_ITEMS)(IGObj* pSelf, IGObj* pKiller);

	static FN_CGOBJCOS_DROP_ALL_ITEMS s_pfnCGObjCOS_DropAllItems;
	static FN_CGOBJCOS_IHAVETRADEITEM s_pfnCGObjCOS_IHaveTradeItem;
	static FN_CGOBJPC_TIMER_SEC_TICK s_pfnCGObjPC_TimerSecTick;
	static FN_CGOBJCHAR_CHANGEMOTIONSTATE s_pfnCGObjChar_ChangeMotionState;
	static FN_CGOBJ_UPDATE_STUN s_pfnCGObj_UpdateStun;
	static FN_CGOBJ_ONDEAD_DROP_RANDOM_ITEMS s_pfnCGObj_DropRandomItems;

	static BYTE __fastcall MyCGObjPC_TimerSecTick(CGObjPC* pPC, void* /* dummy edx */);
	static void __fastcall MyCGObjChar_ChangeMotionState(CGObjChar* pSelf, void* /* dummy edx */, BYTE btNewMotionState, BYTE btUnk1, float fUnk2);
	static int __fastcall MyCGObj_UpdateStun(void* pSelf, void* /* dummy edx */, BYTE btType, int a3);
	static int __fastcall MyCGObj_OnDead_DropRandomItems(IGObj* pSelf, void* /* dummy edx */, IGObj* pKiller);
	

public:
	static void Setup();

	static void CGObjCOS_ForceDropItems(IGObj* pCOS);
	static BOOL CGObjCOS_IHaveTradeItem(IGObj* pCOS);

	static void CGObjCOS_ForceDropItemsOnLogout(CGObjPC* pPC);


};