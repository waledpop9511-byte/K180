#pragma once
#include "pch.h"
#include "MemoryUtility.h"
#include "InstanceEdit.h"
#include "n_string.h"

//OK
class CIFEdit
{
private:
#define GET_TEXT_FN_OFFSET	0x00653350
#define SET_TEXT_FN_OFFSET	0x00635EA0

	typedef const wchar_t* (__thiscall* FN_GET_TEXT)(CIFEdit* pSelf);
	typedef bool(__thiscall* FN_SET_TEXT)(CIFEdit* pSelf, const wchar_t* pwszText);

	char pad_first[48];
	CInstanceEdit* m_pInstanceEdit;
	char pad_second[356];
	w_string_last m_strInnerText;
	char pad_third[584];
	int m_nTextAreaSize;
	char pad_fourth[68];
	int m_nCurIndex;
	char pad_fifth[996];

	static FN_GET_TEXT s_pfnGetText;
	static FN_SET_TEXT s_pfnSetText;
public:
	static void Setup()
	{
		s_pfnGetText = reinterpret_cast<FN_GET_TEXT>(GET_TEXT_FN_OFFSET);
		s_pfnSetText = reinterpret_cast<FN_SET_TEXT>(SET_TEXT_FN_OFFSET);
	}

	CInstanceEdit* GetInstance() const
	{
		return m_pInstanceEdit;
	}

	const wchar_t* GetText() const
	{
		return s_pfnGetText(const_cast<CIFEdit*>(this));
	}

	bool SetText(const wchar_t* pwszText)
	{
		return s_pfnSetText(this, pwszText);
	}

	int GetTextAreaSize() const
	{
		return m_nTextAreaSize;
	}

	int GetCurIndex() const
	{
		return m_nCurIndex;
	}

	void SetCurIndex(int nIndex)
	{
		m_nCurIndex = nIndex;
	}

	void SetTextAreaSize(int nSize)
	{
		m_nTextAreaSize = nSize;
	}
};
