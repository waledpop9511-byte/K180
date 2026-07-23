#pragma once
#include "pch.h"
#include "MemoryUtility.h"

class CSOItem;

class CIFInventory
{
private:
	

#define GET_ITEM_BY_SLOT_INDEX_FN_OFFSET	0x006B3E50
#define SHOW_GWND_FN_OFFSET					0x00652B70

	typedef CSOItem* (__thiscall* FN_GET_ITEM_BY_SLOT_INDEX)(CIFInventory*, BYTE btSlotIndex);
	typedef void(__thiscall* FN_SHOW_GWND)(CIFInventory*);

	static FN_GET_ITEM_BY_SLOT_INDEX s_pfnGetItemBySlotIndex;
	static FN_SHOW_GWND s_pfnShowGWnd;

public:
	char pad_to_slots[944];
	unsigned int pSlots;


	static void Setup()
	{
		s_pfnGetItemBySlotIndex = reinterpret_cast<FN_GET_ITEM_BY_SLOT_INDEX>(
			GET_ITEM_BY_SLOT_INDEX_FN_OFFSET
			);

		s_pfnShowGWnd = reinterpret_cast<FN_SHOW_GWND>(
			SHOW_GWND_FN_OFFSET
			);
	}

	void* GetSlots() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x3B0, void*);
	}

	void ShowGWnd(bool bVisible)
	{
		std::cout << __FUNCTION__ << " - not implemented" << std::endl;
		s_pfnShowGWnd(this);
	}

	CSOItem* GetItemBySlotIndex(BYTE btSlotIndex)
	{
		return s_pfnGetItemBySlotIndex(this, btSlotIndex);
	}
};
