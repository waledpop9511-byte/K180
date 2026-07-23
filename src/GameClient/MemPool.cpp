#include "pch.h"
#include "MemPool.h"

#define ALLOC_ITEM_FUNC_ADDR		0x00425400

//TODO: Fix this one, idk...
//template<typename T>
//CMemPool<T>::FN_ALLOC_ITEM_T CMemPool<T>::s_pfnAllocItem = nullptr;

template<typename T>
void CMemPool<T>::AssignFunctionPointers()
{
	s_pfnAllocItem = reinterpret_cast<FN_ALLOC_ITEM_T>(ALLOC_ITEM_FUNC_ADDR);
}

template<typename T>
T CMemPool<T>::AllocItem()
{
	return s_pfnAllocItem(this);
}