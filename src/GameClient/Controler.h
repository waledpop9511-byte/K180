#pragma once
#include "pch.h"

class CControler
{
public:
	char pad_0000[80]; //0x0000
	uint32_t cursorPosX; //0x0050
	uint32_t cursorPosY; //0x0054
	char pad_0058[4072]; //0x0058
}; //Size: 0x1040
#define g_Controler (*(CControler**)0x0110F7D4)

