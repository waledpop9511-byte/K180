#include "pch.h"

class CInterfaceBuilder
{
private:
#define GET_UI_ELEMENT_BY_ID_FN_OFFSET	0x008B51F0
	typedef void* (__thiscall* FN_GET_UI_ELEMENT_BY_ID)(CInterfaceBuilder*, int nID, int a2);

	static FN_GET_UI_ELEMENT_BY_ID s_pfnGetUiElementByID;
public:

	static void Setup()
	{
		s_pfnGetUiElementByID = reinterpret_cast<FN_GET_UI_ELEMENT_BY_ID>(GET_UI_ELEMENT_BY_ID_FN_OFFSET);
	}

	//void* GetUiElementByID(int nID, int a2)
	//{
	//	return s_pfnGetUiElementByID(this, nID, a2);
	//}
};

