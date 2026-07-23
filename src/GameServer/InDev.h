#pragma once
#include "pch.h"
#include "IGObj.h"

class CGObjPC;
class CMsgStreamBuffer;

class CInDev
{
private:
	typedef CMsgStreamBuffer* (__thiscall* FN_CGOBJPC_ALLOC_MSG_FOR_PEER)(CGObjPC* pPC, WORD wMsgID);
	typedef BYTE(__thiscall* FN_CGOBJPC_GET_JOB_STATE)(CGObjPC* pPC);

	static FN_CGOBJPC_ALLOC_MSG_FOR_PEER s_pfnCGObjPC_AllocMsgForPeer;
	static FN_CGOBJPC_GET_JOB_STATE s_pfnCGObjPC_GetJobState;

	static CMsgStreamBuffer* __fastcall MyOnCGObjPC_AllocMsgForPeer(CGObjPC* pPC, void* /* dummy edx*/, WORD wMsgID);
	static BYTE __fastcall MyCGObjPC_GetJobState(CGObjPC* pPC, void* /* dummy edx*/);


public:
	static void Setup();
};