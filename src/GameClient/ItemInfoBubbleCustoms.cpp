#include "pch.h"
#include "ItemInfoBubbleCustoms.h"
#include "IFHelperBubbleWindow.h"
#include "IFSlotWithHelp.h"
#include "n_string.h"

class CSOItem;
CItemInfoBubbleCustoms::FN_WRITE_ITEM_BUBBLE CItemInfoBubbleCustoms::s_pfnWriteItemBubble;

#define FN_WRITE_ITEM_BUBBLE_INFO_OFFSET				0x006784A0

BYTE __fastcall CItemInfoBubbleCustoms::MyWriteItemBubble(CIFSlotWithHelp* pSlot, int a2, CIFHelperBubbleWindow* pWnd)
{
	BYTE btRes = s_pfnWriteItemBubble(pSlot, a2, pWnd);

	printf("pSlot = 0x%x, pItem = 0x%x, pWnd = 0x%x\n", pSlot, pSlot->GetCSOItem(), pWnd);

	w_string_last data(L"Data here ----");
	pWnd->WriteLine(data, 0, -1, 0, 1);

	return btRes;
}

void CItemInfoBubbleCustoms::Initialize()
{
	s_pfnWriteItemBubble = reinterpret_cast<FN_WRITE_ITEM_BUBBLE>(
		FN_WRITE_ITEM_BUBBLE_INFO_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnWriteItemBubble, CItemInfoBubbleCustoms::MyWriteItemBubble);
	DetourTransactionCommit();
}