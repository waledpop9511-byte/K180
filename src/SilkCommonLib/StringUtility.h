#pragma once
#include "pch.h"

#define STR_A_TO_W(strA) \
	std::wstring(strA.begin(), strA.end())

#define STR_W_TO_A(strW) \
	std::string(strW.begin(), strW.end())

std::vector<std::string> SplitStringA(const char* szStr, std::string strDelimeter);
std::string TrimStringA(std::string str);

