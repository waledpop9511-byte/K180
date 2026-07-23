#include "pch.h"
#include "MyPetMgr.h"
#include "IGObj.h"
#include "GObjPC.h"
#include "GObjPC_COSManager.h"
#include "RefDataManager.h"
#include "STypeID.h"

CMyPetMgr g_MyPetMgr;
class CRefObjChar;
class CharData;

typedef IGObj* (__stdcall* FN_CGObjPC_COSManager_SpawnPet)(CGObjPC_COSManager* pPC, CRefObjChar* pRefObjChar, CharData* pCharData, BYTE btType);
FN_CGObjPC_COSManager_SpawnPet pfnCGObjPC_COSManager_SpawnPet;

IGObj* __stdcall MyCGObjPC_SpawnPet(CGObjPC_COSManager* pSelf, CRefObjChar* pRefObjChar, CharData* pCharData, BYTE btType)
{
	CGObjPC* pOwnerPC = pSelf->m_pPC;
	SPosInfo posInfo;
	pOwnerPC->GetPosInfo(posInfo);

	if (posInfo.wRegionID == 25000)
		return NULL;

	return pfnCGObjPC_COSManager_SpawnPet(pSelf, pRefObjChar, pCharData, btType);
#if 0
	int nRefObjID = MEMUTIL_READ_BY_PTR_OFFSET(pRefObjChar, 0x08, int);
	STypeID tid(MEMUTIL_READ_BY_PTR_OFFSET(pRefObjChar, 0x80, WORD));
	BYTE tid1 = tid.GetFirstGroup();
	BYTE tid2 = tid.GetSecondGroup();
	BYTE tid3 = tid.GetThirdGroup();
	BYTE tid4 = tid.GetFourthGroup();

	// 3 2 == horse
	// 3 3 == attack pet
	// 3 4 == grab pet
	// 
	// transport tid 4 varies on its 'grade'
	if (tid3 == 3 && tid4 == 4)  //this is for grab pets
	{
		if (posInfo.wRegionID == 25000)
		{
			LOG_WRITE(LOG_WARNING, "pPC = 0x%x pRefObjChar = 0x%x, pCharData = 0x%x, btType = 0x%x, from 0x%x\n",
				pSelf, pRefObjChar, pCharData, btType, REMODEL_GET_RETURN_ADDRESS());
			return NULL;
		}
	}

	return pfnCGObjPC_COSManager_SpawnPet(pSelf, pRefObjChar, pCharData, btType);
#endif
}

void CMyPetMgr::Initialize()
{
	pfnCGObjPC_COSManager_SpawnPet = reinterpret_cast<FN_CGObjPC_COSManager_SpawnPet>(0x004FBAE0);
	//DetourTransactionBegin();
	//DetourAttach(&(PVOID&)pfnCGObjPC_COSManager_SpawnPet, MyCGObjPC_SpawnPet);
	//DetourTransactionCommit();
}