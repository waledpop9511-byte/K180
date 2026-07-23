#pragma once
#include "pch.h"

class CInstanceEdit
{
private:
	CInstanceEdit* m_pSelf;

public:
	CInstanceEdit* GetPtr() const
	{
		return m_pSelf;
	}
};
