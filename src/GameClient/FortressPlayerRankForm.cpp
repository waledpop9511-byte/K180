#include "pch.h"
#include "FortressPlayerRankForm.h"
#include "FormMgr.h"
#include "GraphicsMgr.h"

#ifdef ENABLE_GUI_SYSTEM

#define ROWS_COUNT 6

CFortressPlayerRankForm::CFortressPlayerRankForm() : OSHGui::Form()
{
}

void CFortressPlayerRankForm::InitializeComponent()
{
	this->SetName("FortressPlayerRankForm");

	ImagePtr frameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_FORTRESS_PLAYER_RANKING);
	ImagePtr closeBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	this->SetFormImage(frameImg);
	this->SetSize(frameImg->GetSize());
	this->SetCloseButtonImage(closeBtnImg, closeBtnImg, closeBtnImg);
	//this->SetDragAble(false);
	this->SetCloseButtonEnabled(false);
}

void CFortressPlayerRankForm::AddRow(int rowID, SFortressPlayerRankRecord record)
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
	auto btnCharName = new Button();
	btnCharName->SetLocation(PointI(43, 1));
	btnCharName->SetSize(SizeI(35, 12));
	btnCharName->SetBackColor(Color::Empty());
	btnCharName->SetText(std::wstring(record.CharName.begin(), record.CharName.end()));
	panel->AddControl(btnCharName);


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

void CFortressPlayerRankForm::ClearRows()
{
	for (auto row : m_rowPanels)
		this->RemoveControl(row);
	m_rowPanels.clear();
}

void CFortressPlayerRankForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
	this->ClearRows();

	int recordCount = pMsg->Read<int>();

	for (int i = 0; i < recordCount; i++)
	{
		std::string charname = pMsg->ReadStringA();
		int kills = pMsg->Read<int>();

		SFortressPlayerRankRecord record(charname, kills);
		this->AddRow(i + 1, record);
	}
}


void CFortressPlayerRankForm::SetLocationDependingOnRes()
{
	RECT rect;
	GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &rect);

	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	int myWidth = this->GetSize().Width;

	this->SetLocation((width - myWidth) - 4, height / 2);
}

#endif