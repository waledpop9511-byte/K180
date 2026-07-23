#pragma once
#include "pch.h"

class CGObjPC;
class IGObj;

class CKillCounter
{
private:
	//CGameWorldContextController (CDefaultGameWorldContextController, CSiegeWorldContextController etc).
	typedef void(__thiscall* FN_CGOBJ_HANDLE_DMG)(CGObjPC* pTarget, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);

	static FN_CGOBJ_HANDLE_DMG s_pfnCGObjPC_HandleDmg_DefaultWorld;
	static FN_CGOBJ_HANDLE_DMG s_pfnCGObjPC_HandleDmg_SpecialWorld;

	//Guess this one is particularry for CGObjStruct or smth like that
	static FN_CGOBJ_HANDLE_DMG s_pfnCGObj_HandleDmg_SiegeWorld;

	static void __fastcall MyCGObjPC_NormalWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);
	static void __fastcall MyCGObjPC_SpecialWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);

	//Guess this one is particularry for CGObjStruct or smth like that
	static void __fastcall MyCGObj_SiegeWorld_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);

	static void ReportPlayerKill(CGObjPC* pKiller, CGObjPC* pVictim);
	static void ReportPlayerKill_ConsignmentCaravan(CGObjPC* pKiller, CGObjPC* pVictim);

public:
	static void Setup();
};