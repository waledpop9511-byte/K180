#include "pch.h"
#include "GEffSoundBody.h"
#include "MemoryUtility.h"
#include "RemodelUtility.h"
#include "ICPlayer.h"

CGEffSoundBody::FN_CGEffSoundBody_PlaySound CGEffSoundBody::s_pfnCGEffSoundBody_PlaySound;

void CGEffSoundBody::Initialize()
{
	s_pfnCGEffSoundBody_PlaySound = REMODEL_GET_VIRTUAL_FN(g_pCGEffSoundBody, FN_CGEffSoundBody_PlaySound, 0x30);
}

void CGEffSoundBody::PlaySoundOnSelf(std::string strPath, float fDuration)
{
	if (g_pCICPlayer == NULL)
		return;

	try
	{
		n_string strNew(strPath.c_str());
		s_pfnCGEffSoundBody_PlaySound(g_pCGEffSoundBody, strNew, (void*)MEMUTIL_ADD_PTR(g_pCICPlayer, 0x90), fDuration);
	}
	catch (...)
	{
		printf("Exception on %s\n", __FUNCTION__);
	}
}