#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;
class CMsgStreamBuffer;

class CNpcCustoms
{
	typedef BOOL(__thiscall* FN_CGOBJ_ADD_AVAILABLE_INTERACTION)(IGObj* pObj, int nInteractionID);
	typedef void* (__fastcall* FN_CGOBJ_SELECT_REQUEST)(IGObj* pTarget, CGObjPC* pPC);

	static FN_CGOBJ_ADD_AVAILABLE_INTERACTION s_pfnCGObj_AddAvailableInteraction;
	static FN_CGOBJ_SELECT_REQUEST s_pfnCGObj_SelectRequest;

	static BOOL __fastcall MyCGObj_AddAvailableInteraction(IGObj* pObj, void* /* dummy edx */, int nInteractionID);
	static void* __fastcall MyCGObj_SelectRequest(IGObj* pTarget, CGObjPC* pPC);

public:
	static void Setup();

};