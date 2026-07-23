#include "pch.h"
#include "StringUtility.h"

std::vector<std::string> SplitStringA(const char* szStr, std::string strDelimeter)
{
	std::vector<std::string> list;
	std::string s = std::string(szStr);
	size_t pos = 0;
	std::string token;

	while ((pos = s.find(strDelimeter)) != std::string::npos)
	{
		token = s.substr(0, pos);
		list.push_back(token);
		s.erase(0, pos + strDelimeter.length());
	}
	list.push_back(s);

	return list;
}

std::string TrimStringA(std::string str) {
	const std::string whiteSpaces = " \t\n\r\f\v";
	// Remove leading whitespace
	size_t first_non_space = str.find_first_not_of(whiteSpaces);
	str.erase(0, first_non_space);
	// Remove trailing whitespace
	size_t last_non_space = str.find_last_not_of(whiteSpaces);
	str.erase(last_non_space + 1);
	return str;
}