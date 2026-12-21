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
    if (ppVOSoundBank != NULL)
    {
        CVOSoundBank* pVOSoundBank = *ppVOSoundBank;
        if (pVOSoundBank != NULL)
        {
            if (pVOSoundBank->m_nReferences != 0)
            {
                pVOSoundBank->m_nReferences--;
            }
            *ppVOSoundBank = NULL;
        }
    }
}

// PC 0x00677C00
BOOL CVOSoundBank::Init(const CExoString& sConversation)
{
    CExoString sPath;
    sPath.Format("vo\\%s\\", sConversation.SubString(0, 3).CStr());
    m_pWaveBank = new CWaveBank;
    if (m_pWaveBank == NULL)
    {
        return FALSE;
    }
    m_pSoundBank = new CSoundBank;
    if (m_pSoundBank == NULL)
    {
        if (m_pWaveBank != NULL)
        {
            delete m_pWaveBank;
        }
        m_pWaveBank = NULL;
        return FALSE;
    }
    m_pWaveBank->SetName(sConversation);
    m_pSoundBank->SetName(sConversation);
    CSoundBankData* pBankData = m_pSoundBank->GetData();
    pBankData->m_pWaveBankData = m_pWaveBank->GetData();
    if (!m_pWaveBank->Activate(TRUE, sPath, TRUE))
    {
        if (m_pSoundBank != NULL)
        {
            delete m_pSoundBank;
        }
        if (m_pWaveBank != NULL)
        {
            delete m_pWaveBank;
        }
        m_pSoundBank = NULL;
        m_pWaveBank = NULL;
        return FALSE;
    }
    if (!m_pSoundBank->Activate(sPath, TRUE))
    {
        if (m_pSoundBank != NULL)
        {
            delete m_pSoundBank;
        }
        if (m_pWaveBank != NULL)
        {
            delete m_pWaveBank;
        }
        m_pSoundBank = NULL;
        m_pWaveBank = NULL;
        return FALSE;
    }

    CSoundBankData* pData = m_pSoundBank->m_pData;
    if (pData != NULL)
    {
        for (unsigned int i = 0; i < pData->m_nNumCategories; i++)
        {
            if (!_stricmp(pData->m_pCategories[i].m_szName, "Music"))
            {
                float fVolume = g_pExoSound->m_fMusicVolume;
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "Dialog"))
            {
                float fVolume = g_pExoSound->m_fVoiceVolume;
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "Effects") || !_stricmp(pData->m_pCategories[i].m_szName, "PEffects") || !_stricmp(pData->m_pCategories[i].m_szName, "ZGui"))
            {
                float fVolume = g_pExoSound->m_fSoundFXVolume;
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(pData->m_pCategories[i].m_szName, "VolumeSlider"))
            {
                float fVolume = g_pExoSound->m_fSliderVolume;
                pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
        }
    }
    return TRUE;
}

// PC 0x00677F80
BOOL CExoSound::AcquireVOSoundBank(const CExoString& sConversation, CVOSoundBank** ppVOSoundBank)
{
    if (!sConversation.GetLength())
    {
        return FALSE;
    }
    CExoString sName = sConversation.LowerCase();
    int nFree = -1;
    for (int i = 0; i < m_lVOSoundBanks.GetSize(); i++)
    {
        *ppVOSoundBank = m_lVOSoundBanks[i];
        if (*ppVOSoundBank == NULL)
        {
            nFree = i;
        }
        else if ((*ppVOSoundBank)->m_pSoundBank->m_sName == sName)
        {
            (*ppVOSoundBank)->m_nReferences++;
            return FALSE;
        }
    }

    if (nFree != -1)
    {
        *ppVOSoundBank = new CVOSoundBank;
        if (*ppVOSoundBank == NULL)
        {
            *ppVOSoundBank = NULL;
            return FALSE;
        }
        if (!(*ppVOSoundBank)->Init(sName))
        {
            delete *ppVOSoundBank;
            *ppVOSoundBank = NULL;
            return FALSE;
        }
        delete m_lVOSoundBanks[nFree];
        (*ppVOSoundBank)->m_nReferences++;
        m_lVOSoundBanks[nFree] = *ppVOSoundBank;
        return TRUE;
    }

    *ppVOSoundBank = new CVOSoundBank;
    if (*ppVOSoundBank == NULL)
    {
        *ppVOSoundBank = NULL;
        return FALSE;
    }
    if (!(*ppVOSoundBank)->Init(sName))
    {
        delete *ppVOSoundBank;
        *ppVOSoundBank = NULL;
        return FALSE;
    }
    (*ppVOSoundBank)->m_nReferences++;
    m_lVOSoundBanks.Add(*ppVOSoundBank);
    DoXACTWork();
    return TRUE;
}
