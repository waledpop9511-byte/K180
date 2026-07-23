#include "pch.h"
#include "TextCustoms.h"
#include "MemoryUtility.h"
#include "RemodelUtility.h"
#include <sstream>


__TEXT_CUSTOMS_CHARNAME_COLOR_MAP				CTextCustoms::s_mapCharnameColors;
__TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP			CTextCustoms::s_mapTitleTexts;
__TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP			CTextCustoms::s_mapTitleColors;

CTextCustoms::FN_SETUP_CHARNAME_COLOR CTextCustoms::s_pfnSetCharnameColor;
CTextCustoms::FN_SETUP_CHARNAME_TEXTURE CTextCustoms::s_pfnSetupCharnameTexture;
CTextCustoms::FN_SETUP_TITLE_TEXTURE CTextCustoms::s_pfnSetupTitleTexture;
CTextCustoms::FN_CGFONTTEXTURE_SET_COLOR CTextCustoms::s_pfnSetFontTextureColor;
CTextCustoms::FN_CGFONTTEXTURE_SET_TEXT CTextCustoms::s_pfnSetFontTextureText;
CTextCustoms::FN_CIFHELPERBUBBLEWINDOW_WRITE_TEXT CTextCustoms::s_pfnCIFHelperBubbleWindow_WriteText;

#define SET_CHARNAME_COLOR_FUNC_OFFSET										0x009C1920
#define SETUP_CHARNAME_TEXTURE_FUNC_OFFSET									0x009CFD50

#define SETUP_TITLE_TEXTURE_FUNC_OFFSET										0x009C28A0

#define CGFRONTTEXTURE_SET_COLOR_FUNC_OFFSET								0x008B2B70
#define CGFONTTEXTURE_SET_TEXT_FUNC_OFFSET									0x008B3BD0

#define CIFHELPERBUBBLEWINDOW_WRITE_TEXT_FUNC_ADDR							0x00776D20
#define CIFHELPERBUBBLEWINDOW_WRITE_ITEM_PRICE_ON_NPC_INV_RET_ADDR			0x00678E24
#define CIFHELPERBUBBLEWINDOW_WRITE_ITEM_PRICE_ON_OWN_INV_RET_ADDR			0x00678CF2

#define CIFEDIT_WRITE_TEXT_FUNC_ADDR										0x00634D30
#define CIFEDIT_WRITE_PRICE_RET_ADDR										0x007C1ED8

#define GET_JOB_STATE_FN_OFFSET												0x009C7A60

#define GET_CHARACTOR_NAME_TEXTURE(ptr) \
	(CGFontTexture*)(MEMUTIL_ADD_PTR(ptr, 0x12C))

#define GET_CHARACTOR_TITLE_TEXTURE(ptr) \
	(CGFontTexture*)(MEMUTIL_ADD_PTR(ptr, 0x1B0))

#define GET_CHARACTOR_NAME_STR(ptr) \
	MEMUTIL_READ_BY_PTR_OFFSET(ptr, 0x110, wstring05)

#define GET_CHARACTOR_TITLE_STR(ptr) \
	MEMUTIL_READ_BY_PTR_OFFSET(ptr, 0x194, wstring05)

#define GET_JOB_STATE(pPlayer) \
	reinterpret_cast<BYTE(__thiscall*)(CICharactor*)>(GET_JOB_STATE_FN_OFFSET)(pPlayer)

bool CTextCustoms::Initialize()
{
	s_pfnSetCharnameColor = reinterpret_cast<FN_SETUP_CHARNAME_COLOR>(SET_CHARNAME_COLOR_FUNC_OFFSET);
	s_pfnSetupCharnameTexture = reinterpret_cast<FN_SETUP_CHARNAME_TEXTURE>(SETUP_CHARNAME_TEXTURE_FUNC_OFFSET);
	s_pfnSetupTitleTexture = reinterpret_cast<FN_SETUP_TITLE_TEXTURE>(SETUP_TITLE_TEXTURE_FUNC_OFFSET);
	s_pfnSetFontTextureColor = reinterpret_cast<FN_CGFONTTEXTURE_SET_COLOR>(CGFRONTTEXTURE_SET_COLOR_FUNC_OFFSET);
	s_pfnSetFontTextureText = reinterpret_cast<FN_CGFONTTEXTURE_SET_TEXT>(CGFONTTEXTURE_SET_TEXT_FUNC_OFFSET);
	s_pfnCIFHelperBubbleWindow_WriteText = reinterpret_cast<FN_CIFHELPERBUBBLEWINDOW_WRITE_TEXT>(CIFHELPERBUBBLEWINDOW_WRITE_TEXT_FUNC_ADDR);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnSetCharnameColor, CTextCustoms::MySetCharnameColor);
	//DetourAttach(&(PVOID&)s_pfnSetupCharnameTexture, CTextCustoms::MySetupCharnameTexture);
	DetourAttach(&(PVOID&)s_pfnSetupTitleTexture, CTextCustoms::MySetupTitleTexture);
	DetourTransactionCommit();

	return true;
}

void CTextCustoms::SetCharnameColor(std::string charname, DWORD color)
{
	s_mapCharnameColors[charname] = color;
}

void CTextCustoms::SetTitleColor(std::string charname, DWORD color)
{
	s_mapTitleColors[charname] = color;
}

void CTextCustoms::SetTitleText(std::string charname, std::string text)
{
	s_mapTitleTexts[charname] = text;
}

__TEXT_CUSTOMS_CHARNAME_COLOR_MAP& CTextCustoms::GetCharnameColors()
{
	return s_mapCharnameColors;
}


__TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP& CTextCustoms::GetTitleColors()
{
	return s_mapTitleColors;
}

__TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP& CTextCustoms::GetTitleTexts()
{
	return s_mapTitleTexts;
}


void __fastcall CTextCustoms::MySetCharnameColor(CICharactor* pChar, LPVOID /* dummy edx */, DWORD dwColor)
{
	wstring05 charname_old = GET_CHARACTOR_NAME_STR(pChar);
	std::wstring charname(charname_old.c_str());

	//Find custom title color record.
	__TEXT_CUSTOMS_CHARNAME_COLOR_MAP& mapCharnameColors = CTextCustoms::GetCharnameColors();

	__TEXT_CUSTOMS_CHARNAME_COLOR_MAP_IT it = std::find_if(
		mapCharnameColors.begin(), mapCharnameColors.end(),
		[&charname](const auto& pair)
		{
			std::wstring curName(pair.first.begin(), pair.first.end());
			if (curName.length() != charname.length())
				return false;

			return wcscmp(curName.c_str(), charname.c_str()) == 0;
		});

	//No custom charname color record was found.
	if (it == mapCharnameColors.end() || GET_JOB_STATE(pChar) != 4)
	{
		s_pfnSetCharnameColor(pChar, dwColor);
		return;
	}

	s_pfnSetCharnameColor(pChar, it->second);
}

LPVOID __fastcall CTextCustoms::MySetupCharnameTexture(CICharactor* pChar, LPVOID /* dummy edx */)
{
	LPVOID lpResult = s_pfnSetupCharnameTexture(pChar);

	wstring05 charname_old = GET_CHARACTOR_NAME_STR(pChar);
	std::wstring charname(charname_old.c_str());

	CGFontTexture* pNameTexture = GET_CHARACTOR_NAME_TEXTURE(pChar);

	if (pNameTexture == nullptr)
		return lpResult;

	//Find custom title color record.
	__TEXT_CUSTOMS_CHARNAME_COLOR_MAP& mapCharnameColors = CTextCustoms::GetCharnameColors();

	__TEXT_CUSTOMS_CHARNAME_COLOR_MAP_IT it = std::find_if(
		mapCharnameColors.begin(), mapCharnameColors.end(),
		[&charname](const auto& pair)
		{
			std::wstring curName(pair.first.begin(), pair.first.end());
			if (curName.length() != charname.length())
				return false;

			return wcscmp(curName.c_str(), charname.c_str()) == 0;
		});

	//No custom charname color record was found.
	if (it == mapCharnameColors.end() || GET_JOB_STATE(pChar) != 4)
		return lpResult;

	s_pfnSetFontTextureColor(pNameTexture, it->second);

	return lpResult;
}

LPVOID __fastcall CTextCustoms::MySetupTitleTexture(CICharactor* pChar, LPVOID /* dummy edx */, DWORD a2, DWORD a3)
{
	LPVOID lpResult = s_pfnSetupTitleTexture(pChar, a2, a3);

	wstring05 charname_old = GET_CHARACTOR_NAME_STR(pChar);
	std::wstring charname(charname_old.c_str());

	CGFontTexture* pTitleTexture = GET_CHARACTOR_TITLE_TEXTURE(pChar);

	if (pTitleTexture == nullptr)
		return lpResult;

	//Find custom title color record.
	__TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP& mapTitleColors = CTextCustoms::GetTitleColors();

	__TEXT_CUSTOMS_CHARNAME_TITLE_COLOR_MAP_IT itTitleColor = std::find_if(
		mapTitleColors.begin(), mapTitleColors.end(),
		[&charname](const auto& pair)
		{
			std::wstring curName(pair.first.begin(), pair.first.end());
			if (curName.length() != charname.length())
				return false;

			return wcscmp(curName.c_str(), charname.c_str()) == 0;
		});

	//Assign the new title color.
	if (itTitleColor != mapTitleColors.end())
		s_pfnSetFontTextureColor(pTitleTexture, itTitleColor->second);

	//Find custom title text record.
	__TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP& lstTitleTexts = CTextCustoms::GetTitleTexts();

	__TEXT_CUSTOMS_CHARNAME_TITLE_TEXT_MAP_IT itTitleText = std::find_if(
		lstTitleTexts.begin(), lstTitleTexts.end(),
		[&charname](const auto& pair)
		{
			std::wstring curName(pair.first.begin(), pair.first.end());
			if (curName.length() != charname.length())
				return false;

			return wcscmp(curName.c_str(), charname.c_str()) == 0;
		});

	//Update the title text.
	if (itTitleText != lstTitleTexts.end())
	{
		std::wstring tmp(itTitleText->second.begin(), itTitleText->second.end());
		s_pfnSetFontTextureText(pTitleTexture, new wstring05(tmp.c_str()));
	}

	return lpResult;
}


//unk2 = color?
int __fastcall CTextCustoms::MyCIFHelperBubbleWindow_WriteText(CIFHelperBubbleWindow* self, void* /* dummy edx */, wstring05* str, int unk1, DWORD dwColor, int unk3, int unk4)
{
#define MAX_STR_LEN 128
#define PRICE_TEXT_COLOR 0xFF00FF00

	uintptr_t retAddr = REMODEL_GET_RETURN_ADDRESS();

	//When hovering item on NPC inventory.
	if (retAddr == CIFHELPERBUBBLEWINDOW_WRITE_ITEM_PRICE_ON_NPC_INV_RET_ADDR)
	{
		const wchar_t* lpwszFormat = L"%s : %I64d%s";

		//After adding commas to price the price becomes string, so format is different
		//from the original one.
		const wchar_t* lpwszFinalFormat = L"%s : %s%s";

		//The start of str ("Price : ").
		wchar_t wszPrice[64] = { 0 };
		UINT64 ullPrice = 0;

		//The end of str ("Gold", "Silk" or "Coin").
		wchar_t wszCurrency[64] = { 0 };

		swscanf(str->c_str(), lpwszFormat, &wszPrice, &ullPrice, wszCurrency);

		std::string strPriceOrigValueA = std::to_string(ullPrice);
		ullPrice = strtoull(strPriceOrigValueA.c_str(), nullptr, 10);

		//Now format the price, it becomes text because commas added.
		char* szPriceValueFormatted = CTextCustoms::FormatIntegerWithCommas(ullPrice);
		std::string strPriceValueFormattedA(szPriceValueFormatted);

		//Convert formatted price to wstr because of wsprintf req.
		std::wstring strPriceValueFormattedW = std::wstring(
			strPriceValueFormattedA.begin(), strPriceValueFormattedA.end()
		);

		//Apply changes.
		auto finalBuf = new wchar_t[MAX_STR_LEN];
		wsprintf(finalBuf, lpwszFinalFormat, wszPrice, strPriceValueFormattedW.c_str(), wszCurrency);

		str = new wstring05(finalBuf);
		dwColor = PRICE_TEXT_COLOR;
	}

	//When hovering item on player inventory.
	if (retAddr == CIFHELPERBUBBLEWINDOW_WRITE_ITEM_PRICE_ON_OWN_INV_RET_ADDR)
	{
		const wchar_t* lpwszFormat = L"Price %d";
		//After adding commas to price the price becomes string, so format is different
		//from the original one.
		const wchar_t* lpwszFinalFormat = L"Price %s";

		uint32_t nPrice = 0;

		swscanf(str->c_str(), lpwszFormat, &nPrice);

		char* szPriceValueFormatted = CTextCustoms::FormatIntegerWithCommas(nPrice);
		std::string strPriceValueFormattedA(szPriceValueFormatted);

		//Convert formatted price to wstr because of wsprintf req.
		std::wstring strPriceValueFormattedW = std::wstring(
			strPriceValueFormattedA.begin(), strPriceValueFormattedA.end()
		);

		//Apply changes.
		auto finalBuf = new wchar_t[MAX_STR_LEN];
		wsprintf(finalBuf, lpwszFinalFormat, strPriceValueFormattedW.c_str());

		str = new wstring05(finalBuf);
		dwColor = PRICE_TEXT_COLOR;
	}

	return s_pfnCIFHelperBubbleWindow_WriteText(self, str, unk1, dwColor, unk3, unk4);
}

//Taken from stackoverflow, can't find the original link sadly.
char* CTextCustoms::FormatIntegerWithCommas(long long n)
{
	/*
		convert number to an array of chars
	*/
	char _number_array[20] = { '\0' };
	_i64toa_s(n, _number_array, sizeof(_number_array), 10);
	char* _number_pointer = _number_array;
	int _number_of_digits = 0;
	while (*(_number_pointer + _number_of_digits++));
	--_number_of_digits;


	/*
		count the number of digits
		calculate the position for the first comma separator
		calculate the final length of the number with commas

		the starting position is a repeating sequence 123123... which depends on the number of digits
		the length of the number with commas is the sequence 111222333444...
	*/

	int _starting_separator_position = _number_of_digits < 4 ? 0 : _number_of_digits % 3 == 0 ? 3 : _number_of_digits % 3;
	int _formatted_number_length = _number_of_digits + _number_of_digits / 3 - (_number_of_digits % 3 == 0 ? 1 : 0);

	/*
		create formatted number array based on calculated information.
	*/
	char* _formatted_number = new char[_formatted_number_length];

	/*
		place all the commas
	*/
	for (int i = _starting_separator_position; i < _formatted_number_length - 3; i += 4)
		_formatted_number[i] = ',';

	/*
		place the digits
	*/
	for (int i = 0, j = 0; i < _formatted_number_length; i++)
		if (_formatted_number[i] != ',')
			_formatted_number[i] = _number_pointer[j++];

	/* close the string */
	_formatted_number[_formatted_number_length] = '\0';

	return _formatted_number;
}

void CTextCustoms::ClearTitleInfo()
{
	s_mapTitleColors.clear();
	s_mapTitleTexts.clear();
}

void CTextCustoms::ClearCharNameColorInfo()
{
	s_mapCharnameColors.clear();
}

//Jump straight to point where the actual formatting done.. after replacing the str.
const DWORD FORMAT_CIFEDIT_PRICE_JMPBACK = 0x007C1ECD;

int tmpPrice = 0;
wchar_t* tmpPriceStr = nullptr;
wchar_t* tmpFormat = nullptr;


void __stdcall MyModifyCIFEdit_Price()
{
	char* szFormatted = CTextCustoms::FormatIntegerWithCommas(tmpPrice);
	std::string tmpStrA(szFormatted);
	printf("Formatted = %s\n", tmpStrA.c_str());

	std::wstring tmpStrW(tmpStrA.begin(), tmpStrA.end());
	std::wcout << "Formatted wide = " << tmpStrW.c_str() << std::endl;

	//tmpPriceStr = const_cast<wchar_t*>(tmpStrW.c_str());
	tmpFormat = const_cast<wchar_t*>(tmpStrW.c_str());
}

__declspec(naked) void MyOnFormatCIFEdit_Price()
{
	__asm mov tmpPrice, edx;
	__asm mov tmpFormat, dword ptr[0x00E1800C];

	__asm pushad;
	__asm pushfd;
	__asm call MyModifyCIFEdit_Price;
	__asm popfd;
	__asm popad;

	//__asm push tmpPrice;
	__asm push tmpFormat;
	__asm jmp FORMAT_CIFEDIT_PRICE_JMPBACK;
}

void CTextCustoms::ApplyNpcPriceCommaPatch()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCIFHelperBubbleWindow_WriteText, CTextCustoms::MyCIFHelperBubbleWindow_WriteText);
	DetourTransactionCommit();

	/*
	CMemoryUtility::Nop(0x007C1B50, 6);

	CMemoryUtility::SetupHook(E_MEMUTIL_HOOK_TYPE::LONG_JUMP, (uintptr_t)(0x007C1B56), (uintptr_t)MyOnFormatCIFEdit_Price);
	*/
}