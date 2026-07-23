#pragma once
#include "pch.h"

class CGObjPC;
class IGObj;


class CRegionAttackRestrictionsMgr
{
private:
	//return FALSE if cannot attack, otherwise TRUE..
	//see sub 0x005293A0
	typedef BOOL(__thiscall* FN_CGOBJPC_CAN_ATTACK)(IGObj* pObjFirst, IGObj* pObjSecond, int a3, WORD& pwResultCode);
	static FN_CGOBJPC_CAN_ATTACK s_pfnCGObjPC_CanAttack;

private:
	static BOOL __fastcall MyCGObjPC_CanAttack(IGObj* pObjFirst, void* /* dummy edx */, IGObj* pObjSecond, int a3, WORD& pwResultCode);
public:
	static void Setup();
};