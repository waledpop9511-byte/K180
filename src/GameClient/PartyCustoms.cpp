#include "pch.h"
#include "PartyCustoms.h"
#include "MemoryUtility.h"
#include "o_wstring.h"
#include "PartyRegDataMgr.h"
#include "RefDataManager.h"

CPartyCustoms::FN_PARTYREGDATAMGR_ADD_RECORD_OWN CPartyCustoms::s_pfnPartyDataMgr_AddRecordOwn;
CPartyCustoms::FN_PARTYREGDATAMGR_ADD_RECORD CPartyCustoms::s_pfnPartyDataMgr_AddRecord;
CPartyCustoms::FN_PARTYREGDATA_ADD_RECORD CPartyCustoms::s_pfnPartyRegData_AddRecord;
CPartyCustoms::FN_CIFPARTYMATCHREGISTER_CREATE CPartyCustoms::s_pfnCIFPartyMatch_Create;
CIFPartyMatchRegister* CPartyCustoms::s_pPartyMatchRegisterWnd;

#define FN_PARTYREGDATAMGR_ADD_RECORD_OWN_OFFSET	0x0097C530
#define FN_PARTYREGDATAMGR_ADD_RECORD_OFFSET		0x0097C960
#define FN_PARTYREGDATA_ADD_RECORD_OFFSET			0x0097DCA0
#define FN_PARTYMATCHREGISTER_CREATE_OFFSET			0x0073F820

#pragma pack(push, 1)
struct SPartyMemberInfo
{
	o_wstring strName;
};
#pragma pack(pop)

void CPartyCustoms::Initialize()
{
	//real func name smth like 'SetRegDataByPacketData(packetdata*)'
	s_pfnPartyDataMgr_AddRecordOwn = reinterpret_cast<FN_PARTYREGDATAMGR_ADD_RECORD_OWN>(
		FN_PARTYREGDATAMGR_ADD_RECORD_OWN_OFFSET
		);

	s_pfnPartyDataMgr_AddRecord = reinterpret_cast<FN_PARTYREGDATAMGR_ADD_RECORD>(
		FN_PARTYREGDATAMGR_ADD_RECORD_OFFSET
		);

	s_pfnPartyRegData_AddRecord = reinterpret_cast<FN_PARTYREGDATA_ADD_RECORD>(
		FN_PARTYREGDATA_ADD_RECORD_OFFSET
		);

	s_pfnCIFPartyMatch_Create = reinterpret_cast<FN_CIFPARTYMATCHREGISTER_CREATE>(
		FN_PARTYMATCHREGISTER_CREATE_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnPartyDataMgr_AddRecordOwn, CPartyCustoms::MyPartyRegDataMgrAddRecordOwn);
	DetourAttach(&(PVOID&)s_pfnPartyDataMgr_AddRecord, CPartyCustoms::MyPartyRegDataMgrAddRecord);
	DetourAttach(&(PVOID&)s_pfnPartyRegData_AddRecord, CPartyCustoms::MyPartyRegDataAddRecord);
	DetourAttach(&(PVOID&)s_pfnCIFPartyMatch_Create, CPartyCustoms::MyCIFPartyMatchRegister_Create);
	DetourTransactionCommit();
}

bool CPartyCustoms::IsMyPartyMember(const wchar_t* pwszCharName)
{
#define ADHOC_PT_IDX_MAX 16
	bool res = false;

	CCharacterDependentData* pData = reinterpret_cast<CCharacterDependentData*>(0x00EEEBD8);
	if (pData == NULL)
		return res;

	for (int i = 0; i < ADHOC_PT_IDX_MAX; i++)
	{
		SPartyMemberInfo* pMemberInfo = 
			reinterpret_cast<SPartyMemberInfo * (__thiscall*)(CCharacterDependentData*, int)>(0x009921E0)(pData, i);

		if (pMemberInfo == NULL)
			continue;

		if (wcscmp(pwszCharName, pMemberInfo->strName.c_str()) == 0)
		{
			res = true;
			break;
		}
	}
	return res;
}

void __fastcall CPartyCustoms::MyPartyRegDataMgrAddRecordOwn(CPartyRegDataMgr* pSelf, void* /* dummy edx */, SPartyRegData_ForCreator* pRecord)
{
	if (pRecord == NULL)
	{
		printf("%s - pRecord == NULL\n", __FUNCTION__);
		return s_pfnPartyDataMgr_AddRecordOwn(pSelf, pRecord);
	}

	s_pfnPartyDataMgr_AddRecordOwn(pSelf, pRecord);

	SPartyMatchInfoRecord stRecord;
	ZeroMemory(&stRecord, sizeof(SPartyMatchInfoRecord));


	if (CRefDataManager::TryGetPartyMatchInfoRecord(stRecord, pRecord->nPartyID))
	{
		w_string_last strNewText(stRecord.strTitle.c_str());

		CPartyRegDataMgr* pRegDataMgr = CPartyRegDataMgr::GetInstance();
		pRegDataMgr->stRegData.strTitle = strNewText;
	}

	//can update this struct but it will be ascii.. so do it on PartyRegDataMgr !
	//pRecord->strTitle = n_string("Hello, ửiting thí for tét [mine]");
}

void __fastcall CPartyCustoms::MyPartyRegDataMgrAddRecord(CPartyRegDataMgr* pSelf, void* /* dummy edx */, SPartyRegData* pRecord)
{
	if (pRecord == NULL)
	{
		printf("%s - pRecord == NULL\n", __FUNCTION__);
		return s_pfnPartyDataMgr_AddRecord(pSelf, pRecord);
	}

	SPartyMatchInfoRecord stRecord;
	ZeroMemory(&stRecord, sizeof(SPartyMatchInfoRecord));

	if (CRefDataManager::TryGetPartyMatchInfoRecord(stRecord, pRecord->nPartyID))
	{
		w_string_last strNewText(stRecord.strTitle.c_str());
		CPartyRegDataMgr* pRegDataMgr = CPartyRegDataMgr::GetInstance();
		pRecord->strTitle = strNewText;
	}

	s_pfnPartyDataMgr_AddRecord(pSelf, pRecord);
}

void __fastcall CPartyCustoms::MyPartyRegDataAddRecord(CPartyRegData* pSelf, void* /* dummy ed */, SPartyRegData* pRecord)
{
	if (pRecord == NULL)
	{
		printf("%s - pRecord == NULL\n", __FUNCTION__);
		return s_pfnPartyRegData_AddRecord(pSelf, pRecord);
	}

	SPartyMatchInfoRecord stRecord;
	ZeroMemory(&stRecord, sizeof(SPartyMatchInfoRecord));

	if (CRefDataManager::TryGetPartyMatchInfoRecord(stRecord, pRecord->nPartyID))
	{
		w_string_last strNewText(stRecord.strTitle.c_str());
		CPartyRegDataMgr* pRegDataMgr = CPartyRegDataMgr::GetInstance();
		pRecord->strTitle = strNewText;
	}

	s_pfnPartyRegData_AddRecord(pSelf, pRecord);
}

CIFPartyMatchRegister* __fastcall CPartyCustoms::MyCIFPartyMatchRegister_Create(CIFPartyMatchRegister* pSelf, void* /* dummy edx */, int unk)
{
	s_pPartyMatchRegisterWnd = pSelf;
	return s_pfnCIFPartyMatch_Create(pSelf, unk);
}

CIFPartyMatchRegister* CPartyCustoms::GetMatchRegisterWnd()
{
	return s_pPartyMatchRegisterWnd;
}