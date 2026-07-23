#include "pch.h"
#include "IRMManager.h"

CIRMManager::FN_GET_RES_OBJ CIRMManager::s_pfnGetResObj;

#define FN_GET_RES_OBJ_OFFSET			0x008B51F0

void CIRMManager::Initialize()
{
	s_pfnGetResObj = reinterpret_cast<FN_GET_RES_OBJ>(FN_GET_RES_OBJ_OFFSET);
}