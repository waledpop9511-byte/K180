#pragma once
#include "pch.h"
#include "MsgHandlerMgr.h"
#include "MsgStreamBuffer.h"


enum class E_DYNAMIC_RANKING_TYPE : int
{
	GEAR = 0,
	UNIQUES = 1,
	GUILD = 2,
	ALCHEMY = 3,
	JOB_TRADER = 4,
	JOB_THIEF = 5,
	HONOR = 6,

	MAX
};

enum class E_TOP_MSG_TYPE : uint8_t
{
	GAME_MASTER								= 0,
	WARNING									= 1,
	QUEST									= 2
};

class CNetCustoms
{
private:
	using FN_RECV_MSG = bool(__thiscall*)(void* pSender, CMsgStreamBuffer* pMsg);
	using FN_SEND_MSG = void*(__cdecl*)(const CMsgStreamBuffer* pMsg);
	static FN_RECV_MSG s_pfnRecvMsg;
	static FN_SEND_MSG s_pfnSendMsg;

	static bool __fastcall HandleMsgInEx(void* pSender, void* /* dummy edx */, CMsgStreamBuffer* pMsg);
	static void* __cdecl HandleMsgOutEx(CMsgStreamBuffer* pMsg);

public:
	static void Initialize();
	static void SendMsgToClient(CMsgStreamBuffer* pMsg);
	static void SendMsgToClient(void* pSender, CMsgStreamBuffer* pMsg);
};