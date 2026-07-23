#include "pch.h"
#include "GObjChar.h"

bool CGObjChar::RefreshHealthMana()
{
	return reinterpret_cast<bool(__thiscall*)(CGObjChar*)>(0x004A8510)(this);
}

void CGObjChar::SetHealth(int nHealth)
{
	//CInstanceChar
	CInstance* pInstance = this->GetInstance();
	MEMUTIL_WRITE_BY_PTR_OFFSET(pInstance, 0x2c, int, nHealth);

	//MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0xA00, int, nHealth);
	//MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0xA04, int, nMana);
	//LOG_WRITE(LOG_WARNING, "Update hp mp %d %d newww", nHealth, nMana);
}