#include "pch.h"
#include "NetCustoms.h"
#include "CrashStuff.h"

CNetCustoms::FN_RECV_MSG CNetCustoms::s_pfnRecvMsg = nullptr;
CNetCustoms::FN_SEND_MSG CNetCustoms::s_pfnSendMsg = nullptr;

#define RECV_MSG_FUNC_OFFSET	0x00BA8F70
#define SEND_MSG_FUNC_OFFSET	0x008418D0

void CNetCustoms::Initialize()
{
	s_pfnRecvMsg = reinterpret_cast<FN_RECV_MSG>(RECV_MSG_FUNC_OFFSET);
	s_pfnSendMsg = reinterpret_cast<FN_SEND_MSG>(SEND_MSG_FUNC_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnRecvMsg, CNetCustoms::HandleMsgInEx);
	DetourAttach(&(PVOID&)s_pfnSendMsg, CNetCustoms::HandleMsgOutEx);
	DetourTransactionCommit();
}

bool __fastcall CNetCustoms::HandleMsgInEx(void* pSender, void* /* dummy edx */, CMsgStreamBuffer* pMsg)
{
//#define ADHOC_ENABLE_TOPEX_DEBUG_MODE
	bool bPassThrough = false;

#ifndef ADHOC_ENABLE_TOPEX_DEBUG_MODE 
	try {
#endif
		CCrashStuff::WritePacketLog(pMsg);

		uint16_t msgID = pMsg->GetID();
		//printf("Receiving msg, ID = 0x%x\n", msgID);

		__MSG_HANDLER_T handler = CMsgHandlerMgr::GetInMsgHandler(msgID);
		E_MSG_HANDLER_RESULT handlerResult = handler(pSender, pMsg);


		switch (handlerResult)
		{
		case E_MSG_HANDLER_RESULT::PASS_THROUGH:
			pMsg->Seek(0);
			bPassThrough = true;
			break;
		case E_MSG_HANDLER_RESULT::BLOCK:
			pMsg->Seek(pMsg->GetLength());
			bPassThrough = false;
			break;
		}

		if (!bPassThrough)
			return false;

		return s_pfnRecvMsg(pSender, pMsg);

#ifndef ADHOC_ENABLE_TOPEX_DEBUG_MODE
	}
	catch (...)
	{
		std::cout << "Exception occoured on in msg handler" << std::endl;
		printf("MsgID = 0x%x\n", pMsg->GetID());

		//return s_pfnRecvMsg(pSender, pMsg);
		if (bPassThrough)
			return s_pfnRecvMsg(pSender, pMsg);
		return false;
	}
#endif
}

void* __cdecl CNetCustoms::HandleMsgOutEx(CMsgStreamBuffer* pMsg)
{
	try
	{
		uint16_t msgID = pMsg->GetID();

		//printf("Sending msg, ID = 0x%x\n", msgID);

		__MSG_HANDLER_T handler = CMsgHandlerMgr::GetOutMsgHandler(msgID);
		E_MSG_HANDLER_RESULT handlerResult = handler(NULL, pMsg);

		bool passThrough = false;

		switch (handlerResult)
		{
		case E_MSG_HANDLER_RESULT::PASS_THROUGH:
			pMsg->Seek(0);
			passThrough = true;
			break;
		case E_MSG_HANDLER_RESULT::BLOCK:
			pMsg->Seek(pMsg->GetLength());
			passThrough = false;
			break;
		}

		if (!passThrough)
			return nullptr;
		return s_pfnSendMsg(pMsg);
	}
	catch (...)
	{
		std::cout << "Exception occoured on msg out handler" << std::endl;
		//return s_pfnSendMsg(pMsg);
		return nullptr;
	}

}

void CNetCustoms::SendMsgToClient(CMsgStreamBuffer* pMsg)
{
	pMsg->Seek(0);
	class CDummyScene;
#define g_pCurrentScene (*((CDummyScene**)0x00EECEA4))
	s_pfnRecvMsg(g_pCurrentScene, pMsg);

	//printf("%s !!!!!!!\n", __FUNCTION__);
	//FreeMsg
	//reinterpret_cast<void(__thiscall*)(CMsgStreamBuffer*)>(0x005097A0)(pMsg);
}

void CNetCustoms::SendMsgToClient(void* pSender, CMsgStreamBuffer* pMsg)
{
	s_pfnRecvMsg(pSender, pMsg);
	//printf("%s !!!!!!!!!!!!!!!!!\n", __FUNCTION__);
	//FreeMsg
	//reinterpret_cast<void(__thiscall*)(CMsgStreamBuffer*)>(0x005097A0)(pMsg);
}