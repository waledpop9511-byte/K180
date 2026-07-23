#pragma once
#include "pch.h"
#include "wstring05.h"

#define __TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP			std::map<std::string, std::string>
#define __TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP_IT		__TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP::iterator

#define __TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP			std::map<std::string, DWORD>
#define __TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP_IT		__TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP::iterator

#define __TEXT_CUSTOMS_CHARNAME_COLOR_MAP				std::map<std::string, DWORD>
#define __TEXT_CUSTOMS_CHARNAME_COLOR_MAP_IT			__TEXT_CUSTOMS_CHARNAME_COLOR_MAP::iterator

class CICharactor;
class CGFontTexture;
class CGObjCharacter;
class CIFHelperBubbleWindow;


class CTextCustoms
{
private:
	using FN_SETUP_CHARNAME_COLOR = void(__thiscall*)(CICharactor*, DWORD);
	using FN_SETUP_CHARNAME_TEXTURE = LPVOID(__thiscall*)(CICharactor*);

	using FN_SETUP_TITLE_TEXTURE = LPVOID(__thiscall*)(CICharactor*, DWORD, DWORD);
	using FN_CGFONTTEXTURE_SET_COLOR = DWORD(__thiscall*)(CGFontTexture*, DWORD);
	using FN_CGFONTTEXTURE_SET_TEXT = void(__thiscall*)(CGFontTexture*, wstring05*);

	//this, str, 0, -1, 0, 1
	using FN_CIFHELPERBUBBLEWINDOW_WRITE_TEXT = int(__thiscall*)(CIFHelperBubbleWindow* self, wstring05* str, int unk1, DWORD dwColor, int unk3, int unk4);

	static __TEXT_CUSTOMS_CHARNAME_COLOR_MAP s_mapCharnameColors;
	static __TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP s_mapTitleTexts;
	static __TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP s_mapTitleColors;

	static FN_SETUP_CHARNAME_COLOR s_pfnSetCharnameColor;
	static FN_SETUP_CHARNAME_TEXTURE s_pfnSetupCharnameTexture;

	static FN_SETUP_TITLE_TEXTURE s_pfnSetupTitleTexture;
	static FN_CGFONTTEXTURE_SET_COLOR s_pfnSetFontTextureColor;
	static FN_CGFONTTEXTURE_SET_TEXT s_pfnSetFontTextureText;
	static FN_CIFHELPERBUBBLEWINDOW_WRITE_TEXT s_pfnCIFHelperBubbleWindow_WriteText;

	//Hook functions.

	static void __fastcall MySetCharnameColor(CICharactor* pChar, LPVOID /* dummy edx */, DWORD dwColor);
	static LPVOID __fastcall MySetupCharnameTexture(CICharactor* pChar, LPVOID /* dummy edx */);
	static LPVOID __fastcall MySetupTitleTexture(CICharactor* pChar, LPVOID /* dummy edx */, DWORD a2, DWORD a3);
	
	static int __fastcall MyCIFHelperBubbleWindow_WriteText(CIFHelperBubbleWindow* self, void* /* dummy edx */, wstring05* str, int unk1, DWORD dwColor, int unk3, int unk4);

public:
	static bool Initialize();

	static void SetCharnameColor(std::string charname, DWORD color);
	static void SetTitleColor(std::string charname, DWORD color);
	static void SetTitleText(std::string charname, std::string text);
	static void ClearTitleInfo();
	static void ClearCharNameColorInfo();

	static void ApplyNpcPriceCommaPatch();

	static __TEXT_CUSTOMS_CHARNAME_COLOR_MAP& GetCharnameColors();

	static __TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP& GetTitleColors();
	static __TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP& GetTitleTexts();

	//Helpers.
	static char* FormatIntegerWithCommas(long long n);
};