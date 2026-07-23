#pragma once
#include "pch.h"
#include "MemoryUtility.h"
class CIFInventory;
class CIFEquipment;

class CIFMainPopup
{
private:
#define GET_INVENTORY_FN_OFFSET	0x006A1D20
#define GET_EQUIPMENT_FN_OFFSET	0x006A1D50
	typedef CIFInventory* (__thiscall* FN_GET_INVENTORY)(CIFMainPopup*);
	typedef CIFEquipment* (__thiscall* FN_GET_EQUIPMENT)(CIFMainPopup*);
	static FN_GET_INVENTORY s_pfnGetInventory;
	static FN_GET_EQUIPMENT s_pfnGetEquipment;

public:

	static void Setup()
	{
		s_pfnGetInventory = reinterpret_cast<FN_GET_INVENTORY>(GET_INVENTORY_FN_OFFSET);
		s_pfnGetEquipment = reinterpret_cast<FN_GET_EQUIPMENT>(GET_EQUIPMENT_FN_OFFSET);
	}

	CIFInventory* GetInventory()
	{
		return s_pfnGetInventory(const_cast<CIFMainPopup*>(this));
	}

	CIFEquipment* GetEquipment()
	{
		return s_pfnGetEquipment(const_cast<CIFMainPopup*>(this));
	}
};