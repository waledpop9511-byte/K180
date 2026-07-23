#pragma once
#include "pch.h"

class CInstanceGuild;
class CInstanceGuildMember;
class CGuildMember;

#pragma pack(push, 1)
//CGuildCommon ?
class CGuild
{
public:
	void* pVFT;
	CInstanceGuild* pInstanceGuild;
	CInstanceGuildMember* pInstanceGuildMember;
	CInstanceGuild* GetInstance() const;

	CGuildMember* GetMemberByCharID(int nCharID);

};
#pragma pack(pop)