#pragma once
#include "pch.h"

class CICPlayer;

#define __MAP_GID_PAIR						std::map<int, int>
#define __MAP_GID_PAIR_IT					__MAP_GID_PAIR::iterator

#define WSTR_UNIQUE_MOB_TARGET_EFFECT_NAME	L"SYSTEM_HELPERMARK"

//Attacker = unique mob, Target = Player
class CUniqueMobTarget
{
private:
	static __MAP_GID_PAIR s_mapLastTargetAttacker;
public:
	static void Initialize();

	static void SetLastAttackedPlayerGID(int nTargetGID, int nAttackerGID);
	static int GetLastAttackedPlayerGID(int nTargetGID);

	static void OnDespawnTargetObject(int nGameID);
};