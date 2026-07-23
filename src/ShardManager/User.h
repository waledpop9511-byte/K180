#pragma once
#include "pch.h"

#pragma pack(push, 1)
class CUser
{
private:
	//For now, ignore anything except char ID..
	char m_pad[0x7C];
	int m_nCharID;
public:
	int GetCharID() const;

	//Func names might be kinda wrong, but for now its 'best explanation' haha.
	//High / low parts of [CUser + 0x234], prolly it's a struct { WORD, WORD };
	//Named this 'low / high' coz DWORD for now..
	WORD GetLobbyStateHigh() const;
	WORD GetLobbyStateLow() const;
};
#pragma pack(pop)