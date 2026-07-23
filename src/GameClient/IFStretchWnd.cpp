#include "pch.h"
#include "IFStretchWnd.h"


void CIFStretchWnd::SetEdgeTextures(const std::string& strLeft, const std::string& strTop, const std::string& strRight, const std::string& strBottom)
{
	reinterpret_cast<void(__thiscall*)(CIFStretchWnd*, const std::string&, const std::string&, const std::string&, const std::string&)>(
		0x00819690)(this, strLeft, strTop, strRight, strBottom);
}

void CIFStretchWnd::SetCornerTextures(const std::string& strTexturePath)
{
	reinterpret_cast<void(__thiscall*)(CIFStretchWnd*, const std::string&)>(0x008199E0)(
		this, strTexturePath);
}