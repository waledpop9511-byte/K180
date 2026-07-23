#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>

#include "NetCustoms.h"
using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


struct SEventScheduleRecord
{
	std::string strEventName;
	std::string strStatus;

	SEventScheduleRecord(std::string strEventName, std::string strStatus)
	{
		this->strEventName = strEventName;
		this->strStatus = strStatus;
	}
};

class CEventScheduleForm : public OSHGui::Form
{
private:
	std::vector<Panel*> m_rowPanels;
	std::vector<SEventScheduleRecord> m_eventRecords;
	Label* m_lblCurPage;

	void HandlePrevPageNavClick(Control* ctrl);
	void HandleNextPageNavClick(Control* ctrl);
	void HandleFormClosing(Control* ctrl);
	void HandleRefreshClick(Control* ctrl);

public:
	CEventScheduleForm();
	void InitializeComponent();
	void SetupMainForm();
	void SetupNavigationPanel();

	void AddRecord(SEventScheduleRecord stRecord);
	void ClearRecords();

	void DisplayRows(int nPageID);

	void AddRow(int rowID, std::string eventName, std::string strStatus);
	void ClearRows();

	void SendRefreshReq();
	E_MSG_HANDLER_RESULT ReadMsg(CMsgStreamBuffer* pMsg);
};