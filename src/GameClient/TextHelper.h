#pragma once
#include "pch.h"

class CTextHelper
{
public:
	static SIZE GetCharSize(std::wstring strFontName, int nFontSize, wchar_t ch);
	static SIZE GetStringSize(std::wstring strFontName, int nFontSize, wchar_t* lpwszStr);
	static int GetMsgCount(std::wstring strFontName, int nFontSize, std::wstring msg);
	static int GetCharOnPixel(std::wstring strFontName, int nFontSize, int nMousePosX, std::wstring str);
};