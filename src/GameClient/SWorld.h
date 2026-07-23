#pragma once
#include "pch.h"

class SWorld
{
public:
	static SWorld* __stdcall GetInstance();
	void SetOption(int nOptionID, int nValue);
};