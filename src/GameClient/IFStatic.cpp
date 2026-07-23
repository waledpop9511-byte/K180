#include "pch.h"
#include "IFStatic.h"

#define FN_SET_TEXT_OFFSET		0x0064D810
#define FN_SET_VISIBLE_OFFSET	0x00652B70

void CIFStatic::SetText(const wchar_t*  pwszText)
{
	reinterpret_cast<void(__thiscall*)(CIFStatic*, const wchar_t*)>(FN_SET_TEXT_OFFSET)(this, pwszText);
}

void CIFStatic::SetVisible(BOOL visible)
{
	reinterpret_cast<void(__thiscall*)(CIFStatic*, BOOL)>(FN_SET_VISIBLE_OFFSET)(this, visible);
}