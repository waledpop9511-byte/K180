#include "pch.h"
#include "PartyRegDataMgr.h"

#define PARTY_REG_DATA_MGR_ADDR 0x00EEEC58

CPartyRegDataMgr* CPartyRegDataMgr::GetInstance()
{
	return reinterpret_cast<CPartyRegDataMgr*>(PARTY_REG_DATA_MGR_ADDR);
}