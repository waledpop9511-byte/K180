#include "pch.h"
#include "ItemChestForm.h"
#include "MsgStreamBuffer.h"

#define FORM_START_POS_X	300
#define FORM_START_POS_Y	300

struct SSelectedItem
{
	int nRecordDBID;
	Panel* pPanel;
};

CItemChestForm::CItemChestForm() : OSHGui::Form()
{

}

void CItemChestForm::InitializeComponent()
{
	this->SetupMainForm();
	this->SetupNavigationPanel();

#if 1 == 0
	SItemChestRecord stRecordFirst;
	stRecordFirst.nDbRecordID = 500;
	stRecordFirst.Name = "Squirrel Summon Scroll";
	stRecordFirst.nQuantity = 1337;
	stRecordFirst.Date = "13.01.2021";
	stRecordFirst.Type = "Squirrel";

	SItemChestRecord stRecordSecond;
	stRecordSecond.nDbRecordID = 501;
	stRecordSecond.Name = "Pony Scroll";
	stRecordSecond.nQuantity = 1321;
	stRecordSecond.Date = "14.01.2020";
	stRecordSecond.Type = "Pet";

	m_vItems.push_back(stRecordFirst);
	m_vItems.push_back(stRecordSecond);

	for (int i = 0; i < 20; i++)
	{
		SItemChestRecord stRecordS;
		stRecordS.nDbRecordID = 500 + i + 5;

		if (i > 10)
			stRecordS.Name = "Pony Scroll";
		else stRecordS.Name = "Page Test";

		stRecordS.nQuantity = 1321;
		stRecordS.Date = "14.01.2020";
		stRecordS.Type = "Accessory";

		m_vItems.push_back(stRecordS);
	}
#endif

	//Display first page rows.
	this->DisplayRows(1);
}

void CItemChestForm::SetupMainForm()
{
	ImagePtr pMainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_ITEM_CHEST);

	ImagePtr pCloseBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr pCloseBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr pCloseBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	m_lblEmptySlotsText = new Label();
	m_lblEmptySlotsText->SetText(L"Remaining Slots: ");
	m_lblEmptySlotsText->SetLocation(557, 389);
	

	m_lblEmptySlotsValue = new Label();
	m_lblEmptySlotsValue->SetText(L"105");
	m_lblEmptySlotsValue->SetLocation(637, 389);

	this->AddControl(m_lblEmptySlotsText);
	this->AddControl(m_lblEmptySlotsValue);

	this->SetFormImage(pMainFrameImg);
	this->SetCloseButtonImage(pCloseBtnNoFocus, pCloseBtnFocus, pCloseBtnPress);

	this->SetSize(SizeI(pMainFrameImg->GetSize().Width, pMainFrameImg->GetSize().Height));
	this->SetLocation(PointI(FORM_START_POS_X, FORM_START_POS_Y));
	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CItemChestForm::HandleOnFormClosing, this, std::placeholders::_1));
	
	this->SendItemListReqMsg();
}


void CItemChestForm::SetupNavigationPanel()
{
	ImagePtr btnLeftNavNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_NOFOCUS);
	ImagePtr btnLeftNavFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_FOCUS);
	ImagePtr btnLeftNavPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_PRESS);

	ImagePtr btnRightNavNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_NOFOCUS);
	ImagePtr btnRightNavFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_FOCUS);
	ImagePtr btnRightNavPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_PRESS);

	m_btnPrevPage = new Button();
	m_btnPrevPage->SetName("btnPrevPage");
	m_btnPrevPage->SetLocation(322, 360);
	m_btnPrevPage->SetSize(btnLeftNavFocusImg->GetSize());
	m_btnPrevPage->SetButtonImage(btnLeftNavNoFocusImg, btnLeftNavFocusImg, btnLeftNavPressImg, btnLeftNavNoFocusImg);
	m_btnPrevPage->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CItemChestForm::HandleOnPrevNavButtonClick, this, std::placeholders::_1));
	
	this->AddControl(m_btnPrevPage);

	m_btnNextPage = new Button();
	m_btnNextPage->SetName("btnNextPage");
	m_btnNextPage->SetLocation(350, 360);
	m_btnNextPage->SetSize(btnRightNavNoFocusImg->GetSize());
	m_btnNextPage->SetButtonImage(btnRightNavNoFocusImg, btnRightNavFocusImg, btnRightNavPressImg, btnRightNavNoFocusImg);
	m_btnNextPage->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CItemChestForm::HandleOnNextNavButtonClick, this, std::placeholders::_1));

	this->AddControl(m_btnNextPage);

	m_lblCurPageNr = new Label();
	m_lblCurPageNr->SetName("lblCurPage");
	m_lblCurPageNr->SetLocation(PointI(342, 362));
	m_lblCurPageNr->SetText(L"1");

	this->AddControl(m_lblCurPageNr);
}

void CItemChestForm::SetLocationDependingOnRes()
{

}



void CItemChestForm::AddRow(int nRowID, SItemChestRecord stRecord)
{
	const int nPanelWidth = 624;
	const int nPanelHeight = 23;

	const int nPanelStartPosX = -4;
	const int nPanelStartPosY = 18;


	auto pPanel = new Panel();
	
	int nPosY = (nPanelHeight + (nRowID * nPanelHeight)) + nPanelStartPosY;
	pPanel->SetSize(SizeI(nPanelWidth, nPanelHeight));
	pPanel->SetLocation(PointI(nPanelStartPosX, nPosY));
	pPanel->SetBackColor(Color::Empty());
	
	//ID
	auto btnRowID = new Button();
	btnRowID->SetLocation(PointI(1, 1));
	btnRowID->SetBackColor(Color::Empty());
	int curPageID = _wtoi(m_lblCurPageNr->GetText().c_str());
	int nRecordID = (nRowID + (curPageID * ROWS_PER_PAGE)) - ROWS_PER_PAGE;
	wchar_t szRowID[16] = { 0 };
	wsprintf(szRowID, L"#%d", nRecordID);
	btnRowID->SetText(szRowID);
	pPanel->AddControl(btnRowID);

	//Item name
	auto btnItemName = new Button();
	btnItemName->SetLocation(PointI(110, 1));
	btnItemName->SetBackColor(Color::Empty());
	btnItemName->SetText(std::wstring(stRecord.Name.begin(), stRecord.Name.end()));
	pPanel->AddControl(btnItemName);

	//Quantity
	auto btnItemQuantity = new Button();
	btnItemQuantity->SetLocation(PointI(240, 1));
	btnItemQuantity->SetBackColor(Color::Empty());

	wchar_t szItemQuantity[32] = { 0 };
	wsprintf(szItemQuantity, L"%d\n", stRecord.nQuantity);
	btnItemQuantity->SetText(szItemQuantity);
	pPanel->AddControl(btnItemQuantity);

	//Date
	auto btnItemDate = new Button();
	btnItemDate->SetLocation(PointI(330, 1));
	btnItemDate->SetBackColor(Color::Empty());
	btnItemDate->SetText(std::wstring(stRecord.Date.begin(), stRecord.Date.end()));
	pPanel->AddControl(btnItemDate);

	//Type
	auto btnItemType = new Button();
	btnItemType->SetLocation(PointI(435, 1));
	btnItemType->SetBackColor(Color::Empty());
	btnItemType->SetText(std::wstring(stRecord.Type.begin(), stRecord.Type.end()));
	pPanel->AddControl(btnItemType);

	//Take button
	auto btnItemTake = new Button();
	btnItemTake->SetLocation(PointI(575, 3));
	btnItemTake->SetSize(SizeI(41, 18));
	btnItemTake->SetText(L"Take");

	btnItemTake->SetTag(stRecord.nDbRecordID);

	ImagePtr pBtnItemTakeNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_NO_FOCUS);
	ImagePtr pBtnItemTakeFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_FOCUS);
	ImagePtr pBtnItemTakePress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_PRESS);
	ImagePtr pBtnItemTakeDisabled = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_DISABLED);

	btnItemTake->SetButtonImage(pBtnItemTakeNoFocus, pBtnItemTakeFocus, pBtnItemTakePress, pBtnItemTakeDisabled);
	btnItemTake->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CItemChestForm::HandleOnTakeButtonClick, this, std::placeholders::_1));


	pPanel->AddControl(btnItemTake);

	m_vRowPanels.push_back(pPanel);
	this->AddControl(pPanel);
}

void CItemChestForm::DisplayRows(int nPageID)
{
	this->ClearRows();

	int nRangeStart = ((nPageID * ROWS_PER_PAGE) - ROWS_PER_PAGE);

	auto itBegin = m_vItems.begin() + nRangeStart;

	std::vector<SItemChestRecord>::iterator itEnd;

	if (itBegin + ROWS_PER_PAGE >= m_vItems.end())
		itEnd = m_vItems.end();
	else itEnd = itBegin + ROWS_PER_PAGE;

	int nRowID = 1;
	for (auto itCurRow = itBegin; itCurRow != itEnd; ++itCurRow)
		this->AddRow(nRowID++, *itCurRow);
}

void CItemChestForm::ClearRows()
{
	for (auto& itRow : m_vRowPanels)
	{
		this->RemoveControl(itRow);
		//When removing a control, if the control is under mouse, the
		//event handlers for that control are still 'executed'.
		itRow->SetLocation(-1500, -1500);
	}

	m_vRowPanels.clear();
}

void CItemChestForm::HandleOnFormClosing(Control* pCtrl)
{
	m_lblCurPageNr->SetText(L"1");

	m_vItems.clear();
	this->ClearRows();
}

void CItemChestForm::HandleOnPrevNavButtonClick(Control* pCtrl)
{
	if (m_vItems.empty())
		return;

	int curPageID = _wtoi(m_lblCurPageNr->GetText().c_str());
	int newPageID = 0;

	if ((curPageID - 1) == 0)
		newPageID = 1;
	else newPageID = (curPageID - 1);

	wchar_t szBuffer[4] = { 0 };
	wsprintf(szBuffer, L"%d", newPageID);

	m_lblCurPageNr->SetText(szBuffer);
	this->DisplayRows(newPageID);
}

void CItemChestForm::HandleOnNextNavButtonClick(Control* pCtrl)
{
	if (m_vItems.empty())
		return;

	int curPageID = _wtoi(m_lblCurPageNr->GetText().c_str());

	int totalPages = (m_vItems.size() / ROWS_PER_PAGE);
	int tail = (m_vItems.size() % ROWS_PER_PAGE);
	if (tail > 0)
		++totalPages;

	if ((curPageID + 1) > totalPages)
		return;

	int newPageID = (curPageID + 1);
	wchar_t szBuffer[4] = { 0 };
	wsprintf(szBuffer, L"%d", newPageID);

	m_lblCurPageNr->SetText(szBuffer);
	this->DisplayRows(newPageID);
}

//TODO: send a req msg to filter to obtain the item.
//the actual control removal needs to be executed from the ack msg handler, this is just a 'demo' code.
void CItemChestForm::HandleOnTakeButtonClick(Control* pCtrl)
{
	int nRecordDBID = pCtrl->GetTag().CastTo<int>();
	this->SendTakeItemReqMsg(nRecordDBID);

#if 1 == 0
	this->ClearRows();

	int nRecordDBID = pCtrl->GetTag().CastTo<int>();

	std::vector<SItemChestRecord>::iterator itItem = std::find_if(
		m_vItems.begin(), m_vItems.end(), [&nRecordDBID](const SItemChestRecord& stRecord)
		{
			return stRecord.nDbRecordID == nRecordDBID;
		});


	if (itItem != m_vItems.end())
		m_vItems.erase(itItem);

	char nCurPageID = atoi(m_lblCurPageNr->GetText().c_str());
	this->DisplayRows(nCurPageID);
#endif
}

void CItemChestForm::ReadItemListMsg(CMsgStreamBuffer* pMsg)
{
	this->ClearRows();

	auto nEmptySlotCount = pMsg->Read<int>();

	wchar_t szBuf[6] = { 0 };
	wsprintf(szBuf, L"%d", nEmptySlotCount);

	m_lblEmptySlotsValue->SetText(szBuf);

	auto nItemCount = pMsg->Read<int>();
	for (int i = 0; i < nItemCount; i++)
	{
		SItemChestRecord stRecord;
		stRecord.nDbRecordID = pMsg->Read<int>();
		stRecord.Name = pMsg->ReadStringA();
		stRecord.nQuantity = pMsg->Read<int>();
		stRecord.Date = pMsg->ReadStringA();
		stRecord.Type = pMsg->ReadStringA();

		m_vItems.push_back(stRecord);
	}

	this->DisplayRows(1);
}

void CItemChestForm::ReadItemTakeMsg(CMsgStreamBuffer* pMsg)
{
	auto nEmptySlotCount = pMsg->Read<int>();

	wchar_t szBuf[6] = { 0 };
	wsprintf(szBuf, L"%d", nEmptySlotCount);

	m_lblEmptySlotsValue->SetText(szBuf);

	auto nRecordDBID = pMsg->Read<int>();
	bool bSuccess = pMsg->Read<bool>();

	//TODO: Report
	if (!bSuccess)
		return;

	std::vector<SItemChestRecord>::iterator it = std::find_if(
		m_vItems.begin(), m_vItems.end(),
		[&nRecordDBID](const SItemChestRecord& stRecord)
		{
			return stRecord.nDbRecordID == nRecordDBID;
		});

	if (it == m_vItems.end())
		return;

	m_vItems.erase(it);

	this->ClearRows();
	char nCurPageID = _wtoi(m_lblCurPageNr->GetText().c_str());
	this->DisplayRows(nCurPageID);
}

void CItemChestForm::SendItemListReqMsg()
{
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::ITEM_CHEST_ITEM_LIST);
	pMsg->Send();
}

void CItemChestForm::SendTakeItemReqMsg(int nRecordDBID)
{
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::ITEM_CHEST_TAKE_ITEM);
	pMsg->Write<int>(nRecordDBID);
	pMsg->Send();
}
