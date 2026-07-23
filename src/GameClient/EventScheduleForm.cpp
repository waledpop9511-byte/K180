#include "pch.h"
#include "EventScheduleForm.h"
#include "FormResMgr.h"

#define ROWS_PER_PAGE		10


CEventScheduleForm::CEventScheduleForm() : OSHGui::Form()
{

}

void CEventScheduleForm::InitializeComponent()
{
	this->SetupMainForm();
	this->SetupNavigationPanel();
	this->DisplayRows(1);
}

void CEventScheduleForm::SetupMainForm()
{
	ImagePtr frameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_EVENT_SCHEDULE);
	this->SetFormImage(frameImg);
	this->SetSize(frameImg->GetSize().Width, frameImg->GetSize().Height);
	this->SetText(L"");

	this->SetLocation(300, 300);

	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	this->SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);

	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CEventScheduleForm::HandleFormClosing, this, std::placeholders::_1)
	);
}

void CEventScheduleForm::SetupNavigationPanel()
{
	//The page selector panel.
	const int panelWidth = 100;
	const int panelHeight = 19;

	const int panelStartPosX = 136;
	const int panelStartPosY = 285;

	auto panel1 = new Panel();
	panel1->SetLocation(PointI(panelStartPosX, panelStartPosY));
	panel1->SetSize(SizeI(panelWidth, panelHeight));
	panel1->SetBackColor(Color::Empty());


	ImagePtr leftNavBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_NOFOCUS);
	ImagePtr leftNavBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_FOCUS);
	ImagePtr leftNavBtnPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_PRESS);

	ImagePtr rightNavBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_NOFOCUS);
	ImagePtr rightNavBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_FOCUS);
	ImagePtr rightNavBtnPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_PRESS);

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	//The previous page nav button.
	auto btnPrevPageNav = new Button();
	btnPrevPageNav->SetLocation(PointI(0, 0));
	btnPrevPageNav->SetSize(leftNavBtnNoFocusImg->GetSize());
	btnPrevPageNav->SetBackColor(Color::Empty());
	btnPrevPageNav->SetButtonImage(leftNavBtnNoFocusImg, leftNavBtnFocusImg, leftNavBtnPressImg, leftNavBtnNoFocusImg);
	btnPrevPageNav->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CEventScheduleForm::HandlePrevPageNavClick, this, std::placeholders::_1)
	);

	//The current page number label.
	m_lblCurPage = new Label();
	m_lblCurPage->SetLocation(leftNavBtnNoFocusImg->GetSize().Width + 4, 2);
	m_lblCurPage->SetText(L"1");

	//The next page nav button.
	auto btnNextPageNav = new Button();
	btnNextPageNav->SetLocation(m_lblCurPage->GetLocation().X + (m_lblCurPage->GetSize().Width) + 4, 0);
	btnNextPageNav->SetSize(rightNavBtnNoFocusImg->GetSize());
	btnNextPageNav->SetBackColor(Color::Empty());
	btnNextPageNav->SetButtonImage(rightNavBtnNoFocusImg, rightNavBtnFocusImg, rightNavBtnPressImg, rightNavBtnNoFocusImg);
	btnNextPageNav->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CEventScheduleForm::HandleNextPageNavClick, this, std::placeholders::_1)
	);

	//The refresh button.
	auto btnRefresh = new Button();
	btnRefresh->SetLocation((btnNextPageNav->GetLocation().X + btnNextPageNav->GetSize().Width) + 35, -1);
	btnRefresh->SetSize(btnMediumNoFocus->GetSize());
	btnRefresh->SetBackColor(Color::Empty());
	btnRefresh->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnRefresh->SetText(L"Refresh");
	btnRefresh->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CEventScheduleForm::HandleRefreshClick, this, std::placeholders::_1));

	panel1->AddControl(btnPrevPageNav);
	panel1->AddControl(m_lblCurPage);
	panel1->AddControl(btnNextPageNav);
	panel1->AddControl(btnRefresh);

	this->AddControl(panel1);
}

void CEventScheduleForm::AddRecord(SEventScheduleRecord stRecord)
{
	m_eventRecords.push_back(stRecord);
}

void CEventScheduleForm::ClearRecords()
{
	m_eventRecords.clear();
}

void CEventScheduleForm::AddRow(int rowID, std::string strName, std::string strStatus)
{
	int nPanelStartX = 46;
	const int panelWidth = 315;
	const int panelHeight = 23;
	const int panelStartPosY = 19;

	auto panel1 = new Panel();
	panel1->SetLocation(PointI(nPanelStartX, panelStartPosY + ((rowID * panelHeight))));
	panel1->SetSize(SizeI(panelWidth, panelHeight));
	panel1->SetBackColor(Color::Empty());

	//event name
	auto btnEventName = new Button();
	btnEventName->SetLocation(PointI(2, 1));
	btnEventName->SetBackColor(Color::Empty());
	btnEventName->SetText(std::wstring(strName.begin(), strName.end()));
	panel1->AddControl(btnEventName);

	//event status
	auto btnStatus = new Button();
	btnStatus->SetLocation(PointI(136, 1));
	btnStatus->SetSize(SizeI(110, 24));
	btnStatus->SetBackColor(Color::Empty());
	btnStatus->SetText(std::wstring(strStatus.begin(), strStatus.end()));
	panel1->AddControl(btnStatus);


	panel1->AddControl(btnStatus);



	AddControl(panel1);

	m_rowPanels.push_back(panel1);
}

void CEventScheduleForm::ClearRows()
{
	for (auto row : m_rowPanels)
		this->RemoveControl(row);

	m_rowPanels.clear();
}

void CEventScheduleForm::DisplayRows(int nPageID)
{
	this->ClearRows();

	//Magic, do not touch.
	int rangeStart = ((nPageID * ROWS_PER_PAGE) - ROWS_PER_PAGE);

	//Clear previously rendered rows.
	this->ClearRows();

	auto begin = m_eventRecords.begin() + rangeStart;
	std::vector<SEventScheduleRecord>::iterator itEnd;

	if (begin + ROWS_PER_PAGE >= m_eventRecords.end())
		itEnd = (m_eventRecords.end());
	else itEnd = (begin + ROWS_PER_PAGE);

	int rowID = 1;

	for (auto it = begin; it != itEnd; ++it)
		this->AddRow(rowID++, it->strEventName, it->strStatus);
}

void CEventScheduleForm::SendRefreshReq()
{
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::GUI_EVENT_SCHEDULE_GET_INFO);
	pMsg->Send();
}

E_MSG_HANDLER_RESULT CEventScheduleForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
	this->ClearRows();
	this->ClearRecords();

	auto nCount = pMsg->Read<int>();
	for (int i = 0; i < nCount; i++)
	{
		std::string strEvName = pMsg->ReadStringA();
		std::string strEvStatus = pMsg->ReadStringA();
		//printf("name %s status %s\n", strEvName.c_str(), strEvStatus.c_str());

		SEventScheduleRecord record(strEvName, strEvStatus);
		this->AddRecord(record);
	}

	this->DisplayRows(1);

	return E_MSG_HANDLER_RESULT::BLOCK;
}


void CEventScheduleForm::HandlePrevPageNavClick(Control* ctrl)
{
	if (m_eventRecords.empty())
		return;

	int curPageID = _wtoi(m_lblCurPage->GetText().c_str());
	int newPageID = 0;

	if ((curPageID - 1) == 0)
		newPageID = 1;
	else newPageID = (curPageID - 1);

	wchar_t szBuffer[4] = { 0 };
	wsprintf(szBuffer, L"%d", newPageID);

	m_lblCurPage->SetText(szBuffer);
	this->DisplayRows(newPageID);
}

void CEventScheduleForm::HandleNextPageNavClick(Control* ctrl)
{
	if (m_eventRecords.empty())
		return;

	int curPageID = _wtoi(m_lblCurPage->GetText().c_str());

	int totalPages = (m_eventRecords.size() / ROWS_PER_PAGE);
	int tail = (m_eventRecords.size() % ROWS_PER_PAGE);
	if (tail > 0)
		++totalPages;

	if ((curPageID + 1) > totalPages)
		return;

	int newPageID = (curPageID + 1);
	wchar_t szBuffer[4] = { 0 };
	wsprintf(szBuffer, L"%d", newPageID);

	m_lblCurPage->SetText(szBuffer);
	this->DisplayRows(newPageID);
}

void CEventScheduleForm::HandleFormClosing(Control* ctrl)
{
	m_lblCurPage->SetText(L"1");
	this->ClearRows();
	this->DisplayRows(1);
}

void CEventScheduleForm::HandleRefreshClick(Control* ctrl)
{
	m_lblCurPage->SetText(L"1");
	this->SendRefreshReq();
}