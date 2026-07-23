#pragma once
#include "pch.h"

class IGObj;
class CMsgStreamBuffer;

struct SPosInfo;

class CMobMgr
{
private:
	//see sub 0x005293A0
	typedef BOOL(__thiscall* FN_CGOBJPC_CAN_ATTACK)(IGObj* pAttacker, IGObj* pVictim, int a3, WORD& pwResultCode);
	static FN_CGOBJPC_CAN_ATTACK s_pfnCanAttack;

	static BOOL __fastcall MyCanAttack(IGObj* pAttacker, void* /* dummy edx */, IGObj* pVictim, int a3, WORD& wResultCode);
public:
	void Initialize();
	void InvokeHandleMsg(IGObj* pObject, CMsgStreamBuffer* pMsg);
};

extern CMobMgr g_MobMgr;