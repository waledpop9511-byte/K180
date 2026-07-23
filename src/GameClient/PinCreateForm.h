#pragma once
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"
#include "MsgStreamBuffer.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CPinCreateForm : public OSHGui::Form
{
private:
	void Handle_Num00_Click(Control* ctrl);
	void Handle_Num01_Click(Control* ctrl);
	void Handle_Num02_Click(Control* ctrl);
	void Handle_Num03_Click(Control* ctrl);
	void Handle_Num04_Click(Control* ctrl);
	void Handle_Num05_Click(Control* ctrl);
	void Handle_Num06_Click(Control* ctrl);
	void Handle_Num07_Click(Control* ctrl);
	void Handle_Num08_Click(Control* ctrl);
	void Handle_Num09_Click(Control* ctrl);
	void Handle_NumC_Click(Control* ctrl);
	void Handle_NumRemoveLast_Click(Control* ctrl);
	void Handle_ConfirmClick(Control* ctrl);

	void Handle_FirstInputBoxClick(Control* ctrl);
	void Handle_SecondInputBoxClick(Control* ctrl);
	void Handle_Cancel_Click(Control* ctrl);
	void Handle_Close_Click(Control* ctrl);

	void WritePinNrToFocusedInputBox(int nr);

	Button* m_btnFirstInput;
	Button* m_btnSecondInput;
	Button* m_btnConfirm;

	std::wstring m_btnFirstInputRealContent;
	std::wstring m_btnSecondInputRealContent;

	bool m_bFirstOrSecondInputFocused;

	void Handle_FormClosing(Control* ctrl);

public:
	CPinCreateForm();
	void InitializeComponent();
	void SetLocationDependingOnRes();

	CMsgStreamBuffer* WriteToMsg();
	void FocusFirstInput();

	void HighlightDefaultInput();
};


#endif