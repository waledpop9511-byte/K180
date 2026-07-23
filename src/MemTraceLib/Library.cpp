#include "pch.h"
#include "Library.h"
#include "MemLeakTracer.h"
void CLibrary::Initialize()
{
	AllocConsole();
	freopen("CONOUT$", "w+", stdout);
	printf("MemTraceLib v1.0.0\nChernobyl, 2023\nDiscord: Chernobyl#1465\n");

	CMemLeakTracer::Initialize();
}