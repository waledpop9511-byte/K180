#pragma once
#include "pch.h"

#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

struct SFortressGuildRankRecord
{
	std::string GuildName;
	int Kills;

	SFortressGuildRankRecord(std::string guildName, int kills)
	{
		this->GuildName = guildName;
		this->Kills = kills;
	}
};

class CFortressGuildRankForm : public OSHGui::Form
{
public:
	CFortressGuildRankForm();
	void InitializeComponent();

	void AddRow(int rowID, SFortressGuildRankRecord record);
	void ClearRows();
	void ReadMsg(CMsgStreamBuffer* pMsg);
	void SetLocationDependingOnRes();
protected:
private:
	std::vector<Panel*> m_rowPanels;

};

#endif