// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "Library.h"


__declspec(dllexport) void EntryPoint()
{
    CLibrary::Initialize();
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        setlocale(LC_ALL, "en-US");
        DisableThreadLibraryCalls(hModule);
        CLibrary::Initialize();
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

