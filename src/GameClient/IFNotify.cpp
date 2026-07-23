#include "pch.h"
#include "IFNotify.h"

CIFNotify::FN_SHOW_MESSAGE CIFNotify::s_pfnShowMessage;
CIFNotify::FN_SET_COLOR CIFNotify::s_pfnSetColor;

#define FN_SHOW_MESSAGE_OFFSET			0x007B3EB0
#define FN_SET_COLOR_OFFSET				0x007B3D10

void CIFNotify::Setup()
{
	s_pfnShowMessage = reinterpret_cast<FN_SHOW_MESSAGE>(FN_SHOW_MESSAGE_OFFSET);
	s_pfnSetColor = reinterpret_cast<FN_SET_COLOR>(FN_SET_COLOR_OFFSET);
}

void CIFNotify::ShowMessage(std::wstring wstr)
{
	auto tmp = new wstring05(wstr.c_str());
	s_pfnShowMessage(this, tmp);
}

void CIFNotify::SetColor(BYTE btColorRed, BYTE btColorGreen, BYTE btColorBlue)
{
	s_pfnSetColor(this, btColorRed, btColorGreen, btColorBlue);
}

