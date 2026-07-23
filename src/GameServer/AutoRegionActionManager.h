#pragma once
#include "pch.h"

class CGObjPC;
class CMsgStreamBuffer;


class CAutoRegionActionManager
{
private:
	static void ExecuteAutoPvpRegionsForAll();
public:
	static void Setup();
	static void ExecuteForAll();
};