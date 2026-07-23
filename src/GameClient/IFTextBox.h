#pragma once
#include "pch.h"
#include "MemoryUtility.h"
#include "o_wstring.h"
class CIFChatViewer;

class CIFTextBox
{
public:
	CIFChatViewer* GetChatViewer() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x30, CIFChatViewer*);
	}


	int GetChatType() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, int);
	}

	int GetLastIndex() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x03C0, int);
		//return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x3DC, int);
	}

	int GetHoveredIndex() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x378, int);
	}

	void SetLastIndex(int nIndex)
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x03C0, int, nIndex);
	}

	std::wstring GetText() const
	{
		class CGFontTexture;
		o_wstring buf(L"");

		CGFontTexture* pTexture = (CGFontTexture*)MEMUTIL_ADD_PTR(this, 0x90);
		o_wstring* tmp = reinterpret_cast<o_wstring * (__thiscall*)(const CGFontTexture*, o_wstring* )>(0x008B3C10)(
			pTexture, &buf
			);

		return std::wstring(tmp->c_str());
	}
};
