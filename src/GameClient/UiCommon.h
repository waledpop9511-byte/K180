#pragma once
#include "pch.h"

class CNIFWnd;

class CUiCommon
{
public:
	static void Initialize();

	static void Move(CNIFWnd* pWnd, int posX, int posY);
	static bool IsVisible(CNIFWnd* pWnd);
	static void SetVisible(CNIFWnd* pWnd, bool bVisible);


	static int GetSlotID(void* pCtrl);
	static int GetPosX(void* pCtrl);
	static int GetPosY(void* pCtrl);
	static int GetWidth(void* pCtrl);
	static int GetHeight(void* pCtrl);
	static int GetUniqueID(void* pCtrl);
};