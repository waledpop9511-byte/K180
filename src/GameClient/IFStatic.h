#pragma once
#include "wstring05.h"
class CIFSlotWithHelp;
	
class CIFStatic
{
public:
	char _pad_to_instance[0x30];
	CIFSlotWithHelp* pSlot;

	void SetText(const wchar_t* pwszText);
	void SetVisible(BOOL visible);
};