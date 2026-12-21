#include "exosound.h"
#include "Lti/RenderSystem.h"

// Set while the sound and the wave bank of a cue are loaded together
static bool g_bActivatingBanks = false;

// Set while a bank stops its cues: they are freed by the bank
static bool g_bShuttingDownBank = false;

// PC 0x00678920
CWaveBank::CWaveBank()
{
    m_pData = (CWaveBankData*)operator new(sizeof(CWaveBankData));
    if (m_pData != NULL)
    {
        memset(m_pData, 0, sizeof(CWaveBankData));
        m_pData->m_nNumWaves = 0;
        m_pData->m_bReserved41 = false;
        m_pData->m_bReserved40 = false;
    }
    m_pBuffer = NULL;
    m_pFile = NULL;
    m_nReserved24 = 0;
    m_nReserved28 = 0;
    m_bPrepared = TRUE;
}

// PC 0x00679410
CWaveBank::~CWaveBank()
{
    ShutDown();
    delete m_pData;
}

// PC 0x006789A0
void CWaveBank::ShutDown()
{
    if (m_pData != NULL && m_pData->m_nNumWaves > 0 && m_pData->m_pWaves != NULL)
    {
        for (unsigned int i = 0; i < m_pData->m_nNumWaves; i++)
        {
            CWaveData* pWave = &m_pData->m_pWaves[i];
            if (pWave != NULL && pWave->m_nSound != -1)
            {
                SOUNDAPI_Unload(pWave->m_nSound);
                pWave->m_nSound = -1;
            }
        }
        m_pData->m_nNumWaves = 0;
        delete[] m_pData->m_pWaves;
        m_pData->m_pWaves = NULL;
    }
    if (m_pBuffer != NULL)
    {
        delete[] (char*)m_pBuffer;
        m_pBuffer = NULL;
    }
    if (m_pFile != NULL)
    {
        fclose(m_pFile);
        m_pFile = NULL;
    }
}

// TODO 0x00678A40 CWaveBank::Activate(int, CExoString const&, int)

// PC 0x0067BB80
CSoundBank::CSoundBank()
{
    m_pData = new CSoundBankData;
    if (m_pData != NULL)
    {
        memset(m_pData, 0, sizeof(CSoundBankData));
        m_pData->m_pWaveBankData = NULL;
    }
    m_bLoaded = FALSE;
    m_nReserved28 = 0;
    m_bActive = FALSE;
    m_nReserved32 = 0;
    m_nIndex = -1;
}

// PC 0x0067DC20
CSoundBank::~CSoundBank()
{
    ShutDown();
    if (m_pData != NULL)
    {
        for (int i = 0; i < m_pData->m_lOneShotCues.num; i++)
        {
            if (m_pData->m_lOneShotCues[i] != NULL)
            {
                delete m_pData->m_lOneShotCues[i];
                m_pData->m_lOneShotCues[i] = NULL;
            }
        }
        m_pData->m_lOneShotCues.RemoveAll();
        for (int i = 0; i < m_pData->m_lCues.num; i++)
        {
            _PCSoundCue* pCue = m_pData->m_lCues[i];
            if (pCue != NULL && pCue->m_pCueData != NULL)
            {
                if (pCue->m_pCueData->m_nNumVariations != 0)
                {
                    delete[] pCue->m_pCueData->m_pVariations;
                    pCue->m_pCueData->m_pVariations = NULL;
                    pCue->m_pCueData->m_nNumVariations = 0;
                }
                if (m_nIndex == -1 && pCue->m_pCueData != NULL)
                {
                    delete pCue->m_pCueData;
                    pCue->m_pCueData = NULL;
                }
            }
            if (m_pData->m_lCues[i] != NULL)
            {
                delete m_pData->m_lCues[i];
                m_pData->m_lCues[i] = NULL;
            }
        }
        m_pData->m_lCues.RemoveAll();
        delete m_pData;
        m_pData = NULL;
    }
}

// PC 0x0067BC20
void CSoundBank::ShutDown()
{
    if (m_pData != NULL)
    {
        int i;
        g_bShuttingDownBank = true;
        for (i = 0; i < m_pData->m_lOneShotCues.num; i++)
        {
            if (m_pData->m_lOneShotCues[i] != NULL)
            {
                StopCue(m_pData->m_lOneShotCues[i]);
            }
        }
        for (i = 0; i < m_pData->m_lCues.num; i++)
        {
            if (m_pData->m_lCues[i] != NULL)
            {
                StopCue(m_pData->m_lCues[i]);
            }
        }
        g_bShuttingDownBank = false;
        m_pData->m_bReserved80 = false;
        if (m_nReserved32 != 0)
        {
            m_pData->m_bReserved81 = false;
        }
        int nNumCues = m_pData->m_lCues.num;
        if (m_pData->m_nNumCategories > 0 && m_pData->m_pCategories != NULL)
        {
            delete[] m_pData->m_pCategories;
            m_pData->m_nNumCategories = 0;
            m_pData->m_pCategories = NULL;
        }
        for (i = 0; i < nNumCues; i++)
        {
            _PCSoundCue* pCue = m_pData->m_lCues[i];
            if (pCue != NULL && pCue->m_pCueData != NULL)
            {
                if (pCue->m_pCueData->m_nNumVariations != 0)
                {
                    delete[] pCue->m_pCueData->m_pVariations;
                    pCue->m_pCueData->m_pVariations = NULL;
                    pCue->m_pCueData->m_nNumVariations = 0;
                }
                if (m_nIndex == -1 && pCue->m_pCueData != NULL)
                {
                    delete pCue->m_pCueData;
                    pCue->m_pCueData = NULL;
                }
            }
            if (m_nIndex == -1 && m_pData->m_lCues[i] != NULL)
            {
                delete m_pData->m_lCues[i];
                m_pData->m_lCues[i] = NULL;
            }
        }
        if (m_nIndex == -1)
        {
            m_pData->m_lCues.RemoveAll();
        }
        int nNumProperties = m_pData->m_lProperties.num;
        for (i = 0; i < nNumProperties; i++)
        {
            CSoundProperties* pProperties = m_pData->m_lProperties[i];
            if (pProperties != NULL && pProperties->m_nReserved332 != 0)
            {
                delete[] (char*)pProperties->m_pReserved336;
                pProperties->m_pReserved336 = NULL;
            }
            if (m_pData->m_lProperties[i] != NULL)
            {
                delete m_pData->m_lProperties[i];
                m_pData->m_lProperties[i] = NULL;
            }
        }
        m_pData->m_lProperties.RemoveAll();
    }
    if (m_bLoaded)
    {
        m_bLoaded = FALSE;
    }
}

// PC 0x006797B0
void CSoundBank::StopCue(_PCSoundCue* pCue)
{
    if (!g_pExoSound->m_bAudioStarted || pCue == NULL || pCue->m_nNotification == -1)
    {
        return;
    }
    SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
    // The voice over files are named vo...: they fade out
    if (pCue->m_pWave != NULL && pCue->m_pWave->m_szName[2] == 'v' && pCue->m_pWave->m_szName[3] == 'o')
    {
        int nVolume = SOUND_VOLUME_MUTE - (int)((1.0f - -0.0001f * pCue->m_nVolume) * -8000.0f);
        SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        CSoundFade* pFade = new CSoundFade;
        pFade->m_nNotification = pCue->m_nNotification;
        pFade->m_nSteps = SOUND_FADE_STEPS;
        pFade->m_nVolume = nVolume;
        g_pExoSound->m_lSoundFades.Add(pFade);
        if (pCue->m_bReserved22 && pCue->m_pWave != NULL && pCue->m_pWave->m_nSound != -1)
        {
            pCue->m_pWave->m_nSound = -1;
            pCue->m_pWave = NULL;
        }
    }
    else
    {
        SOUNDAPI_Stop(pCue->m_nNotification);
        if (pCue->m_bReserved22)
        {
            if (pCue->m_bReserved20 == true)
            {
                SOUNDAPI_Unload(pCue->m_nNotification);
                pCue->m_nNotification = -1;
                pCue->m_pWave = NULL;
            }
            else if (pCue->m_pWave != NULL && pCue->m_pWave->m_nSound != -1)
            {
                SOUNDAPI_Unload(pCue->m_pWave->m_nSound);
                pCue->m_pWave->m_nSound = -1;
                pCue->m_pWave = NULL;
            }
            else
            {
                SOUNDAPI_Unload(pCue->m_nNotification);
            }
        }
    }
    pCue->m_nNotification = -1;
    if (pCue->m_bReserved23 && !pCue->m_bDelayed && !g_bShuttingDownBank && m_pData != NULL && m_pData->m_lOneShotCues.Contains(pCue))
    {
        m_pData->m_lOneShotCues.Remove(pCue);
        if (!g_pExoSound->m_lReserved560.Contains(pCue))
        {
            delete pCue;
        }
    }
}

// PC 0x00679680
void CSoundBank::AddCue(CSoundCueBank* pCueBank)
{
    _PCSoundCue* pCue = new _PCSoundCue;
    if (pCue == NULL)
    {
        m_pData->m_lCues[pCueBank->m_nCue] = NULL;
        return;
    }
    memset(pCue, 0, sizeof(_PCSoundCue));
    pCue->m_bReserved23 = false;
    pCue->m_bDelayed = false;
    pCue->m_bReserved22 = false;
    pCue->m_pCueData = pCueBank;
    pCue->m_nNotification = -1;
    pCue->m_pWave = NULL;
    pCue->m_pVariation = NULL;
    int nNumCues = m_pData->m_lCues.num;
    if (nNumCues <= (int)pCueBank->m_nCue)
    {
        int nNewSize = pCueBank->m_nCue + 1;
        m_pData->m_lCues.SetSize(nNewSize);
        for (int i = nNumCues; i < nNewSize; i++)
        {
            m_pData->m_lCues[i] = NULL;
        }
    }
    m_pData->m_lCues[pCueBank->m_nCue] = pCue;
}

// TODO 0x0067C000 CSoundBank::Activate(CExoString const&, int)

// PC 0x006793C0
BOOL CSoundBank::RegisterCutsceneNotification(unsigned int nCue)
{
    return g_pExoSound->m_bAudioStarted != FALSE;
}

// TODO 0x00679990 CSoundBank::PlayCue(CSoundSource*, unsigned int, _PCSoundCue**, int, int, unsigned int&)
// TODO 0x0067AB50 CSoundBank::PlayOneShotCue(CSoundSource*, unsigned int, unsigned int, int, unsigned int&)

// PC 0x006794F0
BOOL CSoundBank::SelectSoundVariation(unsigned int nCue, unsigned int nVariation)
{
    if (m_pData != NULL)
    {
        _PCSoundCue* pCue = m_pData->m_lCues[nCue];
        CSoundCueBank* pCueBank = pCue->m_pCueData;
        if (pCueBank != NULL)
        {
            pCueBank->m_nVariation = nVariation;
        }
    }
    return TRUE;
}

// PC 0x0067DB20
BOOL CSoundBank::ActivateSoundAndWaveBanks()
{
    if (!m_bLoaded)
    {
        m_bActive = TRUE;
        if (!g_pExoSound->ActivateWaveBank(m_sName, TRUE))
        {
            RenderSystem::Log("ActivateSoundAndWaveBanks(): ActivateWaveBank call fails! WAVE(%s)\n", m_sName.CStr());
            ShutDown();
            return FALSE;
        }
        g_bActivatingBanks = true;
        Activate("", FALSE);
        g_bActivatingBanks = false;
        if (m_pData->m_lProperties.num == 0)
        {
            RenderSystem::Log("ActivateSoundAndWaveBanks(): ActivateWaveBank call fails! SOUND(%s)\n", m_sName.CStr());
            return FALSE;
        }
    }
    return TRUE;
}

void CSoundBank::UnRegisterCutsceneNotification(unsigned int nCue)
{
}
