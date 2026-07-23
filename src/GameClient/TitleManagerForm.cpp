#include "pch.h"
#include "TitleManagerForm.h"

#ifdef ENABLE_GUI_SYSTEM

CTitleManagerForm::CTitleManagerForm() : OSHGui::Form()
{

}

void CTitleManagerForm::InitializeComponent()
{
    this->SetupMainForm();
    this->SetupNavigationPanel();

    this->DisplayRows(1);
}

void CTitleManagerForm::SetupMainForm()
{
    const int yMinus = 30;

    ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER);

    ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
    ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
    ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

    ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
    ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
    ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

    this->SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
    this->SetFormImage(mainFrameImg);
    this->SetText(L"Title Manager");
    this->SetSize(mainFrameImg->GetSize());
    this->SetLocation(PointI(300, 300));
    this->GetFormClosingEvent() += FormClosingEventHandler(
        std::bind(&CTitleManagerForm::HandleFormClosing, this, std::placeholders::_1)
    );

    lblAvailableTitles = new Label();
    lblAvailableTitles->SetName("lblAvailableTitles");
    lblAvailableTitles->SetLocation(PointI(113, 84 - yMinus));
    lblAvailableTitles->SetText(L"Available Titles");
    this->AddControl(lblAvailableTitles);

    lblTitle = new Label();
    lblTitle->SetName("lblTitle");
    lblTitle->SetLocation(PointI(80, 45 - yMinus));
    lblTitle->SetText(L"Current Title");
    this->AddControl(lblTitle);

    lblCurTitleText = new Label();
    lblCurTitleText->SetName("lblCurTitleText");
    lblCurTitleText->SetLocation(PointI(157, 45 - yMinus));
    lblCurTitleText->SetText(L"< None >");
    this->AddControl(lblCurTitleText);

    cpColor = new ColorPicker();
    cpColor->SetName("cpColor");
    cpColor->SetLocation(PointI(20, 254 - yMinus));
    cpColor->SetSize(SizeI(72, 21));
    cpColor->GetColorChangedEvent() += ColorChangedEventHandler(
        std::bind(&CTitleManagerForm::HandleColorChanged, this, std::placeholders::_1)
    );

    this->AddControl(cpColor);

    btnSave = new Button();
    btnSave->SetName("btnSave");
    btnSave->SetLocation(PointI(186, 254 - yMinus));
    btnSave->SetText(L"Save");
    btnSave->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
    btnSave->SetSize(btnMediumNoFocus->GetSize());
    btnSave->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CTitleManagerForm::HandleSaveButtonClick, this, std::placeholders::_1)
    );
    this->AddControl(btnSave);

}

void CTitleManagerForm::SetupNavigationPanel()
{
    ImagePtr leftNavBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_NOFOCUS);
    ImagePtr leftNavBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_FOCUS);
    ImagePtr leftNavBtnPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_PRESS);

    ImagePtr rightNavBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_NOFOCUS);
    ImagePtr rightNavBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_FOCUS);
    ImagePtr rightNavBtnPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_PRESS);

    const int yMinus = 30;

    btnPrevPage = new Button();
    btnPrevPage->SetName("btnPrevPage");
    btnPrevPage->SetLocation(PointI(120, 257 - yMinus));
    btnPrevPage->SetSize(leftNavBtnNoFocusImg->GetSize());
    btnPrevPage->SetButtonImage(leftNavBtnNoFocusImg, leftNavBtnFocusImg, leftNavBtnPressImg, leftNavBtnNoFocusImg);
    btnPrevPage->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CTitleManagerForm::HandlePrevPageNavClick, this, std::placeholders::_1)
    );

    this->AddControl(btnPrevPage);

    btnNextPage = new Button();
    btnNextPage->SetName("btnNextPage");
    btnNextPage->SetLocation(PointI(150, 257 - yMinus));
    btnNextPage->SetSize(rightNavBtnNoFocusImg->GetSize());
    btnNextPage->SetButtonImage(rightNavBtnNoFocusImg, rightNavBtnFocusImg, rightNavBtnPressImg, rightNavBtnNoFocusImg);
    btnNextPage->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CTitleManagerForm::HandleNextPageNavClick, this, std::placeholders::_1)
    );
    this->AddControl(btnNextPage);

    lblCurPage = new Label();
    lblCurPage->SetName("lblCurPage");
    lblCurPage->SetLocation(PointI(btnPrevPage->GetLocation().X + btnPrevPage->GetSize().Width + 4, 259 - yMinus));
    lblCurPage->SetText(L"1");
    this->AddControl(lblCurPage);
}

void CTitleManagerForm::AddRow(int rowID, std::string titleText)
{
    const int panelWidth = 258;
    const int panelHeight = 23;
    const int panelStartPosX = 105;
    const int panelStartPosY = 25;

    auto panel1 = new Panel();

    int posY = (panelHeight + (rowID * panelHeight)) + panelStartPosY;
    panel1->SetLocation(PointI(panelStartPosX, posY));
    panel1->SetSize(SizeI(panelWidth, panelHeight));
    panel1->SetBackColor(Color::Empty());

    //The title text.
    auto btnTitleText = new Button();
    btnTitleText->SetLocation(PointI(2, 1));
    btnTitleText->SetBackColor(Color::Empty());
    btnTitleText->SetText(std::wstring(titleText.begin(), titleText.end()));
    btnTitleText->GetMouseClickEvent() += MouseClickEventHandler(
        std::bind(&CTitleManagerForm::HandleRowClick, this, std::placeholders::_1)
    );


    panel1->AddControl(btnTitleText);

    this->AddControl(panel1);

    m_rowPanels.push_back(panel1);
}

void CTitleManagerForm::DisplayRows(int pageID)
{
    this->ClearRows();

    //Magic, do not touch.
    int rangeStart = ((pageID * ROWS_PER_PAGE) - ROWS_PER_PAGE);

    //Clear previously rendered rows.
    this->ClearRows();

    auto begin = m_availableTitles.begin() + rangeStart;
    std::vector<SAvailableTitleRecord>::iterator itEnd;

    if (begin + ROWS_PER_PAGE >= m_availableTitles.end())
        itEnd = (m_availableTitles.end());
    else itEnd = (begin + ROWS_PER_PAGE);

    int rowID = 1;

    for (auto it = begin; it != itEnd; ++it)
        this->AddRow(rowID++, it->Text);
}

void CTitleManagerForm::ClearRows()
{
    for (auto row : m_rowPanels)
    {
        this->RemoveControl(row);
    }
}

void CTitleManagerForm::HandleSaveButtonClick(Control* ctrl)
{
    this->SendTitleChangeReq();
}

void CTitleManagerForm::HandleColorChanged(Control* ctrl)
{
    Color selectedColor = cpColor->GetColor();
    lblCurTitleText->SetForeColor(selectedColor);
}

void CTitleManagerForm::HandleRowClick(Control* ctrl)
{
    auto btn = static_cast<Button*>(ctrl);
    std::wstring text = btn->GetText();
    lblCurTitleText->SetText(text);
}

void CTitleManagerForm::HandlePrevPageNavClick(Control* ctrl)
{
    if (m_availableTitles.empty())
        return;

    int curPageID = _wtoi(lblCurPage->GetText().c_str());
    int newPageID = 0;

    if ((curPageID - 1) == 0)
        newPageID = 1;
    else newPageID = (curPageID - 1);

    wchar_t szBuffer[4] = { 0 };
    wsprintf(szBuffer, L"%d", newPageID);

    lblCurPage->SetText(szBuffer);
    this->DisplayRows(newPageID);
}

void CTitleManagerForm::HandleNextPageNavClick(Control* ctrl)
{
    if (m_availableTitles.empty())
        return;

    int curPageID = _wtoi(lblCurPage->GetText().c_str());

    int totalPages = (m_availableTitles.size() / ROWS_PER_PAGE);
    int tail = (m_availableTitles.size() % ROWS_PER_PAGE);
    if (tail > 0)
        ++totalPages;

    if ((curPageID + 1) > totalPages)
        return;

    int newPageID = (curPageID + 1);
    wchar_t szBuffer[4] = { 0 };
    wsprintf(szBuffer, L"%d", newPageID);

    lblCurPage->SetText(szBuffer);
    this->DisplayRows(newPageID);
}

void CTitleManagerForm::HandleFormClosing(Control* ctrl)
{
    this->SendRefreshReq();
}

void CTitleManagerForm::SendRefreshReq()
{
    auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
    pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::AVAILABLE_TITLE_LIST);
    pMsg->Send();
}

void CTitleManagerForm::SendTitleChangeReq()
{
    std::wstring curTitle = lblCurTitleText->GetText();
    Color selectedColor = cpColor->GetColor();

    //Fucking oshgui stores argb as floats... fuck me
    //reverse order?????
#pragma pack(push, 1)
    struct SColorARGB
    {
        uint8_t B;
        uint8_t G;
        uint8_t R;
        uint8_t A;
    };

    struct SColorUnion
    {
        union
        {
            SColorARGB argb;
            uint32_t value;
        };
    };
#pragma pack(pop)


    SColorUnion color;
    color.value = selectedColor.GetARGB();

    auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);

    pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::UPDATE_TITLE);
    pMsg->WriteStringA(std::string(curTitle.begin(), curTitle.end()));

    pMsg->Write<uint8_t>(color.argb.R);
    pMsg->Write<uint8_t>(color.argb.G);
    pMsg->Write<uint8_t>(color.argb.B);

    printf("Should be r %d g %d b %d\n", color.argb.R, color.argb.G, color.argb.B);

    pMsg->Send();
}

E_MSG_HANDLER_RESULT CTitleManagerForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
    //Prepare for refresh.
    lblCurPage->SetText(L"1");
    m_availableTitles.clear();

    this->ClearRows();

    //Read the current title info.
    std::string curTitleText = pMsg->ReadStringA();
    auto curTitleColorR = pMsg->Read<uint8_t>();
    auto curTitleColorG = pMsg->Read<uint8_t>();
    auto curTitleColorB = pMsg->Read<uint8_t>();

    Color clr = Color::FromARGB(255, curTitleColorR, curTitleColorG, curTitleColorB);

    lblCurTitleText->SetForeColor(clr);
    lblCurTitleText->SetText(std::wstring(curTitleText.begin(), curTitleText.end()));
    cpColor->SetColor(clr);

    //Read the available title list.
    auto availTitleCount = pMsg->Read<int>();
    for (int i = 0; i < availTitleCount; i++)
    {
        std::string text = pMsg->ReadStringA();

        SAvailableTitleRecord record(text);
        m_availableTitles.emplace_back(record);
    }

    this->DisplayRows(1);

    return E_MSG_HANDLER_RESULT::BLOCK;
}

#endif