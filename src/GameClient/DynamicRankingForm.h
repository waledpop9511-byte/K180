#pragma once
#include "pch.h"

#include <OSHGui/OSHGui.hpp>
#include "NetCustoms.h"


#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


struct SRankingRecord
{
	std::string Name;
	std::string Guild;
	std::string PointsAndKills;


	SRankingRecord(std::string name, std::string guild, std::string pointsAndKills)
	{
		this->Name = name;
		this->Guild = guild;
		this->PointsAndKills = pointsAndKills;
	}

};

struct SOwnRankingRecord
{
	int Rank;
	std::string Name;
	std::string Guild;
	std::string Points;

	SOwnRankingRecord(int rank, std::string name, std::string guild, std::string points)
	{
		this->Rank = rank;
		this->Name = name;
		this->Guild = guild;
		this->Points = points;
	}

	SOwnRankingRecord() {}
};

class CDynamicRankingForm : public OSHGui::Form
{
private:
	Label* m_lblCurPage;
	PictureBox* m_pbMainPanel;

	std::vector<Panel*> m_serverRankRowPanels;
	Panel* m_curOwnRankingRowPanel;

	std::map<E_DYNAMIC_RANKING_TYPE, std::vector<SRankingRecord>> m_serverRankingRecords;
	std::map<E_DYNAMIC_RANKING_TYPE, SOwnRankingRecord> m_ownRankingRecords;

	E_DYNAMIC_RANKING_TYPE m_curRankingTabType;
	std::map<E_DYNAMIC_RANKING_TYPE, Button*> m_tabButtons;

	void AddServerRankingRecord(E_DYNAMIC_RANKING_TYPE type, SRankingRecord record);
	void AddServerRankingRow(int rowID, SRankingRecord record);
	void AddOwnRankingInfoRow();

	void DisplayServerRankingRows(E_DYNAMIC_RANKING_TYPE type, int pageID);

	void ClearServerRankingRows();
	void ClearServerRankingRecords();

	void HighlightSelectedTabButton();

	void HandlePrevPageNavClick(Control* ctrl);
	void HandleNextPageNavClick(Control* ctrl);
	void HandleRefreshClick(Control* ctrl);

	void HandleGearTabClick(Control* ctrl);
	void HandleUniquesTabClick(Control* ctrl);
	void HandleGuildTabClick(Control* ctrl);
	void HandleAlchemyTabClick(Control* ctrl);
	void HandleJobTraderTabClick(Control* ctrl);
	void HandleJobThiefTabClick(Control* ctrl);
	//void HandleHonorTabClick(Control* ctrl);

	void HandleFormClosing(Control* ctrl);

	void SetNormalMainPanelImg();
	void SetMiscMainPanelImg();

public:
	CDynamicRankingForm() : OSHGui::Form()
	{

	}

	void InitializeComponent();
	void SetupMainForm();
	void SetupNavigationPanel();
	void SetupTabSwitchPanel();

	void SendRefreshReq(E_DYNAMIC_RANKING_TYPE type);
	void SendRefreshAllReq();
	void SendRefreshOwnRankReq();

	E_MSG_HANDLER_RESULT ReadRankingMsg(CMsgStreamBuffer* pMsg);
	E_MSG_HANDLER_RESULT ReadOwnRankMsg(CMsgStreamBuffer* pMsg);
};

#endif