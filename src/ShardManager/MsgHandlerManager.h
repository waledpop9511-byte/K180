#pragma once
#include "pch.h"

class CMsgStreamBuffer;
typedef void* (__stdcall FN_CUSTOM_NET_MSG_HANDLER)(LPVOID lpContext, CMsgStreamBuffer* pMsg);

class CMsgHandlerManager
{
public:
	static void Setup();
};