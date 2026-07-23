#pragma once
#include "pch.h"

class CIFHelperBubbleWindow;
class CIFSlotWithHelp;

class CItemInfoBubbleCustoms
{
private:
	typedef BYTE(__fastcall* FN_WRITE_ITEM_BUBBLE)(CIFSlotWithHelp* pSlot, int a2, CIFHelperBubbleWindow* pWnd);
	static FN_WRITE_ITEM_BUBBLE s_pfnWriteItemBubble;

	static BYTE __fastcall MyWriteItemBubble(CIFSlotWithHelp* pSlot, int a2, CIFHelperBubbleWindow* pWnd);

public:
	static void Initialize();
};