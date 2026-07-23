// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "Library.h"
#include "DebugHelper.h"

#include "IGObj.h"
#include "GObjPC.h"

#include "MsgStreamBuffer.h"

void InitializeLibrary()
{
    AllocConsole();
    freopen("CONOUT$", "w+", stdout);
    LOG_WRITE(LOG_NORMAL, "%s entered", __FUNCTION__);
#ifdef REMOTE_DEBUG
    MessageBox(0, L"Please attach debugger", L"Please attach debugger", MB_OK);
#endif
    
    CLibrary::Initialize();
}

__declspec(dllexport) void EntryPoint() { InitializeLibrary(); }

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        InitializeLibrary();

    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

