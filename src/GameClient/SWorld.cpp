#include "pch.h"
#include "SWorld.h"



SWorld* __stdcall SWorld::GetInstance()
{
	return reinterpret_cast<SWorld * (__stdcall*)()>(0x009EDD60)();
}

void SWorld::SetOption(int nOptionID, int nValue)
{
	reinterpret_cast<void(__thiscall*)(SWorld*, int, int)>(0x00A194A0)(this, nOptionID, nValue);
}