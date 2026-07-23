#pragma once
#include "pch.h"
#include "wstring05.h"

class CIRMManager;
class CIFMainPopup;
class CIFHelperBubbleWindow;


#define g_pCGInterface (*(CGInterface**)0x0110F80C)

class CGInterface
{
private:
#define GET_MAIN_POPUP_FN_OFFSET	0x00798D00

	typedef CIFMainPopup* (__thiscall* FN_GET_MAIN_POPUP)(CGInterface*);

	typedef void(__thiscall* FN_CGINTERFACE_CHAT_WRITE_W)(
		CGInterface*, uint32_t nChatType, const wchar_t* pwszMsg, DWORD dwColor, uint32_t nFontStyle
		);

	typedef void(__thiscall* FN_CGINTERFACE_CONSUME_CHAT)(CGInterface*, void* pMem, int nChatType, BYTE btChatIndex);

	using FN_SHOW_TOP_MSG = void(__thiscall*)(CGInterface*, const wstring05& msg);

	static FN_SHOW_TOP_MSG s_pfnShowTopMsgWarning;
	static FN_SHOW_TOP_MSG s_pfnShowTopMsgNotice;
	static FN_SHOW_TOP_MSG s_pfnShowTopMsgQuest;
	static FN_GET_MAIN_POPUP s_pfnGetMainPopup;
	static FN_CGINTERFACE_CHAT_WRITE_W s_pfnWriteChatW;
	static FN_CGINTERFACE_CONSUME_CHAT s_pfnConsumeChat;
public:
	static void Initialize();

	CIRMManager* GetIRMManager();

	void ShowTopMsg_Warning(const wstring05& msg);
	void ShowTopMsg_Notice(const wstring05& msg);
	void ShowTopMsg_Quest(const wstring05& msg);
	void WriteChatW(uint32_t nChatType, const wchar_t* pwszMsg, DWORD dwColor, uint32_t nFontStyle);
	void WriteStallChatW(int nUnk1, const wchar_t* pwszMsg, DWORD dwColor);

	void MarkChatMsgAsConsumed(int nChatType, BYTE btChatIndex);
	CIFMainPopup* GetMainPopup() const;
	void WriteBottomMsg(const wchar_t* pwszMsg);
	void SetBottomMsgVisible(BOOL bVisible);
	CIFHelperBubbleWindow* GetHelperWindow() const;
	void ShowTopNoticeMsgWithDuration(const wchar_t* pwszMsg, int nDurationSec);
};



