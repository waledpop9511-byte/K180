#pragma once
#include "pch.h"

class CRTNavMeshTerrain;

#pragma pack(push, 1)
class CRTNavCellQuad
{
private:
public:
	CRTNavMeshTerrain* pTerrain;
};
#pragma pack(pop)