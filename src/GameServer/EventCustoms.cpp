#include "pch.h"
#include "EventCustoms.h"

CEventCustoms::FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS CEventCustoms::s_pfnCQEV_PANDORA_BOX_100LV;

#define FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS_OFFSET		0x00872E20

void CEventCustoms::Initialize()
{
	s_pfnCQEV_PANDORA_BOX_100LV = reinterpret_cast<FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS>(
		FN_CQEV_PANDORA_BOX_100LV_ASSIGN_MOBS_OFFSET
		);

	MEMUTIL_HOOK_FN(s_pfnCQEV_PANDORA_BOX_100LV, CEventCustoms::MyCQEV_PANDORA_BOX_100LV_ASSIGN_MOBS);
}

void __fastcall CEventCustoms::MyCQEV_PANDORA_BOX_100LV_ASSIGN_MOBS(CQEV_PANDORA_BOX_100LV* pSelf, void* /* dummy edx */)
{
	s_pfnCQEV_PANDORA_BOX_100LV(pSelf);

	__MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID* mapTest = (__MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID*)MEMUTIL_ADD_PTR(pSelf, 0x2C4);

#if 1 == 0
	__MAP_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID_IT it = mapTest->begin();

	for (; it != mapTest->end(); it++)
		printf("key = 0x%x, value = 0x%x\n", it->first, it->second);
#endif

	mapTest->insert(__PAIR_EVENT_CUSTOMS_MOB_LVL_REF_OBJ_ID(111, 1337));
}