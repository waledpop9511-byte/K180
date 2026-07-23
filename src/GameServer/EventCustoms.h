#pragma once
#include "pch.h"

class CQEV_PANDORA_BOX_100LV;

#define __MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID			std::map<int, int>
#define __MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID_IT		__MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID::iterator
#define __PAIR_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID			std::pair<int, int>
class CEventCustoms
{
private:
	typedef void(__thiscall* FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS)(CQEV_PANDORA_BOX_100LV* pSelf);
	static FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS s_pfnCQEV_PANDORA_BOX_100LV;

	static void __fastcall MyCQEV_PANDORA_BOX_100LV_ASSIGN_MOBS(CQEV_PANDORA_BOX_100LV* pSelf, void* /* dummy edx */);
public:
	static void Initialize();
};