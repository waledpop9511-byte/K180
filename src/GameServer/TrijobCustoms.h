#pragma once
#include "pch.h"

class CGObjPC;
class IGObj;

class CTrijobCustoms
{
private:
	typedef BYTE(__thiscall* FN_TRADE_PREPARE_AND_GET_RISK)(CGObjPC* pPC);
	BYTE __fastcall MyTradePrepareAndGetRisk(CGObjPC* pPC, void* /* dummy edx */);
	typedef void(__thiscall* FN_ON_GOBJ_DEATH_PVP)(IGObj* pObj, IGObj* pOther, int a3, int a4);
	static FN_TRADE_PREPARE_AND_GET_RISK s_pfnTradePrepareAndGetRisk;
	static FN_ON_GOBJ_DEATH_PVP s_pfnOnCGObj_DeathPvp;


	static void __fastcall MyOnDeathPvp(IGObj* pObj, void* /* dummy edx */, IGObj* pOther, int a3, int a4);
public:
	static void Setup();
};