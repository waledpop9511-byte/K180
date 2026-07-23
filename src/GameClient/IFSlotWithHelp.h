#pragma once
#include "pch.h"
#include "MemoryUtility.h"

class CSOItem;

class CIFSlotWithHelp
{
private:
#define MAKE_BUBBLE_FN_OFFSET		0x00686DB0
#define SHOW_GWND_FN_OFFSET			0x00652B70
#define UPDATE_LOCATION_FN_OFFSET	0x006529A0
#define ON_RIGHT_CLICK_FN_OFFSET	0x00676570

	typedef void(__thiscall* FN_MAKE_BUBBLE)(CIFSlotWithHelp*);
	typedef void(__thiscall* FN_SHOW_GWND)(CIFSlotWithHelp*, bool bVisible);
	typedef void(__thiscall* FN_UPDATE_LOCATION)(CIFSlotWithHelp*, int, int);
	typedef BYTE(__thiscall* FN_ON_RIGHT_CLICK)(CIFSlotWithHelp*);

	static FN_MAKE_BUBBLE s_pfnMakeBubble;
	static FN_SHOW_GWND s_pfnShowGWnd;
	static FN_UPDATE_LOCATION s_pfnUpdateLocation;
	static FN_ON_RIGHT_CLICK s_pfnOnRightClick;

public:



	static void Setup();

	int GetSlotID() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, int);
	}

	int GetPosX() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x40, int);
	}

	int GetPosY() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44, int);
	}

	int GetWidth() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x48, int);
	}

	int GetHeight() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x4C, int);
	}

	bool GetIsVisible() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x61, bool);
	}

	bool GetIsIconVisible() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x180, bool);
	}

	void SetIsIconVisible(bool bVisible)
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x180, bool, bVisible);
	}

	int GetSlotTypeFirst() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x36C, int);
	}

	void SetSlotTypeFirst(int nSlotType)
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x36C, int, nSlotType);
	}

	int GetSlotTypeSecond() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x370, int);
	}

	CSOItem* GetCSOItem() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x390, CSOItem*);
	}



	void SetCSOItem(CSOItem* pItem)
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x390, CSOItem*, pItem);
	}

	void UpdateLocation(int nPosX, int nPosY)
	{
		s_pfnUpdateLocation(this, nPosX, nPosY);
	}

	void ShowGWnd(bool bVisible)
	{
		s_pfnShowGWnd(this, bVisible);
	}

	void MakeBubble()
	{
		s_pfnMakeBubble(this);
	}

	void SetVisible(bool bVisible) const
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x61, bool, bVisible);
	}
};

