#include "pch.h"
#include "DynamicRankingForm.h"
#include "FormResMgr.h"
#include "NetCustoms.h"


#ifdef ENABLE_GUI_SYSTEM

#define ROWS_PER_PAGE	 10


void CDynamicRankingForm::InitializeComponent()
{
	this->SetupMainForm();
    this->SetupNavigationPanel();
    this->SetupTabSwitchPanel();

    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::GEAR;

    //m_records.emplace(E_DYNAMIC_RANKING_TYPE::GLOBAL_UNIQUE, std::vector<SRankingRecord>());

    this->DisplayServerRankingRows(E_DYNAMIC_RANKING_TYPE::GEAR, 1);
}

void CDynamicRankingForm::SetupMainForm()
{
    using namespace OSHGui;
    using namespace OSHGui::Misc;
    using namespace OSHGui::Drawing;

    SetName("form1");
    SetText(L"Dynamic Ranking");

    ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_DYNAMIC_RANKING);
    ImagePtr uniquesMainPanelImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PANEL_DYNAMIC_RANKING_UNIQUES);

    ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
    ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
    ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

    this->SetFormImage(mainFrameImg);
    this->SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
    this->SetSize(mainFrameImg->GetSize());
    this->GetFormClosingEvent() += FormClosingEventHandler(
        std::bind(&CDynamicRankingForm::HandleFormClosing, this, std::placeholders::_1));

    auto mainPanel = new Panel();
    
    m_pbMainPanel = new PictureBox();
    m_pbMainPanel->SetSize(368, 286);
    this->SetNormalMainPanelImg();

    mainPanel->SetLocation(1, 30);
    mainPanel->SetSize(368, 286);
    mainPanel->AddControl(m_pbMainPanel);

    this->AddControl(mainPanel);

    auto dummyRecord = SRankingRecord("Dummy", "Dummy", "Dummy");
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::GEAR, dummyRecord);
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::UNIQUES, dummyRecord);
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::GUILD, dummyRecord);
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::ALCHEMY, dummyRecord);
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::JOB_TRADER, dummyRecord);
    this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::JOB_THIEF, dummyRecord);
    //this->AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE::HONOR, dummyRecord);

    auto dummyOwnRankRecord = SOwnRankingRecord(0, "Dummy", "Dummy", "Dummy");
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::GEAR] = dummyOwnRankRecord;
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::UNIQUES] = dummyOwnRankRecord;
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::GUILD] = dummyOwnRankRecord;
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::ALCHEMY] = dummyOwnRankRecord;
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::JOB_TRADER] = dummyOwnRankRecord;
    m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::JOB_THIEF] = dummyOwnRankRecord;
    //m_ownRankingRecords[E_DYNAMIC_RANKING_TYPE::HONOR] = dummyOwnRankRecord;

    m_curOwnRankingRowPanel = NULL;

}

void CDynamicRankingForm::SetupNavigationPanel()
{
    //The page selector panel.
    const int panelWidth = 100;
    const int panelHeight = 19;

    const int panelStartPosX = 155;
    const int panelStartPosY = 290;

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
        std::bind(&CDynamicRankingForm::HandlePrevPageNavClick, this, std::placeholders::_1)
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
        std::bind(&CDynamicRankingForm::HandleNextPageNavClick, this, std::placeholders::_1)
    );

    //The refresh button.
    auto btnRefresh = new Button();
    btnRefresh->SetLocation((btnNextPageNav->GetLocation().X + btnNextPageNav->GetSize().Width) + 35, -1);
    btnRefresh->SetSize(btnMediumNoFocus->GetSize());
    btnRefresh->SetBackColor(Color::Empty());
    btnRefresh->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
    btnRefresh->SetText(L"Refresh");
    btnRefresh->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleRefreshClick, this, std::placeholders::_1));

    panel1->AddControl(btnPrevPageNav);
    panel1->AddControl(m_lblCurPage);
    panel1->AddControl(btnNextPageNav);
    panel1->AddControl(btnRefresh);

    this->AddControl(panel1);
}

void CDynamicRankingForm::SetupTabSwitchPanel()
{
    const int panelWidth = 100;
    const int panelHeight = 19;

    const int panelStartPosX = 8;
    const int panelStartPosY = 10;

    const int nBtnWidth = 52;

    auto panel = new Panel();
    panel->SetSize(panelWidth, panelHeight);
    panel->SetLocation(panelStartPosX, panelStartPosY);

    printf("v2\n");
    ImagePtr tabBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_NOFOCUS);
    ImagePtr tabBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_FOCUS);

    auto sz = tabBtnNoFocus->GetSize();
    printf("btn size (no focus) = %f\n", sz.Width);

    //60, 24
    auto btnGearTab = new Button();
    btnGearTab->SetLocation(0, 0);
    btnGearTab->SetSize(nBtnWidth, 24);
    btnGearTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnGearTab->SetText(L"Gear");
    btnGearTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleGearTabClick, this, std::placeholders::_1));
    panel->AddControl(btnGearTab);

    auto btnUniquesTab = new Button();
    btnUniquesTab->SetLocation(nBtnWidth, 0);
    btnUniquesTab->SetSize(nBtnWidth, 24);
    btnUniquesTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnUniquesTab->SetText(L"Unique");
    btnUniquesTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleUniquesTabClick, this, std::placeholders::_1));
    panel->AddControl(btnUniquesTab);


    auto btnGuildTab = new Button();
    
    btnGuildTab->SetLocation(nBtnWidth * 2, 0);
    btnGuildTab->SetSize(nBtnWidth, 24);
    btnGuildTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnGuildTab->SetText(L"Guild");
    btnGuildTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleGuildTabClick, this, std::placeholders::_1));
    panel->AddControl(btnGuildTab);


    auto btnAlchemyTab = new Button();
    btnAlchemyTab->SetLocation(nBtnWidth * 3, 0);
    btnAlchemyTab->SetSize(nBtnWidth, 24);
    btnAlchemyTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnAlchemyTab->SetText(L"Alchemy");
    btnAlchemyTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleAlchemyTabClick, this, std::placeholders::_1));
    panel->AddControl(btnAlchemyTab);

    auto btnTraderTab = new Button();
    btnTraderTab->SetLocation(nBtnWidth * 4, 0);
    btnTraderTab->SetSize(nBtnWidth, 24);
    btnTraderTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnTraderTab->SetText(L"Trader");
    btnTraderTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleJobTraderTabClick, this, std::placeholders::_1));
    panel->AddControl(btnTraderTab);

    auto btnThiefTab = new Button();
    btnThiefTab->SetLocation(nBtnWidth * 5, 0);
    btnThiefTab->SetSize(nBtnWidth, 24);
    btnThiefTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnThiefTab->SetText(L"Thief");
    btnThiefTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleJobThiefTabClick, this, std::placeholders::_1));
    panel->AddControl(btnThiefTab);

    /*
    auto btnHonorTab = new Button();
    btnHonorTab->SetLocation(52 + 52 + 52 + 52 + 52 + 52, 0);
    btnHonorTab->SetSize(52, 24);
    btnHonorTab->SetButtonImage(tabBtnNoFocus, tabBtnFocus, tabBtnFocus, tabBtnNoFocus);
    btnHonorTab->SetText(L"Honor");
    btnHonorTab->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CDynamicRankingForm::HandleHonorTabClick, this, std::placeholders::_1));
    panel->AddControl(btnHonorTab);
    */

    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::GEAR, btnGearTab);
    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::UNIQUES, btnUniquesTab);
    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::GUILD, btnGuildTab);
    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::ALCHEMY, btnAlchemyTab);
    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::JOB_TRADER, btnTraderTab);
    m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::JOB_THIEF, btnThiefTab);
    //m_tabButtons.emplace(E_DYNAMIC_RANKING_TYPE::HONOR, btnHonorTab);

    this->AddControl(panel);


    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::GEAR;
    this->HighlightSelectedTabButton();
}

void CDynamicRankingForm::AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE type, SRankingRecord record)
{
    m_serverRankingRecords[type].emplace_back(record);
}

void CDynamicRankingForm::AddServerRankingRow(int rowID, SRankingRecord record)
{
    int curPageID = _wtoi(m_lblCurPage->GetText().c_str());
    int rankID = (rowID + (curPageID * ROWS_PER_PAGE)) - ROWS_PER_PAGE;

    wchar_t rankIdBuf[4] = { 0 };
    wsprintf(rankIdBuf, L"#%d", rankID);

    const int panelWidth = 315;
    const int panelHeight = 19;

    const int panelStartPosX = 5;
    const int panelStartPosY = 30;

    auto panel1 = new Panel();

    panel1->SetLocation(PointI(panelStartPosX, (panelHeight + (rowID * panelHeight)) + panelStartPosY));
    panel1->SetSize(SizeI(panelWidth, panelHeight));
    panel1->SetBackColor(Color::Empty());

    //The # rank.
    auto btnRankID = new Button();
    btnRankID->SetLocation(PointI(1, 1));
    btnRankID->SetBackColor(Color::Empty());
    btnRankID->SetText(std::wstring(rankIdBuf));
    panel1->AddControl(btnRankID);

    
    //The player name.
    auto btnName = new Button();
    btnName->SetLocation(PointI(75, 1));
    btnName->SetSize(SizeI(110, 24));
    btnName->SetBackColor(Color::Empty());
    btnName->SetText(std::wstring(record.Name.begin(), record.Name.end()));
    panel1->AddControl(btnName);


    //The guild name.
    auto btnGuildName = new Button();
    btnGuildName->SetLocation(PointI(185, 1));
    btnGuildName->SetSize(SizeI(110, 24));
    btnGuildName->SetBackColor(Color::Empty());
    btnGuildName->SetText(std::wstring(record.Guild.begin(), record.Guild.end()));
    panel1->AddControl(btnGuildName);

    //The points/kills.
    auto btnPoints = new Button();
    btnPoints->SetLocation(PointI(276, 1));
    btnPoints->SetSize(SizeI(96, 24));
    btnPoints->SetBackColor(Color::Empty());
    btnPoints->SetText(std::wstring(record.PointsAndKills.begin(), record.PointsAndKills.end()));
    panel1->AddControl(btnPoints);

    this->AddControl(panel1);
    m_serverRankRowPanels.push_back(panel1);
}

void CDynamicRankingForm::AddOwnRankingInfoRow()
{
    if (m_curOwnRankingRowPanel != NULL)
        this->RemoveControl(m_curOwnRankingRowPanel);

    auto rankToDisplay = (E_DYNAMIC_RANKING_TYPE)m_curRankingTabType;

    SOwnRankingRecord record = m_ownRankingRecords[rankToDisplay];

    wchar_t buf[32] = { 0 };

    if (record.Rank == 0)
        wsprintf(buf, L"<None>");
    else
        wsprintf(buf, L"#%d", record.Rank);

    std::wstring rankStr(buf);

    ZeroMemory(buf, sizeof(buf));

    auto type = (E_DYNAMIC_RANKING_TYPE)(m_curRankingTabType);

    //Set row text at row pos 11.

    printf("Will set own rank to type %d rank %d name %s guild %s points %s\n",
        rankToDisplay, record.Rank, record.Name.c_str(), record.Guild.c_str(), record.Points.c_str());

    const int panelWidth = 315;
    const int panelHeight = 19;

    const int panelStartPosX = 5;
    const int panelStartPosY = 30;

    auto panel1 = new Panel();

    panel1->SetLocation(PointI(panelStartPosX, (panelHeight + (11 * panelHeight)) + panelStartPosY));
    panel1->SetSize(SizeI(panelWidth, panelHeight));
    panel1->SetBackColor(Color::Empty());

    //The # rank.

    auto btnRankID = new Button();
    btnRankID->SetLocation(PointI(1, 1));
    btnRankID->SetBackColor(Color::Empty());
    btnRankID->SetForeColor(Color::Green());
    btnRankID->SetText(rankStr);
    panel1->AddControl(btnRankID);


    //The player name.
    auto btnName = new Button();
    btnName->SetLocation(PointI(75, 1));
    btnName->SetSize(SizeI(110, 24));
    btnName->SetBackColor(Color::Empty());
    btnName->SetForeColor(Color::Green());
    btnName->SetText(std::wstring(record.Name.begin(), record.Name.end()));
    panel1->AddControl(btnName);


    //The guild name.
    auto btnGuildName = new Button();
    btnGuildName->SetLocation(PointI(185, 1));
    btnGuildName->SetSize(SizeI(110, 24));
    btnGuildName->SetBackColor(Color::Empty());
    btnGuildName->SetForeColor(Color::Green());
    btnGuildName->SetText(std::wstring(record.Guild.begin(), record.Guild.end()));
    panel1->AddControl(btnGuildName);

    //The points/kills.
    auto btnPoints = new Button();
    btnPoints->SetLocation(PointI(276, 1));
    btnPoints->SetSize(SizeI(96, 24));
    btnPoints->SetBackColor(Color::Empty());
    btnPoints->SetForeColor(Color::Green());
    btnPoints->SetText(std::wstring(record.Points.begin(), record.Points.end()));
    panel1->AddControl(btnPoints);

    this->AddControl(panel1);
    m_curOwnRankingRowPanel = panel1;
}

void CDynamicRankingForm::DisplayServerRankingRows(E_DYNAMIC_RANKING_TYPE type, int pageID)
{
    this->ClearServerRankingRows();

    //Magic, do not touch.
    int rangeStart = ((pageID * ROWS_PER_PAGE) - ROWS_PER_PAGE);

    std::vector<SRankingRecord> records;
    
    auto matchingRecords = std::find_if(
        m_serverRankingRecords.begin(), m_serverRankingRecords.end(),
        [&type](const auto& pair)
        {
            return pair.first == type;
        });

    auto begin = matchingRecords->second.begin() + rangeStart;
    auto end = matchingRecords->second.end();

    if (begin + ROWS_PER_PAGE >= matchingRecords->second.end())
    {
        end = (matchingRecords->second.end());
    }
    else
    {
        end = (begin + ROWS_PER_PAGE);
    }

    int rowID = 1;
    
    for (auto it = begin; it != end; ++it)
        this->AddServerRankingRow(rowID++, *it);
}

void CDynamicRankingForm::ClearServerRankingRows()
{
    for (auto rowPanel : m_serverRankRowPanels)
        this->RemoveControl(rowPanel);

    m_serverRankRowPanels.clear();
}

void CDynamicRankingForm::ClearServerRankingRecords()
{
    m_serverRankingRecords.clear();
}


void CDynamicRankingForm::HandlePrevPageNavClick(Control* ctrl)
{
    if (m_serverRankingRecords.empty())
        return;

    int curPageID = _wtoi(m_lblCurPage->GetText().c_str());
    int newPageID = 0;

    if ((curPageID - 1) == 0)
        newPageID = 1;
    else newPageID = (curPageID - 1);

    wchar_t szBuffer[4] = { 0 };
    wsprintf(szBuffer, L"%d", newPageID);

    m_lblCurPage->SetText(szBuffer);
    this->DisplayServerRankingRows(m_curRankingTabType, newPageID);
}

void CDynamicRankingForm::HandleNextPageNavClick(Control* ctrl)
{
    if (m_serverRankingRecords.empty())
        return;

    int curPageID = _wtoi(m_lblCurPage->GetText().c_str());


    std::vector<SRankingRecord> records;

    E_DYNAMIC_RANKING_TYPE tmpType = m_curRankingTabType;
    auto matchingRecords = std::find_if(
        m_serverRankingRecords.begin(), m_serverRankingRecords.end(),
        [&tmpType](const auto& pair)
        {
            return pair.first == tmpType;
        });

    int totalPages = (matchingRecords->second.size() / ROWS_PER_PAGE);
    int tail = (matchingRecords->second.size() % ROWS_PER_PAGE);
    if (tail > 0)
        ++totalPages;

    if ((curPageID + 1) > totalPages)
        return;

    int newPageID = (curPageID + 1);
    wchar_t szBuffer[4] = { 0 };
    wsprintf(szBuffer, L"%d", newPageID);

    m_lblCurPage->SetText(szBuffer);
    this->DisplayServerRankingRows(m_curRankingTabType, newPageID);
}

void CDynamicRankingForm::HandleRefreshClick(Control* ctrl)
{
    m_lblCurPage->SetText(L"1");
    this->SendRefreshReq(m_curRankingTabType);
    this->SendRefreshOwnRankReq();
}

void CDynamicRankingForm::HandleGearTabClick(Control* ctrl)
{
    printf("Showing global unique rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::GEAR;


    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::GEAR);

    this->AddOwnRankingInfoRow();
}

void CDynamicRankingForm::HandleUniquesTabClick(Control* ctrl)
{
    printf("Showing medusa unique rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::UNIQUES;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::UNIQUES);

    this->AddOwnRankingInfoRow();
}

void CDynamicRankingForm::HandleGuildTabClick(Control* ctrl)
{
    printf("Showing death bone unique rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::GUILD;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::GUILD);

    this->AddOwnRankingInfoRow();
}

void CDynamicRankingForm::HandleAlchemyTabClick(Control* ctrl)
{
    printf("Showing merchant rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::ALCHEMY;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::ALCHEMY);

    this->AddOwnRankingInfoRow();
}

void CDynamicRankingForm::HandleJobTraderTabClick(Control* ctrl)
{
    printf("Showing thiefe rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::JOB_TRADER;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::JOB_TRADER);

    this->AddOwnRankingInfoRow();
}

void CDynamicRankingForm::HandleJobThiefTabClick(Control* ctrl)
{
    printf("Showing hunter rank\n");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::JOB_THIEF;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::JOB_THIEF);

    this->AddOwnRankingInfoRow();
}

/*
void CDynamicRankingForm::HandleHonorTabClick(Control* ctrl)
{
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::HONOR;

    m_lblCurPage->SetText(L"1");
    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::HONOR);

    this->AddOwnRankingInfoRow();
}
*/

void CDynamicRankingForm::HighlightSelectedTabButton()
{
    ImagePtr focusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_SMALL_FOCUS);
    ImagePtr noFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_SMALL_NOFOCUS);

    Button* btn = m_tabButtons[m_curRankingTabType];

    for (auto it : m_tabButtons)
        it.second->SetButtonImage(noFocusImg, noFocusImg, noFocusImg, noFocusImg);

    btn->SetButtonImage(focusImg, focusImg, focusImg, noFocusImg);
}

void CDynamicRankingForm::HandleFormClosing(Control* ctrl)
{
    m_lblCurPage->SetText(L"1");
    m_curRankingTabType = E_DYNAMIC_RANKING_TYPE::GEAR;

    this->SetNormalMainPanelImg();
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    this->HighlightSelectedTabButton();
    //this->SendRefreshAllReq();
}

void CDynamicRankingForm::SendRefreshReq(E_DYNAMIC_RANKING_TYPE type)
{
    auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
    pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::DYNAMIC_RANKING_INFO);
    pMsg->Write<E_DYNAMIC_RANKING_TYPE>(type);
    pMsg->Send();
}


void CDynamicRankingForm::SendRefreshAllReq()
{
    this->SendRefreshOwnRankReq();

    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::GEAR);
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::UNIQUES);
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::GUILD);
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::ALCHEMY);
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::JOB_TRADER);
    this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::JOB_THIEF);
    //this->SendRefreshReq(E_DYNAMIC_RANKING_TYPE::HONOR);
}

void CDynamicRankingForm::SendRefreshOwnRankReq()
{
    auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
    pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::DYNAMIC_RANKING_OWN_INFO);
    pMsg->Send();
}

E_MSG_HANDLER_RESULT CDynamicRankingForm::ReadRankingMsg(CMsgStreamBuffer* pMsg)
{
    E_DYNAMIC_RANKING_TYPE rankingType = pMsg->Read<E_DYNAMIC_RANKING_TYPE>();
    auto recordCount = pMsg->Read<int>();

    //Clear old records
    m_serverRankingRecords[rankingType].clear();

    for (int i = 0; i < recordCount; i++)
    {
        std::string name = pMsg->ReadStringA();
        std::string guild = pMsg->ReadStringA();
        std::string points = pMsg->ReadStringA();

        m_serverRankingRecords[rankingType].emplace_back(SRankingRecord(name, guild, points));
    }

    
    m_lblCurPage->SetText(L"1");
    this->DisplayServerRankingRows(m_curRankingTabType, 1);
    
    return E_MSG_HANDLER_RESULT::BLOCK;
}

E_MSG_HANDLER_RESULT CDynamicRankingForm::ReadOwnRankMsg(CMsgStreamBuffer* pMsg)
{
    for (int i = 0; i < (int)E_DYNAMIC_RANKING_TYPE::MAX; i++)
    {
        auto type = pMsg->Read<E_DYNAMIC_RANKING_TYPE>();
        auto rank = pMsg->Read<int>();
        auto name = pMsg->ReadStringA();
        auto guild = pMsg->ReadStringA();
        auto points = pMsg->ReadStringA();

        auto record = SOwnRankingRecord(rank, name, guild, points);
        m_ownRankingRecords[(E_DYNAMIC_RANKING_TYPE)i] = record;
    }

    printf("Own rank info read.\n");

    this->AddOwnRankingInfoRow();

    return E_MSG_HANDLER_RESULT::BLOCK;
}

void CDynamicRankingForm::SetNormalMainPanelImg()
{
    ImagePtr img = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PANEL_DYNAMIC_RANKING_UNIQUES);

    m_pbMainPanel->SetImage(img);
}

void CDynamicRankingForm::SetMiscMainPanelImg()
{
    ImagePtr img = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PANEL_DYNAMIC_RANKING_JOB);

    m_pbMainPanel->SetImage(img);
}

#endif