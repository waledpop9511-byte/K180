#pragma once
#include "pch.h"
#include "../SilkCommonLib/MemoryUtility.h"

class CAgentMainProcess;

#pragma pack(push, 1)
struct SNetSessionInfo
{
	WORD GetNodeID1() { return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x04, WORD); }
	WORD GetNodeID2() { return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x06, WORD); }
	int GetNetSessionID() { return MEMUTIL_READ_BY_PTR_OFFSET(this, 0xD, int); }
};
#pragma pack(pop)

class CNetMgr
{
public:
	void Initialize();

	int GetNetSessionIdByCordID(int nCordID);

};

extern CNetMgr g_NetMgr;