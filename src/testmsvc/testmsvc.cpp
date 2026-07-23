// testmsvc.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"
#include <iostream>
#include <Windows.h>

#pragma pack(push, 1)
union SItemMagParam
{
    unsigned long long lParam;

    struct
    {
        int nParamType;
        int nParamValue;
    };
};
#pragma pack(pop)

#pragma pack(push, 1)
union SItemMagParam_2B
{
    unsigned long dwParam;
    struct 
    {
        WORD wParamType;
        WORD wParamValue;
    };
};
#pragma pack(pop)

int main()
{
    SItemMagParam param1;
    param1.lParam = 1937011306;

    printf("Type %d Value %d hex 0x%016llX\n", param1.nParamType, param1.nParamValue, param1.lParam);

    getchar();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
