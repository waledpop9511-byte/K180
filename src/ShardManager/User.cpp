#include "pch.h"
#include "User.h"
#include "../SilkCommonLib/MemoryUtility.h"

int CUser::GetCharID() const
{
	return m_nCharID;
}

//TODO: Move to normal vars..
WORD CUser::GetLobbyStateHigh() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x234, WORD);
}

WORD CUser::GetLobbyStateLow() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x236, WORD);
}