#include "pch.h"
#include "MainProcess.h"
#include "MsgStreamBuffer.h"
#include "NetMgr.h"

#include "../SilkCommonLib/MemoryUtility.h"


CMainProcess::FN_HANDLE_MSG CMainProcess::s_pfnHandleMsg;
#define HANDLE_MSG_FUNC_OFFSET				0x00401AC0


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


class CNetEngine;
#define g_pNetEngineForSM (*(CNetEngine**)0x004E9A60)

void CMainProcess::Initialize()
{
	s_pfnHandleMsg = reinterpret_cast<FN_HANDLE_MSG>(HANDLE_MSG_FUNC_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnHandleMsg, CMainProcess::MyHandleMsg);
	DetourTransactionCommit();

}

int __fastcall CMainProcess::MyHandleMsg(
	CMainProcess* self, void* /* dummy edx */, CMsgStreamBuffer* pMsg, DWORD dwOverlappedJobID, LPVOID lpParam, CMassiveMsg* pMassiveMsg
)
{
	int res = 0;

	try
	{
		if (pMsg != NULL && pMsg->GetID() == 0x5015)
		{
			pMsg->SetReadPos(6);

			int nModuleID = pMsg->Read<int>();
			WORD wMsgID = pMsg->Read<WORD>();

			int dataLen = pMsg->GetWritePos() - 6 - 2 - 4; //6 + 2 (2 for contained opcode)

			BYTE* pData = new BYTE[dataLen];
			pMsg->Read(pData, dataLen);

			CMsgStreamBuffer* pNewMsg = reinterpret_cast<CMsgStreamBuffer * (__stdcall*)(CNetEngine*, int)>(0x46C110)(g_pNetEngineForSM, 0);

			pNewMsg->SetMsgID(0x5016); 
			pNewMsg->Write<WORD>(wMsgID); 
			pNewMsg->Write(pData, dataLen);

			delete[] pData;

			reinterpret_cast<void(__stdcall*)(CNetEngine*, int, CMsgStreamBuffer*)>(0x0046C080)(
				g_pNetEngineForSM,
				g_NetMgr.GetNetSessionIdByCordID(nModuleID), //ShardManager cord ID from cert
				pNewMsg);


			return NULL;
		}

		res = s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);
	}
	catch (...)
	{
		printf("%s - Exception occoured !\n", __FUNCTION__);
		printf("!!! This could lead to agent server entering invalid state !!!\n");
		printf("!!! It is recommended to shut the server down until the issue is resolved !!!\n");

		if (pMsg != NULL)
		{
			printf("Dumping last [non-massive] msg.\n", __FUNCTION__);

			printf("MsgID = 0x%04X\n", pMsg->GetID());


			__int16 oldReadPos = pMsg->GetReadPos();
			__int16 oldWritePos = pMsg->GetWritePos();

			__int16 bytesToRead = (oldWritePos - 6);

			pMsg->SetReadPos(6);

			char* buffer = new char[bytesToRead];

			pMsg->Read(buffer, bytesToRead);

			hexdump(buffer, bytesToRead);

			delete[] buffer;

			pMsg->SetReadPos(oldReadPos);

			std::cout << std::endl;
		}
	}

	return res;
	//return s_pfnHandleMsg(self, pMsg, dwOverlappedJobID, lpParam, pMassiveMsg);
}
