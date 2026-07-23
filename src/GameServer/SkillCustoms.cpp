#include "pch.h"
#include "SkillCustoms.h"
#include "GObjPC.h"
#include "IGObj.h"
#include "MsgStreamBuffer.h"
#include "RefDataManager.h"

const DWORD cdwCGObjChar_HandleObjActionMsg_Jumpback = 0x004B21E6;

BOOL __stdcall HandleObjActionReq(CGObjPC* pPC, CMsgStreamBuffer* pMsg)
{
	//printf("%s - pPC = 0x%p, pMsg = 0x%p, MsgID = 0x%x\n",
	//	__FUNCTION__, pPC, pMsg, pMsg->GetID());

	int nOldReadPos = pMsg->GetReadPos();
	BYTE btCmdType = pMsg->Read<BYTE>();
	if (btCmdType == 1)
	{
		BYTE btActionType = pMsg->Read<BYTE>();
		if (btActionType == 4)
		{
			int nRefSkillID = pMsg->Read<int>();

			SPosInfo posInfo;
			pPC->GetPosInfo(posInfo);

			bool bIsPlayerOnJob = pPC->GetJobState() != 4;

			if (CRefDataManager::IsSkillBlocked(posInfo.wRegionID, nRefSkillID, bIsPlayerOnJob))
			{
				//dunno why but jmx does this in original code, so, do it here too.
				//if this func returns TRUE that's done by the 'original' code, no need to do it 
				//before return TRUE.
				pMsg->SetReadPos(pMsg->GetWritePos());
				return FALSE;
			}
		}
	}

	pMsg->SetReadPos(nOldReadPos);
	return TRUE;
}


__declspec(naked) void MyOnCGObjChar_HandleObjActionMsg()
{
	__asm pushad;
	__asm pushfd;

	__asm push esi; //pMsg
	__asm push ecx; //pPC
	__asm call HandleObjActionReq;
	__asm cmp eax, TRUE; //FALSE = Block, TRUE = Pass-through
	__asm je PASS_THROUGH;

	__asm popfd;
	__asm popad;

	__asm ret 4;

PASS_THROUGH:
	__asm popfd;
	__asm popad;

	//begin orig
	__asm push ebp;
	__asm mov ebp, esp;
	__asm and esp, 0xFFFFFFF8;
	//end orig
	__asm jmp cdwCGObjChar_HandleObjActionMsg_Jumpback;
}

void CSkillCustoms::SetupSkillUseReqHook()
{
	CMemoryUtility::Nop(0x004B21E0, 6);
	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)0x004B21E0, (uintptr_t)MyOnCGObjChar_HandleObjActionMsg);
}