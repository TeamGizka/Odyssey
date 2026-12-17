#include "exosound.h"

// PC 0x00678250
void CExoSound::UnacquireSoundSet(CSoundSet** ppSoundSet)
{
    if (ppSoundSet != NULL)
    {
        CSoundSet* pSoundSet = *ppSoundSet;
        if (pSoundSet->m_nReferences != 0)
        {
            pSoundSet->m_nReferences--;
            pSoundSet->m_nLastUsed = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
        }
        *ppSoundSet = NULL;
    }
}
