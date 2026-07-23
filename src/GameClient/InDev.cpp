#include "pch.h"
#include "InDev.h"
#include <d3d9.h>
#include <chrono>
#include "RemodelUtility.h"
#include "MemoryUtility.h"
#include "MsgStreamBuffer.h"
#include "IFStall.h"
#include "UiCommon.h"
#include "IFEdit.h"
#include "IFMessageBox.h"
#include "IFStatic.h"
#include "RefDataManager.h"
#include "ICPlayer.h"

CInDev::FN_CRTGEOMETRY_FN1_UNK CInDev::s_pfnCRTGeometry_Fn1_Unk;
CInDev::FN_CCOMPOUNDOBJ_FUNC_14 CInDev::s_pfnCCompoundObj_Fn14_Unk;
CInDev::FN_CMSGSTREAMBUFFER_READ CInDev::s_pfnCMsgStreamBuffer_Read;
CInDev::FN_SETOPTIMIZECLOTH CInDev::s_pfnSetOptimizeCloth;
CInDev::FN_SETOPTIMIZECLOTH_APPLY CInDev::s_pfnSetOptimizeClothApply;
CInDev::FN_GET_CICPLAYER_BY_GID CInDev::s_pfnGetCICPlayerByGameID;
CInDev::FN_ON_SPAWN_REFRESH CInDev::s_pfnOnSpawnRefresh;
CInDev::FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT CInDev::s_pfnProcessItemEquipEffect;
CInDev::FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT CInDev::s_pfnProcessItemUnquipEffect;
CInDev::FN_UI_DISPATCH_COMMAND_RELATED CInDev::s_pfnUiDispatchCommand;
CInDev::FN_UI_DISPATCH_ACTION_BUTTON_PRESS CInDev::s_pfnUiDispatchActionCommand;

__INDEV_HIDE_CLOTHES_REGION_IDS_LST CInDev::s_lstHideClothesRegionIDs;

#define CRTGEOMETRY_FN1_UNK_OFFSET					0x00C39F70
#define CCOMPOUNDOBJ_FN14_UNK_OFFSET				0x00C33230
#define CMSGSTREAMBUFFER_READ_OFFSET				0x004F7220
#define SETOPTIMIZECLOTH_FN_OFFSET					0x00A60F90
#define SETOPTIMIZECLOTH_APPLY_FN_OFFSET			0x00A61C60
#define GET_CICPLAYER_BY_GAME_ID_FN_OFFSET			0x009C3220
#define ON_SPAWN_REFRESH_FN_OFFSET					0x009D70B0 //IGIDObject::Func_30 CICPlayer::Func_25

#define NET_PROCESS_ITEM_EQUIP_EFFECT_FN_OFFSET		0x008A9260
#define NET_PROCESS_ITEM_UNEQUIP_EFFECT_FN_OFFSET	0x008A9560

//Not a func, direct addr
#define CURRENT_REGION_ID_OFFSET					0x00EEF68C

#define UI_DISPATCH_COMMAND_FN_OFFSET				0x00B92540

#define UI_DISPATCH_ACTION_COMMAND_FN_OFFSET		0x00793B00


class CICPlayer;
class CGame;

#define g_pCICPlayer (*((CICPlayer**)0x00EEF5EC))
#define g_pCGame	(*((CICPlayer**)0x00EECE80))

//Used to find out what is the object type right now.
//Can also call first vft func with LPCSTR& res to get type name of obj
#define CICPLAYER_VFT_ADDR	0x00DE2C24
#define CICUSER_VFT_ADDR	0x00DE2E7C

#define HIDE_CLOTHES_CLOTH_ID_FOR_SELF		3
#define HIDE_CLOTHES_CLOTH_ID_FOR_OTHERS	4

#define CURRENT_REGION_ID \
	*(__int16*)(0x00EEF68C)

void CInDev::Setup()
{
	s_pfnCRTGeometry_Fn1_Unk = reinterpret_cast<FN_CRTGEOMETRY_FN1_UNK>(CRTGEOMETRY_FN1_UNK_OFFSET);
	s_pfnCCompoundObj_Fn14_Unk = reinterpret_cast<FN_CCOMPOUNDOBJ_FUNC_14>(CCOMPOUNDOBJ_FN14_UNK_OFFSET);
	s_pfnCMsgStreamBuffer_Read = reinterpret_cast<FN_CMSGSTREAMBUFFER_READ>(CMSGSTREAMBUFFER_READ_OFFSET);
	s_pfnSetOptimizeCloth = reinterpret_cast<FN_SETOPTIMIZECLOTH>(SETOPTIMIZECLOTH_FN_OFFSET);
	s_pfnSetOptimizeClothApply = reinterpret_cast<FN_SETOPTIMIZECLOTH_APPLY>(SETOPTIMIZECLOTH_APPLY_FN_OFFSET);
	s_pfnGetCICPlayerByGameID = reinterpret_cast<FN_GET_CICPLAYER_BY_GID>(GET_CICPLAYER_BY_GAME_ID_FN_OFFSET);
	s_pfnOnSpawnRefresh = reinterpret_cast<FN_ON_SPAWN_REFRESH>(ON_SPAWN_REFRESH_FN_OFFSET);
	s_pfnProcessItemEquipEffect = reinterpret_cast<FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT>(NET_PROCESS_ITEM_EQUIP_EFFECT_FN_OFFSET);
	s_pfnProcessItemUnquipEffect = reinterpret_cast<FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT>(NET_PROCESS_ITEM_UNEQUIP_EFFECT_FN_OFFSET);
	s_pfnUiDispatchCommand = reinterpret_cast<FN_UI_DISPATCH_COMMAND_RELATED>(UI_DISPATCH_COMMAND_FN_OFFSET);
	s_pfnUiDispatchActionCommand = reinterpret_cast<FN_UI_DISPATCH_ACTION_BUTTON_PRESS>(UI_DISPATCH_ACTION_COMMAND_FN_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCRTGeometry_Fn1_Unk, CInDev::MyCRTGeometry_Fn1_Unk);
	DetourAttach(&(PVOID&)s_pfnCCompoundObj_Fn14_Unk, CInDev::MyCCompoundObj_Fn14_Unk);
	//DetourAttach(&(PVOID&)s_pfnCMsgStreamBuffer_Read, CInDev::MyCMsgStreamBuffer_Read);
	//DetourAttach(&(PVOID&)s_pfnOnSpawnRefresh, CInDev::MyOnSpawnRefresh);
	//DetourAttach(&(PVOID&)s_pfnProcessItemEquipEffect, CInDev::MyOnProcessItemEquipEffect);
	//DetourAttach(&(PVOID&)s_pfnProcessItemUnquipEffect, CInDev::MyOnProcessItemUnequipEffect);
	DetourAttach(&(PVOID&)s_pfnUiDispatchCommand, MyUiDispatchCommand);
	DetourAttach(&(PVOID&)s_pfnUiDispatchActionCommand, MyUiDispatchActionCommand);
	DetourTransactionCommit();

	//s_lstHideClothesRegionIDs.push_back(25000);
}

//Returns direct3d texture or smth ?
void* __fastcall CInDev::MyCRTGeometry_Fn1_Unk(CRTGeometry* pSelf, void* /* dummy edx*/, int a2)
{
	void* res = NULL;

	try
	{
		res = s_pfnCRTGeometry_Fn1_Unk(pSelf, a2);
	}
	catch (...)
	{
		//MessageBoxA(0, "Exception occoured in CRTGeometry handler.", "Error", MB_OK);
	}


	return res;
}

double __fastcall CInDev::MyCCompoundObj_Fn14_Unk(void* pSelf, void* /* dummy edx */, int a2, int a3, float a4)
{
	double res = 0.0;
	try
	{
		res = s_pfnCCompoundObj_Fn14_Unk(pSelf, a2, a3, a4);
	}
	catch (...)
	{
		//MessageBoxA(0, "Exception on CCompoundObj::Func_14 !", "Error", MB_OK);
	}
	return res;
}

size_t _fastcall CInDev::MyCMsgStreamBuffer_Read(CMsgStreamBuffer* pMsg, void* /* dummy edx */, void* dest, size_t count)
{
	size_t res = 0;

	char szHeaderBuf[1024];
	ZeroMemory(szHeaderBuf, sizeof(szHeaderBuf));

	//pMsg->Seek(5);

	if ((pMsg->GetRemainRead() < count))
	{
		sprintf(szHeaderBuf,
			"RetAddr = 0x%x, MsgID = 0x%x, Length = %d, Offset = %d, RemainRead = %d, Trying to read %d bytes\n",
			REMODEL_GET_RETURN_ADDRESS(), pMsg->GetID(), pMsg->GetLength(), pMsg->GetOffset(), pMsg->GetRemainRead(), count);

		auto now = std::chrono::system_clock::now();
		time_t time_now = std::chrono::system_clock::to_time_t(now);
		tm local_tm = *localtime(&time_now);

		char szFileName[256];
		ZeroMemory(szFileName, sizeof(szFileName));
		sprintf(szFileName, "%d-%d-%d_%d-%d-%d_pid_%d_dmp.txt",
			local_tm.tm_mday, local_tm.tm_mon + 1, local_tm.tm_year + 1900,
			local_tm.tm_hour, local_tm.tm_min, local_tm.tm_min,
			GetCurrentProcessId());


		std::ofstream file(szFileName);
		file << szHeaderBuf << std::endl;
		file.close();

		MessageBoxA(0, szHeaderBuf, "Debug", MB_OK);
		ExitProcess(0);

	}


	res = s_pfnCMsgStreamBuffer_Read(pMsg, dest, count);
	return res;
}

void CInDev::SetOptimizeCloth(int nClothID)
{
	CInDev::SetOptimizeCloth(g_pCICPlayer, nClothID);
}

void CInDev::SetOptimizeCloth(CICPlayer* pPlayer, int nClothID)
{
	CObjCharacter* pChar = MEMUTIL_READ_BY_PTR_OFFSET(pPlayer, 0x9C, CObjCharacter*);
	printf("pChar = 0x%p\n", pChar);
	s_pfnSetOptimizeCloth(pChar, nClothID);
	s_pfnSetOptimizeClothApply(pChar);
}

//NOTE: You need to check if the returned CICPlayer ptr is null.
CICPlayer* CInDev::GetPlayerByGameID(DWORD dwGameID)
{
	return s_pfnGetCICPlayerByGameID(dwGameID);
}

void* _stdcall CInDev::MyOnSpawnRefresh(void* pSelf)
{
	void* res = s_pfnOnSpawnRefresh(pSelf);
	printf("%s entered\n", __FUNCTION__);

	//CInDev::ApplyHideNameClothes((CICPlayer*)pSelf);
	
	return 	res;
}

__int16 CInDev::GetCurRegionID()
{
	if (g_pCICPlayer != NULL && g_pCGame != NULL)
		return *(__int16*)(CURRENT_REGION_ID_OFFSET);
	return 0;
}

void CInDev::ClearHideClothesRegions()
{
	s_lstHideClothesRegionIDs.clear();
}

void CInDev::AddHideClothesRegion(__int16 id)
{
	s_lstHideClothesRegionIDs.push_back(id);
}

bool CInDev::IsHideClothesRegion(__int16 id)
{
	__INDEV_HIDE_CLOTHES_REGION_ID_LST_IT it =
		std::find(s_lstHideClothesRegionIDs.begin(), s_lstHideClothesRegionIDs.end(),
			id);
	return it != s_lstHideClothesRegionIDs.end();
}

void CInDev::ApplyHideNameClothes(CICPlayer* pObj)
{
	DWORD dwVftAddr = *(DWORD*)(pObj);
	//CICPlayer = the current player (own), CICUser = other players.
	if (dwVftAddr == CICPLAYER_VFT_ADDR || dwVftAddr == CICUSER_VFT_ADDR)
	{
		printf("Valid VFT !\n");

		CICPlayer* pPlayer = (CICPlayer*)(pObj);
		if (CInDev::IsHideClothesRegion(CURRENT_REGION_ID))
		{
			if (pPlayer == g_pCICPlayer)
			{
				printf("ClothUp for own pc\n");
				CInDev::SetOptimizeCloth(pPlayer, HIDE_CLOTHES_CLOTH_ID_FOR_SELF);
			}
			else
			{
				printf("ClothUp for other pc\n");
				CInDev::SetOptimizeCloth(pPlayer, HIDE_CLOTHES_CLOTH_ID_FOR_OTHERS);
			}
		}
	}
	else
	{
		printf("Invalid VFT ? vft = 0x%x\n", dwVftAddr);
	}
}

void* __stdcall CInDev::MyOnProcessItemEquipEffect(CMsgStreamBuffer* pMsg)
{
	DWORD dwPlayerGID = pMsg->Read<DWORD>();
	pMsg->Seek(0);

	void* res = s_pfnProcessItemEquipEffect(pMsg);

	CICPlayer* pPlayer = CInDev::GetPlayerByGameID(dwPlayerGID);
	CInDev::ApplyHideNameClothes(pPlayer);
	printf("%s - applied\n", __FUNCTION__);

	return res;
}

void* __stdcall CInDev::MyOnProcessItemUnequipEffect(CMsgStreamBuffer* pMsg)
{
	DWORD dwPlayerGID = pMsg->Read<DWORD>();
	pMsg->Seek(0);

	void* res = s_pfnProcessItemUnquipEffect(pMsg);

	CICPlayer* pPlayer = CInDev::GetPlayerByGameID(dwPlayerGID);
	CInDev::ApplyHideNameClothes(pPlayer);
	printf("%s - applied\n", __FUNCTION__);
	return res;
}


int __cdecl CInDev::MyUiDispatchCommand(int a1, int a2, int a3, void* pfn, int a5, int a6, int a7, DWORD* a8, int a9)
{
#define ADHOC_CREATE_AND_SHOW_STALL_NAME_MSGBOX_FN_OFFSET 0x006BA8F0

	int nRes = 0;

	if (a9 == 12)
	{
		//Stall change name msg box open
		if ((DWORD)pfn == ADHOC_CREATE_AND_SHOW_STALL_NAME_MSGBOX_FN_OFFSET)
		{
			if (CIFStall::GetIsCreateLocked())
				return 0;

			nRes = s_pfnUiDispatchCommand(a1, a2, a3, pfn, a5, a6, a7, a8, a9);

			std::wstring strPrevStallName = CIFStall::GetLastName();
			if (strPrevStallName.length() == 0)
				return nRes;

			CIFStall* pStall = CIFStall::GetInstance();

			if (pStall != NULL)
			{
				CIFMessageBox* pMsgBox = pStall->GetMessageBox();
				CIFEdit* pEdit = pMsgBox->GetEdit();
				pEdit->SetText(strPrevStallName.c_str());
			}

			return nRes;
		}
	}

	nRes = s_pfnUiDispatchCommand(a1, a2, a3, pfn, a5, a6, a7, a8, a9);

#ifdef __ENABLE_OUTPUT__FOR_UI_DISPATCH__
	switch (a9)
	{
		
		//mouse?
	case 12:
		printf("%s - pfn = 0x%p case 12\n", __FUNCTION__, pfn, a9);
		break;
		//keypress?
	
	case 16:
		printf("%s - pfn = 0x%p case 16\n", __FUNCTION__, pfn, a9);
		break;
		//duno
	case 10:
		break;
	default:
		printf("%s - pfn = 0x%p case %d\n", __FUNCTION__, pfn, a9);
	}
#endif
	return nRes;
}

//_ecx = g_CGInterface, a2 = control id ? a3 = action id (1005 for autoselect)

void __fastcall CInDev::MyUiDispatchActionCommand(void* _ecx, void* /* dummy edx */, int a2, unsigned int a3)
{
	//printf("%s - ecx = %x, a2 = %d (0x%x), a3 = %d (0x%x)\n", __FUNCTION__, _ecx, a2, a2, a3, a3);

	

	//Open stall
	if (a3 == 1009)
	{
		if (CIFStall::GetIsCreateLocked())
			return;

		s_pfnUiDispatchActionCommand(_ecx, a2, a3);

		std::wstring strPrevStallName = CIFStall::GetLastName();
		if (strPrevStallName.length() == 0)
			return;

		CIFStall* pStall = CIFStall::GetInstance();

		if (pStall != NULL)
		{
			CIFMessageBox* pMsgBox = pStall->GetMessageBox();
			CIFEdit* pEdit = pMsgBox->GetEdit();
			pEdit->SetText(strPrevStallName.c_str());
		}

		return;
	}

	s_pfnUiDispatchActionCommand(_ecx, a2, a3);
}