#include "pch.h"
#include "StaticPatches.h"
#include "../SilkCommonLib/MemoryUtility.h"

#define DISABLE_LOCAL_IP_CONN_CHECK_OFFSET		0x00409EB7

void CStaticPatches::ApplyAll()
{
	CStaticPatches::ApplyLocalIpConnCheckDisable();
}

void CStaticPatches::ApplyLocalIpConnCheckDisable()
{
	MEMUTIL_NOP(DISABLE_LOCAL_IP_CONN_CHECK_OFFSET, 6);
}