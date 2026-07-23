#include <string>

// Stolen from here https://github.com/ianchi/jThread/blob/master/src/winUtil.cpp

#define TO_NWSTRING(x) acp_n_decode(x)
#define TO_WSTRING(x) acp_decode(x)

#define TO_STRING(x) acp_encode(x)
#define TO_NSTRING(x) acp_n_encode(x)


// primitive to std::string
std::string acp_encode(const wchar_t* text, size_t length);

// std::wstring to std::string
std::string acp_encode(const std::wstring& wstr);
std::string acp_encode(const std::wstring* wstr);


// primitive to std::wstring
std::wstring acp_decode(const char* str, size_t length);

// std::string to std::wstring
std::wstring acp_decode(const std::string& str);
std::wstring acp_decode(const std::string* str);

