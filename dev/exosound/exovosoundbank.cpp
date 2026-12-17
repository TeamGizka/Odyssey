#include "exosound.h"

// PC 0x00677B90
CVOSoundBank::~CVOSoundBank()
{
    if (m_pSoundBank != NULL)
    {
        delete m_pSoundBank;
    }
    if (m_pWaveBank != NULL)
    {
        delete m_pWaveBank;
    }
}

// PC 0x00677BD0
void CExoSound::UnacquireVOSoundBank(CVOSoundBank** ppVOSoundBank)
{
    if (ppVOSoundBank != NULL && *ppVOSoundBank != NULL)
    {
        if ((*ppVOSoundBank)->m_nReferences != 0)
        {
            (*ppVOSoundBank)->m_nReferences--;
        }
        *ppVOSoundBank = NULL;
    }
}
