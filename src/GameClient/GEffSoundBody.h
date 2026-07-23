#pragma once
#include "pch.h"
#include "n_string.h"


#define g_pCGEffSoundBody (*(CGEffSoundBody**)0x110AAD8)

#define SND_EFF_WND_OPEN_PATH		"prim\\snd\\ui\\uiwinopen.wav"
#define SND_EFF_WND_CLOSE_PATH		"prim\\snd\\ui\\uiwinclose.wav"
#define SND_EFF_UI_BTN_A_PATH		"prim\\snd\\ui\\uibutton_a.wav"
#define SND_EFF_UI_BTN_B_PATH		"prim\\snd\\ui\\uibutton_b.wav"

class CGEffSoundBody
{
private:
	typedef void(__thiscall* FN_CGEffSoundBody_PlaySound)(CGEffSoundBody* pSelf, n_string& strPath, void* ptr, float fDuration);
	static FN_CGEffSoundBody_PlaySound s_pfnCGEffSoundBody_PlaySound;

public:
	static void Initialize();

	static void PlaySoundOnSelf(std::string strPath, float fDuration);
};