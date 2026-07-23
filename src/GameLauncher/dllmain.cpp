// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"



typedef std::string& (__thiscall* FN_GET_STRING)(void* pSelf, const char* szName);
FN_GET_STRING pfnGetString = reinterpret_cast<FN_GET_STRING>(0x00448F40);

std::string& __fastcall MyGetString(void* pSelf, void* /* dummy edx */, const char* szName)
{
    std::string res = pfnGetString(pSelf, szName);


   // printf("%s\n", res.c_str());


    if (strcmp(szName, "UIC_STT_FONTNAME") == 0)
    {
        printf("replaced str\n");
        res = std::string(".VnArial");
    }
    return res;
}

void Initialize()
{
    AllocConsole();
    freopen("CONOUT$", "w+", stdout);
    printf("init\n");

    DetourTransactionBegin();
    DetourAttach(&(PVOID&)pfnGetString, MyGetString);

    DetourTransactionCommit();
}


__declspec(dllexport) void EntryPoint()
{
    Initialize();
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        Initialize();

    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

