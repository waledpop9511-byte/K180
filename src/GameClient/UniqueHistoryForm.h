#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>
#include "NetCustoms.h"
#include "MsgStreamBuffer.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


struct SUniqueHistoryRecord
{
public:
	std::string UniqueName;
	std::string KillerName;
	std::string Status;

	SUniqueHistoryRecord(std::string uniqueName, std::string killerName, std::string status)
	{
		this->UniqueName = uniqueName;
		this->KillerName = killerName;
		this->Status = status;
	}
};


class CUniqueHistoryForm : public OSHGui::Form
{
private:
	std::vector<Panel*> m_rowPanels;
	std::vector<SUniqueHistoryRecord> m_uniqueRecords;
	Label* m_lblCurPage;


	void HandlePrevPageNavClick(Control* ctrl);
	void HandleNextPageNavClick(Control* ctrl);

	void HandleFormClosing(Control* ctrl);
	void HandleRefreshClick(Control* ctrl);
public:
	CUniqueHistoryForm();

	void InitializeComponent();
	void SetupMainForm();
	void SetupNavigationPanel();

	void AddUniqueRecord(SUniqueHistoryRecord record);
	void ClearUniqueRecords();

	void DisplayRows(int pageID);

	void AddRow(int rowID, std::string uniqueName, std::string killerName, std::string status);
	void ClearRows();

	void SendRefreshReq();
	E_MSG_HANDLER_RESULT ReadMsg(CMsgStreamBuffer* pMsg);
};

#endif