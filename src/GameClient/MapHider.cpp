#include "pch.h"
#include "MapHider.h"
#include "IRMManager.h"
#include "GInterface.h"
#include "RefDataManager.h"
#include "MsgStreamBuffer.h"
#include "MemoryUtility.h"

class CIFWorldMap;
class CIFMinimap;
class CIFFortressMap;
class CICPlayer;
class CIFCOSManager;


#define g_pCICPlayer (*((CICPlayer**)0x00EEF5EC))

CMapHider::FN_CNIFWORLDMAP_TOGGLE CMapHider::s_pfnCNIFWorldMap_Toggle;
CMapHider::FN_CICHARACTER_UPDATE_POS CMapHider::s_pfnCICCharactor_UpdatePos;
bool CMapHider::s_bMakeVisible;

#define FN_CNIFWORLDMAP_TOGGLE_OFFSET		0x0079ABE0
#define FN_CICCHARACTOR_UPDATE_POS_OFFSET	0x009CF530

#if 1 == 0
typedef void* (__thiscall* FN_IRM_GETRESOBJ)(void*, int, int);
FN_IRM_GETRESOBJ pfnGetResObj = reinterpret_cast<FN_IRM_GETRESOBJ>(0x008B51F0);

void* __fastcall MyIrmGetResObj(void* pSelf, void* /* dummy edx */, int a2, int a3)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (a2 == 5 || a2 == 7)
	{
		printf("res obj id %d, ret addr = 0x%x\n", a2, dwRetAddr);
	}
	return pfnGetResObj(pSelf, a2, a3);
}

#endif

std::list<void*> lstCosStatusWndPtrs;

typedef void* (__cdecl* FN_CREATE_WND)(void* pSelf, void* pClass, DWORD& a3, DWORD a4, DWORD a5);
FN_CREATE_WND pfnCreateWnd = reinterpret_cast<FN_CREATE_WND>(0x00BA20B0);

typedef void* (__thiscall* FN_CIFCOSTATUS_DESTROY)(void* pWnd, BYTE a2);
FN_CIFCOSTATUS_DESTROY pfnCIFCOSStatus_Destroy = reinterpret_cast<FN_CIFCOSTATUS_DESTROY>(0x007A8C20);

typedef void* (__thiscall* FN_CIFCOSSTATUS_REPOSITION)(void* pWnd);
FN_CIFCOSSTATUS_REPOSITION pfnCOSStatus_Reposition = reinterpret_cast<FN_CIFCOSSTATUS_REPOSITION>(0x00810660);


void* __fastcall MyCIFStatus_Reposition(void* pWnd, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	printf("%s - ret addr 0x%x\n", __FUNCTION__, dwRetAddr);

	void* pRes = pfnCOSStatus_Reposition(pWnd);

	//3 ret addrs in total on orig client without addon lib
	if (dwRetAddr == 0x0079F260)
		return pRes;

	try
	{
		for (auto it : lstCosStatusWndPtrs)
		{
			int posX = MEMUTIL_READ_BY_PTR_OFFSET(it, 0x40, int);
			int posY = MEMUTIL_READ_BY_PTR_OFFSET(it, 0x44, int);

			const int nAlign = 125;

			bool bVisible = false;
			WORD wRegionID = MEMUTIL_READ_BY_PTR_OFFSET(g_pCICPlayer, 0x7C, WORD);

			if (CRefDataManager::IsHideMapRegion(wRegionID))
				reinterpret_cast<void(__thiscall*)(void*, int, int)>(0x006529A0)(it, posX + nAlign, posY);
		}
	}
	catch (...)
	{
		printf("ex in %s\n", __FUNCTION__);
	}

	return pRes;

}

void* __cdecl MyCreateWnd(void* pSelf, void* pClass, DWORD& a3, DWORD a4, DWORD a5)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	//printf("ret addr for create wnd 0x%x\n", dwRetAddr);

	if (dwRetAddr == 0x00810CD0)
	{
		void* pRes = pfnCreateWnd(pSelf, pClass, a3, a4, a5);
		lstCosStatusWndPtrs.push_back(pRes);

		return pRes;
	}
	return pfnCreateWnd(pSelf, pClass, a3, a4, a5);
}

void* __fastcall MyCIFCOSStatus_Destroy(void* pWnd, void* /* dummy edx */, BYTE a2)
{
	try
	{
		lstCosStatusWndPtrs.remove_if([pWnd](void* pItem)
			{
				return pWnd == pItem;
			});
	}
	catch (...)
	{
		printf("ex in %s\n", __FUNCTION__);
	}

	return pfnCIFCOSStatus_Destroy(pWnd, a2);
}

void CMapHider::Initialize()
{
	//Map is visible by default
	s_bMakeVisible = true;

	s_pfnCNIFWorldMap_Toggle = reinterpret_cast<FN_CNIFWORLDMAP_TOGGLE>(FN_CNIFWORLDMAP_TOGGLE_OFFSET);
	s_pfnCICCharactor_UpdatePos = reinterpret_cast<FN_CICHARACTER_UPDATE_POS>(FN_CICCHARACTOR_UPDATE_POS_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCNIFWorldMap_Toggle, CMapHider::MyCNIFWorldMap_Toggle);
	DetourAttach(&(PVOID&)s_pfnCICCharactor_UpdatePos, CMapHider::MyCICCharactor_UpdatePos);

	//DetourAttach(&(PVOID&)pfnGetResObj, MyIrmGetResObj);
	DetourAttach(&(PVOID&)pfnCreateWnd, MyCreateWnd);
	DetourAttach(&(PVOID&)pfnCIFCOSStatus_Destroy, MyCIFCOSStatus_Destroy);
	DetourAttach(&(PVOID&)pfnCOSStatus_Reposition, MyCIFStatus_Reposition);

	DetourTransactionCommit();
}


void CMapHider::SetVisible(bool bVisible, bool bForce)
{
	bool bStateChanged = (s_bMakeVisible != bVisible)|| bForce;

	if (!bStateChanged && !bForce)
		return;

	s_bMakeVisible = bVisible;
	
	CIRMManager* pIRM = g_pCGInterface->GetIRMManager();

	if (pIRM == NULL)
		return;

	CIFMinimap* pMiniMap = pIRM->GetResObj<CIFMinimap>(10, 1);

	//Hide the COS manager (pet icons ..)
	CIFCOSManager* pCosManager = pIRM->GetResObj<CIFCOSManager>(39, 1);

	if (pCosManager == NULL)
		return;

	if (pMiniMap != NULL)
		reinterpret_cast<void(__thiscall*)(CIFMinimap*, bool)>(0x00652B70)(pMiniMap, bVisible);


	MyCIFStatus_Reposition(pCosManager, NULL);

	//Only need to make the minimap & cos status wnd visible... the world map is toggled by player key or mouse press..
	if (bVisible)
		return;

	CIRMManager* pOtherIRM = reinterpret_cast<CIRMManager*>(0x115DD40);
	if (pOtherIRM != NULL)
		return;

	CIFWorldMap* pWorldMap = reinterpret_cast<CIFWorldMap * (__thiscall*)(CIRMManager*, int)>(0x00469020)(pOtherIRM, 28);
	if(pWorldMap != NULL)
		reinterpret_cast<void(__thiscall*)(CIFWorldMap*, bool)>(0x00624550)(pWorldMap, bVisible);
}

int __fastcall CMapHider::MyCNIFWorldMap_Toggle(CIFWorldMap* pSelf, void* /* dummy edx */)
{
	if (!s_bMakeVisible)
	{
		//printf("s_bMakeVisible == false, block map wnd\n");
		return 0;
	}

	return s_pfnCNIFWorldMap_Toggle(pSelf);
}


bool filterMsgReceived = false;

//on spawn
void CMapHider::HandleFilterMsg(CMsgStreamBuffer* pMsg)
{
	auto nCount = pMsg->Read<int>();

	for (int i = 0; i < nCount; i++)
	{
		auto wRegionID = pMsg->Read<WORD>();
		CRefDataManager::AddHideMapRegion(wRegionID);
	}

	//needed?
	if (g_pCICPlayer != NULL)
	{
		WORD wRegionID = MEMUTIL_READ_BY_PTR_OFFSET(g_pCICPlayer, 0x7C, WORD);

		if (!CRefDataManager::IsHideMapRegion(wRegionID))
			CMapHider::SetVisible(true, true);
		else CMapHider::SetVisible(false, true);
	}
}

int __fastcall CMapHider::MyCICCharactor_UpdatePos(CICCharactor* pSelf, void* /* dummy edx */, int a2)
{
	if ((CICPlayer*)pSelf != g_pCICPlayer)
		return s_pfnCICCharactor_UpdatePos(pSelf, a2);

	WORD wOldRegionID = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x7C, WORD);

	int res = s_pfnCICCharactor_UpdatePos(pSelf, a2);
	//*(DWORD*)0 = 0xDEADBEEF;

	WORD wRegionID = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x7C, WORD);
	
	if (wOldRegionID != wRegionID)
	{
		if (!CRefDataManager::IsHideMapRegion(wRegionID))
			CMapHider::SetVisible(true, true);
		else CMapHider::SetVisible(false, true);
	}
	
	return res;
}