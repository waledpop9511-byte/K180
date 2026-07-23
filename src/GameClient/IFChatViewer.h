#pragma once
#include "pch.h"
#include "wstring05.h"

class CIFEdit;
class CIFTextBox;
class CIFStatic;

class CIFChatViewer
{
private:
	DWORD selfPtr;

	typedef void(__thiscall* FN_CHAT_BLOCK_SHOW)(CIFChatViewer* pSelf, int a2);
	static FN_CHAT_BLOCK_SHOW s_pfnChatBlockShow;

	static void __fastcall MyChatBlockShow(CIFChatViewer* pSelf, void* /* dummy edx */, int a2);
public:
	static void Initialize();

	CIFChatViewer* GetPtr() const;
	CIFTextBox* GetCurTextBox() const;
	CIFTextBox* GetAllChatTextBox() const;
	CIFTextBox* GetPartyChatTextBox() const;
	CIFTextBox* GetGuildChatTextBox() const;
	CIFTextBox* GetUnionChatTextBox() const;
	CIFTextBox* GetAcademyChatTextBox() const;
	CIFEdit* GetEdit();

	CIFStatic* GetBottomMsgStatic() const;
};