#include "pch.h"
#include "UiCommon.h"
#include "MemoryUtility.h"
#define FN_CNIFWORLDMAP_TOGGLE_OFFSET	0x0079ABE0
#define FN_CNIFWND_MOVE_OFFSET			0x006529A0
#define FN_CNIFWND_IS_VISIBLE_OFFSET	0x00B8F530

void CUiCommon::Initialize()
{

}

void CUiCommon::Move(CNIFWnd* pWnd, int posX, int posY)
{
	reinterpret_cast<void(__thiscall*)(void*, int, int)>(FN_CNIFWND_MOVE_OFFSET)(pWnd, posX, posY);
}

bool CUiCommon::IsVisible(CNIFWnd* pWnd)
{
	return reinterpret_cast<bool(__thiscall*)(CNIFWnd*)>(FN_CNIFWND_IS_VISIBLE_OFFSET)(pWnd);
}

void CUiCommon::SetVisible(CNIFWnd* pWnd, bool bVisible)
{
	reinterpret_cast<void(__thiscall*)(CNIFWnd * pWnd, bool)>(0x00652B70)(pWnd, bVisible);
}

int CUiCommon::GetSlotID(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x34, int);
}

int CUiCommon::GetPosX(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x40, int);
}

int CUiCommon::GetPosY(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x44, int);
}

int CUiCommon::GetWidth(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x48, int);
}

int CUiCommon::GetHeight(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x4C, int);
}


int CUiCommon::GetUniqueID(void* pCtrl)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pCtrl, 0x34, int);
}