#pragma once
#include "pch.h"


class CInDevNew
{
private:
	static int s_nGlobalRefItemID;

public:
	static int GetGlobalRefItemID();
	static void SetGlobalRefItemID(int nRefItemID);

	static void Setup();
};