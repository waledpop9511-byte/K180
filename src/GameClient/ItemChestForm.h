#pragma once
#include "pch.h"
#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

#define ROWS_PER_PAGE		12

class CMsgStreamBuffer;

struct SItemChestRecord
{
	int nDbRecordID;
	std::string Name;
	int nQuantity;
	std::string Date;
	std::string Type;
};

class CItemChestForm : public OSHGui::Form
{
private:
	std::vector<SItemChestRecord> m_vItems;
	std::vector<Panel*> m_vRowPanels;

	Button* m_btnPrevPage;
	Button* m_btnNextPage;
	Label* m_lblCurPageNr;
	Label* m_lblEmptySlotsText;
	Label* m_lblEmptySlotsValue;

	void AddRow(int nRowID, SItemChestRecord stRecord);
	void DisplayRows(int nPageID);
	void ClearRows();

	void SetupMainForm();
	void SetupNavigationPanel();

	//Event handlers.
	void HandleOnFormClosing(Control* pCtrl);

	void HandleOnPrevNavButtonClick(Control* pCtrl);
	void HandleOnNextNavButtonClick(Control* pCtrl);

	void HandleOnTakeButtonClick(Control* pCtrl);
public:
	CItemChestForm();
	
	void InitializeComponent();
	void SetLocationDependingOnRes();

	void SendItemListReqMsg();
	void SendTakeItemReqMsg(int nRecordDBID);

	void ReadItemListMsg(CMsgStreamBuffer* pMsg);
	void ReadItemTakeMsg(CMsgStreamBuffer* pMsg);
};