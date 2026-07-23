#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;


class CUniqueTarget
{
private:
	typedef void(__thiscall* FN_CGOBJ_HANDLE_DMG)(CGObjPC* pTarget, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);
	static FN_CGOBJ_HANDLE_DMG s_pfnCGObjNPC_HandleDmg;

	static void __fastcall MyCGObjNPC_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2);

public:

	static void Setup();
};