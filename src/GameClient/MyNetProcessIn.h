#pragma once
#include "pch.h"
#include "NetCustoms.h"
class CMsgStreamBuffer;

class CMyNetProcessIn
{
public:
	static E_MSG_HANDLER_RESULT On_SERVER_SKILL_CASTING_DATA(CMsgStreamBuffer* pMsg);
};