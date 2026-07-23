#pragma once
#include "pch.h"

class CGPackageItem
{
public:
	void* pVFT;
	void* pData;

	//... there are others but don't care 

	int GetRefPackageID() const;
	std::string GetCodeName() const;
};