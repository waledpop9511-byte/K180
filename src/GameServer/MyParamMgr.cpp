#include "pch.h"
#include "MyParamMgr.h"
#include "IGObj.h"
#include "Param.h"
#include "Skill.h"
#include <cmath>

CMyParamMgr g_MyParamMgr;
#define FN_SET_PARAM_OFFSET		0x004B3510

//todo: move to CParam or smth
struct E_PARAM_UPDATE_MODE
{
	enum Enum : int
	{
		SET_VALUE_DIRECT = 0,
		UNK_1 = 1, //never seen so far
		APPEND = 2, //append value to current param value
		SET_PERCENT = 3, //for example, zerk sets param 24 to 200% and then when ended sets to 100%
		COUNT

	};
};

const char* arrParamUpdateTypeText[] =
{
	"SET_VALUE_DIRECT",	//0
	"UNK_1",			//1
	"APPEND",			//2
	"SET_PERCENT"		//3 -> set, but including current value (using original), zerk sets to 200 then sets to 100 (probably that's set %)
};

struct SSetParamPair
{
	IGObj* pObject;
	CParam* pParams;
};

class CAsyncJobManagerForPC;
//pSKillActor is like scroll "skill" that is is used for example
typedef void(__stdcall* FN_CAsyncJobManager_SetParam)(E_PARAM_UPDATE_MODE::Enum eUpdateType, sSkillActor* pSkillActor, float fValue);
FN_CAsyncJobManager_SetParam pfnCAsyncJobManagerForPC_SetParam;


WORD wTmpParamID;
SSetParamPair* pTmpSelfPair;

void __stdcall MyCAsyncJobManager_SetParam(E_PARAM_UPDATE_MODE::Enum eUpdateType, sSkillActor* pSkillActor, float fValue)
{
	__asm mov wTmpParamID, di;
	__asm mov pTmpSelfPair, esi;

	__asm pushad;
	__asm pushfd;

	IGObj* pObject = pTmpSelfPair->pObject;

	if (wTmpParamID == GOBJ_PARAM::PARAM_MOVEMENT_SPEED)
	{
		if (pObject->IsPet() && pObject->IsCOS() && pObject->IsAttackableCOS())
		{
			CRefObj* pRefObj = pObject->GetRefObj();
			WORD wMovementSpeed = MEMUTIL_READ_BY_PTR_OFFSET(pRefObj, 0xE6, WORD);

			eUpdateType = E_PARAM_UPDATE_MODE::SET_VALUE_DIRECT;
			fValue = wMovementSpeed;
			LOG_WRITE(LOG_WARNING, "pObject = 0x%x, Value [new] %f, from 0x%x, update type %d", pObject, fValue, REMODEL_GET_RETURN_ADDRESS(), eUpdateType);
		}
	}

	__asm popfd;
	__asm popad;

	//Restore possibly corrupted register values
	__asm mov di, wTmpParamID;
	__asm mov esi, pTmpSelfPair;

	pfnCAsyncJobManagerForPC_SetParam(eUpdateType, pSkillActor, fValue);
}

void CMyParamMgr::Initialize()
{
	pfnCAsyncJobManagerForPC_SetParam = reinterpret_cast<FN_CAsyncJobManager_SetParam>(FN_SET_PARAM_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnCAsyncJobManagerForPC_SetParam, MyCAsyncJobManager_SetParam);
	DetourTransactionCommit();
}