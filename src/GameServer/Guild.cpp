#include "pch.h"
#include "Guild.h"


CInstanceGuild* CGuild::GetInstance() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x04, CInstanceGuild*);
}

CGuildMember* CGuild::GetMemberByCharID(int nCharID)
{
	return reinterpret_cast<CGuildMember * (__thiscall*)(CGuild*, int)>(0x005D0C90)(this, nCharID);
}