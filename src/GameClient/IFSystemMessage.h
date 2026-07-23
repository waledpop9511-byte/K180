#pragma once
#include "pch.h"
#include <d3d9.h>
class CIFSystemMessage
{
	//this, 255, color, msg, 0, 1 (font size?)
	using FN_WRITE_MESSAGE = void(__thiscall*)(CIFSystemMessage*, int a1, D3DCOLOR color, const wchar_t* lpwszMsg, int a4, int nFontSize);

	static FN_WRITE_MESSAGE s_pfnWriteMessage;
public:
	static void Initialize();

	void WriteMessage(D3DCOLOR color, const wchar_t* lpwszMsg, int nFontSize);
};