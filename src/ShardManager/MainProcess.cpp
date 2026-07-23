#include "pch.h"
#include "MainProcess.h"
#include "MsgStreamBuffer.h"
#include "ShardNetManager.h"
#include "DbMgr.h"
#include "MiscDBSet.h"
#include "NetCmdMgr.h"


CMainProcess::FN_SET_MSG_HANDLER CMainProcess::s_pfnSetMsgHandler;
CMainProcess::FN_HANDLE_MSG CMainProcess::s_pfnHandleMsg;
CMainProcess::FN_GET_INSTANCE CMainProcess::s_pfnGetInstance;

//TODO: Update get inst for shard.
#define SET_MSG_HANDLER_FUNC_OFFSET			0x006990C0
#define HANDLE_MSG_FUNC_OFFSET				0x006990D0
#define GET_INSTANCE_FUNC_OFFSET			0x00401D30



void hexdump(void* ptr, int buflen) {
	unsigned char* buf = (unsigned char*)ptr;
	int i, j;
	for (i = 0; i < buflen; i += 16) {
		printf("%06x: ", i);
		for (j = 0; j < 16; j++)
			if (i + j < buflen)
				printf("%02x ", buf[i + j]);
			else
				printf("   ");
		printf(" ");
		for (j = 0; j < 16; j++)
			if (i + j < buflen)
				printf("%c", isprint(buf[i + j]) ? buf[i + j] : '.');
		printf("\n");
	}
}


void CMainProcess::Initialize()
{
	s_pfnSetMsgHandler = reinterpret_cast<FN_SET_MSG_HANDLER>(SET_MSG_HANDLER_FUNC_OFFSET);
	s_pfnHandleMsg = reinterpret_cast<FN_HANDLE_MSG>(HANDLE_MSG_FUNC_OFFSET);
	s_pfnGetInstance = reinterpret_cast<FN_GET_INSTANCE>(GET_INSTANCE_FUNC_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnHandleMsg, CMainProcess::MyHandleMsg);
	DetourTransactionCommit();

}


void DumpMainProcMsg(CMsgStreamBuffer* pMsg)
{
	if (pMsg == NULL)
		return;

	LOG_WRITE(LOG_WARNING, "\nMsgID = 0x%04X", pMsg->GetID());

	__int16 oldReadPos = pMsg->GetReadPos();
	__int16 oldWritePos = pMsg->GetWritePos();

	__int16 bytesToRead = (oldWritePos - 6);

	pMsg->SetReadPos(6);

	char* buffer = new char[bytesToRead];

	pMsg->Read(buffer, bytesToRead);

	hexdump(buffer, bytesToRead);

	delete[] buffer;

	pMsg->SetReadPos(oldReadPos);

	LOG_WRITE(LOG_WARNING, "");
	LOG_WRITE(LOG_WARNING, "=============================================");
}


__int16 __fastcall CMainProcess::MySetMsgHandler(CMainProcess* self, void* /* dummy edx */, __int16 id, void* handler)
{
	LOG_WRITE(LOG_ERROR, "%s -> self = 0x%p, id = 0x%04X, handler = 0x%p\n",
		self, id, handler);

	return s_pfnSetMsgHandler(self, id, handler);
}


int __fastcall CMainProcess::MyHandleMsg(
	CMainProcess* self, void* /* dummy edx */, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg
)
{
	int res = 0;

	try
	{
		if (pMsg != NULL)
		{

			//if(pMsg->GetID() != 0x2007 && pMsg->GetID() != 0x600D)
			//LOG_WRITE(LOG_WARNING, "MsgID 0x%x\n", pMsg->GetID());

			if (pMsg->GetID() == 0x5016)
			{
				__int16 oldReadPos = pMsg->GetReadPos();
				__int16 oldWritePos = pMsg->GetWritePos();

				pMsg->SetReadPos(6);

				DumpMainProcMsg(pMsg);

				g_NetCmdMgr.HandleFilterCmdMsg(pMsg);

				pMsg->SetReadPos(pMsg->GetWritePos());

				return NULL;
			}

			if (pMsg->GetID() == 0x7808)
			{
				
				__int16 oldReadPos = pMsg->GetReadPos();
				__int16 oldWritePos = pMsg->GetWritePos();

				__int16 bytesToRead = (oldWritePos - 6);

				pMsg->SetReadPos(6);

				WORD wContainedOpcode = pMsg->Read<WORD>();

				if (wContainedOpcode == 0x300C)
				{

					WORD wOpID = pMsg->Read<WORD>();

					if (wOpID == 0xC05)
					{
						DWORD dwRefObjID = pMsg->Read<DWORD>();
						CDbMgr::GetMiscDbSet()->CallUniqueEnteredSP(dwRefObjID);
					}

					//Unique monster killed..
					if (wOpID == 0xC06)
					{
						DWORD dwRefObjID = pMsg->Read<DWORD>();
						std::string strKillerName = pMsg->ReadStringA();
						CDbMgr::GetMiscDbSet()->CallUniqueKilledSP(dwRefObjID, strKillerName.c_str());
					}
				}
				
				pMsg->SetReadPos(oldReadPos);
			}


			if (pMsg->GetID() == 0x8888)
			{
				//LOG_WRITE(LOG_WARNING, "0x8888 RECEIVED");

				BYTE btType = pMsg->Read<BYTE>();

				//Chat item link relay msg.
				if (btType == 0x07)
				{
					//LOG_WRITE(LOG_WARNING, "0x8888 - type 7");

#define FILTER_API_KEY "FILTER API SECRET KEY"

					int nDataLen = pMsg->GetWritePos() - pMsg->GetReadPos();
					BYTE* pDataBuf = new BYTE[nDataLen];
					pMsg->Read(pDataBuf, nDataLen);

					CMsgStreamBuffer* pGsReq = CShardNetManager::AllocMsgForGS();
					pGsReq->SetMsgID(0x5012);
					pGsReq->WriteStringA(FILTER_API_KEY);
					pGsReq->Write<int>(6); //CHAT_ITEMLINK_FROM_SHARD
					pGsReq->Write(pDataBuf, nDataLen);
					CShardNetManager::BroadcastMsgToGameServers(pGsReq);

					//LOG_WRITE(LOG_WARNING, "Broadcasted req to all gameservers..");
					delete[] pDataBuf;

					pMsg->SetReadPos(pMsg->GetWritePos());
					return NULL;
				}
			}
#ifdef __SHARDNET_DEMO__
			if (pMsg->GetID() == 0x7025)
			{
				//Read the original message.. then

				res = s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);

				//Only read this special data if you appended it to 0x7025, normal chat request
				//packets - we don't care about those.
				if (pMsg->GetReadPos() != pMsg->GetWritePos())
				{
					//... read type, src charname and target charname

					//Then send the teleport request to all gameservers, everything else is done 'behind the eyes'... from now on.
					CMsgStreamBuffer* pMsg = CShardNetManager::AllocMsgForGS();

					//Packet for broadcasting to all gameservers for teleport start..

					pMsg->SetMsgID(0x8888);
					//Request for teleport
					pMsg->Write<BYTE>(0x00);

					//Teleport Chernobyl to Squirrel pos.
					pMsg->WriteStringA("Chernobyl");
					pMsg->WriteStringA("Squirrel");

					CShardNetManager::BroadcastMsgToGameServers(pMsg);
				}
			}
			//Shard net demo, 0x8888 is coming from the gameserver (pos info if type 0)
			if (pMsg->GetID() == 0x8888)
			{
				BYTE btType = pMsg->Read<BYTE>();

				//Gameserver sending players pos info (For teleporting in this case).
				if (btType == 0x00)
				{
					//============================================================================================

					std::string strTeleportThisPlayerCharname = pMsg->ReadStringA();
					std::string strTargetPlayerCharname = pMsg->ReadStringA();
					DWORD dwWorldID = pMsg->Read<DWORD>();
					WORD wRegionID = pMsg->Read<WORD>();
					float fPosX = pMsg->Read<float>();
					float fPosY = pMsg->Read<float>();
					float fPosZ = pMsg->Read<float>();

					printf("[gsnet] - recv pos info for target %s, player which to teleport %s region id = %d, pos x %f y %f z %f\n",
						strTargetPlayerCharname.c_str(), strTeleportThisPlayerCharname.c_str(), wRegionID, fPosX, fPosY, fPosZ);

					//============================================================================================
					//Now we are ready for requesting actual teleporting..

					CMsgStreamBuffer* pTeleportReq = CShardNetManager::AllocMsgForGS();
					pTeleportReq->SetMsgID(0x8888);

					//Teleport req msg type.
					pTeleportReq->Write<BYTE>(0x01);
					pTeleportReq->WriteStringA(strTeleportThisPlayerCharname.c_str());
					pTeleportReq->Write<DWORD>(dwWorldID);
					pTeleportReq->Write<WORD>(wRegionID);
					pTeleportReq->Write<float>(fPosX);
					pTeleportReq->Write<float>(fPosY);
					pTeleportReq->Write<float>(fPosZ);
					
					CShardNetManager::BroadcastMsgToGameServers(pTeleportReq);

					//============================================================================================
				}
			}

#endif
		}
		res = s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);
	}
	catch (...)
	{
		LOG_WRITE(LOG_ERROR, "%s - Exception occoured !\n", __FUNCTION__);
		LOG_WRITE(LOG_ERROR, "!!! This could lead to shard mgr entering invalid state !!!\n");
		LOG_WRITE(LOG_ERROR, "!!! It is recommended to shut the server down until the issue is resolved !!!\n");

		if (pMsg != NULL)
		{
			LOG_WRITE(LOG_ERROR, "%s - Dumping last [non-massive] msg.\n", __FUNCTION__);

			LOG_WRITE(LOG_ERROR, "MsgID = 0x%04X\n", pMsg->GetID());


			__int16 oldReadPos = pMsg->GetReadPos();
			__int16 oldWritePos = pMsg->GetWritePos();

			__int16 bytesToRead = (oldWritePos - 6);

			pMsg->SetReadPos(6);

			char* buffer = new char[bytesToRead];

			pMsg->Read(buffer, bytesToRead);

			hexdump(buffer, bytesToRead);

			delete[] buffer;

			pMsg->SetReadPos(oldReadPos);

			LOG_WRITE(LOG_ERROR, "");
		}
	}

	return res;
}


CMainProcess* CMainProcess::GetInstance()
{
	return s_pfnGetInstance();
}

void CMainProcess::RegisterMsgHandler(__int16 id, FN_MSG_HANDLER handler)
{
	s_pfnSetMsgHandler(CMainProcess::GetInstance(), id, handler);
	LOG_WRITE(LOG_ERROR, "%s - msg handler registered 0x%x", __FUNCTION__, id);
}