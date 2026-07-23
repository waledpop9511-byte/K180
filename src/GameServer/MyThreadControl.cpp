#include "pch.h"
#include "MyThreadControl.h"

CMyThreadControl g_MyThreadControl;

#pragma pack(push, 1)
class CThreadControl
{
public:
	char pad_0000[20]; //0x0000
	int N00000C53; //0x0014
	char pad_0018[4]; //0x0018
	int N00000C55; //0x001C
	class CTask* pTask; //0x0020
	class CProactorIOCP* pProactorIOCP; //0x0024
	char pad_0028[12]; //0x0028
	int N00000C5C; //0x0034
	int N00000C5D; //0x0038
	char pad_003C[4]; //0x003C
	class CThreadManager* pThreadManager; //0x0040
}; //Size: 0x0044
#pragma pack(pop)

void CMyThreadControl::Initialize()
{

}