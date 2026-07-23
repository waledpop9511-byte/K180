#include "pch.h"
#include "TextHelper.h"

SIZE CTextHelper::GetCharSize(std::wstring strFontName, int nFontSize, wchar_t ch)
{
	HDC hDC = GetDC(NULL);

	HFONT hFont = CreateFont(nFontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, strFontName.c_str());

	SIZE size;
	HFONT oldfont = (HFONT)SelectObject(hDC, hFont);
	GetTextExtentPoint32(hDC, &ch, 1, &size);

	SelectObject(hDC, oldfont);
	DeleteObject(hFont);

	ReleaseDC(NULL, hDC);

	return size;

}

SIZE CTextHelper::GetStringSize(std::wstring strFontName, int nFontSize, wchar_t* lpwszStr)
{
	HDC hDC = GetDC(NULL);

	HFONT hFont = CreateFont(nFontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, strFontName.c_str());

	SIZE size;
	HFONT oldfont = (HFONT)SelectObject(hDC, hFont);
	GetTextExtentPoint32(hDC, lpwszStr, wcslen(lpwszStr), &size);

	SelectObject(hDC, oldfont);
	DeleteObject(hFont);

	ReleaseDC(NULL, hDC);

	return size;
}

//Times New Roman, 15
int CTextHelper::GetMsgCount(std::wstring strFontName, int nFontSize, std::wstring msg)
{
	int nResult = 0;

	//370 350
	const int nFirstMsgPixels = 370;
	const int nNextMsgPixels = 350;

	int nCurMsgSizePx = 0;
	for (int i = 0; i < msg.length(); i++)
	{
		SIZE stCharSize = GetCharSize(strFontName, nFontSize, msg[i]);

		//first msg
		if (nResult == 0)
		{
			if ((nCurMsgSizePx + stCharSize.cx > nFirstMsgPixels))
			{
				nResult++;
				nCurMsgSizePx = 0;
			}
			nCurMsgSizePx += stCharSize.cx;
		}
		else
		{
			if ((nCurMsgSizePx + stCharSize.cx > nNextMsgPixels))
			{
				nResult++;
				nCurMsgSizePx = 0;
			}
			nCurMsgSizePx += stCharSize.cx;
		}
	}
	return nResult;
}


int CTextHelper::GetCharOnPixel(std::wstring strFontName, int nFontSize, int nMousePosX, std::wstring str)
{
	int nPixelPos = 0;
	int nResult = 0;

	for (int i = 0; i < str.length(); i++)
	{
		SIZE stCharSize = GetCharSize(strFontName, nFontSize, str[i]);

		if ((nMousePosX >= nPixelPos) && nMousePosX <= (nPixelPos + stCharSize.cx))
		{
			nResult = i;
			break;
		}

		nPixelPos += stCharSize.cx;
	}

	return nResult;
}