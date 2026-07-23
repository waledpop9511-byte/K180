#include "pch.h"
#include "GInterface.h"
#include "MemoryUtility.h"
#include "IFStatic.h"
#include "IRMManager.h"
#include "IFChatViewer.h"
#include "IFStatic.h"
#include "ICPlayer.h"

CGInterface::FN_SHOW_TOP_MSG CGInterface::s_pfnShowTopMsgWarning;
CGInterface::FN_SHOW_TOP_MSG CGInterface::s_pfnShowTopMsgNotice;
CGInterface::FN_SHOW_TOP_MSG CGInterface::s_pfnShowTopMsgQuest;

//Defs for CGInterface
CGInterface::FN_GET_MAIN_POPUP CGInterface::s_pfnGetMainPopup;

CGInterface::FN_CGINTERFACE_CHAT_WRITE_W CGInterface::s_pfnWriteChatW;
CGInterface::FN_CGINTERFACE_CONSUME_CHAT CGInterface::s_pfnConsumeChat;

#define FN_SHOW_TOP_MSG_WARNING_OFFSET		0x0077B580
#define FN_SHOW_TOP_MSG_NOTICE_OFFSET		0x00777BF0
#define FN_SHOW_TOP_MSG_QUEST_OFFSET		0x0077B5B0
#define FN_WRITE_CHAT_OFFSET				0x00777C30
#define FN_CONSUME_CHAT_FN_OFFSET			0x00787DB0

void CGInterface::Initialize()
{
	s_pfnShowTopMsgWarning = reinterpret_cast<FN_SHOW_TOP_MSG>(FN_SHOW_TOP_MSG_WARNING_OFFSET);
	s_pfnShowTopMsgNotice = reinterpret_cast<FN_SHOW_TOP_MSG>(FN_SHOW_TOP_MSG_NOTICE_OFFSET);
	s_pfnShowTopMsgQuest = reinterpret_cast<FN_SHOW_TOP_MSG>(FN_SHOW_TOP_MSG_QUEST_OFFSET);
	s_pfnGetMainPopup = reinterpret_cast<FN_GET_MAIN_POPUP>(GET_MAIN_POPUP_FN_OFFSET);
	s_pfnWriteChatW = reinterpret_cast<FN_CGINTERFACE_CHAT_WRITE_W>(FN_WRITE_CHAT_OFFSET);
	s_pfnConsumeChat = reinterpret_cast<FN_CGINTERFACE_CONSUME_CHAT>(FN_CONSUME_CHAT_FN_OFFSET);
}

CIRMManager* CGInterface::GetIRMManager()
{
	CIRMManager* pMgr = (CIRMManager*)MEMUTIL_ADD_PTR(this, 0x36C);
	return pMgr;
}

void CGInterface::ShowTopMsg_Warning(const wstring05& msg)
{
	s_pfnShowTopMsgWarning(this, msg);
}

void CGInterface::ShowTopMsg_Notice(const wstring05& msg)
{
	s_pfnShowTopMsgNotice(this, msg);
}

void CGInterface::ShowTopMsg_Quest(const wstring05& msg)
{
	s_pfnShowTopMsgQuest(this, msg);
}

void CGInterface::WriteChatW(uint32_t nChatType, const wchar_t* pwszMsg, DWORD dwColor, uint32_t nFontStyle)
{
	s_pfnWriteChatW(this, nChatType, pwszMsg, dwColor, nFontStyle);
}

void CGInterface::WriteStallChatW(int nUnk1, const wchar_t* pwszMsg, DWORD dwColor)
{
	reinterpret_cast<void(__thiscall*)(CGInterface*, int, const wchar_t*, DWORD)>(0x00778A10)(
		g_pCGInterface, 1, pwszMsg, dwColor
		);
}

void CGInterface::MarkChatMsgAsConsumed(int nChatType, BYTE btChatIndex)
{
	void* pMem = malloc(128);

	s_pfnConsumeChat(g_pCGInterface, pMem, nChatType, btChatIndex);

	free(pMem);
}

CIFMainPopup* CGInterface::GetMainPopup() const
{
	return s_pfnGetMainPopup(const_cast<CGInterface*>(this));
}

void CGInterface::WriteBottomMsg(const wchar_t* pwszMsg)
{
	if (g_pCGInterface == NULL || g_pCICPlayer == NULL)
		return;

	try
	{
		//printf("bottom msg enter\n");
		CIRMManager* pIRM = this->GetIRMManager();
		CIFChatViewer* pViewer = pIRM->GetResObj<CIFChatViewer>(1, 1);
		CIFStatic* pStatic = pViewer->GetBottomMsgStatic();

		//printf("Will now write msg, pIRM = 0x%x, pViewer = 0x%x, pStatic = 0x%x\n",
		//	pIRM, pViewer, pStatic);

		pStatic->SetVisible(TRUE);
		pStatic->SetText(pwszMsg);
	}
	catch (...)
	{
		printf("Exception in %s\n", __FUNCTION__);
	}
}

void CGInterface::SetBottomMsgVisible(BOOL bVisible)
{
	CIRMManager* pIRM = this->GetIRMManager();
	CIFChatViewer* pViewer = pIRM->GetResObj<CIFChatViewer>(1, 1);
	CIFStatic* pStatic = pViewer->GetBottomMsgStatic();

	pStatic->SetVisible(bVisible);
}

CIFHelperBubbleWindow* CGInterface::GetHelperWindow() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x730, CIFHelperBubbleWindow*);
}

void CGInterface::ShowTopNoticeMsgWithDuration(const wchar_t* pwszMsg, int nDurationSec)
{
#define ADHOC_PATCH_DISPLAY_DURATION_MS_OFFSET		(0x007B3EC1 + 6)

	//Put custom msg display duration for this one.
	MEMUTIL_WRITE_VALUE(int, ADHOC_PATCH_DISPLAY_DURATION_MS_OFFSET, nDurationSec * 1000);

	wstring05 tmp(pwszMsg);
	s_pfnShowTopMsgNotice(this, tmp);

	//Set back to original 7s
	MEMUTIL_WRITE_VALUE(int, ADHOC_PATCH_DISPLAY_DURATION_MS_OFFSET, 7 * 1000);
}