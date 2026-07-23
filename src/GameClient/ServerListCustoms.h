#pragma once
#include "pch.h"
#include "n_string.h"

class CGFontTexture;
class CIFWnd;
class CIFStatic;

struct SServerNameSpoof;

#define __SERVER_NAME_SPOOF_VEC     std::vector<SServerNameSpoof>
#define __SERVER_NAME_SPOOF_VEC_IT  __SERVER_NAME_SPOOF_VEC::iterator


class CServerListCustoms
{
private:
	typedef void* (__cdecl* FN_GET_FARM_INFO)();
	typedef int(__thiscall* FN_CGFONTTEXTURE_SET_TEXT)(CGFontTexture* pSelf, w_string_last* pText);
	typedef int(__thiscall* FN_CIFWND_SET_TEXT)(CIFWnd* pSelf, const wchar_t* pwszText);
	typedef w_string_last* (__thiscall* FN_CGFONTTEXTURE_GETTEXT)(CGFontTexture* pSelf, w_string_last* str);
	typedef wchar_t* (__thiscall* FN_CIFWND_GETTEXT)(CIFWnd* pWnd);
	typedef int(__thiscall* FN_CIFSTATIC_SET_TEXT)(CIFStatic* pSelf, wchar_t* pwszText);

	static FN_GET_FARM_INFO s_pfnGetFarmInfo;
	static FN_CGFONTTEXTURE_SET_TEXT s_pfnCGFontTexture_SetText;
	static FN_CIFWND_SET_TEXT s_pfnCIFWnd_SetText;
	static FN_CGFONTTEXTURE_GETTEXT s_pfnCGFontTexture_GetText;
	static FN_CIFWND_GETTEXT s_pfnCIFWnd_GetText;
	static FN_CIFSTATIC_SET_TEXT s_pfnCIFStatic_SetText;


	static int __fastcall MyCIFStatic_SetText(CIFStatic* pSelf, void* /* dummy edx */, wchar_t* pwszText);
	static wchar_t* __fastcall MyCIFWnd_GetText(CIFWnd* pWnd, void* /* dummy edx */);
    static w_string_last* __fastcall MyCGFontTexture_GetText(CGFontTexture* pSelf, void* /* dummy edx */, w_string_last* str);
    static int __fastcall MyCGFontTexture_SetText(CGFontTexture* pSelf, void* /* dummy edx */, w_string_last* pText);
    static void* __cdecl MyGetFarmInfo();

	static __SERVER_NAME_SPOOF_VEC s_vecNameSpoof;

	static bool GetSpoofRecordByOldName(SServerNameSpoof& stResult, const std::wstring& strOrigName);
	static bool GetSpoofRecordByNewName(SServerNameSpoof& stResult, const std::wstring& strNewName);
	static void AddSpoofRecords();
public:
	static void Initialize();
};