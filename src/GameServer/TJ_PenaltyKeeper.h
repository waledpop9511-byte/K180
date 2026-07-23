#pragma once
#include "pch.h"

class IGObj;
class CInstanceTimedJob;
class CTimedJobManager;

#pragma pack(push, 1)
class CTJ_PenaltyKeeper
{
	void* m_pVFT;
	IGObj* m_pObject;
	CInstanceTimedJob* m_pInstTimedJob;
	void* m_unk;
	CTimedJobManager* m_pTimedJobMgr;
	DWORD m_unk2;


private:
	typedef BOOL(__thiscall* FN_CREATE)(CTJ_PenaltyKeeper* pSelf, void* a2, IGObj* pObj, DWORD a4, DWORD a5);
	static FN_CREATE s_pfnCreate;

	static BOOL __fastcall MyCreate(CTJ_PenaltyKeeper* pSelf, void* /* dummy edx */, void* a2, IGObj* pObj, DWORD a4, DWORD a5);

public:


	static void Setup();

	//Those exist on VFT, but too lazy for it now..
	IGObj* GetGameObj() const;
	CInstanceTimedJob* GetInstanceTimedJob() const;
	CTimedJobManager* GetTimedJobMgr() const;
};
#pragma pack(pop)