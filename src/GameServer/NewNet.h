#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;
class CMsgStreamBuffer;

class CNewNet
{
	typedef int(__thiscall* FN_EXEC_HANDLER_FOR_CGOBJPC_MSG)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	typedef void(__stdcall* FN_DISPATCH_MSG)(void* pUnk);

	static FN_EXEC_HANDLER_FOR_CGOBJPC_MSG s_pfnExecHandlerForCGObjPC_Msg;
	static FN_DISPATCH_MSG s_pfnDispatchMsg;

	static int __fastcall MyExecHandlerForCGObjPC_Msg(CGObjPC* pPC, void* /* dummy edx*/, CMsgStreamBuffer* pMsg);
	static void __stdcall MyDispatchMsg(IGObj* pObject);

	//true = allow, false = block


public:
	static void Setup();
	static void ExecHandlerForPC(CGObjPC* pPC, CMsgStreamBuffer* pMsg);

	static bool OnForgotternWorldPartyAction(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	static bool SendRecallGuildMemberList(CGObjPC* pCaller);
	static bool SendRecallGuildMemberConfirmReq(CGObjPC* pCaller, const std::string& strTargetName);
	static bool HandleRecallGuildMemberConfirm(CGObjPC* pRecalledPlayer);
};