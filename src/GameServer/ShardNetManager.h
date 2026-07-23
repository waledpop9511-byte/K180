#pragma once
#include "pch.h"

class CMsgStreamBuffer;
class CNetEngine;

//return reinterpret_cast<CMsgStreamBuffer* (__cdecl*)(WORD)>(MSG_ALLOC_NEW_FOR_SM_FN_OFFSET)(wMsgID);
class CShardNetManager
{
private:
	typedef void* (__thiscall* FN_SHARD_MSG_HANDLER)(void* pProcess, CMsgStreamBuffer* pMsg, int a3, int a4, int a5);
	static FN_SHARD_MSG_HANDLER s_pfnHandleUserLogout;
	static void* __fastcall MyHandleUserLogout(void* pProcess, void* /* dummy edx */, CMsgStreamBuffer* pMsg, int a3, int a4, int a5);

public:
	static void Setup();
};