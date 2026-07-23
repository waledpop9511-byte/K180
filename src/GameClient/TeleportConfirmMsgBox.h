#pragma once
#include "pch.h"
#include "MsgBoxWithConfirmation.h"

#ifdef ENABLE_GUI_SYSTEM
class CTeleportConfirmMsgBox : public CMsgBoxWithConfirmation
{
public:

	CTeleportConfirmMsgBox() : CMsgBoxWithConfirmation(L"Confirmation", L"Confirm teleport") {}

	virtual void OnConfirmClick() override;
	virtual void OnCancelClick() override;
	virtual void OnFormClosing() override;
};
#endif