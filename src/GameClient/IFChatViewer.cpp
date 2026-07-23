#include "pch.h"
#include "IFChatViewer.h"
#include "MemoryUtility.h"
#include "LibThreadWorker.h"
#include "RemodelUtility.h"

CIFChatViewer::FN_CHAT_BLOCK_SHOW CIFChatViewer::s_pfnChatBlockShow;

//Func5
#define FN_CIFCHATVIEWER_SHOW_CHAT_BLOCK_OFFSET		0x007A9F70 

void CIFChatViewer::Initialize()
{
	s_pfnChatBlockShow = reinterpret_cast<FN_CHAT_BLOCK_SHOW>(
		FN_CIFCHATVIEWER_SHOW_CHAT_BLOCK_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnChatBlockShow, CIFChatViewer::MyChatBlockShow);
	DetourTransactionCommit();
}

void __fastcall CIFChatViewer::MyChatBlockShow(CIFChatViewer* pSelf, void* /* dummy edx */, int a2)
{
	//Timer callback (always?)
	//DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	//printf("%s ret 0x%x\n", __FUNCTION__, dwRetAddr);

	//Do not show 'chat blocked' msg while bottom msg is showing.
	if (CLibThreadWorker::IsCustomBottomMsgShowing())
	{
		a2 = 0x52;
		MEMUTIL_WRITE_BY_PTR_OFFSET(pSelf, 0x3F4, int, -1);
		s_pfnChatBlockShow(pSelf, a2);

		return;
	}

	s_pfnChatBlockShow(pSelf, a2);
}

CIFChatViewer* CIFChatViewer::GetPtr() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x00, CIFChatViewer*);
}

CIFTextBox* CIFChatViewer::GetCurTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 0, CIFTextBox*);
}

CIFTextBox* CIFChatViewer::GetAllChatTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 4, CIFTextBox*);
}

CIFTextBox* CIFChatViewer::GetPartyChatTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 8, CIFTextBox*);
}

CIFTextBox* CIFChatViewer::GetGuildChatTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 12, CIFTextBox*);
}

CIFTextBox* CIFChatViewer::GetUnionChatTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 16, CIFTextBox*);
}

CIFTextBox* CIFChatViewer::GetAcademyChatTextBox() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x44C + 20, CIFTextBox*);
}

CIFEdit* CIFChatViewer::GetEdit()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x4A0, CIFEdit*);
}

CIFStatic* CIFChatViewer::GetBottomMsgStatic() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x468, CIFStatic*);
}
