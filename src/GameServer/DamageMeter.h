#pragma once
#include "pch.h"
#include "IGObj.h"
#include "FilterContentDBSet.h"

class CDamageMeter
{
private:
    typedef void*(__thiscall* FN_CGOBJNPC_AGGRO_MAP)(IGObj*, int a2);

    static FN_CGOBJNPC_AGGRO_MAP s_pfnCGObjNpcAggroMap;

    static void* __fastcall MyCGObjNPC_HandleAggroMap(IGObj* pObj, void* /* dummy edx */, int a2);
public:

    static void Initialize();
};