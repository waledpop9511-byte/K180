#pragma once
#include "pch.h"


class CMsgStreamBuffer;

enum class E_MSG_HANDLER_RESULT
{
	PASS_THROUGH,
	BLOCK
};

#define __MSG_HANDLER_T		std::function<E_MSG_HANDLER_RESULT(void* pSender, CMsgStreamBuffer*)>
#define __MSG_HANDLER_MAP_T	std::map<uint16_t, __MSG_HANDLER_T>

class CMsgHandlerMgr
{
private:
	static __MSG_HANDLER_MAP_T m_inMsgHandlerMap;
	static __MSG_HANDLER_MAP_T m_outMsgHandlerMap;
	static __MSG_HANDLER_T m_inDefaultMsgHandler;
	static __MSG_HANDLER_T m_outDefaultMsgHandler;

public:
	static void SetDefaultInMsgHandler(__MSG_HANDLER_T handler);
	static void SetDefaultOutMsgHandler(__MSG_HANDLER_T handler);

	static void SetInMsgHandler(uint16_t id, __MSG_HANDLER_T handler);
	static void SetOutMsgHandler(uint16_t id, __MSG_HANDLER_T handler);

	static __MSG_HANDLER_T GetInMsgHandler(uint16_t id);
	static __MSG_HANDLER_T GetOutMsgHandler(uint16_t id);
};