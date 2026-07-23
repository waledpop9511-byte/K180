#include "pch.h"
#include "IFHelperBubbleWindow.h"
#include "MemoryUtility.h"

CIFSlotWithHelp* CIFHelperBubbleWindow::GetOwnerWindow() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7DC, CIFSlotWithHelp*);
}

//	CIFHelperBubbleWindow_WriteLine(pWnd, data, 0, -1, 0, 1);
void CIFHelperBubbleWindow::WriteLine(w_string_last& str, int a2, int a3, int a4, int a5)
{
	reinterpret_cast<void(__thiscall*)(CIFHelperBubbleWindow*, w_string_last & str, int, int, int, int)>(0x00776D20)(
		this, str, a2, a3, a4, a5
		);
}