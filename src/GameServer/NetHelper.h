#pragma once
#include "pch.h"

class CGObjPC;
class CMsgStreamBuffer;
class CNetEngine;
class CTrainingCamp;
class CParty;
class CGuild;

#define NET_ENGINE_REF_OFFSET							0x00C8258C
#define g_pNetEngine (*(CNetEngine**)NET_ENGINE_REF_OFFSET)

#define g_CStreamBufferUnk 0xCD7DFC

#define NEWMSG(msgid, encrypted) \
	CNetHelper::AllocMsg(msgid, encrypted)

#define FREEMSG(msg) \
	CNetHelper::FreeMsg(msg);

#define SEND_MSG_TO_PC(pc, msg) \
	CNetHelper::SendMsgToPC(pc, msg)

class CNetHelper
{
private:
	typedef CMsgStreamBuffer* (__stdcall* FN_ALLOC_MSG)(CNetEngine*, int);
	typedef CMsgStreamBuffer* (__cdecl* FN_ALLOC_MSG_FOR_BROADCAST)(WORD wMsgID);
	typedef int(__thiscall* FN_EXEC_HANDLER_FOR_CGOBJPC)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	typedef void(__stdcall* FN_FREE_MSG)(CNetEngine*, CMsgStreamBuffer* pMsg);
	typedef CMsgStreamBuffer* (__thiscall* FN_CGOBJPC_ALLOCMSGFORPEER)(CGObjPC* pPC, WORD wMsgID);
	typedef CMsgStreamBuffer* (__thiscall* FN_ALLOC_MSG_FOR_SM)(CNetEngine* pNet, int);


	static FN_ALLOC_MSG s_pfnAllocMsg;
	static FN_ALLOC_MSG_FOR_BROADCAST s_pfnAllocMsgForBroadcast;
	static FN_EXEC_HANDLER_FOR_CGOBJPC s_pfnExecHandlerForCGObjPC;
	static FN_FREE_MSG s_pfnFreeMsg;
	static FN_CGOBJPC_ALLOCMSGFORPEER s_pfnCGObjPC_AllocMsgForPeer;

	static CMsgStreamBuffer* __fastcall MyCGObjPC_AllocMsgForPeer(CGObjPC* pPC, void* /* dummy edx */, WORD wMsgID);

public:
	static void Initialize();
	static void SendMsgToPC(CGObjPC* pPC, CMsgStreamBuffer* pMsg);

	static CMsgStreamBuffer* AllocMsg(WORD wMsgID, bool bEncrypted);
	static CMsgStreamBuffer* AllocMsgForBroadcast(WORD wMsgID);

	static void FreeMsg(CMsgStreamBuffer* pMsg);

	static void SendMsgToSM(CMsgStreamBuffer* pMsg);

	static void SendMsgToPartyMembers(CParty* pParty, CMsgStreamBuffer* pMsg, int nSenderGID);
	//Not sure if it's GameID or CharID here (we only need '0')
	static void SendMsgToGuildMembers(CGuild* pGuild, CMsgStreamBuffer* pMsg, int nSenderID);
	static void SendMsgToTrainingCampMembers(CTrainingCamp* pCamp, CMsgStreamBuffer* pMsg, int nSenderID);

	static void BindStreamBufferWithMsg(CMsgStreamBuffer* pMsg);
	static void FlushStreamBufferMsg(CMsgStreamBuffer* pMsg);

	static CMsgStreamBuffer* CopyMsg(CMsgStreamBuffer* pSrcMsg);
	static CMsgStreamBuffer* CopyMsg(CMsgStreamBuffer* pSrcMsg, CGObjPC* pPC);
};