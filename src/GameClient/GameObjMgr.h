#pragma once
#include "pch.h"


#define __LST_GOBJMGR_DESPAWN_OBJS		std::list<int>
#define __LST_GOBJMGR_DESPAWN_OBJS_IT	__LST_GOBJMGR_DESPAWN_OBJS::iterator

class CGameObjMgr
{
	static __LST_GOBJMGR_DESPAWN_OBJS s_lstTmpDespawnedObjects;

public:
	static void Initialize();
};