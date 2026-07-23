#pragma once
#include "pch.h"
#include "Enchant.h"

class CGItem;
class CGObjPC;

class CEnchant_Reinforce : public CEnchant
{
private:
	typedef WORD(__thiscall* FN_Execute)(CEnchant_Reinforce* pEnchant, WORD& wResCode);
	static FN_Execute s_pfnExecute;

	static WORD __fastcall MyExecute(CEnchant_Reinforce* pEnchant, void* /* dummy edx */, WORD& wResCode);
public:
	static void OnBeforeExecuteWithSpecialLuckyPowder();
	static void OnAfterExecuteWithSpecialLuckyPowder(CGObjPC* pPC, CGItem* pEnchantTargetItem);

	static void Initialize();
};