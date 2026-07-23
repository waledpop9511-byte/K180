#include "pch.h"
#include "TeleportConfirmMsgBox.h"
#include "NetCustoms.h"

#ifdef ENABLE_GUI_SYSTEM
void CTeleportConfirmMsgBox::OnConfirmClick()
{
	CMsgStreamBuffer* pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::TP_CONFIRM_BTN_PRESS);
	pMsg->Send();
}

void CTeleportConfirmMsgBox::OnCancelClick()
{

}

void CTeleportConfirmMsgBox::OnFormClosing()
{

}
#endif