#pragma once
#include "pch.h"

class CGameWorld;

class CGameWorldManager
{
public:
	static void Initialize();
	static CGameWorldManager* GetInstance();

	CGameWorld* GetWorldByID(DWORD dwWorldID);
	CGameWorld* GetWorldByName(std::string& name);

	void TestCreateGameWorld();
};