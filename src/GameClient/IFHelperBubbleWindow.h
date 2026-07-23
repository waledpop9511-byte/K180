#pragma once
#include "pch.h"
#include "n_string.h"
class CIFSlotWithHelp;

class CIFHelperBubbleWindow
{
public:
	CIFSlotWithHelp* GetOwnerWindow() const;
	//	CIFHelperBubbleWindow_WriteLine(pWnd, data, 0, -1, 0, 1);
	void WriteLine(w_string_last& str, int a2, int a3, int a4, int a5);
};