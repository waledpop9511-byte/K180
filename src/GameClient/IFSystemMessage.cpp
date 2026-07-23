#include "pch.h"
#include "IFSystemMessage.h"

CIFSystemMessage::FN_WRITE_MESSAGE CIFSystemMessage::s_pfnWriteMessage;

#define FN_WRITE_MESSAGE_OFFSET		0x007B89E0

void CIFSystemMessage::Initialize()
{
	s_pfnWriteMessage = reinterpret_cast<FN_WRITE_MESSAGE>(FN_WRITE_MESSAGE_OFFSET);
}

//From 0 to 3 inclusive, 1 is default?
void CIFSystemMessage::WriteMessage(D3DCOLOR color, const wchar_t* lpwszMsg, int nFontSize)
{
	s_pfnWriteMessage(this, 255, color, lpwszMsg, 0, nFontSize);
}