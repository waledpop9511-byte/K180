#include "pch.h"
#include "CrashStuff.h"
#include "MsgStreamBuffer.h"
#include <time.h>
#include "ICPlayer.h"
#include <ostream>
#include <iomanip>


typedef int(__thiscall* FN_SUB_0x009CE950)(void* pSelf);
CCrashStuff::FN_FTP_THREAD_WORKER CCrashStuff::s_pfnFtpThreadWorker;
CCrashStuff::FN_CUSTOM_EXCEPTION_HANDLER CCrashStuff::s_pfnCustomExceptionHandler;
CCrashStuff::FN_0x9C1840 CCrashStuff::s_pfn0x9C1840;
CCrashStuff::FN_SWPRINTF_S CCrashStuff::s_pfnSWPRINTF_S;

#define FN_CUSTOM_EXCEPTION_HANDLER_OFFSET	0x00832110
#define FN_0x9C1840_OFFSET					0x9C1840

int  CCrashStuff::MyFN_0x9C1840(void* pSelf, void* /* dummy edx */, int nID)
{
	int res = nID;

	try
	{
		res = s_pfn0x9C1840(pSelf, nID);
	}
	catch (...)
	{
		printf("%s - exception, id = %d\n", __FUNCTION__, nID);
	}

	return res;
}

#if 1 == 0
FN_SUB_0x009CE950 pfnSub_0x009CE950;

int __fastcall MySub_0x009CE950(void* pSelf, void* /* dummy edx */)
{
	int nResult = 0;

	try
	{
		nResult = pfnSub_0x009CE950(pSelf);
	}
	catch (...)
	{
		printf("%s - exception (obj = 0x%x)\n", __FUNCTION__, pSelf);
	}
	return nResult;
}

#endif


typedef int(__thiscall* FN_UNK_0x93F2F0)(void* pSelf, int a2);
FN_UNK_0x93F2F0 pfnUnk0x93F2F0 = reinterpret_cast<FN_UNK_0x93F2F0>(0x0093F2F0);
typedef char(__fastcall* FN_MySkillDeco)(float* a2, int a3, int a4);
FN_MySkillDeco pfnMySkillDeco = reinterpret_cast<FN_MySkillDeco>(0x00A513A0);

int __fastcall MyUnk0x93F2F0(void* pSelf, void* /* dummy edx */, int a2)
{
	int res = 0;

	try
	{
		res = pfnUnk0x93F2F0(pSelf, a2);
	}
	catch (...)
	{

	}

	return res;
}


char __fastcall MySkillDeco(float* a2, int a3, int a4)
{
	char res = 0;
	try
	{
		res = pfnMySkillDeco(a2, a3, a4);
	}
	catch (...)
	{

	}
	return res;
}
void CCrashStuff::Initialize()
{
	/*
	pfnSub_0x009CE950 = reinterpret_cast<FN_SUB_0x009CE950>(0x009CE950);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnSub_0x009CE950, MySub_0x009CE950);
	DetourTransactionCommit();
	*/

	s_pfnFtpThreadWorker = reinterpret_cast<FN_FTP_THREAD_WORKER>(0x00500950);
	s_pfnCustomExceptionHandler = reinterpret_cast<FN_CUSTOM_EXCEPTION_HANDLER>(FN_CUSTOM_EXCEPTION_HANDLER_OFFSET);
	s_pfn0x9C1840 = reinterpret_cast<FN_0x9C1840>(FN_0x9C1840_OFFSET);

	//SetUnhandledExceptionFilter(CCrashStuff::MyCustomExceptionHandler);

	s_pfnSWPRINTF_S = reinterpret_cast<FN_SWPRINTF_S>(0x00B434FC);
	printf("s_pfnSWPRINTF = 0x%x\n", s_pfnSWPRINTF_S);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnFtpThreadWorker, CCrashStuff::MyFtpThreadWorker);
	DetourAttach(&(PVOID&)pfnUnk0x93F2F0, MyUnk0x93F2F0);
	DetourAttach(&(PVOID&)pfnMySkillDeco, MySkillDeco);
	//DetourAttach(&(PVOID&)s_pfnCustomExceptionHandler, CCrashStuff::MyCustomExceptionHandler);
	//DetourAttach(&(PVOID&)s_pfn0x9C1840, CCrashStuff::MyFN_0x9C1840);
	DetourAttach(&(PVOID&)s_pfnSWPRINTF_S, CCrashStuff::MySwprintf_s);
	DetourTransactionCommit();
}


DWORD WINAPI CCrashStuff::MyFtpThreadWorker()
{
	printf("%s entered\n", __FUNCTION__);
	DWORD dwRes = 0;

	try
	{
		dwRes = s_pfnFtpThreadWorker();
	}
	catch (...)
	{
		printf("Exception occoured in %s\n", __FUNCTION__);
		MessageBoxA(NULL, "Exception occoured on MyFtpThreadWorker", "Error", MB_OK);
	}

	return 0;
}

std::string hexDump(const void* data, size_t size) {
	const unsigned char* bytes = static_cast<const unsigned char*>(data);
	std::ostringstream oss;

	for (size_t i = 0; i < size; ++i) {
		if (i % 16 == 0) {
			if (i != 0) {
				oss << std::endl;
			}
			oss << std::setfill('0') << std::setw(8) << std::hex << i << " ";
		}
		oss << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(bytes[i]) << " ";
	}

	if (size % 16 != 0) {
		oss << std::string((16 - size % 16) * 3, ' ');
	}

	oss << " ";

	for (size_t i = size / 16 * 16; i < size; ++i) {
		oss << (isprint(bytes[i]) ? static_cast<char>(bytes[i]) : '.');
	}

	return oss.str();
}


void CCrashStuff::WritePacketLog(CMsgStreamBuffer* pMsg)
{
	return;

	char szFileName[256] = { 0 };

	time_t now = time(0);
	tm* nowTm = localtime(&now);


	std::string strCharName("!none!");

	if (g_pCICPlayer != NULL)
	{
		std::wstring wstrCharName = g_pCICPlayer->GetCharName();
		strCharName = std::string(wstrCharName.begin(), wstrCharName.end());
	}


	sprintf(szFileName, "[%d-%02d-%02d_athour_%02d_charname_%s]-%d.txt",
		nowTm->tm_year + 1900, nowTm->tm_mon, nowTm->tm_mday,
		nowTm->tm_hour,  strCharName.c_str(), GetCurrentProcessId());

	//printf("FileName for log out = %s\n", szFileName);

	WORD wOldOffset = pMsg->GetOffset();
	int nMsgLen = pMsg->GetLength();

	pMsg->Seek(0);

	BYTE* pMsgData = new BYTE[nMsgLen];
	ZeroMemory(pMsgData, nMsgLen);
	pMsg->Read(pMsgData, nMsgLen);

	pMsg->Seek(wOldOffset);


	std::stringstream ss;
	ss << "MsgID = " << std::hex << pMsg->GetID() << std::endl;
	ss << hexDump(pMsgData, nMsgLen) << std::endl;
	std::string strFinal = ss.str();
	
	FILE* pFile = fopen(szFileName, "w+");
	fwrite(strFinal.c_str(), 1, strFinal.length(), pFile);
	fflush(pFile);
	fclose(pFile);
}

LONG WINAPI CCrashStuff::MyCustomExceptionHandler(EXCEPTION_POINTERS* exceptionInfo)
{
#define __ADHOC_ANABLE_MINI_EXCEPTION_CUSTOM_INFO__
//#define __ADHOC_ENABLE_MINIDUMP_WRITE__

	//MessageBoxA(0, "Enter ex", "Enter ex", MB_OK);

#ifdef __ADHOC_ANABLE_MINI_EXCEPTION_CUSTOM_INFO__
	printf("%s entered\nEIP = 0x%x\nAddr = 0x%x\nCode = 0x%x\n",
		__FUNCTION__,
		exceptionInfo->ContextRecord->Eip,
		exceptionInfo->ExceptionRecord->ExceptionAddress,
		exceptionInfo->ExceptionRecord->ExceptionCode);
	//while (true)
	//	Sleep(1);
#endif

#ifdef __ADHOC_ENABLE_MINIDUMP_WRITE__
	//Allow write minidump
	s_pfnCustomExceptionHandler(exceptionInfo);
#endif

	return EXCEPTION_CONTINUE_EXECUTION;
}

wchar_t wszErrorVn[] = L"Giả kim thuật thành công";
wchar_t wszErrorShort[] = L"<ERROR>";
wchar_t wszErrorEmpty[] = L"";

wchar_t* pwszBufForFormat = new wchar_t[8192];

int __stdcall CCrashStuff::MySwprintf_s(wchar_t* buffer, size_t size, const wchar_t* format, ...)
{
	va_list args;
	va_start(args, format);


	int nResult = vswprintf_s(pwszBufForFormat, 8192, format, args);

	if (wcslen(pwszBufForFormat) <= size)
	{
		//(len * 2) + 2 (logical len * wchar_t size) + sizeof(wchar_t) for null terminator
		memcpy(buffer, pwszBufForFormat, (wcslen(pwszBufForFormat) * sizeof(wchar_t)) + sizeof(wchar_t));
	}
	else
	{
		if (sizeof(wszErrorVn) <= size)
			memcpy(buffer, wszErrorVn, sizeof(wszErrorVn));
		else if (sizeof(wszErrorShort) <= size)
			memcpy(buffer, wszErrorShort, sizeof(wszErrorShort));
		else
			memcpy(buffer, wszErrorEmpty, sizeof(wszErrorEmpty));

		wprintf(L"\n%s - ERROR!!!, size = %d, format = %s, \nres=[%s]\nret = 0x%x\nmybuf wcs len %d\n----------------------------\n",
			__FUNCTIONW__, size, format, buffer, REMODEL_GET_RETURN_ADDRESS(), wcslen(pwszBufForFormat));
	}

	ZeroMemory(pwszBufForFormat, 8192);

	//impl
	//wprintf(L"size = %d, format = %s, \nres=[%s]\nret = 0x%x\n----------------------------\n", size, format, buffer, REMODEL_GET_RETURN_ADDRESS());

	va_end(args);
	return nResult;
}
