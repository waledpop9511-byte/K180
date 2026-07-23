#include "pch.h"
#include "InDevelopment.h"
#include "IGObj.h"

CInDevelopment g_InDevelopment;

class CAsyncJobManagerForPC;
class CParam;
class IGObj;

IGObj* pObject						= NULL;
CParam* pParam						= NULL;
WORD wParamID						= 0;
float fValue						= 0.0f;

const DWORD cdwSetParamHookAddr		= 0x004B3518;
const DWORD cdwSetParamJumpback		= 0x004B3520;

void __stdcall MySetParam()
{
	if (wParamID != 0)
		return;

	try
	{
		DWORD dwValue = *(DWORD*)pParam;
		CParam* pParam = (CParam*)dwValue;


		if (pObject->IsPC() || pObject->IsPet())
		{
			//printf("patch param %d -> %.3f for %s\n", wParamID, fValue, pObject->GetCodeName());
			//LOG_WRITE(LOG_NORMAL, "%f", MEMUTIL_READ_BY_PTR_OFFSET(pParam, 0x1c, float));
			//LOG_WRITE(LOG_NORMAL, "%f", MEMUTIL_READ_BY_PTR_OFFSET(pParam, 0x20, float));
			//LOG_WRITE(LOG_NORMAL, "%f", MEMUTIL_READ_BY_PTR_OFFSET(pParam, 0x24, float));
			printf("pParam = 0x%x\n", pParam);
			//MEMUTIL_WRITE_BY_PTR_OFFSET(pParam, 0x1c, float, fValue);
			MEMUTIL_WRITE_BY_PTR_OFFSET(pParam, 0x1c, float, fValue);
			MEMUTIL_WRITE_BY_PTR_OFFSET(pParam, 0x24, float, 150.0f);
			//printf("Patch max lvl for %s, %f %f!!!!\n", pObject->GetCodeName(), fValue, 150.0f);
		}
	}
	catch (...)
	{
		printf("ex\n");
	}
}

__declspec(naked) void IL_OnSetParam()
{
	__asm mov pObject, ebx;
	__asm mov pParam, eax;
	__asm mov wParamID, di;

	__asm push eax;
	__asm mov eax, dword ptr[esp + 0x10]; //[esp+0xc], but 0xC + 4 coz push ? 
	__asm mov fValue, eax;
	__asm pop eax;

	//emulate orig code start
	__asm fld dword ptr ss:[esp + 0xC] ;
	__asm mov eax, dword ptr ss: [esp + 0x08] ;
	//emulate orig code end

	__asm pushad;
	__asm pushfd;
	__asm call MySetParam;
	__asm popfd;
	__asm popad;

	__asm jmp cdwSetParamJumpback;
}

void CInDevelopment::Initialize()
{

	return;

	MEMUTIL_NOP(0x004B3518, 8);
	MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)cdwSetParamHookAddr, (uintptr_t)&IL_OnSetParam);
}