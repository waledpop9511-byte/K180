#include "pch.h"
#include "MsgHandlerMgr.h"

__MSG_HANDLER_MAP_T CMsgHandlerMgr::m_inMsgHandlerMap;
__MSG_HANDLER_MAP_T CMsgHandlerMgr::m_outMsgHandlerMap;
__MSG_HANDLER_T CMsgHandlerMgr::m_inDefaultMsgHandler;
__MSG_HANDLER_T CMsgHandlerMgr::m_outDefaultMsgHandler;

void CMsgHandlerMgr::SetDefaultInMsgHandler(__MSG_HANDLER_T handler)
{
	m_inDefaultMsgHandler = handler;
}

void CMsgHandlerMgr::SetDefaultOutMsgHandler(__MSG_HANDLER_T handler)
{
	m_outDefaultMsgHandler = handler;
}

void CMsgHandlerMgr::SetInMsgHandler(uint16_t id, __MSG_HANDLER_T handler)
{
	if (m_inMsgHandlerMap.find(id) != m_inMsgHandlerMap.end())
		m_inMsgHandlerMap[id] = handler;
	else m_inMsgHandlerMap.insert(std::make_pair(id, handler));
}

void CMsgHandlerMgr::SetOutMsgHandler(uint16_t id, __MSG_HANDLER_T handler)
{
	if (m_outMsgHandlerMap.find(id) != m_outMsgHandlerMap.end())
		m_outMsgHandlerMap[id] = handler;
	else m_inMsgHandlerMap.insert(std::make_pair(id, handler));
}

__MSG_HANDLER_T CMsgHandlerMgr::GetInMsgHandler(uint16_t id)
{
	__MSG_HANDLER_MAP_T::const_iterator it = m_inMsgHandlerMap.find(id);
	return (it != m_inMsgHandlerMap.end()) ? it->second : m_inDefaultMsgHandler;
}

__MSG_HANDLER_T CMsgHandlerMgr::GetOutMsgHandler(uint16_t id)
{
	__MSG_HANDLER_MAP_T::const_iterator it = m_outMsgHandlerMap.find(id);
	return (it != m_outMsgHandlerMap.end()) ? it->second : m_outDefaultMsgHandler;
}