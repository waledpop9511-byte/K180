#include "pch.h"
#include "MemLeakTracer.h"

CMemLeakTracer::FN_MALLOC CMemLeakTracer::s_pfnMalloc;
CMemLeakTracer::FN_FREE CMemLeakTracer::s_pfnFree;
DWORD CMemLeakTracer::s_dwModuleBaseAddr;
DWORD CMemLeakTracer::s_dwModuleEndAddr;

std::list<SMemAllocInfo> CMemLeakTracer::s_lstNonFreedMemAllocs;


#define MEM_PTR_HANG_BARRIER_MS						5000
#define MEM_ALLOC_REPORT_THREAD_INTERVAL_MS			300

void CMemLeakTracer::Initialize()
{
	HMODULE hMyModule = GetModuleHandleA("MemTraceLib.dll");

	if (hMyModule == NULL)
	{
		printf("failed to get own module handle (make sure the name is MemTraceLib.dll)");
		return;
	}

	HANDLE hMyProc = GetCurrentProcess();

	MODULEINFO mi;
	GetModuleInformation(hMyProc, hMyModule, &mi, sizeof(mi));

	s_dwModuleBaseAddr = (DWORD)mi.lpBaseOfDll;
	s_dwModuleEndAddr = s_dwModuleBaseAddr + mi.SizeOfImage;

	printf("MemTraceLib module start = 0x%x, end = 0x%x\n", s_dwModuleBaseAddr, s_dwModuleEndAddr);

	//TODO: add j_ funcs (depending on module?)
	s_pfnMalloc = reinterpret_cast<FN_MALLOC>(&malloc);
	s_pfnFree = reinterpret_cast<FN_FREE>(&free);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnMalloc, CMemLeakTracer::MyMalloc);
	DetourAttach(&(PVOID&)s_pfnFree, CMemLeakTracer::MyFree);
	DetourTransactionCommit();

	CreateAllocReportThread();

}

void CMemLeakTracer::CreateAllocReportThread() 
{
	CreateThread(NULL, 0, CMemLeakTracer::AllocReportWorkerThread, NULL, 0, NULL);
	printf("%s - allocation report thread spawned\n", __FUNCTION__);
}

void* __cdecl CMemLeakTracer::MyMalloc(size_t nSize)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	void* pPtr = s_pfnMalloc(nSize);

	//Ignore calls from current (MemTraceLib module).
	if (dwRetAddr >= s_dwModuleBaseAddr && dwRetAddr <= s_dwModuleEndAddr)
		return pPtr;

	SMemAllocInfo stAllocInfo(pPtr, nSize, dwRetAddr);
	s_lstNonFreedMemAllocs.push_back(stAllocInfo);
	
	return pPtr;
}

void __cdecl CMemLeakTracer::MyFree(void* pBlock) 
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	//Ignore calls from current (MemTraceLib module).
	if (dwRetAddr >= s_dwModuleBaseAddr && dwRetAddr <= s_dwModuleEndAddr)
	{
		s_pfnFree(pBlock);
		return;
	}

	auto it = std::remove_if(s_lstNonFreedMemAllocs.begin(), s_lstNonFreedMemAllocs.end(),
		[&pBlock](const SMemAllocInfo& stAllocInfo)
		{
			return (stAllocInfo.pPtr == pBlock);
		});

	if (it != s_lstNonFreedMemAllocs.end())
		s_lstNonFreedMemAllocs.erase(it);

	s_pfnFree(pBlock);
}

DWORD WINAPI CMemLeakTracer::AllocReportWorkerThread(LPVOID lpParam)
{
	while (true)
	{
		Sleep(MEM_ALLOC_REPORT_THREAD_INTERVAL_MS);
		system("cls");

		int nTotalMemLeak = 0;

		for (auto& stAllocInfo : s_lstNonFreedMemAllocs)
		{
			printf("[non freed], RetAddr = 0x%x, Ptr = 0x%x, Size = 0x%x (%d)\n",
				stAllocInfo.dwRetAddr, stAllocInfo.pPtr, stAllocInfo.nSize, stAllocInfo.nSize
			);
			
			nTotalMemLeak += stAllocInfo.nSize;
			
		}

		printf("total leak count = %d, mem size = %d\n", s_lstNonFreedMemAllocs.size(), nTotalMemLeak);

		//printf("... demo ...\n");
		//CleanupHangingMem();
	}
}

// WARNING : !!! Demo code only !!!
void CMemLeakTracer::CleanupHangingMem()
{
	for (auto it = s_lstNonFreedMemAllocs.begin(); it != s_lstNonFreedMemAllocs.end(); it++)
	{
		if (it->dwRetAddr == 0x7B4186BF)
		{
			int nElapsedMs = GetTickCount() - it->nMemAllocTime;

			if (nElapsedMs >= MEM_PTR_HANG_BARRIER_MS)
			{
				printf("(elapsed >= barrier) force-free memory block 0x%x (hanging for %d ms)\n", it->pPtr, nElapsedMs);
				s_lstNonFreedMemAllocs.erase(it);
				s_pfnFree(it->pPtr);
			}
		}
	}
}