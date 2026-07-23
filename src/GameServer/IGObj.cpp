#include "pch.h"
#include "IGObj.h"
#include "GObjPC_COSManager.h"
#include "GObjPC.h"
#include "STypeID.h"
#include "Game.h"

IGObj* IGObj::GetOwner() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CD8, IGObj*);
}

CInstance* IGObj::GetInstance() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, CInstance*);
}

CRefObj* IGObj::GetRefObj() const
{
	CInstance* pInst = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInst, 0x18, CRefObj*);
}

CGStorage* IGObj::GetStorage(E_STORAGE_TYPE::Enum eStorageType) const
{
	CGStorage* pResult = NULL;

	if (eStorageType == E_STORAGE_TYPE::PC_STORAGE)
	{
		pResult = (CGStorage*)MEMUTIL_ADD_PTR(this, 0x1C10);
		return pResult;
	}
	else if (eStorageType == E_STORAGE_TYPE::AVATAR_INVENTORY)
	{
		pResult = (CGStorage*)MEMUTIL_ADD_PTR(this, 0x1C34);
		return pResult;
	}
	else if (eStorageType == E_STORAGE_TYPE::CHEST)
	{
		pResult = (CGStorage*)MEMUTIL_ADD_PTR(this, 0x1D74);
		return pResult;
	}
	else if (eStorageType == E_STORAGE_TYPE::COS_INVENTORY)
	{
		CGObjPC_COSManager& cosMgr = ((CGObjPC*)this)->GetCosManager();

		__MAP_GID_COSDATA_T mapPetData = cosMgr.GetPetData();
		__MAP_GID_COSDATA_IT it = mapPetData.begin();

		for (; it != mapPetData.end(); it++)
		{
			IGObj* pObject = it->second->pObject;
			if (pObject == NULL)
				continue;

			STypeID tid(pObject->GetTypeID());
			if (tid.IsGrabPet()) //or if is transport ?
			{
				pResult = pObject->GetStorage(E_STORAGE_TYPE::PC_STORAGE); //not sure, to check !.. mby diff MEMUTIL_ADD_PTR offset yay
				break;
			}
		}
	}
	else LOG_WRITE(LOG_ERROR, "Failed to get unknown storage type %d", eStorageType);


	return pResult;
}

BYTE IGObj::GetBattleState() const
{
	BYTE* pFlags = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x30, BYTE*);
	return pFlags[13]; 
}


void IGObj::CancelBuff(int nRefSkillID)
{
	const DWORD dwCancelBuffCallAddr = 0x0059F0C0;

	__asm pushad;
	__asm pushfd;

	//pSkillMgr -> EDX
	__asm mov edx, this;
	__asm add edx, 0xA30;

	//Call function
	__asm mov ebx, nRefSkillID;
	__asm mov eax, edx;
	__asm call dwCancelBuffCallAddr;

	__asm popfd;
	__asm popad;
}

void IGObj::SetParam(WORD wParamID, int eType1, int eType2, float fValue)
{
	const DWORD dwSetParamCallAddr = 0x004B3510;
	__asm pushad;
	__asm pushfd;

	__asm push fValue;
	__asm push eType2;
	__asm push eType1;
	__asm mov esi, this;
	__asm add esi, 0x1EC; //AsyncJobMgr
	__asm mov di, wParamID;
	__asm call dwSetParamCallAddr;

	__asm popfd;
	__asm popad;
}

//turn off pragma optimize if needed
CSkillManager* IGObj::GetSkillManager()
{
	return (CSkillManager*)MEMUTIL_ADD_PTR(this, 0xA30);
}
