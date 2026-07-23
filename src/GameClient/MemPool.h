#pragma once
#include "pch.h"


//sizeof = 16
template<typename T>
class CMemPool
{
private:
	using FN_ALLOC_ITEM_T = T(__thiscall*)(CMemPool<T>*);
	static FN_ALLOC_ITEM_T s_pfnAllocItem;
public:

	static void AssignFunctionPointers();

	T AllocItem();
};
