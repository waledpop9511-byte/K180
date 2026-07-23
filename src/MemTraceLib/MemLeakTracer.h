#pragma once
#include "pch.h"

struct SMemAllocInfo
{
	void* pPtr;
	int nSize;
	int nMemAllocTime;
	DWORD dwRetAddr;
	
	SMemAllocInfo(void* pPtr, int nSize, DWORD dwRetAddr)
	{
		this->pPtr = pPtr;
		this->nSize = nSize;
		this->nMemAllocTime = GetTickCount();
		this->dwRetAddr = dwRetAddr;
	}
};


class CMemLeakTracer
{
	//corecrt
	typedef void* (__cdecl* FN_MALLOC)(size_t nSize);
	typedef void(__cdecl* FN_FREE)(void* pBlock);

	static FN_MALLOC s_pfnMalloc;
	static FN_FREE s_pfnFree;

	static DWORD s_dwModuleBaseAddr;
	static DWORD s_dwModuleEndAddr;
	static std::list<SMemAllocInfo> s_lstNonFreedMemAllocs;

	static void CreateAllocReportThread();
	static DWORD WINAPI AllocReportWorkerThread(LPVOID lpParam);
	// WARNING : !!! Demo code only !!!
	static void CleanupHangingMem();

	static void* __cdecl MyMalloc(size_t nSize);
	static void __cdecl MyFree(void* pBlock);
public:
	static void Initialize();
};