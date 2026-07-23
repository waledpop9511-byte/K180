#pragma once
#include "pch.h"

#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


struct SUniqueDamageRecord
{
	std::string CharName;
	int GameID;
	int Damage;

	SUniqueDamageRecord(std::string charname, int gid, int damage)
	{
		this->CharName = charname;
		this->GameID = gid;
		this->Damage = damage;
	}
};

class CUniqueDmgForm : public OSHGui::Form
{
private:
	std::vector<Panel*> m_rowPanels;
	Panel* m_uniqueNamePanel;
	Button* m_btnUniqueName;

	static std::string GetDamageString(int dmg);
public:
	CUniqueDmgForm();

	void InitializeComponent();

	void AddRow(int rowID, SUniqueDamageRecord record, int customRankID);
	void SetUniqueName(std::wstring name);
	void Clear();

	void ReadMsg(CMsgStreamBuffer* pMsg);
	void SetLocationDependingOnRes();
};

#endif