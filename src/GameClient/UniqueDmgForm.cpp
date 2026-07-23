#include "pch.h"
#include "UniqueDmgForm.h"
#include "GraphicsMgr.h"
#include "MemoryUtility.h"
#include "wstring05.h"
#include "FormMgr.h"
#include "ICPlayer.h"
#ifdef ENABLE_GUI_SYSTEM

#define ROWS_COUNT 8
#define USE_PANDORA_GUI

OSHGui::Drawing::FontPtr pFont = nullptr;

CUniqueDmgForm::CUniqueDmgForm() : OSHGui::Form()
{
	
}

void CUniqueDmgForm::InitializeComponent()
{
	pFont = FontManager::LoadFont("Arial", 9.0, true);

	this->SetName("UniqueDmgForm");

	ImagePtr frameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::NEW_UNIQUE_DMG_INFO_WND_BG);

	this->SetFont(pFont);

	ImagePtr closeBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	this->SetFormImage(frameImg);
	this->SetSize(frameImg->GetSize());
	this->SetCloseButtonImage(closeBtnImg, closeBtnImg, closeBtnImg);
	this->SetCloseButtonEnabled(false);
	this->SetDragAble(false);
	//this->SetBounds(0, 0, 0, 0);
	


	//this->SetBounds(0, 0, 0, 0);
	m_btnUniqueName = new Button();
	m_btnUniqueName->SetFont(pFont);

	m_btnUniqueName->SetBackColor(Color::Empty());
	m_btnUniqueName->SetText(L"<Unique Name>");
	m_btnUniqueName->SetLocation(32, -17);
	
	this->AddControl(m_btnUniqueName);
}


void CUniqueDmgForm::AddRow(int rowID, SUniqueDamageRecord record, int customRankID)
{
	bool isMyGameID = g_pCICPlayer->GetGameID() == record.GameID;

	bool green = false;
	bool red = false;

	if (isMyGameID || customRankID > 0)
		green = true;


	const int panelWidth = 148;
	const int panelHeight = 16;

	const int panelStartPosX = 26;
	const int panelStartPosY = -26;

	auto panel = new Panel();
	panel->SetFont(pFont);
	panel->SetLocation(PointI(panelStartPosX, (panelHeight + (rowID * panelHeight)) + panelStartPosY));
	panel->SetSize(SizeI(panelWidth, panelHeight));
	panel->SetBackColor(Color::Empty());

	//The player name.
	auto btnPlayerName = new Button();
	btnPlayerName->SetFont(pFont);
	btnPlayerName->SetLocation(PointI(40, 1));
	btnPlayerName->SetSize(SizeI(42, panelHeight));
	btnPlayerName->SetBackColor(Color::Empty());

	/*
	if (green)
		btnPlayerName->SetForeColor(Color::Green());
	if (red)
		btnPlayerName->SetForeColor(Color::Red());
	*/

	btnPlayerName->SetText(std::wstring(record.CharName.begin(), record.CharName.end()));

	panel->AddControl(btnPlayerName);

	//The damage.
	auto btnDmg = new Button();
	btnDmg->SetLocation(100, 1);
	btnDmg->SetFont(pFont);
	btnDmg->SetSize(SizeI(96, panelHeight));
	btnDmg->SetBackColor(Color::Empty());

	std::string strDmg = CUniqueDmgForm::GetDamageString(record.Damage);

	btnDmg->SetText(std::wstring(strDmg.begin(), strDmg.end()));

	//if (green)
	//	btnDmg->SetForeColor(Color::Green());

	if (red)
	{
		//btnDmg->SetForeColor(Color::Red());
		btnDmg->SetText(L"-");
	}

	panel->AddControl(btnDmg);

	m_rowPanels.emplace_back(panel);
	this->AddControl(panel);
}

void CUniqueDmgForm::SetUniqueName(std::wstring name)
{
	const int panelWidth = 116;
	const int panelHeight = 15;

	const int panelStartPosX = 18;
	const int panelStartPosY = 4;

	m_uniqueNamePanel = new Panel();
	m_uniqueNamePanel->SetLocation(PointI(panelStartPosX, (panelHeight + (1 * panelHeight)) + panelStartPosY));
	m_uniqueNamePanel->SetSize(SizeI(panelWidth, panelHeight));
	m_uniqueNamePanel->SetBackColor(Color::Empty());

	//The unique icon.
	auto uniqueIcon = new PictureBox();
	uniqueIcon->SetImage(CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::UNIQUE_ICON));
	uniqueIcon->SetSize(SizeI(12, 12));
	uniqueIcon->SetBackColor(Color::Empty());
	uniqueIcon->SetLocation(PointI(18, 2));
	m_uniqueNamePanel->AddControl(uniqueIcon);

	m_btnUniqueName->SetText(name);
}

void CUniqueDmgForm::Clear()
{
	for (auto row : m_rowPanels)
		this->RemoveControl(row);
	m_rowPanels.clear();

	//this->RemoveControl(m_btnUniqueName);
}


void CUniqueDmgForm::ReadMsg(CMsgStreamBuffer* pMsg)
{
	try
	{
		if (g_pCICPlayer == NULL)
		{
			std::cout << "The player own ptr is null" << std::endl;
			CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
			return;
		}

		this->Clear();

		std::wstring uniqueName = pMsg->ReadStringW();
		this->SetUniqueName(uniqueName);

		int recordCount = pMsg->Read<int>();
		if (recordCount == 0)

		{

			std::cout << "record count == 0" << std::endl;
			CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
		}
		int recordCountToDisplay = (recordCount >= 8) ? 8 : recordCount;

		std::map<int, int> gidDmgMap;

		std::wstring tmp(g_pCICPlayer->GetCharName());
		std::string myName(tmp.begin(), tmp.end());

		for (int i = 0; i < recordCountToDisplay; i++)
		{
			std::string charName = pMsg->ReadStringA();
			int gid = pMsg->Read<int>();
			int dmg = pMsg->Read<int>();


			gidDmgMap.emplace(std::make_pair(gid, dmg));

			SUniqueDamageRecord record(charName, gid, dmg);
			this->AddRow(i + 1, record, 0); //0 rank = use row id
		}

		//Find own damage & rank.

		int myGID = g_pCICPlayer->GetGameID();

		std::map<int, int>::iterator itMyDmg = std::find_if(gidDmgMap.begin(), gidDmgMap.end(),
			[&myGID](const auto& pair)
			{
				return (pair.first == myGID);
			});

		//int myIndexInDmgMap = std::distance(gidDmgMap.begin(), gidDmgMap.find(myGID));
		//std::map<int, int>::iterator itMyDmgInMap = gidDmgMap.find(myGID);

		int myIndexInDmgMap = std::distance(gidDmgMap.begin(), itMyDmg);

		if (itMyDmg != gidDmgMap.end())
		{
			//we did some damage to this unique monster.
			printf("this name %s gid (%d), dmg %d did some damage to the monster.\n",
				myName.c_str(),
				itMyDmg->first, itMyDmg->second
			);

			SUniqueDamageRecord record(myName, myGID, itMyDmg->second);

			this->AddRow(9, record, -2);
		}
		else
		{
			//we did not do any damage to this unique monster.
			printf("this gid (%d) did no damage to the monter\n", myGID);

			SUniqueDamageRecord record(myName, myGID, 0);

			this->AddRow(9, record, -1);
		}
	}
	catch (...)
	{
		CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);

		std::cout << "Exception occoured while reading unique dmg msg" << std::endl;
	}
}

void CUniqueDmgForm::SetLocationDependingOnRes()
{
	RECT rect;
	GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &rect);

	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	int myWidth = this->GetSize().Width;

	this->SetLocation(width - 390, 2);
}

//Adopted to c++ version of 
//https://stackoverflow.com/questions/9769554/how-to-convert-number-into-k-thousands-m-million-and-b-billion-suffix-in-jsp
std::string CUniqueDmgForm::GetDamageString(int dmg)
{
#define ONE_THOUSAND 1000

	char buffer[16] = { 0 };
	char letters[6] = { 'k', 'M', 'G', 'T', 'P', 'E' };

	if (dmg < ONE_THOUSAND)
	{
		sprintf(buffer, "%d", dmg);
		return std::string(buffer);
	}

	int exp = std::log(dmg) / std::log(ONE_THOUSAND);
	sprintf(buffer, "%.2f%c", dmg / std::pow(ONE_THOUSAND, exp),
		letters[exp - 1]);

	return std::string(buffer);
}


#endif