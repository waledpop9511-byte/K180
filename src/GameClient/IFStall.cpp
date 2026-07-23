#include "pch.h"
#include "IFStall.h"
#include "GInterface.h"
#include "MemoryUtility.h"
#include "n_string.h"
#include "RefDataManager.h"
#include "RemodelUtility.h"

CIFStall::FN_SET_NAME_INSIDE CIFStall::s_pfnSetNameInside;
std::wstring CIFStall::s_strLastName;
bool CIFStall::s_bIsCreateLocked;

#define FN_SET_NAME_INSIDE_OFFSET   0x006BAAA0    

void CIFStall::Initialize()
{
    s_bIsCreateLocked = false;

    s_pfnSetNameInside = reinterpret_cast<FN_SET_NAME_INSIDE>(
        FN_SET_NAME_INSIDE_OFFSET
        );

    DetourTransactionBegin();
    DetourAttach(&(PVOID&)s_pfnSetNameInside, CIFStall::MySetNameInside);
    DetourTransactionCommit();
}

CIFStall* CIFStall::GetInstance()
{
    CIFStall* pStall = reinterpret_cast<CIFStall * (__thiscall*)(CGInterface*)>(0x00778A30)(g_pCGInterface);
    return pStall;
}

CIFMessageBox* CIFStall::GetMessageBox() const
{
    CIFMessageBox* pMsgBox = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7C0, CIFMessageBox*);
    return pMsgBox;
}

CIFEdit* CIFStall::GetEdit() const
{
    CIFMessageBox* pMsgBox = this->GetMessageBox();
    if (pMsgBox == NULL)
        return NULL;

    CIFEdit* pEdit = MEMUTIL_READ_BY_PTR_OFFSET(pMsgBox, 0x8F8, CIFEdit*);
    return pEdit;
}


void CIFStall::SetMessage(const wchar_t* pwszText)
{
    try
    {
        w_string_last str(pwszText);
        reinterpret_cast<void(__thiscall*)(CIFStall*, w_string_last&, int)>(0x006BAE30)(this, str, 1);
    }
    catch (...)
    {

    }
}

void CIFStall::SetNameInsideStall(const wchar_t* pwszText)
{
    try
    {
        w_string_last str(pwszText);
        CIFStall::MySetNameInside(this, NULL, str, 1);
    }
    catch (...)
    {
        printf("ex on %s\n", __FUNCTION__);
    }
    //s_pfnSetNameInside(this, str, 1);
}

int CIFStall::GetOwnerGameID() const
{
    return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7FC, int);
}

int __fastcall CIFStall::MySetNameInside(CIFStall* pSelf, void* /* dummy edx */, w_string_last& str, int unk1)
{
    DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

    //When func called manually..
    if(dwRetAddr != 0x006BB086)
        s_strLastName = std::wstring(str.c_str());


    int nGameID = pSelf->GetOwnerGameID();

    SStallInfoRecord stRecord;
    ZeroMemory(&stRecord, sizeof(SStallInfoRecord));

    if (CRefDataManager::TryGetStallInfoRecord(stRecord, nGameID) && str.length() > 0)
    {
        if (str.length() > 250)
            str = w_string_last(L"Dummy");

        wchar_t wszFormat[1024] = { 0 };
        wsprintf(wszFormat, L"[%s]", stRecord.strName.c_str());

        w_string_last newNameFinal(wszFormat);
        return s_pfnSetNameInside(pSelf, newNameFinal, unk1);
    }

    return s_pfnSetNameInside(pSelf, str, unk1);
}


std::wstring CIFStall::GetLastName()
{
    return s_strLastName;
}

void CIFStall::SetIsCreateLocked(bool bLocked)
{
    s_bIsCreateLocked = bLocked;
}

bool CIFStall::GetIsCreateLocked()
{
    return s_bIsCreateLocked;
}