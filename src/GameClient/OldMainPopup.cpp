#include "pch.h"
#include "OldMainPopup.h"
#include "MemoryUtility.h"
#define PATCH_BYTE(offset, value) MEMUTIL_WRITE_VALUE(BYTE, offset, value)

void COldMainPopup::Setup()
{
	MEMUTIL_NOP(0x006A290A, 3);
	MEMUTIL_NOP(0x006A2918, 3);
	MEMUTIL_NOP(0x006A2926, 3);
	MEMUTIL_NOP(0x006A2934, 3);
	MEMUTIL_NOP(0x006A2942, 3);
	MEMUTIL_NOP(0x006A295E, 3);
	MEMUTIL_NOP(0x006A2973, 3);
}