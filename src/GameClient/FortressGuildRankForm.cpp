#include "pch.h"
#include "FortressGuildRankForm.h"
#include "FormMgr.h"
#include "GraphicsMgr.h"

#ifdef ENABLE_GUI_SYSTEM

#define ROWS_COUNT 6

CFortressGuildRankForm::CFortressGuildRankForm() : OSHGui::Form()
{

}

void CFortressGuildRankForm::InitializeComponent()
{
	this->SetName("FortressGuildRankForm");
	//this->SetText(L"Fortress Kill Rank");

	ImagePtr frameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_FORTRESS_GUILD_RANKING);
	ImagePtr closeBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	this->SetFormImage(frameImg);
	this->SetSize(frameImg->GetSize());
	this->SetCloseButtonImage(closeBtnImg, closeBtnImg, closeBtnImg);
	//this->SetDragAble(false);
	this->SetCloseButtonEnabled(false);
}

void CFortressGuildRankForm::AddRow(int rowID, SFortressGuildRankRecord record)
{
	wchar_t rankIdBuf[4] = { 0 };
	wsprintf(rankIdBuf, L"#%d", rowID);

	const int panelWidth = 126;
	const int panelHeight = 14;

	const int panelStartPosX = 7;
	const int panelStartPosY = -17;


	auto panel = new Panel();
	panel->SetLocation(PointI(panelStartPosX, (panelHeight + (rowID * panelHeight)) + panelStartPosY));
	panel->SetSize(SizeI(panelWidth, panelHeight));
	panel->SetBackColor(Color::Empty());
	

	//The # rank.
	auto btnRankID = new Button();
	btnRankID->SetLocation(PointI(2, 1));
	btnRankID->SetSize(17, 13);
	btnRankID->SetBackColor(Color::Empty());
	btnRankID->SetText(rankIdBuf);
	panel->AddControl(btnRankID);

	//The guild name.
	auto btnGuildName = new Button();
	btnGuildName->SetLocation(PointI(43, 1));
	btnGuildName->SetSize(SizeI(35, 12));
	btnGuildName->SetBackColor(Color::Empty());
	btnGuildName->SetText(std::wstring(record.GuildName.begin(), record.GuildName.end()));
	panel->AddControl(btnGuildName);


	//The kill count.
	wchar_t killCountBuf[4] = { 0 };
	wsprintf(killCountBuf, L"%d", record.Kills);

	auto btnKillCount = new Button();
	btnKillCount->SetLocation(PointI(75, 1));
	btnKillCount->SetSize(SizeI(85, 12));
	btnKillCount->SetBackColor(Color::Empty());
	btnKillCount->SetText(std::wstring(killCountBuf));
	panel->AddControl(btnKillCount);


	m_rowPanels.emplace_back(panel);
	this->AddControl(panel);
}

void CFortressGuildRankForm::ClearRows()
{
	for (auto row : m_rowPanels)
		this->RemoveControl(row);
	m_rowPanels.clear();
}

void CFortressGuildRankForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
	this->ClearRows();

	int recordCount = pMsg->Read<int>();

	for (int i = 0; i < recordCount; i++)
	{
		std::string guildName = pMsg->ReadStringA();
		int kills = pMsg->Read<int>();

		SFortressGuildRankRecord record(guildName, kills);
		this->AddRow(i + 1, record);
	}
}

void CFortressGuildRankForm::SetLocationDependingOnRes()
{
	RECT rect;
	GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &rect);

	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	int myWidth = this->GetSize().Width;

	//Next to player ranking form.. with some spacing.
	this->SetLocation(width - (myWidth * 2) - 6, height / 2);
}

#endif