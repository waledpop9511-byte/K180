#pragma once
#include "pch.h"


class CProtectionHelper
{
private:
	//typedef LRESULT(CALLBACK* FN_WNDPROC)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

public:
	static void HandleWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static void Setup();
	static bool CheckIsRunning_iTools();
};
