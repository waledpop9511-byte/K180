#include "pch.h"
#include "o_wstring.h"

o_wstring::o_wstring(const wchar_t* pwszContent)
{
	m_pAllocator = NULL;
	m_nSize = m_nReservedSize = wcslen(pwszContent);
	if (m_nSize < 8)
		memcpy(m_wszContent, pwszContent, (m_nSize + 1) * sizeof(wchar_t));
	else m_pwszContent = const_cast<wchar_t*>(pwszContent);
}

int o_wstring::length() const
{
	return m_nSize;
}

const wchar_t* o_wstring::c_str() const
{
	if (this->length() < 8)
		return m_wszContent;
	return m_pwszContent;
}