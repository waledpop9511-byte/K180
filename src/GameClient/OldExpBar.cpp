#include "pch.h"
#include "OldExpBar.h"
#include "GlobalDataManager.h"
#include "BasicPlayerInfo.h"
#include "MemoryUtility.h"
#include "RefDataManager.h"
#include "ICPlayer.h"
#include "UiCommon.h"

int COldExpBar::s_nExpGaugeTextureID;

class CNIFWnd
{
private:
	char pad[0x344];
public:

	virtual void* F01();
	virtual void* F02();
	virtual ~CNIFWnd();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12();
	virtual void F13();
	virtual void F14();
	virtual void F15();
	virtual void F16();
	virtual void F17();
	virtual void F18();
	virtual void F19();
	virtual void F20();
	virtual void F21();
	virtual void F22();
	virtual void F23();
	virtual void F24();
	virtual void F25();
	virtual void F26();
	virtual void F27();
	virtual void F28();
	virtual void F29();
	virtual void F30();
	virtual void F31();
	virtual void F32();
	virtual void F33();
	virtual void F34();
	virtual void F35();
	virtual void F36();
	virtual void F37();
	virtual void F38();
	virtual void F39();
	virtual void F40();
	virtual void F41();
	virtual void F42();
	virtual void F43();
	virtual void F44();
	virtual void F45();
	virtual void F46();
	virtual void F47();
	virtual void F48();
	virtual void F49();
	virtual void F50();
};

class CNIFStatic : public CNIFWnd { // 872 bytes
public:
	virtual void SetText(const wchar_t* format, ...);
	char pad[32];

};


class CNIFGauge : public CNIFStatic { // 928
public:
	float background_value;
	float foreground_value;
	char pad[48];
};

class CLevelData {
public:
	char pad[8];
	long long Exp_C;
};

int tmpX = 0;

class CNIFUnderMenuBar : public CNIFWnd {
private:

	// 1192 - 840 = 352
public:
	char padx[8];

	CNIFGauge* gauge_skillexp; // 350
	CNIFStatic* lbl_percentage; // 354
	CNIFStatic* lbl_spcount; // 358
	CNIFStatic* lbl_exp_bar_scaler; // 35C
	CNIFStatic* lbl_360; // 360
	CNIFStatic* lbl_percent_bar; // 364 
	CNIFStatic* lbl_level; // 368 
	CNIFGauge* gauges[10]; // 36C

	char pad_cnifundermenubar[352 - 36 - (10 * 4)];


	void Update()
	{
		return;

		// Skip, if player object is not loaded yet (KEEP!)
		if (!g_pCICPlayer) 
		{
			return;
		}

		try
		{
			// Some other call that is important (KEEP!)
			((void(__thiscall*)(CNIFUnderMenuBar*))0x46CD80)(this);

			// Check if control is visible
			if (!((char(__thiscall*)(CNIFUnderMenuBar*))0x00B8F530)(this)) {
				return;
			}

			// Retrieve LevelData for current Level
			// (this is one line of Media\server_dep\silkroad\textdata\leveldata.txt)

			CBasicPlayerInfo::Update();

			//printf("level %d, level (get) %d\n", CBasicPlayerInfo::btLevel, g_pCICPlayer->GetLevel());

			CLevelData* data = g_CGlobalDataManager->GetLevelData(CBasicPlayerInfo::btLevel);

			// Don't continue if level-data is invalid
			if (data == NULL) {
				return;
			}

			long long llCurExp = g_pCICPlayer->GetOffsetExpPoint();
			//printf("llCurExp == %llu\n", llCurExp);

			// Calculate EXP as percentage value
			double exp_percentage = llCurExp * 100.0 / data->Exp_C;

			//printf("Percentage = %f\n", exp_percentage);

			// Limit maximum percentage to 99.99%
			if (exp_percentage > 99.99)
				exp_percentage = 99.99;

			// Calculate the number of bars that are full
			int barnum = floor(exp_percentage / 10.0);

			for (int i = 0; i < 10; i++)
			{
				//gauges[i]->background_value = 0.0;
				//gauges[i]->foreground_value = 0.0;
#if 1 == 0
				CNIFGauge* pGauge = reinterpret_cast<CNIFGauge * (__thiscall*)(void*, int)>(0x0046E060)(
					this, COldExpBar::GetExpGaugeTextureID() + i
					);

				// Fill or empty bars
				if (barnum <= i) {
					pGauge->background_value = 0.0;
					pGauge->foreground_value = 0.0;
				}
				else {
					pGauge->background_value = 1.0;
					pGauge->foreground_value = 1.0;
				}

				gauges[i] = pGauge;
#endif

				// Fill or empty bars
				if (barnum <= i) {
					gauges[i]->background_value = 0.0;
					gauges[i]->foreground_value = 0.0;
				}
				else {
					gauges[i]->background_value = 1.0;
					gauges[i]->foreground_value = 1.0;
				}

			}

			// Fill the bar that is neither full or empty with the remaining percentage
			double exp_remain = (exp_percentage - (barnum * 10.0)) / 10.0;

			gauges[barnum]->background_value = exp_remain;
			gauges[barnum]->foreground_value = exp_remain;

			// Assign more texts
			this->lbl_level->SetText(L"Level: %d", CBasicPlayerInfo::btLevel);
			this->lbl_percentage->SetText(L"%.2lf %%", exp_percentage);

			//gauges[5]->SetText(L"%.2lf", exp_percentage);
			//gauges[6]->SetText(L"%%");

			// Skillpoints
			//879

			this->lbl_spcount->SetText(L"%d", g_pCICPlayer->GetSkillPointCount());

			//NOTE: Reading only one 32-bit part of 64-bit
			this->gauge_skillexp->background_value = MEMUTIL_READ_BY_PTR_OFFSET(g_pCICPlayer, 0x878, int) / 400.0;
			this->gauge_skillexp->foreground_value = MEMUTIL_READ_BY_PTR_OFFSET(g_pCICPlayer, 0x878, int) / 400.0;

			// You can also draw text directly at the gauge. It will be centered automatically
			 //this->gauge_skillexp->SetText(L"%d", g_CICPlayer->skill_exp);


			this->lbl_exp_bar_scaler->SetText(L""); // Prescaler is disabled

			// This label is right in the middle of the EXP-Bar
			//this->lbl_360->SetText(L"lbl_360");
		}
		catch (...)
		{

		}
	}
};


template<typename T>
static int addr_from_this(T funptr) {
	union {
		int addr;
		T ptr;
	} myu;

	myu.ptr = funptr;
	return myu.addr;
}

void COldExpBar::Setup()
{
	MEMUTIL_WRITE_VALUE(DWORD, 0x00D9841C, addr_from_this(&CNIFUnderMenuBar::Update));
	COldExpBar::SetExpGaugeTextureID(150);
}

//170 = default, 150 = 100%, 160 = 50%
void COldExpBar::SetExpGaugeTextureID(int nTextureID)
{
	s_nExpGaugeTextureID = nTextureID;
}

int COldExpBar::GetExpGaugeTextureID()
{
	return s_nExpGaugeTextureID;
}