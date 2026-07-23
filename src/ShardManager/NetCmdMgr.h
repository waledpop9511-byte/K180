#pragma once
#include "pch.h"
#include "NetCmdMgr.h"

class CMsgStreamBuffer;

class CNetCmdMgr
{
private:
	void HandleBroadcastMsgToAllGS(WORD wInnerMsgID, CMsgStreamBuffer* pMsg);
public:
	void HandleFilterCmdMsg(CMsgStreamBuffer* pMsg);
};

extern CNetCmdMgr g_NetCmdMgr;