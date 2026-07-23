#include "pch.h"
#include "IFSlotWithHelp.h"
#include "SOItem.h"
#include "GlobalDataManager.h"
#include "GInterface.h"
#include "RefDataManager.h"


//Defs for CIFSlotWithHelp
CIFSlotWithHelp::FN_MAKE_BUBBLE CIFSlotWithHelp::s_pfnMakeBubble;
CIFSlotWithHelp::FN_SHOW_GWND CIFSlotWithHelp::s_pfnShowGWnd;
CIFSlotWithHelp::FN_UPDATE_LOCATION CIFSlotWithHelp::s_pfnUpdateLocation;
CIFSlotWithHelp::FN_ON_RIGHT_CLICK CIFSlotWithHelp::s_pfnOnRightClick;
const DWORD dwRightClickHookAddr =			0x006765C4;
const DWORD dwRightClickHookOrigJmpback =	0x006765CC;
const DWORD dwRightClickEnsureAddr =		0x00676A09;

/*
* state-> eax = CSOItem*
006765C4 | 8BD8                          | MOV EBX,EAX                                                                                 |
006765C6 | 33FF                          | XOR EDI,EDI                                                                                 | edi:"|TÞ"
006765C8 | 807B 28 00                    | CMP BYTE PTR DS:[EBX+28],0                                                                  |
*/

bool __stdcall IsItemUseConfirmNeeded(CSOItem* pItem)
{
	if (pItem == NULL)
		return false;

	SGenericObjectData* pData = g_CGlobalDataManager->GetGenericObjectDataByID(pItem->GetObjectID());
	if (pData == NULL)
		return false;

	return CRefDataManager::IsAskItemBeforeUseID(pData->dwRefObjID);
}

__declspec(naked) void IL_OnRightClickHook()
{
	__asm pushad;
	__asm pushfd;

	//CSOItem*
	__asm push eax;
	__asm call IsItemUseConfirmNeeded;
	__asm cmp al, 1; //mod needed (ask to ensure player wants to use item)
	__asm je IS_MOD_NEEDED;

	//not jumped (no logic mod needed), cleanup & orig code replaced by hook code
	__asm popfd; //Otherwise, cleanup & run orig code..
	__asm popad;

	//orig code begin
	__asm mov ebx, eax;
	__asm xor edi, edi;
	__asm cmp byte ptr ds : [ebx + 0x28] , 0;
	//orig code end

	__asm jmp dwRightClickHookOrigJmpback;

IS_MOD_NEEDED:
	__asm popfd;
	__asm popad;
	__asm jmp dwRightClickEnsureAddr;
}



void CIFSlotWithHelp::Setup()
{
	s_pfnMakeBubble = reinterpret_cast<FN_MAKE_BUBBLE>(MAKE_BUBBLE_FN_OFFSET);
	s_pfnShowGWnd = reinterpret_cast<FN_SHOW_GWND>(SHOW_GWND_FN_OFFSET);
	s_pfnUpdateLocation = reinterpret_cast<FN_UPDATE_LOCATION>(UPDATE_LOCATION_FN_OFFSET);
	s_pfnOnRightClick = reinterpret_cast<FN_ON_RIGHT_CLICK>(ON_RIGHT_CLICK_FN_OFFSET);

	MEMUTIL_SETUP_HOOK(E_MEMUTIL_HOOK_TYPE::LONG_JUMP, (uintptr_t)dwRightClickHookAddr, (uintptr_t)IL_OnRightClickHook);
}

