#pragma once
#include "pch.h"
#include "n_string.h"
class CCharacterDependentData;

//Not related to SPartyRegData !
class CPartyRegData;
class CPartyRegDataMgr;
struct SPartyMemberInfo;
struct SPartyRegData;
class CIFPartyMatchRegister;


#pragma pack(push, 1)
struct SPartyRegData_ForCreator
{
	int nPartyID;
	int nUnk1;
	char pad[4];

	n_string strTitle;
};
#pragma pack(pop)



class CPartyCustoms
{
private:
	typedef CIFPartyMatchRegister* (__thiscall* FN_CIFPARTYMATCHREGISTER_CREATE)(CIFPartyMatchRegister* pSelf, int unk);

	typedef void(__thiscall* FN_PARTYREGDATAMGR_ADD_RECORD_OWN)(CPartyRegDataMgr* pSelf, SPartyRegData_ForCreator* pRecord);
	typedef void(__thiscall* FN_PARTYREGDATAMGR_ADD_RECORD)(CPartyRegDataMgr* pSelf, SPartyRegData* pRecord);
	typedef void(__thiscall* FN_PARTYREGDATA_ADD_RECORD)(CPartyRegData* pSelf, SPartyRegData* pRecord);
	
	static FN_PARTYREGDATAMGR_ADD_RECORD_OWN s_pfnPartyDataMgr_AddRecordOwn;
	static FN_PARTYREGDATAMGR_ADD_RECORD s_pfnPartyDataMgr_AddRecord;
	static FN_PARTYREGDATA_ADD_RECORD s_pfnPartyRegData_AddRecord;
	static FN_CIFPARTYMATCHREGISTER_CREATE s_pfnCIFPartyMatch_Create;
	static CIFPartyMatchRegister* s_pPartyMatchRegisterWnd;

	static void __fastcall MyPartyRegDataMgrAddRecordOwn(CPartyRegDataMgr* pSelf, void* /* dummy edx */, SPartyRegData_ForCreator* pRecord);
	static void __fastcall MyPartyRegDataMgrAddRecord(CPartyRegDataMgr* pSelf, void* /* dummy edx */, SPartyRegData* pRecord);
	static void __fastcall MyPartyRegDataAddRecord(CPartyRegData* pSelf, void* /* dummy ed */, SPartyRegData* pRecord);

	static CIFPartyMatchRegister* __fastcall MyCIFPartyMatchRegister_Create(CIFPartyMatchRegister* pSelf, void* /* dummy edx */, int unk);

public:
	static void Initialize();

	static bool IsMyPartyMember(const wchar_t* pwszCharName);

	static CIFPartyMatchRegister* GetMatchRegisterWnd();
};