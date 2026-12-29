#include "exoresman.h"
#include "exosound.h"

// A sound set nobody uses for ten seconds may be replaced
#define SOUNDSET_UNUSED_TIME 10000

CSoundSet::CSoundSet()
{
    m_nReferences = 0;
    m_pWaveBank = NULL;
    m_pSoundBank = NULL;
}

// PC 0x00678290
BOOL CSoundSet::Init(const CExoString& sSoundSet)
{
    m_pWaveBank = new CWaveBank;
    if (m_pWaveBank == NULL)
    {
        return FALSE;
    }
    m_pSoundBank = new CSoundBank;
    if (m_pSoundBank == NULL)
    {
        delete m_pWaveBank;
        m_pWaveBank = NULL;
        return FALSE;
    }
    m_pWaveBank->SetName(sSoundSet);
    m_pSoundBank->SetName(sSoundSet);
    CSoundBankData* pBankData = m_pSoundBank->GetData();
    pBankData->m_pWaveBankData = m_pWaveBank->GetData();
    if (!m_pWaveBank->Activate(TRUE, "soundsets\\", FALSE))
    {
        delete m_pSoundBank;
        delete m_pWaveBank;
        m_pSoundBank = NULL;
        m_pWaveBank = NULL;
        return FALSE;
    }
    if (!m_pSoundBank->Activate("soundsets\\", FALSE))
    {
        delete m_pSoundBank;
        delete m_pWaveBank;
        m_pSoundBank = NULL;
        m_pWaveBank = NULL;
        return FALSE;
    }

    CSoundBankData* pData = m_pSoundBank->GetData();
    if (pData != NULL)
    {
        for (unsigned int i = 0; i < pData->m_nNumCategories; i++)
        {
            if (!_stricmp(pData->m_pCategories[i].m_szName, "Music"))
            {
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - g_pExoSound->m_fMusicVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "Dialog"))
            {
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - g_pExoSound->m_fVoiceVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "Effects") || !_stricmp(pData->m_pCategories[i].m_szName, "PEffects") || !_stricmp(pData->m_pCategories[i].m_szName, "ZGui"))
            {
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - g_pExoSound->m_fSoundFXVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "VolumeSlider"))
            {
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - g_pExoSound->m_fSliderVolume) * SOUND_VOLUME_MUTE);
            }
        }
    }
    return TRUE;
}

CSoundSet::~CSoundSet()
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

void CSoundSet::DecrementRefCount()
{
    if (m_nReferences != 0)
    {
        m_nReferences--;
        m_nLastUsed = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    }
}

BOOL CSoundSet::DelayShutdownTimeExpired()
{
    return g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - m_nLastUsed >= SOUNDSET_UNUSED_TIME;
}

// PC 0x00678620
void CExoSound::AcquireSoundSet(const CExoString& sSoundSet, CSoundSet** ppSoundSet)
{
    CExoString sName;
    if (!sSoundSet.GetLength())
    {
        return;
    }
    sName = sSoundSet.LowerCase();
    int nFree = -1;
    for (int i = 0; i < m_lSoundSets.num; i++)
    {
        if (m_lSoundSets[i] == NULL)
        {
            nFree = i;
            continue;
        }
        *ppSoundSet = m_lSoundSets[i];
        if ((*ppSoundSet)->m_pSoundBank->m_sName == sName)
        {
            (*ppSoundSet)->m_nReferences++;
            return;
        }
        if ((*ppSoundSet)->m_nReferences == 0)
        {
            CSoundSet* pSoundSet = *ppSoundSet;
            if (g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - pSoundSet->m_nLastUsed >= SOUNDSET_UNUSED_TIME)
            {
                nFree = i;
            }
        }
    }

    if (nFree != -1)
    {
        *ppSoundSet = new CSoundSet;
        if (*ppSoundSet == NULL)
        {
            *ppSoundSet = NULL;
            return;
        }
        if (!(*ppSoundSet)->Init(sName))
        {
            delete *ppSoundSet;
            *ppSoundSet = NULL;
            return;
        }
        delete m_lSoundSets[nFree];
        (*ppSoundSet)->m_nReferences++;
        m_lSoundSets[nFree] = *ppSoundSet;
        return;
    }

    *ppSoundSet = new CSoundSet;
    if (*ppSoundSet == NULL)
    {
        *ppSoundSet = NULL;
        return;
    }
    if (!(*ppSoundSet)->Init(sName))
    {
        delete *ppSoundSet;
        *ppSoundSet = NULL;
        return;
    }
    (*ppSoundSet)->m_nReferences++;
    m_lSoundSets.Add(*ppSoundSet);
    return;
}

// PC 0x00678250
void CExoSound::UnacquireSoundSet(CSoundSet** ppSoundSet)
{
    if (ppSoundSet != NULL)
    {
        CSoundSet* pSoundSet = *ppSoundSet;
        if (pSoundSet->m_nReferences != 0)
        {
            pSoundSet->m_nReferences--;
            pSoundSet->m_nLastUsed = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        }
        *ppSoundSet = NULL;
    }
}
