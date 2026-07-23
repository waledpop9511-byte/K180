#pragma once
#include "pch.h"


class padder {
	char pad_[4];
};

class n_string : padder, public std::string {
	using std::string::string;
};
// Use n_wstring everywhere
class w_string_last : padder, public std::wstring {
	using std::wstring::wstring;
};
