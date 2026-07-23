#pragma once
#include "pch.h"

class o_wstring
{
private:
	void* m_pAllocator;
	union
	{
		wchar_t m_wszContent[8];
		wchar_t* m_pwszContent;
	};

	int m_nSize;
	int m_nReservedSize;


public:
	o_wstring(const wchar_t* pwszContent);
	int length() const;
	const wchar_t* c_str() const;
};