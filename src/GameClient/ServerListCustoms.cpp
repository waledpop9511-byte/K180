#include "pch.h"
#include "ServerListCustoms.h"
#include "RemodelUtility.h"
#include "MemoryUtility.h"

CServerListCustoms::FN_GET_FARM_INFO CServerListCustoms::s_pfnGetFarmInfo;
CServerListCustoms::FN_CGFONTTEXTURE_SET_TEXT CServerListCustoms::s_pfnCGFontTexture_SetText;
CServerListCustoms::FN_CIFWND_SET_TEXT CServerListCustoms::s_pfnCIFWnd_SetText;
CServerListCustoms::FN_CGFONTTEXTURE_GETTEXT CServerListCustoms::s_pfnCGFontTexture_GetText;
CServerListCustoms::FN_CIFWND_GETTEXT CServerListCustoms::s_pfnCIFWnd_GetText;
CServerListCustoms::FN_CIFSTATIC_SET_TEXT CServerListCustoms::s_pfnCIFStatic_SetText;
__SERVER_NAME_SPOOF_VEC CServerListCustoms::s_vecNameSpoof;

struct SServerNameSpoof
{
    std::wstring strOldName;
    std::wstring strOldNameMbot;
    std::wstring strNewName;


    SServerNameSpoof(std::wstring oldName, std::wstring oldNameMbot, std::wstring newName)
    {
        this->strOldName = oldName;
        this->strOldNameMbot = oldNameMbot;
        this->strNewName = newName;
    }

    SServerNameSpoof() : strOldName(), strOldNameMbot(), strNewName()
    {

    }
};


static bool bIsMbot = false;

void CServerListCustoms::Initialize()
{
	s_pfnGetFarmInfo = reinterpret_cast<FN_GET_FARM_INFO>(0x004F9CA0);
	s_pfnCGFontTexture_SetText = reinterpret_cast<FN_CGFONTTEXTURE_SET_TEXT>(0x8B3B60);
	s_pfnCIFWnd_SetText = reinterpret_cast<FN_CIFWND_SET_TEXT>(0x00653AC0);
	s_pfnCGFontTexture_GetText = reinterpret_cast<FN_CGFONTTEXTURE_GETTEXT>(0x008B3C10);
	s_pfnCIFWnd_GetText = reinterpret_cast<FN_CIFWND_GETTEXT>(0x00653350);
	s_pfnCIFStatic_SetText = reinterpret_cast<FN_CIFSTATIC_SET_TEXT>(0x0064D810);


	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnGetFarmInfo, MyGetFarmInfo);
	DetourAttach(&(PVOID&)s_pfnCGFontTexture_SetText, MyCGFontTexture_SetText);
	DetourAttach(&(PVOID&)s_pfnCGFontTexture_GetText, MyCGFontTexture_GetText);

	DetourAttach(&(PVOID&)s_pfnCIFWnd_GetText, MyCIFWnd_GetText);
	DetourAttach(&(PVOID&)s_pfnCIFStatic_SetText, MyCIFStatic_SetText);
	DetourTransactionCommit();

    AddSpoofRecords();
}

void CServerListCustoms::AddSpoofRecords()
{
    SServerNameSpoof stServer1;
    stServer1.strOldName = std::wstring(L"SqHoodSpoof");
    stServer1.strOldNameMbot = std::wstring(L"[64] SqHoodSpoof");
    stServer1.strNewName = std::wstring(L"Bảo Bình (Mới)");
    s_vecNameSpoof.push_back(stServer1);

    SServerNameSpoof stServer2;
    stServer2.strOldName = std::wstring(L"BadgerSpoof");
    stServer2.strOldNameMbot = std::wstring(L"[100] BadgerSpoof");
    stServer2.strNewName = std::wstring(L"Song Tử");
    s_vecNameSpoof.push_back(stServer2);
}

int __fastcall CServerListCustoms::MyCIFStatic_SetText(CIFStatic* pSelf, void* /* dummy edx */, wchar_t* pwszText)
{
    DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

    if (dwRetAddr == 0x866d45)
    {
        wprintf(L"%s -> orig text %s\n", __FUNCTIONW__, pwszText);

        SServerNameSpoof stSpoof;

        bool bFound = CServerListCustoms::GetSpoofRecordByOldName(stSpoof,
            std::wstring(pwszText)
        );

        if (bFound)
        {
            pwszText = const_cast<wchar_t*>(stSpoof.strNewName.c_str());
        }
        else
        {
            std::wstring strFirstSrvName = s_vecNameSpoof.begin()->strNewName;
            pwszText = const_cast<wchar_t*>(strFirstSrvName.c_str());
        }
    }

    return s_pfnCIFStatic_SetText(pSelf, pwszText);
}

wchar_t* __fastcall CServerListCustoms::MyCIFWnd_GetText(CIFWnd* pWnd, void* /* dummy edx */)
{
    DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

    wchar_t* text = s_pfnCIFWnd_GetText(pWnd);

    //if new, return old 

    if (dwRetAddr == 0x00865B56)
    {
       // text = const_cast<wchar_t*>(L"Bảo Bình (Mới)");
    }

    if (dwRetAddr == 0x0086895F)
    {
        SServerNameSpoof stSpoof;
        bool bFound = CServerListCustoms::GetSpoofRecordByNewName(stSpoof,
            std::wstring(text)
        );

        if (bFound)
            text = const_cast<wchar_t*>(stSpoof.strOldName.c_str());
    }

    return text;
}

w_string_last* __fastcall CServerListCustoms::MyCGFontTexture_GetText(CGFontTexture* pSelf, void* /* dummy edx */, w_string_last* str)
{
    w_string_last* pRes = s_pfnCGFontTexture_GetText(pSelf, str);

    SServerNameSpoof stSpoof;

    bool bFound = CServerListCustoms::GetSpoofRecordByNewName(stSpoof, std::wstring(str->c_str()));
    
    if (bFound)
    {
        if (bIsMbot)
            str->assign(stSpoof.strOldNameMbot.c_str());
        else
            str->assign(stSpoof.strOldName.c_str());
    }
    else
    {
        //wprintf(L"res = %s, ret = 0x%x\n", pRes->c_str(), REMODEL_GET_RETURN_ADDRESS());
    }

    return pRes;
}

int __fastcall CServerListCustoms::MyCGFontTexture_SetText(CGFontTexture* pSelf, void* /* dummy edx */, w_string_last* pText)
{
    DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
    //wprintf(L"%s - 0x%x, text = %s\n", __FUNCTIONW__, dwRetAddr, pText->c_str());

    SServerNameSpoof stSpoof;
    bool bFound = CServerListCustoms::GetSpoofRecordByOldName(stSpoof, std::wstring(pText->c_str()));

    if (bFound)
    {
        if (wcscmp(pText->c_str(), stSpoof.strOldNameMbot.c_str()) == 0)
            bIsMbot = true;
        else bIsMbot = false;

        w_string_last* newShardName = (w_string_last*)MEMUTIL_ADD_PTR(s_pfnGetFarmInfo(), 0x30);
        newShardName->assign(stSpoof.strNewName.c_str());
        pText->assign(stSpoof.strNewName.c_str());
    }

    return s_pfnCGFontTexture_SetText(pSelf, pText);
}

//Should be 'recent server info'
void* __cdecl CServerListCustoms::MyGetFarmInfo()
{
    void* pRes = s_pfnGetFarmInfo();

    w_string_last* newShardName = (w_string_last*)MEMUTIL_ADD_PTR(pRes, 0x30);

    SServerNameSpoof stSpoof;
    bool bFound = CServerListCustoms::GetSpoofRecordByOldName(stSpoof, std::wstring(newShardName->c_str()));

    if (bFound || (DWORD)REMODEL_GET_RETURN_ADDRESS() == 0x0086BAA5)
    {
        newShardName->assign(stSpoof.strNewName.c_str());
        //MEMUTIL_WRITE_BY_PTR_OFFSET(pRes, 0x2C, int, 64);
    }

    return pRes;
}


bool CServerListCustoms::GetSpoofRecordByOldName(SServerNameSpoof& stResult, const std::wstring& strOrigName)
{
    auto it = std::find_if(s_vecNameSpoof.begin(), s_vecNameSpoof.end(),
        [&, strOrigName](const SServerNameSpoof& record)
        {
            if (wcscmp(record.strOldName.c_str(), strOrigName.c_str()) == 0)
                return true;

            if (wcscmp(record.strOldNameMbot.c_str(), strOrigName.c_str()) == 0)
                return true;

            return false;
        });

    
    if (it != s_vecNameSpoof.end())
    {
        stResult = SServerNameSpoof(std::wstring(it->strOldName), std::wstring(it->strOldNameMbot), std::wstring(it->strNewName));
        return true;
    }
    
    return false;
}

bool CServerListCustoms::GetSpoofRecordByNewName(SServerNameSpoof& stResult, const std::wstring& strNewName)
{
    auto it = std::find_if(s_vecNameSpoof.begin(), s_vecNameSpoof.end(),
        [&, strNewName](const SServerNameSpoof& record)
        {
            if (wcscmp(record.strNewName.c_str(), strNewName.c_str()) == 0)
                return true;

            return false;
        });

    if (it != s_vecNameSpoof.end())
    {
        stResult = SServerNameSpoof(std::wstring(it->strOldName), std::wstring(it->strOldNameMbot), std::wstring(it->strNewName));
        return true;
    }

    return false;
}