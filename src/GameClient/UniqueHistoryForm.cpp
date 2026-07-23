#include "pch.h"
#include "UniqueHistoryForm.h"
#include "FormResMgr.h"

#ifdef ENABLE_GUI_SYSTEM

#define ROWS_PER_PAGE	 10

CUniqueHistoryForm::CUniqueHistoryForm() : OSHGui::Form()
{

}

void CUniqueHistoryForm::InitializeComponent()
{
	this->SetupMainForm();
	this->SetupNavigationPanel();

	//SUniqueHistoryRecord record1("Unique1", "Chernobyl", "0h 00m 00s ago");
	//this->AddUniqueRecord(record1);

	this->DisplayRows(1);
}

void CUniqueHistoryForm::SetupMainForm()
{
	ImagePtr frameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_UNIQUE_HISTORY);
	this->SetFormImage(frameImg);
	this->SetSize(frameImg->GetSize().Width, frameImg->GetSize().Height);
	this->SetText(L"Unique History");
	this->SetLocation(PointI(300, 300));

	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	this->SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);

	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CUniqueHistoryForm::HandleFormClosing, this, std::placeholders::_1)
	);
}

void CUniqueHistoryForm::SetupNavigationPanel()
{
	//The page selector panel.
	const int panelWidth = 100;
	const int panelHeight = 19;

	const int panelStartPosX = 155;
	const int panelStartPosY = 240;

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
		std::bind(&CUniqueHistoryForm::HandlePrevPageNavClick, this, std::placeholders::_1)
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
		std::bind(&CUniqueHistoryForm::HandleNextPageNavClick, this, std::placeholders::_1)
	);

	//The refresh button.
	auto btnRefresh = new Button();
	btnRefresh->SetLocation((btnNextPageNav->GetLocation().X + btnNextPageNav->GetSize().Width) + 35, -1);
	btnRefresh->SetSize(btnMediumNoFocus->GetSize());
	btnRefresh->SetBackColor(Color::Empty());
	btnRefresh->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnRefresh->SetText(L"Refresh");
	btnRefresh->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CUniqueHistoryForm::HandleRefreshClick, this, std::placeholders::_1));

	panel1->AddControl(btnPrevPageNav);
	panel1->AddControl(m_lblCurPage);
	panel1->AddControl(btnNextPageNav);
	panel1->AddControl(btnRefresh);

	this->AddControl(panel1);
}

void CUniqueHistoryForm::DisplayRows(int pageID)
{
	this->ClearRows();

	//Magic, do not touch.
	int rangeStart = ((pageID * ROWS_PER_PAGE) - ROWS_PER_PAGE);

	//Clear previously rendered rows.
	this->ClearRows();

	auto begin = m_uniqueRecords.begin() + rangeStart;
	std::vector<SUniqueHistoryRecord>::iterator itEnd;

	if (begin + ROWS_PER_PAGE >= m_uniqueRecords.end())
		itEnd = (m_uniqueRecords.end());
	else itEnd = (begin + ROWS_PER_PAGE);

	int rowID = 1;

	for (auto it = begin; it != itEnd; ++it)
		this->AddRow(rowID++, it->UniqueName, it->KillerName, it->Status);
}

void CUniqueHistoryForm::AddUniqueRecord(SUniqueHistoryRecord record)
{
	m_uniqueRecords.push_back(record);
}

void CUniqueHistoryForm::ClearUniqueRecords()
{
	m_uniqueRecords.clear();

}

void CUniqueHistoryForm::AddRow(int rowID, std::string uniqueName, std::string killerName, std::string status)
{
	const int panelWidth = 315;
	const int panelHeight = 19;
	const int panelStartPosX = 35;

	auto panel1 = new Panel();
	panel1->SetLocation(PointI(panelStartPosX, panelHeight + (rowID * panelHeight)));
	panel1->SetSize(SizeI(panelWidth, panelHeight));
	panel1->SetBackColor(Color::Empty());

	//The unique name.
	auto btnUniqueName = new Button();
	btnUniqueName->SetLocation(PointI(2, 1));
	btnUniqueName->SetBackColor(Color::Empty());
	btnUniqueName->SetText(std::wstring(uniqueName.begin(), uniqueName.end()));
	panel1->AddControl(btnUniqueName);

	//The killer name.
	auto btnKillerName = new Button();
	btnKillerName->SetLocation(PointI(103, 1));
	btnKillerName->SetSize(SizeI(110, 24));
	btnKillerName->SetBackColor(Color::Empty());
	btnKillerName->SetText(std::wstring(killerName.begin(), killerName.end()));
	panel1->AddControl(btnKillerName);
	
	//The unique status.
	auto btnStatus = new Button();
	btnStatus->SetLocation(PointI(210, 1));
	btnStatus->SetSize(SizeI(96, 24));
	btnStatus->SetBackColor(Color::Empty());

	//Hacky, just testing.
	btnStatus->SetText(std::wstring(status.begin(), status.end()));
	if (strcmp(status.c_str(), "ALIVE") == 0)
	{
		btnStatus->SetForeColor(Color::Green());
		btnStatus->SetText(L"Alive");
	}

	panel1->AddControl(btnStatus);



	AddControl(panel1);

	m_rowPanels.push_back(panel1);
}

void CUniqueHistoryForm::ClearRows()
{
	for (auto row : m_rowPanels)
		this->RemoveControl(row);

	m_rowPanels.clear();
}

void CUniqueHistoryForm::HandlePrevPageNavClick(Control* ctrl)
{
	if (m_uniqueRecords.empty())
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

void CUniqueHistoryForm::HandleNextPageNavClick(Control* ctrl)
{
	if (m_uniqueRecords.empty())
		return;

	int curPageID = _wtoi(m_lblCurPage->GetText().c_str());

	int totalPages = (m_uniqueRecords.size() / ROWS_PER_PAGE);
	int tail = (m_uniqueRecords.size() % ROWS_PER_PAGE);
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

void CUniqueHistoryForm::HandleFormClosing(Control* ctrl)
{
	m_lblCurPage->SetText(L"1");
	this->ClearRows();
	this->DisplayRows(1);
}

void CUniqueHistoryForm::SendRefreshReq()
{
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::LAST_UNIQUE_KILL_INFO);
	pMsg->Send();
}

E_MSG_HANDLER_RESULT CUniqueHistoryForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
	std::cout << __FUNCTION__ << " entered" << std::endl;

	this->ClearRows();
	this->ClearUniqueRecords();

	auto recordCount = pMsg->Read<int>();

	for (int i = 0; i < recordCount; i++)
	{
		std::string codename = pMsg->ReadStringA();
		std::string killer = pMsg->ReadStringA();
		std::string time = pMsg->ReadStringA();

		printf("Codename = %s, Killer = %s, Time = %s\n",
			codename.c_str(), killer.c_str(), time.c_str());

		SUniqueHistoryRecord record(codename, killer, time);
		this->AddUniqueRecord(record);
	}

	this->DisplayRows(1);

	//We dont want client to receive the msg, it will crash.
	return E_MSG_HANDLER_RESULT::BLOCK;
}

void CUniqueHistoryForm::HandleRefreshClick(Control* ctrl)
{
	m_lblCurPage->SetText(L"1");
	this->SendRefreshReq();
}


#endif