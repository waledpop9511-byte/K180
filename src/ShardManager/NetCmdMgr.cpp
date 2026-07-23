#include "pch.h"
#include "NetCmdMgr.h"
#include "MsgStreamBuffer.h"
#include "ShardNetManager.h"

CNetCmdMgr g_NetCmdMgr;

void CNetCmdMgr::HandleFilterCmdMsg(CMsgStreamBuffer* pMsg)
{
	LOG_WRITE(LOG_WARNING, "[%s][%s] entered", __FILE__, __FUNCTION__);

	const WORD wInnerMsgID = pMsg->Read<WORD>();

	LOG_WRITE(LOG_WARNING, "Filter command %d", wInnerMsgID);
	switch (wInnerMsgID)
	{
	case E_SRV_ADDON_NET_CMD_REQ_TYPE::SM_BROADCAST_MSG_TO_ALL_GS:
		this->HandleBroadcastMsgToAllGS(wInnerMsgID, pMsg);
		break;
	default:
		LOG_WRITE(LOG_ERROR, "[%s][%s] Unknown filter net cmd opcode [%d]", __FILE__, __FUNCTION__, wInnerMsgID);
	}
}

void CNetCmdMgr::HandleBroadcastMsgToAllGS(WORD wInnerMsgID, CMsgStreamBuffer* pMsg)
{
	int nRemainRead = pMsg->GetWritePos() - pMsg->GetReadPos();
	BYTE* pBuffer = new BYTE[nRemainRead];
	pMsg->Read(pBuffer, nRemainRead);

	CMsgStreamBuffer* pGsMsg = CShardNetManager::AllocMsgForGS();
	pGsMsg->SetMsgID(0x5016);
	pGsMsg->Write<WORD>(wInnerMsgID);
	pGsMsg->Write(pBuffer, nRemainRead);
	CShardNetManager::BroadcastMsgToGameServers(pGsMsg);

	delete[] pBuffer;
}