#pragma once
#include "pch.h"

class CGObjPC;
struct SWorldID;
struct STeleportPos;

class CMovementCustoms
{
	typedef bool(__thiscall* FN_TELEPORT_TO)(CGObjPC*, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1);
	static FN_TELEPORT_TO s_pfnTeleportTo;

	static bool __fastcall MyTeleportTo(CGObjPC* pPC, void* /* dummy edx */, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1);

public:
	static void Setup();
};

