#pragma once
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"
#include "GEffSoundBody.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CPinChangeForm : public OSHGui::Form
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

	void WritePinNrToFocusedInputBox(int nr);

	void Handle_NumRemoveLast_Click(Control* ctrl);

	void Handle_Close_Click(Control* ctrl);
	void Handle_ConfirmOldPin_Click(Control* ctrl);
	void Handle_ConfirmNewPin_Click(Control* ctrl);

	void Handle_Cancel_Click(Control* ctrl);

	void Handle_FirstInputButton_Click(Control* ctrl);
	void Handle_SecondInputButton_Click(Control* ctrl);
	void Handle_ThirdInputButton_Click(Control* ctrl);

	Button* GetLastFocusedInputButton();


	std::wstring m_strFirstInputReal;
	std::wstring m_strSecondInputReal;
	std::wstring m_strThirdInputReal;
	Button* m_btnFirstInput;
	Button* m_btnSecondInput;
	Button* m_btnThirdInput;
	int m_nFocusedInputIndex;

	void HandleOnFormClosing(Control* ctrl);

public:
	CPinChangeForm();
	void InitializeComponent();
	void SetLocationDependingOnRes();
	void WriteToMsg();

	void HighlightDefaultInput();
};

#endif