#include "pch.h"
#include "MemPoolMgr.h"


#define MSG_STREAM_BUFFER_NODE_POOL_ADDR	0x00EECD98

__MSG_STREAM_BUFFER_NODE_POOL_PTR CMemPoolMgr::s_pMsgStreamNodePool = nullptr;



void CMemPoolMgr::AssignPointers()
{
	s_pMsgStreamNodePool = reinterpret_cast<__MSG_STREAM_BUFFER_NODE_POOL_PTR>(
		MSG_STREAM_BUFFER_NODE_POOL_ADDR
		);

}