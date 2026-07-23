#pragma once
#include "pch.h"

#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

struct SFortressPlayerRankRecord
{
	std::string CharName;
	int Kills;

	SFortressPlayerRankRecord(std::string charName, int kills)
	{
		this->CharName = charName;
		this->Kills = kills;
	}
};

class CFortressPlayerRankForm : public OSHGui::Form
{
public:
	CFortressPlayerRankForm();

	void InitializeComponent();

	void AddRow(int rowID, SFortressPlayerRankRecord record);
	void ClearRows();
	void ReadMsg(CMsgStreamBuffer* pMsg);
	void SetLocationDependingOnRes();

protected:
private:
	std::vector<Panel*> m_rowPanels;

};

#endif