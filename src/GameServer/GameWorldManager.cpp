#include "pch.h"
#include "GameWorldManager.h"
#include "GameWorldLayer.h"
#include "GameWorld.h"

#define FN_GET_GAMEWORLD_BY_ID_OFFSET		0x005F6B80
#define GET_GET_GAMEWORLD_BY_NAME_OFFSET	0x005F6BF0

void CGameWorldManager::Initialize()
{

}

CGameWorldManager* CGameWorldManager::GetInstance()
{
	return reinterpret_cast<CGameWorldManager * (__cdecl*)()>(0x004039D0)();
}

CGameWorld* CGameWorldManager::GetWorldByID(DWORD dwWorldID)
{
	CGameWorld* pResult = NULL;

	__asm mov eax, dwWorldID;
	__asm mov ecx, this;
	__asm push edx;
	__asm mov edx, FN_GET_GAMEWORLD_BY_ID_OFFSET;
	__asm call edx;
	__asm pop edx;
	__asm mov pResult, eax;

	return pResult;
}

//INS_TEMPLE_DEFAULT -> CGameWorld_Normalize_A : CDataDrivenGameWorld : CGameWorld
CGameWorld* CGameWorldManager::GetWorldByName(std::string& name)
{
	CGameWorld* pResult = NULL;

	__asm mov eax, name;
	__asm mov esi, this;
	__asm push edx;
	__asm mov edx, GET_GET_GAMEWORLD_BY_NAME_OFFSET;
	__asm call edx;
	__asm pop edx;
	__asm mov pResult, eax;
	
	return pResult;
}



void CGameWorldManager::TestCreateGameWorld()
{
	std::string strWorldName = "INS_GOD_FLAME_71_80_LEVEL_1";
	CGameWorld* pGameWorld = this->GetWorldByName(strWorldName);

	printf("pGameWorld = 0x%x\n", pGameWorld);
	if (pGameWorld == NULL)
		return;

	CGameWorldLayer* pNewLayer = pGameWorld->CreateLayerTest(2);
	printf("pNewLayer = 0x%x\n", pNewLayer);

	//CGameWorldLayer* pLayer = pGameWorld->GetLayer(35);
	//printf("pLayer == 0x%x\n", pLayer);
	//if (pLayer == NULL)
	//	return;

}