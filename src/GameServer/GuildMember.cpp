#include "pch.h"
#include "GuildMember.h"

CInstanceGuildMember* CGuildMember::GetInstance()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0xC, CInstanceGuildMember*);
}

bool CGuildMember::IsGuildMaster()
{
	CInstanceGuildMember* pInstance = this->GetInstance();
	if (pInstance == NULL)
		return false;

	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x3C, E_GUILD_MEMBER_TYPE::Enum) == E_GUILD_MEMBER_TYPE::GUILD_MASTER;
}