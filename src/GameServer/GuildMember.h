#pragma once
#include "pch.h"

struct E_GUILD_MEMBER_TYPE
{
	enum Enum : BYTE
	{
		GUILD_MASTER = 0,
		VICE_MASTER = 5,
		MEMBER = 15
	};
};
class CInstanceGuildMember;
class CGuildMember
{
public:
	CInstanceGuildMember* GetInstance();
	bool IsGuildMaster();
};