#pragma once
#include "pch.h"
#include "wstring05.h"

class CIFNotify
{
private:
	using FN_SHOW_MESSAGE = void(__thiscall*)(CIFNotify*, wstring05* wstr);
	using FN_SET_COLOR = void(__thiscall*)(CIFNotify*, BYTE btColorRed, BYTE btColorGreen, BYTE btColorBlue);

	static FN_SHOW_MESSAGE s_pfnShowMessage;
	static FN_SET_COLOR s_pfnSetColor;



private:
public:
	static void Setup();

	void ShowMessage(std::wstring str);
	void SetColor(BYTE btColorRed, BYTE btColorGreen, BYTE btColorBlue);
};