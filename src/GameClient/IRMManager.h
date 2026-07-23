#pragma once
#include "pch.h"

class CIFWnd;

class CIRMManager
{
private:
	using FN_GET_RES_OBJ = void * (__thiscall*)(CIRMManager*, DWORD dwObjID, int a2);

	static FN_GET_RES_OBJ s_pfnGetResObj;
public:
	static void Initialize();

	//a2 always 1, 0x008B51F0, 68 = SystemMessage
	template<typename T>
	T* GetResObj(DWORD dwObjID, int a2)
	{
		T* res = reinterpret_cast<T*>(s_pfnGetResObj(this, dwObjID, a2));
		return res;
	}
};