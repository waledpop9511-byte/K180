#pragma once
#include "pch.h"
#include "IGObj.h"

class CGObjPC;
class CGItem;

class CGStorage
{
private:

	typedef void(__stdcall* FN_CLEAR_STORAGE)(CGStorage* pSelf);
	static FN_CLEAR_STORAGE s_pfnClearStorage;

public:
	//begin data
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(CGStorage);
	char pad[0x10]; //actually 0x10 ?! prolly some list or smth
	CGObjPC* pOwner;
	E_STORAGE_TYPE::Enum eType;
	int nCurSlots;
	int nMaxSlots;
	//end data

	static void Setup();

	static void DeleteOrConsumeItem(CGObjPC* pPC, const char* szCodeName128, int nCount);
	static void DeleteOrConsumeItem(CGObjPC* pPC, int nRefItemID, int nCount);
	static void DeleteOrConsumeItem(CGObjPC* pPC, CGStorage* pStorage, int nRefItemID, int nCount);
	static void ClearStorage(CGStorage* pStorage);


	static IGObj* GetItemAtSlot(CGStorage* pStorage, int nSlotIndex);
	BYTE GetFirstEmptySlot(BYTE btStartSlot);
	void DeleteItem(CGObjPC* pPC, BYTE btSlot);

	IGObj* GetOwner() const { return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x14, IGObj*); }

};