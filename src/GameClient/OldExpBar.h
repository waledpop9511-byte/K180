#pragma once
#include "pch.h"


class COldExpBar
{
private:
	static int s_nExpGaugeTextureID;
public:
	static void Setup();
	static void SetExpGaugeTextureID(int nStartID);
	static int GetExpGaugeTextureID();
};