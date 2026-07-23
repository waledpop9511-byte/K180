#pragma once
#include "pch.h"

struct E_AUTOPOT_PILL_TYPE
{
	enum Enum
	{
		HEALTH,
		MANA,
		ABNORMAL_STATUS,

		COUNT 
	};
};

struct SAutoPotItemUseDef
{
	bool bEnabled;
	int nRefItemID;
	int nDelay;
	int nUseAtPercentage; //-1 for ABNORMAL_STATUS
	DWORD dwLastUseTime;

	SAutoPotItemUseDef(bool bEnabled, int nRefItemID, int nDelay, int nUseAtPercentage)
	{
		this->bEnabled = bEnabled;
		this->nRefItemID = nRefItemID;
		this->nDelay = nDelay;
		this->nUseAtPercentage = nUseAtPercentage;
		this->dwLastUseTime = 0;
	}

	SAutoPotItemUseDef()
	{
		this->bEnabled = false;
		this->nRefItemID = -1;
		this->nDelay = -1;
		this->nUseAtPercentage = -1;
		this->dwLastUseTime = 0;
	}
};

#define __AUTOPOT_PILL_TYPE_USE_DEF_MAP		std::map<E_AUTOPOT_PILL_TYPE::Enum, SAutoPotItemUseDef>

class CGObjPC;
class CMsgStreamBuffer;

//	reinterpret_cast<void(__thiscall*)(IGObj*, CMsgStreamBuffer*)>(0x00510980)(m_pPC, pMsg);
//per-CGObjPC instance ?
class CAutoPotManager
{
private:
	typedef void(__thiscall* FN_CGOBJPC_HANDLE_MSG)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);
	static FN_CGOBJPC_HANDLE_MSG s_pfnCGObjPC_HandleItemUseReq;

	CGObjPC* m_pPC;
	__AUTOPOT_PILL_TYPE_USE_DEF_MAP m_mapUseDefs;
public:
	static void Setup();

	CAutoPotManager(CGObjPC* pPC);
	~CAutoPotManager();

	void SetUseDef(E_AUTOPOT_PILL_TYPE::Enum eType, SAutoPotItemUseDef stDef);
	void SetUseDef(E_AUTOPOT_PILL_TYPE::Enum eType, bool bEnabled, int nRefItemID, int nDelay, int nUseAtPercentage);
	void Execute();
};