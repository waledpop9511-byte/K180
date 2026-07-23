#pragma once
#include "pch.h"

class wstring05 {
public:
    wstring05(const wchar_t* cstr)
    {
        allocator = nullptr;
        reserved_size = size = wcslen(cstr);
        if (size < 8)
            memcpy(buffer, cstr, (size + 1) * sizeof(wchar_t));
        else
            p_buffer = cstr;
    }

    int length() {
        return size;
    }

    const wchar_t* c_str() const
    {
        return (size < 8) ? buffer : p_buffer;
    }

private:

    void* allocator;
    union {
        wchar_t buffer[8];
        const wchar_t* p_buffer;
    };

    int size;
    int reserved_size;
};