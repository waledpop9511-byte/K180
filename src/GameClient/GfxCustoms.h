#pragma once
#include "pch.h"


struct CRuntimeClass
{
	LPCSTR m_lpszClassName;
	int m_nObjectSize;
	UINT m_wSchema;
};

class CGfxCustoms
{
public:
	static void Initialize();
};