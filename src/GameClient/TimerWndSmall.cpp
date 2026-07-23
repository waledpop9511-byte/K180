#include "pch.h"
#include "TimerWndSmall.h"


void CTimerWndSmall::InitializeComponent()
{
	ImagePtr imgBlank = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	this->SetSize(150, 70);
	this->SetCloseButtonEnabled(false);
	this->SetDragAble(true);
	this->SetCloseButtonImage(imgBlank, imgBlank, imgBlank);
}

void CTimerWndSmall::SetLocationDependingOnRes()
{
	this->SetLocation(200, 200);
}

void CTimerWndSmall::SetConfig(STimerWndSmallConfig stConfig)
{
	s_stConfig = stConfig;
}

void CTimerWndSmall::SetImage(std::wstring path)
{

}

void CTimerWndSmall::ReadMsg(CMsgStreamBuffer* pMsg)
{

}