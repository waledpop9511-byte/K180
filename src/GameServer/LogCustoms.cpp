#include "pch.h"
#include "LogCustoms.h"
#include "MsgStreamBuffer.h"
#include <fstream>

#define FN_SERVERAPP_ON_LOG_MSG_OFFSET		0x00935BD0
#define LOG_WRITE_TO_FILE_FLUSH_INTERVAL_MS	100

CLogCustoms::FN_SERVERAPP_ON_LOG_MSG CLogCustoms::s_pfnServerApp_OnLogMsg;
std::queue<SLogRecord> CLogCustoms::s_qLogMsgs;
CAutoCriticalSection* CLogCustoms::s_pACS;
HANDLE CLogCustoms::s_hLogWriterThread;

void CLogCustoms::Setup()
{
	s_pfnServerApp_OnLogMsg = reinterpret_cast<FN_SERVERAPP_ON_LOG_MSG>(FN_SERVERAPP_ON_LOG_MSG_OFFSET);
	s_pACS = new CAutoCriticalSection();

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnServerApp_OnLogMsg, CLogCustoms::MyServerApp_OnLogMsg);
	DetourTransactionCommit();

	s_hLogWriterThread = CreateThread(NULL, 0, CLogCustoms::CallLogWriterThread, NULL, 0, NULL);
}

void* __fastcall CLogCustoms::MyServerApp_OnLogMsg(void* pSelf, void* /* dummy edx*/, CMsgStreamBuffer* pMsg)
{
	if (pMsg->GetID() == 0x200A)
	{
		int nOldReadPos = pMsg->GetReadPos();
		int nOldWritePos = pMsg->GetWritePos();

		pMsg->SetReadPos(6);

		int nType = pMsg->Read<int>();
		std::string msg = pMsg->ReadStringA();

		s_pACS->Enter();

		SLogRecord record;
		GetSystemTime(&record.time);
		record.type = nType;
		record.msg = std::string(msg);

		s_qLogMsgs.push(record);

		s_pACS->Leave();

		pMsg->SetReadPos(nOldReadPos);
		pMsg->SetWritePos(nOldWritePos);
	}
	return s_pfnServerApp_OnLogMsg(pSelf, pMsg);
}

DWORD WINAPI CLogCustoms::LogWriterWorker(LPVOID lpParam)
{
	std::ofstream of;

	//Time log file created
	SYSTEMTIME sysTime = { 0 };
	GetSystemTime(&sysTime);

	char szFileNameBuf[256] = { 0 };
	sprintf(szFileNameBuf, ".\\phoenix_%02d-%02d-%02d_%02d-%02d-%02d_log.txt",
		sysTime.wYear, sysTime.wMonth, sysTime.wDay,
		sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

	LOG_WRITE(LOG_WARNING, "[%s] - Using filename [%s] for log output", __FUNCTION__, szFileNameBuf);

	of.open(szFileNameBuf, std::ios::out | std::ios::app);

	char szLineBuf[8192] = { 0 };

	while (true)
	{
		s_pACS->Enter();

		while (s_qLogMsgs.size() > 0)
		{
			SLogRecord record = s_qLogMsgs.front();

			//Time log written
			char szTimeBuf[256] = { 0 };
			sprintf(szTimeBuf, "%02d_%02d_%02d-%02d:%02d:%02d",
				record.time.wDay, record.time.wMonth, record.time.wYear,
				record.time.wHour, record.time.wMinute, record.time.wSecond);

			sprintf(szLineBuf, "[%s] - %s\n", szTimeBuf, record.msg.c_str());

			//SR_GameServer is initialized successfully
			if (strcmp(record.msg.c_str(), "SR_GameServer is initialized successfully") == 0)
			{
				LOG_WRITE(LOG_NORMAL, "Gameserver is now fully loaded");
			}
			//printf("%s - %s\n", __FUNCTION__, szLineBuf);

			of.write(szLineBuf, strlen(szLineBuf));

			s_qLogMsgs.pop();
		}

		s_pACS->Leave();
	
		of.flush();

		Sleep(LOG_WRITE_TO_FILE_FLUSH_INTERVAL_MS);
	}

	of.close();

	return 0;
}

DWORD WINAPI CLogCustoms::CallLogWriterThread(LPVOID lpParam)
{
	return CLogCustoms::LogWriterWorker(lpParam);
}