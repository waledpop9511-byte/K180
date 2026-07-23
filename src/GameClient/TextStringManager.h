#pragma once
#include "pch.h"
#include "n_string.h"
#include "o_wstring.h"
//TODO: Move impl to .cpp
class CTextStringManager
{
public:
	//GetStringByName
	w_string_last GetString(const w_string_last& identifier)
	{
		return reinterpret_cast<const w_string_last & (__thiscall*)(CTextStringManager*, const w_string_last&)>(0x008c9bb0)(this, identifier);
	}


	o_wstring* GetStringByCodeName(const wchar_t* pwszCodeName)
	{
		return reinterpret_cast<o_wstring * (__thiscall*)(CTextStringManager*, const wchar_t*)>(0x008C9C30)(this, pwszCodeName);
	}

	o_wstring GetStringByName(const o_wstring nameStr)
	{
		return reinterpret_cast<const o_wstring & (__thiscall*)(CTextStringManager*, const o_wstring&)>(0x008c9bb0)(this, nameStr);
	}

};

extern CTextStringManager* g_pTextStrMgr;