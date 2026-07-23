#pragma once
#include "pch.h"

class CMsgStreamBuffer;

class CCrashStuff
{
	typedef DWORD(WINAPI* FN_FTP_THREAD_WORKER)();
	static FN_FTP_THREAD_WORKER s_pfnFtpThreadWorker;

	static DWORD WINAPI MyFtpThreadWorker();

	typedef LONG(WINAPI* FN_CUSTOM_EXCEPTION_HANDLER)(EXCEPTION_POINTERS* exceptionInfo);
	static FN_CUSTOM_EXCEPTION_HANDLER s_pfnCustomExceptionHandler;

	typedef int(__thiscall* FN_0x9C1840)(void* pSelf, int nID);
	static FN_0x9C1840 s_pfn0x9C1840;


	typedef int(__stdcall* FN_SWPRINTF_S)(wchar_t* buffer, size_t size, const wchar_t* format, ...);
	static FN_SWPRINTF_S s_pfnSWPRINTF_S;

	static int __stdcall MySwprintf_s(wchar_t* buffer, size_t size, const wchar_t* format, ...);

	static LONG WINAPI MyCustomExceptionHandler(EXCEPTION_POINTERS* exceptionInfo);
	static int  MyFN_0x9C1840(void* pSelf, void* /* dummy edx */, int nID);

public:
	static void Initialize();
	static void WritePacketLog(CMsgStreamBuffer* pMsg);

};