#include "pch.h"
#include "NinjaMgr.h"
#include "IGObj.h"
#include "Param.h"
#include "GObjPC.h"
#include "Game.h"

CNinjaMgr g_NinjaMgr;

IGObj* pIgnoreDmgDealer = NULL;
IGObj* pIgnoreDmgTarget = NULL;
int nTmpHookedIgnoreDmgPercent = 0;

const DWORD cdwOnIgnoreDmgHookJumpback = 0x0058EE14;


int __stdcall OnIgnoreDmgHookEx()
{
    if (pIgnoreDmgDealer == NULL || pIgnoreDmgTarget == NULL)
        return 0;

    double dblIgnoreChance = pIgnoreDmgDealer->GetParam((GOBJ_PARAM)188);
    int nPercent = (int)dblIgnoreChance;

    if (nPercent == 0)
        return 0;

    int nRandomNum = rand() % 100;
    bool bIsIgnored = (nRandomNum <= nPercent);

    if (bIsIgnored)
    {
        //printf("[IGNORE] -> Dealer = %s, Target = %s\n", pIgnoreDmgDealer->GetCodeName(), pIgnoreDmgTarget->GetCodeName());
        if (pIgnoreDmgDealer->IsPC())
        {
            CGObjPC* pPC = (CGObjPC*)pIgnoreDmgDealer;
            g_NinjaMgr.ReportHit(pIgnoreDmgTarget->GetGameID(), pPC->GetDBID(), false, true);
        }
        return 99;
    }

    return 0;
}

__declspec(naked) void IL_OnIgnoreDmg()
{
    __asm mov ecx, dword ptr[esp + 0x12c]; //orig
    __asm mov pIgnoreDmgDealer, edi;
    __asm push eax;
    __asm mov eax, dword ptr[esp + 0x2c]; //0x28
    __asm mov pIgnoreDmgTarget, eax;
    __asm pop eax;

    __asm pushad;
    __asm pushfd;
    __asm call OnIgnoreDmgHookEx;
    __asm mov nTmpHookedIgnoreDmgPercent, eax;
    __asm popfd;
    __asm popad;

    __asm mov eax, nTmpHookedIgnoreDmgPercent;
    __asm jmp cdwOnIgnoreDmgHookJumpback;
}

const DWORD dwOnBeforeZerkProbJumpback = 0x005A1A2C;

CGObjPC* pCritSourcePC = NULL;
int nCritTargetGID = 0;

__declspec(naked) void IL_OnBeforeZerkProb()
{
    //emulate original code
    __asm push ecx;
    __asm add edx, 4;
    __asm push edx;

    __asm mov pCritSourcePC, edi;
    __asm push eax;
    __asm mov eax, ebx;
    __asm mov eax, dword ptr[eax + 0x08];
    __asm mov nCritTargetGID, eax;
    __asm pop eax;
    __asm jmp dwOnBeforeZerkProbJumpback;
}


void __stdcall ReportCritical()
{
    if (pCritSourcePC == NULL || nCritTargetGID == 0)
        return;
    
    IGObj* pCritTarget = CGame::GetObjByGameID(nCritTargetGID);
    if (pCritTarget == NULL)
        return;

    //LOG_WRITE(LOG_WARNING, "Player [%s] did critical damage ! Target = %s", pCritSourcePC->GetCharName(), pCritTarget->GetCodeName());

    if (pCritSourcePC->IsPC())
    {
        CGObjPC* pPC = (CGObjPC*)pCritSourcePC;
        g_NinjaMgr.ReportHit(pCritTarget->GetGameID(), pPC->GetDBID(), true, false);
    }
}

const DWORD dwOnActualZerkDmgJumpback = 0x00599DA0;
const DWORD dwOnActualZerkDmgCallAddr = 0x005A2260;

__declspec(naked) void IL_OnActualZerkDmg()
{
    //orig code
    __asm call dwOnActualZerkDmgCallAddr;

    __asm pushad;
    __asm pushfd;
    __asm call ReportCritical;
    __asm popfd;
    __asm popad;

    __asm jmp dwOnActualZerkDmgJumpback;
}

typedef int(__fastcall* FN_BEFORE_ZERK_PROB)(int _ecx, int _edx);
FN_BEFORE_ZERK_PROB pfnBeforeZerkProb1 = reinterpret_cast<FN_BEFORE_ZERK_PROB>(0x005A1A20);

int __fastcall MyBeforeZerkProb(int _ecx, int _edx)
{
    int _eax = 0;
    __asm mov _eax, eax;

    struct SDummy
    {
        IGObj* pObject;
        class CZoeZoeRnd* pZoe;
    } *pDummy = reinterpret_cast<SDummy*>(_edx);

    if (pDummy != NULL)
    {
        pCritSourcePC = (CGObjPC*)pDummy->pObject;
        if (pCritSourcePC != NULL)
        {
            IGObj* pSelectedObj = pDummy->pObject->GetCurSelectedObj();
            if (pSelectedObj != NULL)
                nCritTargetGID = pSelectedObj->GetGameID();
        }
    }

    __asm mov eax, _eax;
    return pfnBeforeZerkProb1(_ecx, _edx);
}

void CNinjaMgr::Initialize()
{
    //Seems to be ok
    MEMUTIL_NOP(0x0058EE0D, 6);
    MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)0x0058EE0D, (uintptr_t)IL_OnIgnoreDmg);

    //crit
    DetourTransactionBegin();
    DetourAttach(&(PVOID&)pfnBeforeZerkProb1, MyBeforeZerkProb);
    DetourTransactionCommit();

    //MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)0x005A1A27, (uintptr_t)IL_OnBeforeZerkProb);
    MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)0x00599D9B, (uintptr_t)IL_OnActualZerkDmg);
}

bool CNinjaMgr::TryGetCritIgnoreDmgInfo(std::list<SDmgCritIgnoreInfo>& result, int nGameID)
{
    __MAP_DMG_CRIT_IGNORE_INFO_IT it = m_mapGidCritIgnoreInfo.find(nGameID);
    if (it == m_mapGidCritIgnoreInfo.end())
        return false;

    result = it->second;
    return true;
}

bool CNinjaMgr::TryGetCritIgnoreDmgInfo(SDmgCritIgnoreInfo& result, std::list<SDmgCritIgnoreInfo>& lst, int nCharID)
{
    std::list<SDmgCritIgnoreInfo>::iterator it = lst.begin();
    for (; it != lst.end(); it++)
    {
        if (it->nCharDBID == nCharID)
        {
            result = *it;
            return true;
        }
    }
    return false;
}

void CNinjaMgr::AddObjForDmgMonitor(int nGameID)
{
    //LOG_WRITE(LOG_WARNING, "Adding object for monitoring %d", nGameID);

    __MAP_DMG_CRIT_IGNORE_INFO_IT it = m_mapGidCritIgnoreInfo.find(nGameID);
    if (it != m_mapGidCritIgnoreInfo.end())
        return;

    m_mapGidCritIgnoreInfo.insert(std::make_pair(nGameID, std::list<SDmgCritIgnoreInfo>()));

}

void CNinjaMgr::RemoveObjForDmgMonitor(int nGameID)
{
    __MAP_DMG_CRIT_IGNORE_INFO_IT it = m_mapGidCritIgnoreInfo.find(nGameID);
    if (it == m_mapGidCritIgnoreInfo.end())
        return;

    m_mapGidCritIgnoreInfo.erase(nGameID);
   // LOG_WRITE(LOG_WARNING, "Removed obj from monitoring %d", nGameID);
}

void CNinjaMgr::ReportHit(int nGameID, int nCharDBID, bool bIsCrit, bool bIsIgnore)
{
    __MAP_DMG_CRIT_IGNORE_INFO_IT it = m_mapGidCritIgnoreInfo.find(nGameID);
    if (it == m_mapGidCritIgnoreInfo.end())
    {
        LOG_WRITE(LOG_WARNING, "Tried to report hit for unknown gameID %d", nGameID);
        return;
    }

    std::list<SDmgCritIgnoreInfo>::iterator itPlayerDmg = it->second.begin();
    for (; itPlayerDmg != it->second.end(); itPlayerDmg++)
    {
        if (itPlayerDmg->nCharDBID == nCharDBID)
        {
            if (bIsCrit) itPlayerDmg->nCritCount++;
            if (bIsIgnore) itPlayerDmg->nIgnoreCount++;
            return;
        }
    }

    //If here, need to add new record
    SDmgCritIgnoreInfo record;
    record.nCharDBID = nCharDBID;
    record.nCritCount = bIsCrit ? 1 : 0;
    record.nIgnoreCount = bIsIgnore ? 1 : 0;

    it->second.push_back(record);
}