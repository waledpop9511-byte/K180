#include "pch.h"
#include "ParamCustoms.h"
#include "GObjPC.h"

#include "../SilkCommonLib/MemoryUtility.h"

//NOTE: Not yet used, just some test stuff.

const DWORD APPLY_HWAN_PARAM_BOOST_ENABLE_HOOK_OFFSET		= 0x004AAF80;
const DWORD APPLY_HWAN_PARAM_BOOST_DISABLE_HOOK_OFFSET		= 0x004AB060;
const DWORD RESET_PARAM_FN_CALL_OFFSET						= 0x004B3570;
const DWORD SET_PARAM_FN_CALL_OFFSET						= 0x004B3510;
const DWORD CGOBJPC_UPDATE_MOVEMENT_SPEED_FN_OFFSET			= 0x004AA410;

typedef double(__thiscall* FN_CGOBJPC_UPDATE_MOVEMENT_SPEED)(CGObjPC* pPC);
FN_CGOBJPC_UPDATE_MOVEMENT_SPEED pfnCGObjPC_UpdateMovementSpeed;

class CGObjPC;
class CAsyncJobManager_CGObjPC;

#pragma optimize( "", off )

//type 3 for float.. see this later.
void __stdcall ResetParam(CGObjPC* pPC, DWORD dwParamID, DWORD dwParamType)
{
	CAsyncJobManager_CGObjPC* pAJM = MEMUTIL_READ_BY_PTR_OFFSET(pPC, 0x1EC, CAsyncJobManager_CGObjPC*);

	__asm pushad;
	__asm pushfd;
	
	__asm push dwParamType;
	__asm push dwParamID;
	__asm mov edi, pAJM;
	__asm call RESET_PARAM_FN_CALL_OFFSET;

	__asm popfd;
	__asm popad;
}

void __stdcall SetParam_Float(CGObjPC* pPC, DWORD dwParamID, DWORD dwType1, DWORD dwType2, float fltValue)
{
	//need a copy, because otherwise compiler messes stuff up..
	DWORD dwCopy = (DWORD)pPC;
	dwCopy += 0x1EC;

	//FUCKING compiler bs ... breaking my stuff so i need to do weird stuff
	//DWORD dwAddr = (DWORD)(pPC + 0x1EC);

	__asm pushad;
	__asm pushfd;

	__asm push fltValue;
	__asm push dwType2; //dunno about this one yet
	__asm push dwType1; //paramType = float
	__asm mov esi, dwCopy;
	__asm mov edi, dwParamID;
	__asm call SET_PARAM_FN_CALL_OFFSET;

	__asm popfd;
	__asm popad;
}

#pragma optimize( "", on )

void __stdcall MyApplyHwanParamBoostEnable(CGObjPC* pPC, DWORD dwParamCode, float fParamValue)
{
	//CAsyncJobMgr ptr should not really be needed, we can get it on our own..
	
	LOG_WRITE(LOG_WARNING, "%s entered, pPC = 0x%p, dwParamCode = 0x%x, fParamValue = %f",
		__FUNCTION__, pPC, dwParamCode, fParamValue);

	if (dwParamCode == 'DABR') //|| dwParamCode == 'SPDU')
	{
		float fNeg = -fParamValue;

		SetParam_Float(pPC, 174, 2, 3, fNeg);
		SetParam_Float(pPC, 175, 2, 3, fNeg);
		SetParam_Float(pPC, 176, 2, 3, fNeg);
		SetParam_Float(pPC, 177, 2, 3, fNeg);
		LOG_WRITE(LOG_WARNING, "%s - update DARB params", __FUNCTION__);
	}

	if (dwParamCode == 'SPDU')
	{
		SetParam_Float(pPC, 23, 3, 0, 100.00f);
		SetParam_Float(pPC, 24, 3, 0, 100.00f);

		pfnCGObjPC_UpdateMovementSpeed(pPC);

		LOG_WRITE(LOG_WARNING, "%s - updated SPDU params", __FUNCTION__);
	}
}

void __stdcall MyApplyHwanParamBoostDisable(CGObjPC* pPC, DWORD dwParamCode)
{
	LOG_WRITE(LOG_WARNING, "%s entered, pPC = 0x%p, dwParamCode = 0x%x", __FUNCTION__, pPC, dwParamCode);

	if (dwParamCode == 'DABR')// || dwParamCode == 'SPDU')
	{
		//I think better name for this param is switch neg ?
		ResetParam(pPC, 174, 3);
		ResetParam(pPC, 175, 3);
		ResetParam(pPC, 176, 3);
		ResetParam(pPC, 177, 3);

		LOG_WRITE(LOG_WARNING, "%s - resetted DABR params", __FUNCTION__);
	}

	if (dwParamCode == 'SPDU')
	{
		SetParam_Float(pPC, 23, 3, 0, 100.00f);
		SetParam_Float(pPC, 24, 3, 0, 100.00f);

		//This is also 'needed' when we add hwan params (when zerk started, but its done by external code there)
		pfnCGObjPC_UpdateMovementSpeed(pPC);
		LOG_WRITE(LOG_WARNING, "%s - reseted SPDU params", __FUNCTION__);
	}
}

__declspec(naked) void IL_MyOnApplyHwanLevelParam()
{
	//eax = pszParamName
	//ecx = nParamID
	//stack = fParamValue


	__asm pushad;
	__asm pushfd;

	//Coz pushfd etc.. need to add some 
	__asm push dword ptr[esp + 0x28];//fParamValue , esp + 12
	__asm push eax; //szParamName (char arr, fixed size, 4 chars)
	__asm push esi; //pCGObjPC

	__asm call MyApplyHwanParamBoostEnable;

	__asm popfd;
	__asm popad;

	//restore stack, because float was pushed to it (the fParamValue)
	__asm retn 4;
}

__declspec(naked) void IL_MyOnDisableHwanLevelParam()
{
	__asm pushad;
	__asm pushfd;

	__asm push eax; //dwParamCode
	__asm push ebx; //pPC
	__asm call MyApplyHwanParamBoostDisable;

	__asm popfd;
	__asm popad;

	__asm ret;
}


void CParamCustoms::Setup()
{
	pfnCGObjPC_UpdateMovementSpeed = reinterpret_cast<FN_CGOBJPC_UPDATE_MOVEMENT_SPEED>(
		CGOBJPC_UPDATE_MOVEMENT_SPEED_FN_OFFSET
		);

	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, 
		APPLY_HWAN_PARAM_BOOST_ENABLE_HOOK_OFFSET,
		reinterpret_cast<uintptr_t>(IL_MyOnApplyHwanLevelParam));

	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LONG_JUMP,
		APPLY_HWAN_PARAM_BOOST_DISABLE_HOOK_OFFSET,
		reinterpret_cast<uintptr_t>(IL_MyOnDisableHwanLevelParam));

}