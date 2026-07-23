#include "pch.h"
#include "AsyncJobMgr.h"


void CAsyncJobMgr::StartJob(AsyncJob* pJob)
{
	__asm mov esi, pJob;
	reinterpret_cast<void(__stdcall*)(CAsyncJobMgr*)>(0x004066A0)(this);
}

void CAsyncJobMgr::StopJob(AsyncJob* pJob, int a2, int nJobID_1, int nJobID_2)
{
	__asm mov ebx, a2;
	__asm mov eax, pJob;
	reinterpret_cast<void(__stdcall*)(int, int)>(0x004066C0)(
		nJobID_1, nJobID_2
		);
}