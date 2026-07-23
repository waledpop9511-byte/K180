#pragma once
#include "pch.h"
#include "MemoryUtility.h"

class CIFChatViewer;

class CIFChatWndCtrl
{
public:
	void* GetInstance() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x38, void*);
	}

	bool CheckIsChatLinkBox()
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x38, DWORD) == 0xD9E37C;
	}

	CIFChatViewer* GetChatViewer() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x68, CIFChatViewer*);
	}
};