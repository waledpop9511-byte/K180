#pragma once
#include "pch.h"
#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

#define ROWS_PER_PAGE	 6

struct SAvailableTitleRecord
{
    std::string Text;

    SAvailableTitleRecord(std::string text)
    {
        this->Text = text;
    }
};

class CTitleManagerForm : public OSHGui::Form
{
private:
    std::vector<SAvailableTitleRecord> m_availableTitles;
    std::vector<Panel*> m_rowPanels;

    void SetupMainForm();
    void SetupNavigationPanel();

    void AddRow(int rowID, std::string titleText);
    void DisplayRows(int pageID);
    void ClearRows();

    void HandleSaveButtonClick(Control* ctrl);
    void HandleColorChanged(Control* ctrl);
    void HandleRowClick(Control* ctrl);

    void HandlePrevPageNavClick(Control* ctrl);
    void HandleNextPageNavClick(Control* ctrl);
    void HandleFormClosing(Control* ctrl);


    void SendTitleChangeReq();

    OSHGui::Button* btnNextPage;
    OSHGui::Button* btnPrevPage;
    OSHGui::Button* btnRow1;
    OSHGui::Button* btnSave;
    OSHGui::ColorPicker* cpColor;
    OSHGui::Label* lblAvailableTitles;
    OSHGui::Label* lblCurPage;
    OSHGui::Label* lblCurTitleText;
    OSHGui::Label* lblTitle;

public:
    CTitleManagerForm();

    void InitializeComponent();
    void SendRefreshReq();
    E_MSG_HANDLER_RESULT ReadMsg(CMsgStreamBuffer* pMsg);
};

#endif