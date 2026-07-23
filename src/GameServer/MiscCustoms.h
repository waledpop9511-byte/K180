#pragma once
#include "pch.h"

class CMsgStreamBuffer;
class CGObjPC;
class IGObj;

class CMiscCustoms
{
private:
	typedef CMsgStreamBuffer* (__thiscall* FN_CGOBJPC_ALLOC_MSG_FOR_PEER)(CGObjPC* pPC, WORD wMsgID);
	typedef DWORD(__thiscall* FN_SEND_MSG_TO_PEER)(CGObjPC*, CMsgStreamBuffer* pMsg);

	static FN_CGOBJPC_ALLOC_MSG_FOR_PEER s_pfnCGObjPC_AllocMsgForPeer;
	static FN_SEND_MSG_TO_PEER s_pfnCGObjPC_SendMsgToPeer;

	static CMsgStreamBuffer* __fastcall MyCGObjPC_AllocMsgForPeer(CGObjPC* pPC, void* /* dummy edx */, WORD wMsgID);
	//static DWORD __fastcall MyCGObjPC_SendMsgToPeer(CGObjPC* pPC, void* /* dummy edx */, CMsgStreamBuffer* pMsg);

public:
	static CGObjPC* spLastMobKiller;
	static void Setup();
};