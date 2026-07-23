#pragma once
#include "pch.h"
#include "MemPool.h"

struct SMsgStreamBufferNode;

#define __MSG_STREAM_BUFFER_NODE_POOL CMemPool<SMsgStreamBufferNode*>
#define __MSG_STREAM_BUFFER_NODE_POOL_PTR __MSG_STREAM_BUFFER_NODE_POOL*

//NOTE: Not the original implementation, custom.
class CMemPoolMgr
{
private:
	static __MSG_STREAM_BUFFER_NODE_POOL_PTR s_pMsgStreamNodePool;

public:
	static void AssignPointers();

	template<typename T>
	T* GetPool()
	{
		T result = nullptr;

		//Check if the generic type is a msg buffer node pool ptr.
		if (std::is_same<T, __MSG_STREAM_BUFFER_NODE_POOL_PTR>())
			result = s_pMsgStreamNodePool;

		static_assert(result != nullptr, "Memory pool not found.");

		return result;
	}
};