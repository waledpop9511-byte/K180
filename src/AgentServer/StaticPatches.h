#pragma once
#include "pch.h"

class CStaticPatches
{
private:
	static void ApplyLocalIpConnCheckDisable();

public:
	static void ApplyAll();

};