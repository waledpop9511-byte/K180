#pragma once
#include "pch.h"

class CGObjPC;
class CMsgStreamBuffer;

class CAutoCharActionManager
{
private:
	typedef void(__thiscall* FN_CGOBJPC_HANDLE_MSG)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	static FN_CGOBJPC_HANDLE_MSG s_pfnCGObjPC_HandleItemUseReq;
public:
	static void Setup();

	static void UseRepairHammer(CGObjPC* pPC);
};