#pragma once
#include "pch.h"

class CGItem;
class CGObjPC;
class CMsgStreamBuffer;

struct E_CUSTOM_SCROLL_TYPE
{
	enum Enum
	{
		AWAKENING_ENCHANCEMENT,
		RANDOM_ITEM_BOX
	};
};


struct SRandomItemScrollItem
{
	std::string strCodename;
	BYTE btMinPlus;
	BYTE btMaxPlus;
	int nMinCount;
	int nMaxCount;
	float fProbability;

	SRandomItemScrollItem(std::string strCodename, BYTE btMinPlus, BYTE btMaxPlus, int nMinCount, int nMaxCount, float fProb) :
		strCodename(strCodename), btMinPlus(btMinPlus), btMaxPlus(btMaxPlus), nMinCount(nMinCount), nMaxCount(nMaxCount), fProbability(fProb)
	{

	}

	SRandomItemScrollItem() : strCodename(), btMinPlus(0), btMaxPlus(0), nMinCount(0), nMaxCount(0), fProbability(0.0f)
	{

	}
};

class CCustomScrollManager
{
private:
	typedef void(__thiscall* FN_CGOBJPC_USE_ITEM)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	typedef void(__thiscall* FN_CGITEMEXPENDABLE_USE_ITEM)(CGItem*, CMsgStreamBuffer* pMsg, WORD& wResCode, DWORD& a4, int a5);
	typedef WORD(__thiscall* FN_CGITEMEXPENDABLE_USE_ITEM_CHECK_TID3)(CGItem* pItem, int& nStackCount, CMsgStreamBuffer* pMsg, int& a4);

	static FN_CGOBJPC_USE_ITEM s_pfnCGObjPC_UseItem;
	static FN_CGITEMEXPENDABLE_USE_ITEM s_pfnCGItemExpendable_UseItem;
	static FN_CGITEMEXPENDABLE_USE_ITEM_CHECK_TID3 s_pfnCGItemExpendable_UseItem_Check_TID3;

	static void __fastcall MyCGObjPC_UseItem(CGObjPC* pPC, void* /* dummy edx*/, CMsgStreamBuffer* pMsg);
	static void __fastcall MyCGItemExpendable_UseItem(CGItem* pItem, void* /* dummy edx*/, CMsgStreamBuffer* pMsg, WORD& wResCode, DWORD& a4, int a5);

public:
	static void Setup();
};