#include "exoresman.h"
#include "exosound.h"
#include "Lti/RenderSystem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The resource type of a wave bank
#define RESTYPE_XWB             2066

// The names in the bank files, and the length of an empty line
#define BANK_NAME_LENGTH        32
#define BANK_EMPTY_LINE_LENGTH  4

// How far a sound is heard, against the distance in the bank file
#define BANK_DISTANCE_SCALE     1.25f











// The variations and the waves are played in their order up to this one, else at random
#define SOUND_ORDER_SEQUENCE    2

// What the rolloff takes from the volume over the whole distance
#define SOUND_ROLLOFF_VOLUME    300.0f

// The ways the music changes from one variation to another
#define SOUND_TRANSITION_NONE       0
#define SOUND_TRANSITION_CROSSFADE  1
#define SOUND_TRANSITION_SOUND      2

// Set while the sound and the wave bank of a cue are loaded together
static bool LoadingAdditionalSoundBanks = false;

// Set while a bank stops its cues: they are freed by the bank
static bool bDontFreePCSoundCue = false;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00678920
CWaveBank::CWaveBank()
{
    m_pData = (CWaveBankData*)operator new(sizeof(CWaveBankData));
    if (m_pData != NULL)
    {
        memset(m_pData, 0, sizeof(CWaveBankData));
        m_pData->m_nNumWaves = 0;
        m_pData->m_bPrepared = false;
        m_pData->m_bStreamed = false;
    }
    m_pBuffer = NULL;
    m_pFile = NULL;
    m_nReferences = 0;
    m_bVoiceOver = FALSE;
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

// PC 0x00678A40
BOOL CWaveBank::Activate(BOOL bStreamed, const CExoString& sPath, BOOL bVoiceOver)
{
    if (!sPath.IsEmpty())
        SoundLog("WaveBank - %s%s\n", sPath.CStr(), m_sName.CStr());
    else
        SoundLog("WaveBank - %s\n", m_sName.CStr());
    m_bVoiceOver = bVoiceOver;
    if (!g_pExoSound->IsAudioStarted())
        return FALSE;

    ShutDown();
    if (bStreamed)
    {
        CExoString sAlias;
        CExoString sFile;
        if (!sPath.IsEmpty())
            sAlias.Format("SOUND:%s%s", sPath.CStr(), m_sName.CStr());
        else
            sAlias.Format("SOUND:%s", m_sName.CStr());
        sFile = g_pExoBase->GetExoAliasList()->ResolveFileName(sAlias, RESTYPE_XWB, TRUE);
        sFile.Format("%s_xwb.txt", sFile.SubString(0, sFile.FindReverse('.')));
        m_pFile = fopen(sFile.CStr(), "rt");
        if (m_pFile == NULL)
        {
            sAlias.CStr();
            ShutDown();
            return FALSE;
        }
        else
        {
            char szPath[256];
            char szLine[256];
            int nLength = sFile.FindReverse('\\') + 1;
            strncpy(szPath, sFile.CStr(), nLength);
            szPath[nLength] = '\0';
            fgets(szLine, 255, m_pFile);
            fgets(szLine, 255, m_pFile);
            if (szLine[0] == 'S')
                m_pData->m_bStreamed = true;
            else
                m_pData->m_bStreamed = false;
            m_pData->m_bStreamed = true;
            fgets(szLine, 255, m_pFile);
            m_pData->m_nNumWaves = atoi(szLine);
            m_pData->m_pWaves = new CWaveData[m_pData->m_nNumWaves];
            if (GetData()->m_pWaves == NULL)
            {
                ShutDown();
                return FALSE;
            }

            unsigned int i;
            for (i = 0; i < m_pData->m_nNumWaves; i++)
            {
                // The number of the wave, its name, which is made the path of the sound file, and its format
                fgets(szLine, 255, m_pFile);
                char* szToken = strtok(szLine, " ");
                char* szName = strtok(NULL, " ");
                strcpy(GetData()->m_pWaves[i].m_szFileName, szPath);
                strcat(m_pData->m_pWaves[i].m_szFileName, m_sName.CStr());
                strcat(m_pData->m_pWaves[i].m_szFileName, "\\");
                strcat(m_pData->m_pWaves[i].m_szFileName, szName);
                m_pData->m_pWaves[i].m_szFileName[strlen(m_pData->m_pWaves[i].m_szFileName) - 3] = '\0';
                strcat(m_pData->m_pWaves[i].m_szFileName, "ogg");
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nSampleRate = atoi(szToken);
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nChannels = atoi(szToken);
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nBytesPerSample = atoi(szToken);
                m_pData->m_pWaves[i].m_bLoaded = 0;
                m_pData->m_pWaves[i].m_nInstances = 0;
                m_pData->m_pWaves[i].m_nLoopStart = 0;
                m_pData->m_pWaves[i].m_nLoopLength = 0;
            }
            fclose(m_pFile);
            for (i = 0; i < m_pData->m_nNumWaves; i++)
                m_pData->m_pWaves[i].m_nSound = SOUND_INVALID;
            m_bPrepared = TRUE;
        }
    }
    else
    {
        CExoString sFile;
        if (!sPath.IsEmpty())
            sFile.Format("SOUND:%s%s", sPath.CStr(), m_sName.CStr());
        else
            sFile.Format("SOUND:%s", m_sName.CStr());
        sFile.Format("%s_xwb.txt", sFile.SubString(0, sFile.FindReverse('.')));
        unsigned int nAlias = sFile.FindReverse(':');
        if (nAlias < (unsigned int)sFile.GetLength())
            sFile.m_sString[nAlias] = '\\';

        char szPath[256];
        int nLength = sFile.FindReverse('\\') + 1;
        strncpy(szPath, sFile.CStr(), nLength);
        szPath[nLength] = '\0';
        m_pFile = fopen(sFile.CStr(), "rt");
        if (m_pFile == NULL)
        {
            ShutDown();
            return FALSE;
        }
        else
        {
            char szLine[256];
            fgets(szLine, 255, m_pFile);
            fgets(szLine, 255, m_pFile);
            if (szLine[0] == 'S')
                m_pData->m_bStreamed = true;
            else
                m_pData->m_bStreamed = false;
            m_pData->m_bStreamed = false;
            fgets(szLine, 255, m_pFile);
            m_pData->m_nNumWaves = atoi(szLine);
            m_pData->m_pWaves = new CWaveData[m_pData->m_nNumWaves];
            if (GetData()->m_pWaves == NULL)
            {
                ShutDown();
                return FALSE;
            }

            unsigned int i;
            for (i = 0; i < m_pData->m_nNumWaves; i++)
            {
                // The number of the wave, its name, which is made the path of the sound file, and its format
                fgets(szLine, 255, m_pFile);
                char* szToken = strtok(szLine, " ");
                char* szName = strtok(NULL, " ");
                strcpy(m_pData->m_pWaves[i].m_szFileName, szPath);
                strcat(m_pData->m_pWaves[i].m_szFileName, m_sName.CStr());
                strcat(m_pData->m_pWaves[i].m_szFileName, "\\");
                strcat(m_pData->m_pWaves[i].m_szFileName, szName);
                m_pData->m_pWaves[i].m_szFileName[strlen(m_pData->m_pWaves[i].m_szFileName) - 3] = '\0';
                strcat(m_pData->m_pWaves[i].m_szFileName, "ogg");
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nSampleRate = atoi(szToken);
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nChannels = atoi(szToken);
                szToken = strtok(NULL, " ");
                m_pData->m_pWaves[i].m_nBytesPerSample = atoi(szToken);
            }
            fclose(m_pFile);
            for (i = 0; i < m_pData->m_nNumWaves; i++)
                m_pData->m_pWaves[i].m_nSound = SOUND_INVALID;
            m_bPrepared = TRUE;
        }
    }
    g_pExoSound->DoXACTWork();
    return TRUE;
}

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
    m_nReferences = 0;
    m_bActive = FALSE;
    m_bVoiceOver = FALSE;
    m_nIndex = -1;
}

// PC 0x0067DC20
CSoundBank::~CSoundBank()
{
    ShutDown();
    if (m_pData != NULL)
    {
        for (int i = 0; i < m_pData->m_lOneShotCues.GetSize(); i++)
        {
            if (m_pData->m_lOneShotCues[i] != NULL)
            {
                delete m_pData->m_lOneShotCues[i];
                m_pData->m_lOneShotCues[i] = NULL;
            }
        }
        m_pData->m_lOneShotCues.SetSize(0);
        for (int i = 0; i < m_pData->m_lCues.GetSize(); i++)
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
        m_pData->m_lCues.SetSize(0);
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
        bDontFreePCSoundCue = true;
        for (i = 0; i < m_pData->m_lOneShotCues.GetSize(); i++)
        {
            if (m_pData->m_lOneShotCues[i] != NULL)
            {
                StopCue(m_pData->m_lOneShotCues[i]);
            }
        }
        for (i = 0; i < m_pData->m_lCues.GetSize(); i++)
        {
            if (m_pData->m_lCues[i] != NULL)
            {
                StopCue(m_pData->m_lCues[i]);
            }
        }
        bDontFreePCSoundCue = false;
        m_pData->m_bNotificationRegistered = false;
        if (m_bVoiceOver != FALSE)
        {
            m_pData->m_bVoiceOverNotificationRegistered = false;
        }
        int nNumCues = m_pData->m_lCues.GetSize();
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
            m_pData->m_lCues.SetSize(0);
        }
        int nNumProperties = m_pData->m_lProperties.num;
        for (i = 0; i < nNumProperties; i++)
        {
            _PCSoundSound* pProperties = m_pData->m_lProperties[i];
            if (pProperties != NULL && pProperties->m_nNumWaves != 0)
            {
                delete[] pProperties->m_pWaves;
                pProperties->m_pWaves = NULL;
            }
            if (m_pData->m_lProperties[i] != NULL)
            {
                delete m_pData->m_lProperties[i];
                m_pData->m_lProperties[i] = NULL;
            }
        }
        m_pData->m_lProperties.SetSize(0);
    }
    if (m_bLoaded)
    {
        m_bLoaded = FALSE;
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
    pCue->m_bOneShot = false;
    pCue->m_bDelayed = false;
    pCue->m_bStreamed = false;
    pCue->m_pCueData = pCueBank;
    pCue->m_nNotification = -1;
    pCue->m_pWave = NULL;
    pCue->m_pVariation = NULL;
    int nNumCues = m_pData->m_lCues.GetSize();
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

// PC 0x0067C000
BOOL CSoundBank::Activate(const CExoString& sPath, BOOL bVoiceOver)
{
    m_bVoiceOver = bVoiceOver;
    if (!g_pExoSound->IsAudioStarted())
        return FALSE;

    ShutDown();
    bool bNewCues = true;
    bool bConversation = false;
    if (sPath.CStr()[0] == 'v')
        bConversation = true;

    CExoString sFile;
    if (!sPath.IsEmpty())
        sFile.Format("SOUND:%s%s", sPath.CStr(), m_sName.CStr());
    else
        sFile.Format("SOUND:%s", m_sName.CStr());

    // The cues of an indexed bank come from the list of the cues
    if (m_nIndex != -1)
        bNewCues = false;

    sFile.Format("%s_xsb.txt", sFile.SubString(0, sFile.FindReverse('.')));
    unsigned int nAlias = sFile.FindReverse(':');
    if (nAlias < (unsigned int)sFile.GetLength())
        sFile.m_sString[nAlias] = '\\';

    char szPath[256];
    int nLength = sFile.FindReverse('\\') + 1;
    strncpy(szPath, sFile.CStr(), nLength);
    szPath[nLength] = '\0';

    FILE* pFile = fopen(sFile.CStr(), "rt");
    if (pFile == NULL)
    {
        ShutDown();
        return FALSE;
    }

    // The name of the bank stands between quotes
    char szLine[256] = "";
    char* szToken;
    fgets(szLine, 255, pFile);
    unsigned int nBankNameLength = strlen(szLine) - 3;
    if (nBankNameLength > BANK_NAME_LENGTH - 1)
        nBankNameLength = BANK_NAME_LENGTH - 1;
    strncpy(m_pData->m_szName, &szLine[1], nBankNameLength);
    m_pData->m_szName[BANK_NAME_LENGTH - 1] = '\0';

    fgets(szLine, 255, pFile);
    unsigned int i;
    unsigned int k;
    unsigned int nCount = atoi(szLine);
    m_pData->m_nNumCategories = nCount;
    if (m_pData->m_nNumCategories > 0)
    {
        m_pData->m_pCategories = new CSoundCategory[m_pData->m_nNumCategories];
        if (m_pData->m_pCategories == NULL)
        {
            ShutDown();
            return FALSE;
        }
        memset(m_pData->m_pCategories, 0, m_pData->m_nNumCategories * sizeof(CSoundCategory));
        for (i = 0; i < nCount; i++)
        {
            fgets(szLine, 255, pFile);
            int nNameLength = strlen(szLine) - 3;
            if (nNameLength > BANK_NAME_LENGTH - 1)
                nNameLength = BANK_NAME_LENGTH - 1;
            strncpy(m_pData->m_pCategories[i].m_szName, &szLine[1], nNameLength);
            m_pData->m_pCategories[i].m_szName[BANK_NAME_LENGTH - 1] = '\0';
            m_pData->m_pCategories[i].m_nVolume = 0;
        }
        for (i = 0; i < m_pData->m_nNumCategories; i++)
        {
            if (!_stricmp(m_pData->m_pCategories[i].m_szName, "Music"))
            {
                float fVolume = g_pExoSound->m_fMusicVolume;
                m_pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(m_pData->m_pCategories[i].m_szName, "Dialog"))
            {
                float fVolume = g_pExoSound->m_fVoiceVolume;
                m_pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(m_pData->m_pCategories[i].m_szName, "Effects") || !_stricmp(m_pData->m_pCategories[i].m_szName, "Peffects") || !_stricmp(m_pData->m_pCategories[i].m_szName, "ZGui"))
            {
                float fVolume = g_pExoSound->m_fSoundFXVolume;
                m_pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
            else if (!_stricmp(m_pData->m_pCategories[i].m_szName, "VolumeSlider"))
            {
                float fVolume = g_pExoSound->m_fSliderVolume;
                m_pData->m_pCategories[i].m_nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
            }
        }
    }

    // The properties of the sounds
    fgets(szLine, 255, pFile);
    nCount = atoi(szLine);
    if (nCount > 0)
    {
        m_pData->m_lProperties.SetSize(nCount);
        for (i = 0; i < nCount; i++)
            m_pData->m_lProperties[i] = NULL;
    }
    for (i = 0; i < nCount; i++)
    {
        char szCategory[BANK_NAME_LENGTH];
        memset(szCategory, 0, sizeof(szCategory));
        _PCSoundSound* pProperties = new _PCSoundSound;
        if (pProperties == NULL)
        {
            ShutDown();
            return FALSE;
        }
        memset(pProperties, 0, sizeof(_PCSoundSound));
        m_pData->m_lProperties[i] = pProperties;

        fgets(szLine, 255, pFile);
        szToken = strtok(&szLine[1], "\"");
        strncpy(pProperties->m_szName, szToken, BANK_NAME_LENGTH - 1);
        pProperties->m_szName[BANK_NAME_LENGTH - 1] = '\0';
        char* szCategoryToken = strtok(NULL, " ");
        strncpy(szCategory, &szCategoryToken[1], strlen(szCategoryToken) - 2);
        pProperties->m_nCategory = atoi(szCategory);
        if (pProperties->m_nCategory < 0 || pProperties->m_nCategory > (int)m_pData->m_nNumCategories)
        {
            // An effect when the category is not known
            k = 0;
            for (unsigned int j = 0; j < m_pData->m_nNumCategories; j++)
            {
                if (!_stricmp(m_pData->m_pCategories[j].m_szName, "ZGui") || !_stricmp(m_pData->m_pCategories[j].m_szName, "Effects") || !_stricmp(m_pData->m_pCategories[j].m_szName, "Peffects"))
                {
                    k = j;
                    break;
                }
            }
            pProperties->m_nCategory = k;
        }
        szToken = strtok(NULL, " ");
        if (szToken[0] == '1')
            pProperties->m_b3D = true;
        else
            pProperties->m_b3D = false;
        szToken = strtok(NULL, " ");
        if (szToken[0] == '1')
            pProperties->m_bPitchEnvelope = true;
        else
            pProperties->m_bPitchEnvelope = false;
        szToken = strtok(NULL, " ");
        pProperties->m_nVolume = atoi(szToken);
        szToken = strtok(NULL, " ");
        pProperties->m_nVolumeChange = atoi(szToken);
        szToken = strtok(NULL, " ");
        pProperties->m_nBasePitch = atoi(szToken);
        szToken = strtok(NULL, " ");
        pProperties->m_nPriority = atoi(szToken);
        szToken = strtok(NULL, " ");
        pProperties->m_bBoostVolume = szToken[0] == '1';
        szToken = strtok(NULL, " ");
        pProperties->m_anMixBinVolumes[0] = atoi(szToken);
        szToken = strtok(NULL, " ");
        pProperties->m_anMixBinVolumes[1] = atoi(szToken);

        // The lines of the effects, up to an empty one
        fgets(szLine, 255, pFile);
        while (strlen(szLine) != BANK_EMPTY_LINE_LENGTH)
        {
            szToken = strtok(szLine, " ");
            if (szToken[0] == '3')
            {
                pProperties->m_b3D = true;
                szToken = strtok(NULL, " ");
                pProperties->m_anCone[0] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_anCone[1] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_anCone[2] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_anCone[3] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_fMinDistance = (float)atof(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_fMaxDistance = (float)atof(szToken) * BANK_DISTANCE_SCALE;
                szToken = strtok(NULL, " ");
                pProperties->m_fDistanceFactor = (float)atof(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_fRolloff = (float)atof(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_fDopplerFactor = (float)atof(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_fRolloffCurve = (float)atof(szToken);
                if (bConversation && pProperties->m_b3D)
                {
                    pProperties->m_nVolumeChange -= 250;
                    pProperties->m_b3D = false;
                }
            }
            else if (szToken[0] == 'L')
            {
                if (szToken[1] == 'O')
                {
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLoopCount = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMaxLoopCount = atoi(szToken);
                }
                else if (szToken[1] == 'P')
                {
                    pProperties->m_bLowPass = true;
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[1] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[2] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[3] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[4] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[5] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[6] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[7] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLowPass[8] = atoi(szToken);
                }
            }
            else if (szToken[0] == 'A')
            {
                pProperties->m_bAmplitude = true;
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[0] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[1] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[2] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[3] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[4] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[5] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nAmplitude[6] = atoi(szToken);
            }
            else if (szToken[0] == 'P')
            {
                if (szToken[1] == 'E')
                {
                    pProperties->m_bPitchEnvelope = true;
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchEnvelope[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchEnvelope[1] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchEnvelope[2] = atoi(szToken);
                }
                else if (szToken[1] == 'I')
                {
                    pProperties->m_bPitchChange = true;
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[1] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[2] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[3] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[4] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[5] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitchChange[6] = atoi(szToken);
                }
                else if (szToken[1] == 'L')
                {
                    szToken = strtok(NULL, " ");
                    if (pProperties->m_nLoopCount == 0)
                        pProperties->m_nLoopCount = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_bNewWaveOnLoop = atoi(szToken) != 0;
                    szToken = strtok(NULL, " ");
                    pProperties->m_nWaveOrder = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nPitch = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_anVariationLimits[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_anVariationLimits[1] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_anVariationLimits[2] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nDelay = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nLoadDelay = atoi(szToken);
                    if (bConversation && pProperties->m_nLoadDelay == 333)
                        pProperties->m_nLoadDelay = 320;
                    if (pProperties->m_nLoadDelay > 3000)
                        pProperties->m_nLoadDelay = 2800;
                }
            }
            else if (szToken[0] == 'V')
            {
                pProperties->m_bVolumeChange = true;
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[0] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[1] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[2] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[3] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[4] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[5] = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_nVolumeCurve[6] = atoi(szToken);
            }
            else if (szToken[0] == 'M')
            {
                if (szToken[1] == 'A')
                {
                    pProperties->m_bMarker = true;
                    szToken = strtok(NULL, "\"");
                    strncpy(pProperties->m_szMarker, szToken, BANK_NAME_LENGTH - 1);
                    pProperties->m_szMarker[BANK_NAME_LENGTH - 1] = '\0';
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMarker[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMarker[1] = atoi(szToken);
                }
                else if (szToken[1] == 'F')
                {
                    pProperties->m_bMultiFilter = true;
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[0] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[1] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[2] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[3] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[4] = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pProperties->m_nMultiFilter[5] = atoi(szToken);
                }
            }
            fgets(szLine, 255, pFile);
        }

        // The waves it is played with
        pProperties->m_nNumWaves = atoi(szLine);
        unsigned int nNumWaves = pProperties->m_nNumWaves;
        if (pProperties->m_nNumWaves > 0)
        {
            pProperties->m_pWaves = new CSoundWave[pProperties->m_nNumWaves];
            if (pProperties->m_pWaves == NULL)
            {
                ShutDown();
                return FALSE;
            }
            memset(pProperties->m_pWaves, 0, pProperties->m_nNumWaves * sizeof(CSoundWave));
            for (unsigned int j = 0; j < nNumWaves; j++)
            {
                char szBank[BANK_NAME_LENGTH];
                memset(szBank, 0, sizeof(szBank));
                fgets(szLine, 255, pFile);
                szToken = strtok(szLine, "\"");
                strncpy(szBank, szToken, BANK_NAME_LENGTH - 1);
                szBank[BANK_NAME_LENGTH - 1] = '\0';
                strtok(NULL, "\"");
                if (!bNewCues)
                {
                    for (k = 0; k < g_pExoSound->m_nNumWaveBanks; k++)
                    {
                        CWaveBank* pWaveBank = g_pExoSound->GetWaveBank(k);
                        if (!_stricmp(szBank, pWaveBank->m_sName.CStr()))
                        {
                            pProperties->m_pWaves[j].m_pWaveBankData = g_pExoSound->GetWaveBank(k)->GetData();
                            break;
                        }
                    }
                }
                else
                {
                    pProperties->m_pWaves[j].m_pWaveBankData = m_pData->m_pWaveBankData;
                }
                szToken = strtok(NULL, "\"");
                strncpy(pProperties->m_pWaves[j].m_szName, szToken, BANK_NAME_LENGTH - 1);
                pProperties->m_pWaves[j].m_szName[BANK_NAME_LENGTH - 1] = '\0';
                szToken = strtok(NULL, " ");
                pProperties->m_pWaves[j].m_nWave = atoi(szToken);
                szToken = strtok(NULL, " ");
                pProperties->m_pWaves[j].m_nWeight = atoi(szToken);
            }
        }
    }

    // The cues
    fgets(szLine, 255, pFile);
    nCount = atoi(szLine);
    if (bNewCues && nCount > 0)
    {
        m_pData->m_lCues.SetSize(nCount);
        for (i = 0; i < nCount; i++)
            m_pData->m_lCues[i] = NULL;
    }
    for (i = 0; i < nCount; i++)
    {
        char szCue[BANK_NAME_LENGTH];
        memset(szCue, 0, sizeof(szCue));
        CSoundCueBank* pCueBank;
        if (bNewCues)
        {
            pCueBank = new CSoundCueBank;
            if (pCueBank == NULL)
            {
                ShutDown();
                return FALSE;
            }
            pCueBank->m_nVariation = 0;
            pCueBank->m_nSoundBank = m_nIndex;
            pCueBank->m_nCue = i;
            pCueBank->m_fMaxDistance = 0.0f;
            pCueBank->m_bLooping = FALSE;
            pCueBank->m_nVariation = -1;
            pCueBank->m_nLastVariation = 0;
        }
        else
        {
            pCueBank = m_pData->m_lCues[i]->m_pCueData;
        }

        fgets(szLine, 255, pFile);
        szToken = strtok(&szLine[1], "\"");
        strncpy(szCue, szToken, BANK_NAME_LENGTH - 1);
        szCue[BANK_NAME_LENGTH - 1] = '\0';
        pCueBank->m_sName = szCue;
        szToken = strtok(NULL, " ");
        pCueBank->m_nVariationOrder = atoi(szToken);
        szToken = strtok(NULL, " ");
        pCueBank->m_bTransitions = atoi(szToken) != 0;
        strtok(NULL, " ");
        szToken = strtok(NULL, " ");
        pCueBank->m_bInteractive = atoi(szToken) != 0;
        if (bNewCues)
            AddCue(pCueBank);

        fgets(szLine, 255, pFile);
        unsigned int nNumVariations = atoi(szLine);
        pCueBank->m_nNumVariations = nNumVariations;
        if (pCueBank->m_nNumVariations > 0)
        {
            pCueBank->m_pVariations = new CSoundVariation[pCueBank->m_nNumVariations];
            if (pCueBank->m_pVariations == NULL)
            {
                ShutDown();
                return FALSE;
            }
            memset(pCueBank->m_pVariations, 0, pCueBank->m_nNumVariations * sizeof(CSoundVariation));
            for (unsigned int j = 0; j < nNumVariations; j++)
            {
                fgets(szLine, 255, pFile);
                szToken = strtok(&szLine[1], "\"");
                strncpy(pCueBank->m_pVariations[j].m_szName, szToken, BANK_NAME_LENGTH - 1);
                pCueBank->m_pVariations[j].m_szName[BANK_NAME_LENGTH - 1] = '\0';
                szToken = strtok(NULL, " ");
                pCueBank->m_pVariations[j].m_nProperties = atoi(szToken);
                pCueBank->m_pVariations[j].m_pProperties = m_pData->m_lProperties[pCueBank->m_pVariations[j].m_nProperties];
                szToken = strtok(NULL, " ");
                pCueBank->m_pVariations[j].m_nMaxValue = atoi(szToken);
                szToken = strtok(NULL, " ");
                pCueBank->m_pVariations[j].m_nMinValue = atoi(szToken);
            }
        }

        if (pCueBank->m_bTransitions)
        {
            fgets(szLine, 255, pFile);
            unsigned int nNumTransitions = atoi(szLine);
            pCueBank->m_nNumTransitions = nNumTransitions;
            if (pCueBank->m_nNumTransitions > 0)
            {
                pCueBank->m_pTransitions = new CSoundTransition[pCueBank->m_nNumTransitions];
                if (pCueBank->m_pTransitions == NULL)
                {
                    ShutDown();
                    return FALSE;
                }
                memset(pCueBank->m_pTransitions, 0, pCueBank->m_nNumTransitions * sizeof(CSoundTransition));
                for (unsigned int j = 0; j < nNumTransitions; j++)
                {
                    CSoundTransition* pTransition = &pCueBank->m_pTransitions[j];
                    char szFrom[BANK_NAME_LENGTH];
                    char szTo[BANK_NAME_LENGTH];
                    char szVariation[BANK_NAME_LENGTH];
                    memset(szFrom, 0, sizeof(szFrom));
                    memset(szTo, 0, sizeof(szTo));
                    memset(szVariation, 0, sizeof(szVariation));
                    fgets(szLine, 255, pFile);
                    szToken = strtok(&szLine[1], "\"");
                    strncpy(szFrom, szToken, BANK_NAME_LENGTH - 1);
                    szFrom[BANK_NAME_LENGTH - 1] = '\0';
                    strtok(NULL, "\"");
                    szToken = strtok(NULL, "\"");
                    strncpy(szTo, szToken, BANK_NAME_LENGTH - 1);
                    szTo[BANK_NAME_LENGTH - 1] = '\0';
                    strtok(NULL, "\"");
                    szToken = strtok(NULL, "\"");
                    strncpy(szVariation, szToken, BANK_NAME_LENGTH - 1);
                    szVariation[BANK_NAME_LENGTH - 1] = '\0';

                    pTransition->m_nFromVariation = -1;
                    pTransition->m_nToVariation = -1;
                    pTransition->m_nVariation = -1;
                    for (k = 0; k < (unsigned int)pCueBank->m_nNumVariations; k++)
                    {
                        if (!strcmp(pCueBank->m_pVariations[k].m_szName, szFrom))
                            pTransition->m_nFromVariation = k;
                        else if (!strcmp(pCueBank->m_pVariations[k].m_szName, szTo))
                            pTransition->m_nToVariation = k;
                        else if (!strcmp(pCueBank->m_pVariations[k].m_szName, szVariation))
                            pTransition->m_nVariation = k;
                    }

                    char* szType = strtok(NULL, " ");
                    if (!strcmp(szType, "0"))
                        pTransition->m_nType = SOUND_TRANSITION_NONE;
                    else if (!strcmp(szType, "Crossfade"))
                        pTransition->m_nType = SOUND_TRANSITION_CROSSFADE;
                    else if (!strcmp(szType, "Sound"))
                        pTransition->m_nType = SOUND_TRANSITION_SOUND;
                    strtok(NULL, " ");
                    strtok(NULL, " ");
                    szToken = strtok(NULL, " ");
                    pTransition->m_nFadeInTime = atoi(szToken);
                    szToken = strtok(NULL, " ");
                    pTransition->m_nFadeOutTime = atoi(szToken);
                }
            }
        }
    }

    // The waves of a bank that is not streamed are loaded now
    if (!m_pData->m_pWaveBankData->m_bStreamed)
    {
        unsigned int nNumLoaded = m_pData->m_lProperties.num;
        for (i = 0; i < nNumLoaded; i++)
        {
            _PCSoundSound* pProperties = m_pData->m_lProperties[i];
            SOUNDAPI_TYPE nType = pProperties->m_b3D ? SOUND_LOAD_3D : SOUND_LOAD_2D;
            for (int j = 0; j < pProperties->m_nNumWaves; j++)
            {
                CWaveBankData* pWaveBankData = pProperties->m_pWaves[j].m_pWaveBankData;
                unsigned int nWave = pProperties->m_pWaves[j].m_nWave;
                if (pWaveBankData->m_bStreamed == true)
                    continue;
                if (pWaveBankData->m_nNumWaves > nWave && pWaveBankData->m_pWaves[nWave].m_nSound == SOUND_INVALID)
                {
                    pWaveBankData->m_pWaves[nWave].m_nSound = SOUNDAPI_Load(pWaveBankData->m_pWaves[nWave].m_szFileName, nType, SOUND_INSTANCES_SINGLE, true);
                    if (pWaveBankData->m_pWaves[nWave].m_nSound != 0)
                        pWaveBankData->m_bPrepared = true;
                    else
                        SoundLog("SND: CSB::Activate() Load Error %s\n", pWaveBankData->m_pWaves[nWave].m_szFileName);
                }
            }
            SOUNDAPI_LoadSoundFlags(0);
        }
    }
    fclose(pFile);
    m_bLoaded = TRUE;
    if (g_pExoSound->m_bAudioStarted)
    {
        m_pData->m_bNotificationRegistered = true;
        if (m_bVoiceOver)
            m_pData->m_bVoiceOverNotificationRegistered = true;
    }
    return TRUE;
}

// PC 0x006797B0
void CSoundBank::StopCue(_PCSoundCue* pCue)
{
    if (!g_pExoSound->IsAudioStarted() || pCue == NULL || pCue->m_nNotification == -1)
    {
        return;
    }
    SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
    // The voice over files are named vo...: they fade out
    if (pCue->m_pWave != NULL && pCue->m_pWave->m_szFileName[6] == 'v' && pCue->m_pWave->m_szFileName[7] == 'o')
    {
        float fVolume = -0.0001f * pCue->m_nVolume;
        int nVolume = SOUND_VOLUME_MUTE - (int)((1.0f - fVolume) * -8000.0f);
        SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        _PCWaveSlowStop* pFade = new _PCWaveSlowStop;
        pFade->m_nNotification = pCue->m_nNotification;
        pFade->m_nSteps = SOUND_FADE_STEPS;
        pFade->m_nVolume = nVolume;
        g_pExoSound->m_lSoundFades.Add(pFade);
        if (pCue->m_bStreamed && pCue->m_pWave != NULL && pCue->m_pWave->m_nSound != -1)
        {
            pCue->m_pWave->m_nSound = -1;
            pCue->m_pWave = NULL;
        }
    }
    else
    {
        SOUNDAPI_Stop(pCue->m_nNotification);
        if (pCue->m_bStreamed)
        {
            if (pCue->m_bDuplicated == true)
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
    if (pCue->m_bOneShot && !pCue->m_bDelayed && !bDontFreePCSoundCue && m_pData != NULL && m_pData->m_lOneShotCues.Contains(pCue))
    {
        m_pData->m_lOneShotCues.Remove(pCue);
        if (!g_pExoSound->m_lStreamedCues.Contains(pCue))
        {
            delete pCue;
        }
    }
}

// Dead code: not in the PC executable
BOOL CSoundBank::RegisterNotification()
{
    if (!g_pExoSound->IsAudioStarted())
    {
        return FALSE;
    }
    m_pData->m_bNotificationRegistered = true;
    if (m_bVoiceOver)
    {
        m_pData->m_bVoiceOverNotificationRegistered = true;
    }
    return TRUE;
}

// PC 0x006793C0
BOOL CSoundBank::RegisterCutsceneNotification(unsigned long nCue)
{
    return g_pExoSound->IsAudioStarted() != FALSE;
}

void CSoundBank::UnRegisterCutsceneNotification(unsigned long nCue)
{
}

// PC 0x00679990
BOOL CSoundBank::PlayCue(CSoundSource* pSource, unsigned long nCue, _PCSoundCue** ppCue, BOOL bMusic, BOOL bSlowMode, unsigned long& nResult)
{
    nResult = 0;
    if (!g_pExoSound->IsAudioStarted())
        return FALSE;
    if (m_pData == NULL)
        return FALSE;

    bool bDelayed = false;
    if (*ppCue != NULL && (*ppCue)->m_bDelayed)
        bDelayed = true;
    else if (!bPlayingWaitSounds)
        *ppCue = NULL;

    // The pitch follows the slow mode only when it is asked for
    if (bSlowMode)
    {
        if ((int)nCue >= m_pData->m_lCues.GetSize())
        {
            RenderSystem::Log("PlayCue(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n", nCue, m_sName.CStr(), m_pData->m_lCues.GetSize());
            return FALSE;
        }
        if (!bDelayed && !bPlayingWaitSounds)
        {
            *ppCue = new _PCSoundCue;
            **ppCue = *m_pData->m_lCues[nCue];
            (*ppCue)->m_bOneShot = true;
            if (!bMusic)
                m_pData->m_lOneShotCues.Add(*ppCue);
        }

        bool bLoop = false;
        if ((*ppCue)->m_pCueData->m_nNumVariations <= 0)
            goto CueFailed;
        int nVariation = 0;
        if (bMusic)
        {
            nVariation = g_pExoSound->m_nMusicVariation;
            (*ppCue)->m_pCueData->m_nLastVariation = nVariation;
        }
        else if ((*ppCue)->m_pCueData->m_nVariation == -1)
        {
            if ((*ppCue)->m_pCueData->m_nNumVariations > 1)
            {
                int nNext;
                if ((*ppCue)->m_pCueData->m_nVariationOrder <= SOUND_ORDER_SEQUENCE)
                {
                    nNext = ((*ppCue)->m_pCueData->m_nLastVariation + 1) % (*ppCue)->m_pCueData->m_nNumVariations;
                }
                else
                {
                    nNext = rand() % (*ppCue)->m_pCueData->m_nNumVariations;
                    while (nNext == (*ppCue)->m_pCueData->m_nLastVariation)
                        nNext = rand() % (*ppCue)->m_pCueData->m_nNumVariations;
                }
                nVariation = nNext;
                (*ppCue)->m_pCueData->m_nLastVariation = nNext;
            }
            else
            {
                (*ppCue)->m_pCueData->m_nLastVariation = 0;
            }
        }
        else if ((*ppCue)->m_pCueData->m_nVariation < (*ppCue)->m_pCueData->m_nNumVariations)
        {
            nVariation = (*ppCue)->m_pCueData->m_nVariation;
            (*ppCue)->m_pCueData->m_nLastVariation = nVariation;
        }
        else
        {
            nVariation = 0;
            (*ppCue)->m_pCueData->m_nLastVariation = 0;
        }
        CSoundVariation* pVariation = &(*ppCue)->m_pCueData->m_pVariations[nVariation];
        _PCSoundSound* pProperties = pVariation->m_pProperties;
        (*ppCue)->m_pCueData->m_bLooping = FALSE;
        if (pProperties->m_nNumWaves <= 0)
            goto CueFailed;
        int nWave = 0;
        if (pProperties->m_nNumWaves > 1)
        {
            int nNext;
            if (pProperties->m_nWaveOrder <= SOUND_ORDER_SEQUENCE)
            {
                nNext = (pProperties->m_nLastWave + 1) % pProperties->m_nNumWaves;
            }
            else
            {
                nNext = rand() % pProperties->m_nNumWaves;
                while (nNext == pProperties->m_nLastWave)
                    nNext = rand() % pProperties->m_nNumWaves;
            }
            nWave = nNext;
            pProperties->m_nLastWave = nNext;
        }
        else
        {
            pProperties->m_nLastWave = 0;
        }
        CSoundWave* pBankWave = &pProperties->m_pWaves[nWave];
        CWaveData* pWave = &pBankWave->m_pWaveBankData->m_pWaves[pBankWave->m_nWave];
        if (pWave == NULL)
            goto CueFailed;
        if (!(*ppCue)->m_pCueData->m_bLooping && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
            (*ppCue)->m_pCueData->m_bLooping = TRUE;
        if ((*ppCue)->m_pCueData->m_bLooping)
            bLoop = pProperties->m_nDelay == 0;
        if (pBankWave->m_pWaveBankData->m_bStreamed)
        {
            if (!g_pExoSound->m_bRestartCues)
            {
                if ((*ppCue)->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D && !bMusic)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    (*ppCue)->m_nNotification = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                else
                    (*ppCue)->m_nNotification = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if ((*ppCue)->m_nNotification == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load (STREAMING) fialed %s\n", pWave->m_szFileName);
                    if (m_pData->m_lOneShotCues.Contains(*ppCue))
                    {
                        m_pData->m_lOneShotCues.Remove(*ppCue);
                        delete *ppCue;
                    }
                    *ppCue = NULL;
                    return FALSE;
                }
                (*ppCue)->m_bStreamed = true;
            }
        }
        else
        {
            if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
            {
                if ((*ppCue)->m_nNotification != SOUND_INVALID)
                    SOUNDAPI_Stop((*ppCue)->m_nNotification);
            }
            else
            {
                if ((*ppCue)->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D && !bMusic)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                else
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if (pWave->m_nSound == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szFileName);
                    if (m_pData->m_lOneShotCues.Contains(*ppCue))
                    {
                        m_pData->m_lOneShotCues.Remove(*ppCue);
                        delete *ppCue;
                    }
                    *ppCue = NULL;
                    return FALSE;
                }
            }
            (*ppCue)->m_nNotification = pWave->m_nSound;
            (*ppCue)->m_bStreamed = false;
        }
        CWaveBankData* pWaveBankData = m_pData->m_pWaveBankData;
        pWaveBankData->m_bPrepared = true;
        g_pExoSound->DoXACTWork();
        (*ppCue)->m_pVariation = pVariation;
        if (g_pExoSound->m_bRestartCues)
        {
            // It waits until the audio starts again
            _PCSoundWait* pWait = new _PCSoundWait;
            pWait->m_pCue = *ppCue;
            pWait->m_pSoundBank = this;
            pWait->m_pSource = pSource;
            SoundLog("SND: Wait Sound(%s)\n", (*ppCue)->m_pCueData->m_sName.CStr());
            g_pExoSound->m_lInterruptedCues.Add(pWait);
            return TRUE;
        }
        if (EnvironmentalFXEnabled && !bMusic && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
            SOUNDAPI_SetReverb((*ppCue)->m_nNotification, (_DSFXI3DL2Reverb*)g_pExoSound->m_pEnvironment);
        int nVolume = pProperties->m_nVolume + pProperties->m_nVolumeChange;
        if (pProperties->m_nCategory >= 0)
            nVolume += m_pData->m_pCategories[pProperties->m_nCategory].m_nVolume;
        if (nVolume > 0)
            nVolume = 0;
        if (pProperties->m_b3D && pProperties->m_fRolloff > 4.0f && !bLoop && pSource != NULL)
        {
            Vector vPosition = pSource->m_vPosition;
            Vector vListener = g_pExoSound->GetListenerPosition();
            float fDistance = magnitude(Vector(vListener.m_fX - vPosition.m_fX, vListener.m_fY - vPosition.m_fY, vListener.m_fZ - vPosition.m_fZ));
            float fRange = pProperties->m_fMaxDistance - pProperties->m_fMinDistance;
            if (fRange > 0.1f && fDistance > pProperties->m_fMinDistance && fDistance < pProperties->m_fMaxDistance)
            {
                float fPart = (fDistance - pProperties->m_fMinDistance) / fRange;
                nVolume -= (int)(fPart * (pProperties->m_fRolloff * SOUND_ROLLOFF_VOLUME));
            }
        }
        (*ppCue)->m_nVolume = nVolume;
        if (pProperties->m_b3D && pSource != NULL && g_bInConversation && (*ppCue)->m_bDelayed)
            nVolume += pSource->m_nObstructionVolume;
        if (pProperties->m_bBoostVolume && nVolume > -9000)
            nVolume += SOUND_VOLUME_BOOST;
        if (NoSoundFlag)
            nVolume = SOUND_VOLUME_MUTE;
        (*ppCue)->m_nNotification = SOUNDAPI_Play((*ppCue)->m_nNotification, bLoop, true);
        (*ppCue)->m_pWave = pWave;
        SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        if (pProperties->m_nPitch != 0)
        {
            float fSlowMode = g_pExoSound->m_fSlowModePitch;
            unsigned int nFrequency = SOUNDAPI_GetParam((*ppCue)->m_nNotification, SOUND_PARAM_BASE_FREQUENCY);
            SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_FREQUENCY, (long)((fSlowMode * (pProperties->m_nPitch / 16384.0f) + 1.0f) * nFrequency));
        }
        if (pProperties->m_b3D)
        {
            if (pSource != NULL)
            {
                Vector vPosition = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance((*ppCue)->m_nNotification, pProperties->m_fMinDistance, pProperties->m_fMaxDistance);
                SOUNDAPI_Set3DParam((*ppCue)->m_nNotification, SOUND_PARAM_3D_POSITION, vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 0);
            }
            else
            {
                SoundLog("SND: Bad Sound Source(%s)\n", (*ppCue)->m_pCueData->m_sName.CStr());
                SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_VOLUME, nVolume - 1000);
            }
        }
        if (pProperties->m_nDelay != 0 && !(*ppCue)->m_bDelayed)
        {
            // It is played again after a time
            _PCSoundDelay* pDelay = new _PCSoundDelay;
            pDelay->m_nMaxDelay = pProperties->m_nDelay;
            pDelay->m_nStart = GetTickCount();
            pDelay->m_pCue = *ppCue;
            pDelay->m_pSoundBank = this;
            pDelay->m_pSource = pSource;
            pDelay->m_nLength = SOUNDAPI_GetParam((*ppCue)->m_nNotification, SOUND_PARAM_LENGTH);
            unsigned int nHalf = (unsigned int)(pDelay->m_nMaxDelay * 0.5f);
            unsigned int nRest = pDelay->m_nMaxDelay - nHalf;
            pDelay->m_nDelay = nHalf + (int)((rand() / (float)RAND_MAX) * nRest) + pDelay->m_nLength;
            (*ppCue)->m_bDelayed = true;
            SoundLog("SND: Delay Sound(%s) - (%i,%i,%i)\n", (*ppCue)->m_pCueData->m_sName.CStr(), pDelay->m_nStart, pDelay->m_nMaxDelay, pDelay->m_nLength);
            g_pExoSound->m_lDelayedCues.Add(pDelay);
            if (bPlayingWaitSounds)
                SOUNDAPI_SetNotification((*ppCue)->m_nNotification, SOUND_NOTIFY_STOPPED, *ppCue, this);
        }
        if ((*ppCue)->m_nNotification == SOUND_INVALID)
        {
            g_pExoSound->DoXACTWork();
            RenderSystem::Log("%s(%i): SOUNDAPI_Play() call failed!\n", __FILE__, __LINE__);
            if (m_pData->m_lOneShotCues.Contains(*ppCue))
            {
                m_pData->m_lOneShotCues.Remove(*ppCue);
                delete *ppCue;
            }
            *ppCue = NULL;
            return FALSE;
        }
    }
    else
    {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        if ((int)nCue >= m_pData->m_lCues.GetSize())
        {
            RenderSystem::Log("PlayCue2(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n", nCue, m_sName.CStr(), m_pData->m_lCues.GetSize());
            return FALSE;
        }
        if (!bDelayed && !bPlayingWaitSounds)
        {
            *ppCue = new _PCSoundCue;
            **ppCue = *m_pData->m_lCues[nCue];
            (*ppCue)->m_bOneShot = true;
            if (!bMusic)
                m_pData->m_lOneShotCues.Add(*ppCue);
        }

        bool bLoop = false;
        if ((*ppCue)->m_pCueData->m_nNumVariations <= 0)
            goto SecondCueFailed;
        int nVariation = 0;
        if (bMusic)
        {
            nVariation = g_pExoSound->m_nMusicVariation;
            (*ppCue)->m_pCueData->m_nLastVariation = nVariation;
        }
        else if ((*ppCue)->m_pCueData->m_nVariation == -1)
        {
            if ((*ppCue)->m_pCueData->m_nNumVariations > 1)
            {
                int nNext;
                if ((*ppCue)->m_pCueData->m_nVariationOrder <= SOUND_ORDER_SEQUENCE)
                {
                    nNext = ((*ppCue)->m_pCueData->m_nLastVariation + 1) % (*ppCue)->m_pCueData->m_nNumVariations;
                }
                else
                {
                    nNext = rand() % (*ppCue)->m_pCueData->m_nNumVariations;
                    while (nNext == (*ppCue)->m_pCueData->m_nLastVariation)
                        nNext = rand() % (*ppCue)->m_pCueData->m_nNumVariations;
                }
                nVariation = nNext;
                (*ppCue)->m_pCueData->m_nLastVariation = nNext;
            }
            else
            {
                (*ppCue)->m_pCueData->m_nLastVariation = 0;
            }
        }
        else if ((*ppCue)->m_pCueData->m_nVariation < (*ppCue)->m_pCueData->m_nNumVariations)
        {
            nVariation = (*ppCue)->m_pCueData->m_nVariation;
            (*ppCue)->m_pCueData->m_nLastVariation = nVariation;
        }
        else
        {
            nVariation = 0;
            (*ppCue)->m_pCueData->m_nLastVariation = 0;
        }
        CSoundVariation* pVariation = &(*ppCue)->m_pCueData->m_pVariations[nVariation];
        _PCSoundSound* pProperties = pVariation->m_pProperties;
        (*ppCue)->m_pCueData->m_bLooping = FALSE;
        if (pProperties->m_nNumWaves <= 0)
            goto SecondCueFailed;
        int nWave = 0;
        if (pProperties->m_nNumWaves > 1)
        {
            int nNext;
            if (pProperties->m_nWaveOrder <= SOUND_ORDER_SEQUENCE)
            {
                nNext = (pProperties->m_nLastWave + 1) % pProperties->m_nNumWaves;
            }
            else
            {
                nNext = rand() % pProperties->m_nNumWaves;
                while (nNext == pProperties->m_nLastWave)
                    nNext = rand() % pProperties->m_nNumWaves;
            }
            nWave = nNext;
            pProperties->m_nLastWave = nNext;
        }
        else
        {
            pProperties->m_nLastWave = 0;
        }
        CSoundWave* pBankWave = &pProperties->m_pWaves[nWave];
        CWaveData* pWave = &pBankWave->m_pWaveBankData->m_pWaves[pBankWave->m_nWave];
        if (pWave == NULL)
            goto SecondCueFailed;
        if (!(*ppCue)->m_pCueData->m_bLooping && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
            (*ppCue)->m_pCueData->m_bLooping = TRUE;
        if ((*ppCue)->m_pCueData->m_bLooping)
            bLoop = pProperties->m_nDelay == 0;
        if (pBankWave->m_pWaveBankData->m_bStreamed)
        {
            if (!g_pExoSound->m_bRestartCues)
            {
                if ((*ppCue)->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D && !bMusic)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    (*ppCue)->m_nNotification = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                else
                    (*ppCue)->m_nNotification = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if ((*ppCue)->m_nNotification == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load (STREAMING) fialed %s\n", pWave->m_szFileName);
                    if (m_pData->m_lOneShotCues.Contains(*ppCue))
                    {
                        m_pData->m_lOneShotCues.Remove(*ppCue);
                        delete *ppCue;
                    }
                    *ppCue = NULL;
                    return FALSE;
                }
                (*ppCue)->m_bStreamed = true;
            }
        }
        else
        {
            if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
            {
                if (m_pData->m_pWaveBankData->m_bStreamed && (*ppCue)->m_nNotification != SOUND_INVALID)
                    SOUNDAPI_Stop((*ppCue)->m_nNotification);
            }
            else
            {
                if ((*ppCue)->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D && !bMusic)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                else
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D_STREAMED, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if (pWave->m_nSound == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szFileName);
                    if (m_pData->m_lOneShotCues.Contains(*ppCue))
                    {
                        m_pData->m_lOneShotCues.Remove(*ppCue);
                        delete *ppCue;
                    }
                    *ppCue = NULL;
                    return FALSE;
                }
            }
            (*ppCue)->m_nNotification = pWave->m_nSound;
            (*ppCue)->m_bStreamed = false;
        }
        m_pData->m_pWaveBankData->m_bPrepared = true;
        (*ppCue)->m_pVariation = pVariation;
        if (g_pExoSound->m_bRestartCues)
        {
            // It waits until the audio starts again
            _PCSoundWait* pWait = new _PCSoundWait;
            pWait->m_pCue = *ppCue;
            pWait->m_pSoundBank = this;
            pWait->m_pSource = pSource;
            SoundLog("SND: Wait Sound(%s)\n", (*ppCue)->m_pCueData->m_sName.CStr());
            g_pExoSound->m_lInterruptedCues.Add(pWait);
            return TRUE;
        }
        if (EnvironmentalFXEnabled && !bMusic && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
            SOUNDAPI_SetReverb((*ppCue)->m_nNotification, (_DSFXI3DL2Reverb*)g_pExoSound->m_pEnvironment);
        int nVolume = pProperties->m_nVolume + pProperties->m_nVolumeChange;
        if (pProperties->m_nCategory >= 0)
            nVolume += m_pData->m_pCategories[pProperties->m_nCategory].m_nVolume;
        if (nVolume > 0)
            nVolume = 0;
        if (pProperties->m_b3D && pProperties->m_fRolloff > 4.0f && !bLoop && pSource != NULL)
        {
            Vector vPosition = pSource->m_vPosition;
            Vector vListener = g_pExoSound->GetListenerPosition();
            float fDistance = magnitude(Vector(vListener.m_fX - vPosition.m_fX, vListener.m_fY - vPosition.m_fY, vListener.m_fZ - vPosition.m_fZ));
            float fRange = pProperties->m_fMaxDistance - pProperties->m_fMinDistance;
            if (fRange > 0.1f && fDistance > pProperties->m_fMinDistance && fDistance < pProperties->m_fMaxDistance)
            {
                float fPart = (fDistance - pProperties->m_fMinDistance) / fRange;
                nVolume -= (int)(fPart * (pProperties->m_fRolloff * SOUND_ROLLOFF_VOLUME));
            }
        }
        (*ppCue)->m_nVolume = nVolume;
        if (pProperties->m_b3D && pSource != NULL && g_bInConversation && (*ppCue)->m_bDelayed)
            nVolume += pSource->m_nObstructionVolume;
        if (pProperties->m_bBoostVolume && nVolume > -9000)
            nVolume += SOUND_VOLUME_BOOST;
        if (NoSoundFlag)
            nVolume = SOUND_VOLUME_MUTE;
        SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_FREQUENCY, SOUNDAPI_GetParam((*ppCue)->m_nNotification, SOUND_PARAM_BASE_FREQUENCY));
        (*ppCue)->m_nNotification = SOUNDAPI_Play((*ppCue)->m_nNotification, bLoop, true);
        (*ppCue)->m_pWave = pWave;
        SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        if (pProperties->m_b3D)
        {
            if (pSource != NULL)
            {
                Vector vPosition = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance((*ppCue)->m_nNotification, pProperties->m_fMinDistance, pProperties->m_fMaxDistance);
                SOUNDAPI_Set3DParam((*ppCue)->m_nNotification, SOUND_PARAM_3D_POSITION, vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 0);
            }
            else
            {
                SoundLog("SND: Bad Sound Source(%s)\n", (*ppCue)->m_pCueData->m_sName.CStr());
                SOUNDAPI_SetParam((*ppCue)->m_nNotification, SOUND_PARAM_VOLUME, nVolume - 1000);
            }
        }
        if (pProperties->m_nDelay != 0 && !(*ppCue)->m_bDelayed)
        {
            // It is played again after a time
            _PCSoundDelay* pDelay = new _PCSoundDelay;
            pDelay->m_nMaxDelay = pProperties->m_nDelay;
            pDelay->m_nStart = GetTickCount();
            pDelay->m_pCue = *ppCue;
            pDelay->m_pSoundBank = this;
            pDelay->m_pSource = pSource;
            pDelay->m_nLength = SOUNDAPI_GetParam((*ppCue)->m_nNotification, SOUND_PARAM_LENGTH);
            unsigned int nHalf = (unsigned int)(pDelay->m_nMaxDelay * 0.5f);
            unsigned int nRest = pDelay->m_nMaxDelay - nHalf;
            pDelay->m_nDelay = nHalf + (int)((rand() / (float)RAND_MAX) * nRest) + pDelay->m_nLength;
            (*ppCue)->m_bDelayed = true;
            SoundLog("SND: Delay Sound(%s) - (%i,%i,%i)\n", (*ppCue)->m_pCueData->m_sName.CStr(), pDelay->m_nStart, pDelay->m_nMaxDelay, pDelay->m_nLength);
            g_pExoSound->m_lDelayedCues.Add(pDelay);
            if (bPlayingWaitSounds)
                SOUNDAPI_SetNotification((*ppCue)->m_nNotification, SOUND_NOTIFY_STOPPED, *ppCue, this);
        }
        if ((*ppCue)->m_nNotification == SOUND_INVALID)
        {
            RenderSystem::Log("%s(%i): SOUNDAPI_Play() failed!\n", __FILE__, __LINE__);
            if (m_pData->m_lOneShotCues.Contains(*ppCue))
            {
                m_pData->m_lOneShotCues.Remove(*ppCue);
                delete *ppCue;
            }
            *ppCue = NULL;
            return FALSE;
        }
    }
    nResult = bMusic ? -1 : 1;
    return TRUE;

CueFailed:
    if (m_pData->m_lOneShotCues.Contains(*ppCue))
    {
        m_pData->m_lOneShotCues.Remove(*ppCue);
        delete *ppCue;
    }
    *ppCue = NULL;
    return FALSE;

SecondCueFailed:
    if (m_pData->m_lOneShotCues.Contains(*ppCue))
    {
        m_pData->m_lOneShotCues.Remove(*ppCue);
        delete *ppCue;
    }
    *ppCue = NULL;
    return FALSE;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// NOTE: DEBT: which cleanup each failure uses is read from the code; the two labels, their
// names (as in PlayCue) and their place at the end are inferred.
// PC 0x0067AB50
BOOL CSoundBank::PlayOneShotCue(CSoundSource* pSource, unsigned long nCue, unsigned long nVariation, BOOL bSlowMode, unsigned long& nResult)
{
    if (m_pData == NULL)
        return FALSE;
    if (!g_pExoSound->IsAudioStarted())
        return FALSE;
    if (!SelectSoundVariation(nCue, nVariation))
        return FALSE;

    _PCSoundCue* pCue;
    if (bSlowMode)
    {
        if ((int)nCue >= m_pData->m_lCues.GetSize())
        {
            RenderSystem::Log("PlayOneShotCue(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n", nCue, m_sName.CStr(), m_pData->m_lCues.GetSize());
            return FALSE;
        }
        if (m_pData->m_pWaveBankData->m_bStreamed)
        {
            pCue = new _PCSoundCue;
            *pCue = *m_pData->m_lCues[nCue];
            pCue->m_bOneShot = true;
            m_pData->m_lOneShotCues.Add(pCue);
        }
        else
        {
            pCue = m_pData->m_lCues[nCue];
        }

        bool bLoop = false;
        if (pCue->m_pCueData->m_nNumVariations <= 0)
            goto CueFailed;
        int nPlayed = 0;
        if (pCue->m_pCueData->m_nVariation == -1)
        {
            if (pCue->m_pCueData->m_nNumVariations > 1)
            {
                int nNext;
                if (pCue->m_pCueData->m_nVariationOrder <= SOUND_ORDER_SEQUENCE)
                {
                    nNext = (pCue->m_pCueData->m_nLastVariation + 1) % pCue->m_pCueData->m_nNumVariations;
                }
                else
                {
                    nNext = rand() % pCue->m_pCueData->m_nNumVariations;
                    while (nNext == pCue->m_pCueData->m_nLastVariation)
                        nNext = rand() % pCue->m_pCueData->m_nNumVariations;
                }
                nPlayed = nNext;
                pCue->m_pCueData->m_nLastVariation = nNext;
            }
            else
            {
                pCue->m_pCueData->m_nLastVariation = 0;
            }
        }
        else if (pCue->m_pCueData->m_nVariation < pCue->m_pCueData->m_nNumVariations)
        {
            nPlayed = pCue->m_pCueData->m_nVariation;
            pCue->m_pCueData->m_nLastVariation = pCue->m_pCueData->m_nVariation;
        }
        else
        {
            nPlayed = 0;
            pCue->m_pCueData->m_nLastVariation = 0;
        }
        CSoundVariation* pVariation = &pCue->m_pCueData->m_pVariations[nPlayed];
        _PCSoundSound* pProperties = pVariation->m_pProperties;
        pCue->m_pCueData->m_bLooping = FALSE;
        if (pProperties->m_nNumWaves <= 0)
            goto CueFailed;
        int nWave = 0;
        if (pProperties->m_nNumWaves > 1)
        {
            int nNext;
            if (pProperties->m_nWaveOrder <= SOUND_ORDER_SEQUENCE)
            {
                nNext = (pProperties->m_nLastWave + 1) % pProperties->m_nNumWaves;
            }
            else
            {
                nNext = rand() % pProperties->m_nNumWaves;
                while (nNext == pProperties->m_nLastWave)
                    nNext = rand() % pProperties->m_nNumWaves;
            }
            nWave = nNext;
            pProperties->m_nLastWave = nNext;
        }
        else
        {
            pProperties->m_nLastWave = 0;
        }
        CSoundWave* pBankWave = &pProperties->m_pWaves[nWave];
        CWaveData* pWave = &pBankWave->m_pWaveBankData->m_pWaves[pBankWave->m_nWave];
        if (pWave == NULL)
            goto CueFailed;
        if (!pCue->m_pCueData->m_bLooping && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
            pCue->m_pCueData->m_bLooping = TRUE;
        if (pCue->m_pCueData->m_bLooping)
            bLoop = pProperties->m_nDelay == 0;
        if (pBankWave->m_pWaveBankData->m_bStreamed)
        {
            if (!g_pExoSound->m_bRestartCues)
            {
                if (pCue->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
                {
                    if (pProperties->m_b3D)
                        pCue->m_nNotification = SOUNDAPI_DuplicateLoad(pWave->m_nSound, SOUND_LOAD_3D, SOUND_INSTANCES_SINGLE, 1);
                    else
                        pCue->m_nNotification = SOUNDAPI_DuplicateLoad(pWave->m_nSound, SOUND_LOAD_2D, SOUND_INSTANCES_SINGLE, 1);
                    pCue->m_bDuplicated = true;
                    pWave->m_nInstances++;
                }
                else
                {
                    if (pProperties->m_nDelay == 0)
                        SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                    else
                        SOUNDAPI_LoadSoundDelay(0);
                    SOUNDAPI_LoadSoundFlags(8);
                    if (pProperties->m_b3D)
                        pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D, SOUND_INSTANCES_DUPLICATES, 4);
                    else
                        pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D, SOUND_INSTANCES_DUPLICATES, 4);
                    if (g_pExoSound->m_lStreamedCues.IndexOf(pCue) < 0)
                    {
                        g_pExoSound->m_lStreamedCues.Add(pCue);
                        g_pExoSound->m_lStreamedCueBanks.Add(this);
                    }
                    pCue->m_nNotification = pWave->m_nSound;
                    pWave->m_bLoaded = 1;
                    pWave->m_nInstances = 1;
                }
                SOUNDAPI_LoadSoundFlags(0);
                if (pCue->m_nNotification == SOUND_INVALID)
                {
                    int nIndex = g_pExoSound->m_lStreamedCues.IndexOf(pCue);
                    if (nIndex != -1)
                    {
                        g_pExoSound->m_lStreamedCues.DelIndex(nIndex);
                        g_pExoSound->m_lStreamedCueBanks.DelIndex(nIndex);
                    }
                    if (m_pData->m_lOneShotCues.Contains(pCue))
                    {
                        m_pData->m_lOneShotCues.Remove(pCue);
                        delete pCue;
                    }
                    return FALSE;
                }
                pCue->m_bStreamed = true;
            }
        }
        else
        {
            if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
            {
                if (pCue->m_nNotification != SOUND_INVALID)
                    SOUNDAPI_Stop(pCue->m_nNotification);
            }
            else
            {
                if (pCue->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D, SOUND_INSTANCES_SINGLE, 1);
                else
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if (pWave->m_nSound == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szFileName);
                    goto SecondCueFailed;
                }
            }
            pCue->m_nNotification = pWave->m_nSound;
            pCue->m_bStreamed = false;
        }
        pWave->m_nLastUsed = GetTickCount();
        m_pData->m_pWaveBankData->m_bPrepared = true;
        if (pCue->m_nNotification == SOUND_INVALID)
        {
            SoundLog("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szFileName);
            if (m_pData->m_lOneShotCues.Contains(pCue))
            {
                m_pData->m_lOneShotCues.Remove(pCue);
                delete pCue;
            }
            return FALSE;
        }
        g_pExoSound->DoXACTWork();
        pCue->m_pVariation = pVariation;
        if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
            SOUNDAPI_SetReverb(pCue->m_nNotification, (_DSFXI3DL2Reverb*)g_pExoSound->m_pEnvironment);
        int nVolume = pProperties->m_nVolume + pProperties->m_nVolumeChange;
        if (pProperties->m_nCategory >= 0)
            nVolume += m_pData->m_pCategories[pProperties->m_nCategory].m_nVolume;
        if (nVolume > 0)
            nVolume = 0;
        if (pProperties->m_b3D && pProperties->m_fRolloff > 4.0f && !bLoop && pSource != NULL)
        {
            Vector vPosition = pSource->m_vPosition;
            Vector vListener = g_pExoSound->GetListenerPosition();
            float fDistance = magnitude(Vector(vListener.m_fX - vPosition.m_fX, vListener.m_fY - vPosition.m_fY, vListener.m_fZ - vPosition.m_fZ));
            float fRange = pProperties->m_fMaxDistance - pProperties->m_fMinDistance;
            if (fRange > 0.1f && fDistance > pProperties->m_fMinDistance && fDistance < pProperties->m_fMaxDistance)
            {
                float fPart = (fDistance - pProperties->m_fMinDistance) / fRange;
                nVolume -= (int)(fPart * (pProperties->m_fRolloff * SOUND_ROLLOFF_VOLUME));
            }
        }
        pCue->m_nVolume = nVolume;
        if (pProperties->m_b3D && pSource != NULL && g_bInConversation && pCue->m_bDelayed)
            nVolume += pSource->m_nObstructionVolume;
        if (pProperties->m_bBoostVolume && nVolume > -9000)
            nVolume += SOUND_VOLUME_BOOST;
        if (NoSoundFlag)
            nVolume = SOUND_VOLUME_MUTE;
        pCue->m_nNotification = SOUNDAPI_Play(pCue->m_nNotification, bLoop, true);
        pCue->m_pWave = pWave;
        SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        if (pProperties->m_nPitch != 0)
        {
            float fSlowMode = g_pExoSound->m_fSlowModePitch;
            unsigned int nFrequency = SOUNDAPI_GetParam(pCue->m_nNotification, SOUND_PARAM_BASE_FREQUENCY);
            SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_FREQUENCY, (long)((fSlowMode * (pProperties->m_nPitch / 16384.0f) + 1.0f) * nFrequency));
        }
        if (pProperties->m_b3D)
        {
            if (pSource != NULL)
            {
                Vector vPosition = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance(pCue->m_nNotification, pProperties->m_fMinDistance, pProperties->m_fMaxDistance);
                SOUNDAPI_Set3DParam(pCue->m_nNotification, SOUND_PARAM_3D_POSITION, vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 0);
            }
            else
            {
                SoundLog("SND: Bad Sound Source(%s)\n", pCue->m_pCueData->m_sName.CStr());
                SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume - 1000);
            }
        }
        if (m_pData->m_pWaveBankData->m_bStreamed && !g_pExoSound->m_lStreamedCues.Contains(pCue))
            SOUNDAPI_SetNotification(pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, this);
        if (pCue->m_nNotification == SOUND_INVALID)
        {
            RenderSystem::Log("%s(%i): SOUNDAPI_Play() failed!\n", __FILE__, __LINE__);
            if (m_pData->m_lOneShotCues.Contains(pCue))
            {
                m_pData->m_lOneShotCues.Remove(pCue);
                delete pCue;
            }
            return FALSE;
        }
    }
    else
    {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        if ((int)nCue >= m_pData->m_lCues.GetSize())
        {
            RenderSystem::Log("PlayOneShotCue(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n", nCue, m_sName.CStr(), m_pData->m_lCues.GetSize());
            return FALSE;
        }
        if (m_pData->m_pWaveBankData->m_bStreamed)
        {
            pCue = new _PCSoundCue;
            *pCue = *m_pData->m_lCues[nCue];
            pCue->m_bOneShot = true;
            m_pData->m_lOneShotCues.Add(pCue);
        }
        else
        {
            pCue = m_pData->m_lCues[nCue];
        }

        bool bLoop = false;
        if (pCue->m_pCueData->m_nNumVariations <= 0)
            goto SecondCueFailed;
        int nPlayed = 0;
        if (pCue->m_pCueData->m_nVariation == -1)
        {
            if (pCue->m_pCueData->m_nNumVariations > 1)
            {
                int nNext;
                if (pCue->m_pCueData->m_nVariationOrder <= SOUND_ORDER_SEQUENCE)
                {
                    nNext = (pCue->m_pCueData->m_nLastVariation + 1) % pCue->m_pCueData->m_nNumVariations;
                }
                else
                {
                    nNext = rand() % pCue->m_pCueData->m_nNumVariations;
                    while (nNext == pCue->m_pCueData->m_nLastVariation)
                        nNext = rand() % pCue->m_pCueData->m_nNumVariations;
                }
                nPlayed = nNext;
                pCue->m_pCueData->m_nLastVariation = nNext;
            }
            else
            {
                pCue->m_pCueData->m_nLastVariation = 0;
            }
        }
        else if (pCue->m_pCueData->m_nVariation < pCue->m_pCueData->m_nNumVariations)
        {
            nPlayed = pCue->m_pCueData->m_nVariation;
            pCue->m_pCueData->m_nLastVariation = pCue->m_pCueData->m_nVariation;
        }
        else
        {
            nPlayed = 0;
            pCue->m_pCueData->m_nLastVariation = 0;
        }
        CSoundVariation* pVariation = &pCue->m_pCueData->m_pVariations[nPlayed];
        _PCSoundSound* pProperties = pVariation->m_pProperties;
        pCue->m_pCueData->m_bLooping = FALSE;
        if (pProperties->m_nNumWaves <= 0)
            goto SecondCueFailed;
        int nWave = 0;
        if (pProperties->m_nNumWaves > 1)
        {
            int nNext;
            if (pProperties->m_nWaveOrder <= SOUND_ORDER_SEQUENCE)
            {
                nNext = (pProperties->m_nLastWave + 1) % pProperties->m_nNumWaves;
            }
            else
            {
                nNext = rand() % pProperties->m_nNumWaves;
                while (nNext == pProperties->m_nLastWave)
                    nNext = rand() % pProperties->m_nNumWaves;
            }
            nWave = nNext;
            pProperties->m_nLastWave = nNext;
        }
        else
        {
            pProperties->m_nLastWave = 0;
        }
        CSoundWave* pBankWave = &pProperties->m_pWaves[nWave];
        CWaveData* pWave = &pBankWave->m_pWaveBankData->m_pWaves[pBankWave->m_nWave];
        if (pWave == NULL)
            goto SecondCueFailed;
        if (!pCue->m_pCueData->m_bLooping && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER && pProperties->m_nDelay == 0)
            pCue->m_pCueData->m_bLooping = TRUE;
        if (pCue->m_pCueData->m_bLooping)
            bLoop = pProperties->m_nDelay == 0;
        if (pBankWave->m_pWaveBankData->m_bStreamed)
        {
            if (!g_pExoSound->m_bRestartCues)
            {
                if (pCue->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
                {
                    if (pProperties->m_b3D)
                        pCue->m_nNotification = SOUNDAPI_DuplicateLoad(pWave->m_nSound, SOUND_LOAD_3D, SOUND_INSTANCES_SINGLE, 1);
                    else
                        pCue->m_nNotification = SOUNDAPI_DuplicateLoad(pWave->m_nSound, SOUND_LOAD_2D, SOUND_INSTANCES_SINGLE, 1);
                    pCue->m_bDuplicated = true;
                    pWave->m_nInstances++;
                }
                else
                {
                    if (pProperties->m_nDelay == 0)
                        SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                    else
                        SOUNDAPI_LoadSoundDelay(0);
                    SOUNDAPI_LoadSoundFlags(8);
                    if (pProperties->m_b3D)
                        pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D, SOUND_INSTANCES_DUPLICATES, 4);
                    else
                        pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D, SOUND_INSTANCES_DUPLICATES, 4);
                    if (g_pExoSound->m_lStreamedCues.IndexOf(pCue) < 0)
                    {
                        g_pExoSound->m_lStreamedCues.Add(pCue);
                        g_pExoSound->m_lStreamedCueBanks.Add(this);
                    }
                    pCue->m_nNotification = pWave->m_nSound;
                    pWave->m_bLoaded = 1;
                    pWave->m_nInstances = 1;
                }
                SOUNDAPI_LoadSoundFlags(0);
                if (pCue->m_nNotification == SOUND_INVALID)
                {
                    int nIndex = g_pExoSound->m_lStreamedCues.IndexOf(pCue);
                    if (nIndex != -1)
                    {
                        g_pExoSound->m_lStreamedCues.DelIndex(nIndex);
                        g_pExoSound->m_lStreamedCueBanks.DelIndex(nIndex);
                    }
                    if (m_pData->m_lOneShotCues.Contains(pCue))
                    {
                        m_pData->m_lOneShotCues.Remove(pCue);
                        delete pCue;
                    }
                    return FALSE;
                }
                pCue->m_bStreamed = true;
            }
        }
        else
        {
            if (pWave->m_nSound != SOUND_INVALID && SOUNDAPI_IsLoaded(pWave->m_nSound))
            {
                if (pCue->m_nNotification != SOUND_INVALID)
                    SOUNDAPI_Stop(pCue->m_nNotification);
            }
            else
            {
                if (pCue->m_pCueData->m_bLooping)
                    SOUNDAPI_LoadSoundFlags(0);
                if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
                    SOUNDAPI_LoadSoundFlags(4);
                if (pProperties->m_nDelay == 0)
                    SOUNDAPI_LoadSoundDelay(pProperties->m_nLoadDelay);
                else
                    SOUNDAPI_LoadSoundDelay(0);
                if (pProperties->m_b3D)
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_3D, SOUND_INSTANCES_SINGLE, 1);
                else
                    pWave->m_nSound = SOUNDAPI_Load(pWave->m_szFileName, SOUND_LOAD_2D, SOUND_INSTANCES_SINGLE, 1);
                SOUNDAPI_LoadSoundFlags(0);
                if (pWave->m_nSound == SOUND_INVALID)
                {
                    SoundLog("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szFileName);
                    if (m_pData->m_lOneShotCues.Contains(pCue))
                    {
                        m_pData->m_lOneShotCues.Remove(pCue);
                        delete pCue;
                    }
                    return FALSE;
                }
            }
            pCue->m_nNotification = pWave->m_nSound;
            pCue->m_bStreamed = false;
        }
        pWave->m_nLastUsed = GetTickCount();
        m_pData->m_pWaveBankData->m_bPrepared = true;
        pCue->m_pVariation = pVariation;
        if (EnvironmentalFXEnabled && g_pExoSound->m_pEnvironment != NULL && pProperties->m_b3D)
            SOUNDAPI_SetReverb(pCue->m_nNotification, (_DSFXI3DL2Reverb*)g_pExoSound->m_pEnvironment);
        int nVolume = pProperties->m_nVolume + pProperties->m_nVolumeChange;
        if (pProperties->m_nCategory >= 0)
            nVolume += m_pData->m_pCategories[pProperties->m_nCategory].m_nVolume;
        if (nVolume > 0)
            nVolume = 0;
        if (pProperties->m_b3D && pProperties->m_fRolloff > 4.0f && !bLoop && pSource != NULL)
        {
            Vector vPosition = pSource->m_vPosition;
            Vector vListener = g_pExoSound->GetListenerPosition();
            float fDistance = magnitude(Vector(vListener.m_fX - vPosition.m_fX, vListener.m_fY - vPosition.m_fY, vListener.m_fZ - vPosition.m_fZ));
            float fRange = pProperties->m_fMaxDistance - pProperties->m_fMinDistance;
            if (fRange > 0.1f && fDistance > pProperties->m_fMinDistance && fDistance < pProperties->m_fMaxDistance)
            {
                float fPart = (fDistance - pProperties->m_fMinDistance) / fRange;
                nVolume -= (int)(fPart * (pProperties->m_fRolloff * SOUND_ROLLOFF_VOLUME));
            }
        }
        pCue->m_nVolume = nVolume;
        if (pProperties->m_b3D && pSource != NULL && g_bInConversation && pCue->m_bDelayed)
            nVolume += pSource->m_nObstructionVolume;
        if (pProperties->m_bBoostVolume && nVolume > -9000)
            nVolume += SOUND_VOLUME_BOOST;
        if (NoSoundFlag)
            nVolume = SOUND_VOLUME_MUTE;
        SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_FREQUENCY, SOUNDAPI_GetParam(pCue->m_nNotification, SOUND_PARAM_BASE_FREQUENCY));
        pCue->m_nNotification = SOUNDAPI_Play(pCue->m_nNotification, bLoop, true);
        pCue->m_pWave = pWave;
        SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        if (pProperties->m_b3D)
        {
            if (pSource != NULL)
            {
                Vector vPosition = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance(pCue->m_nNotification, pProperties->m_fMinDistance, pProperties->m_fMaxDistance);
                SOUNDAPI_Set3DParam(pCue->m_nNotification, SOUND_PARAM_3D_POSITION, vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 0);
            }
            else
            {
                SoundLog("SND: Bad Sound Source(%s)\n", pCue->m_pCueData->m_sName.CStr());
                SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume - 1000);
            }
        }
        if (m_pData->m_pWaveBankData->m_bStreamed && !g_pExoSound->m_lStreamedCues.Contains(pCue))
            SOUNDAPI_SetNotification(pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, this);
        if (pCue->m_nNotification == SOUND_INVALID)
        {
            RenderSystem::Log("%s(%i): SOUNDAPI_Play() fails!\n", __FILE__, __LINE__);
            if (m_pData->m_lOneShotCues.Contains(pCue))
            {
                m_pData->m_lOneShotCues.Remove(pCue);
                delete pCue;
            }
            return FALSE;
        }
    }
    nResult = 1;
    return TRUE;

CueFailed:
    if (m_pData->m_lOneShotCues.Contains(pCue))
    {
        m_pData->m_lOneShotCues.Remove(pCue);
        delete pCue;
    }
    return FALSE;

SecondCueFailed:
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    if (m_pData->m_lOneShotCues.Contains(pCue))
    {
        m_pData->m_lOneShotCues.Remove(pCue);
        delete pCue;
    }
    return FALSE;
}

// PC 0x006794F0
BOOL CSoundBank::SelectSoundVariation(unsigned long nCue, unsigned long nVariation)
{
    if (m_pData != NULL)
    {
        _PCSoundCue* pCue = m_pData->m_lCues[nCue];
        if (pCue->m_pCueData != NULL)
        {
            pCue->m_pCueData->m_nVariation = nVariation;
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
        if (!g_pExoSound->ActivateWaveBank(m_sName))
        {
            RenderSystem::Log("ActivateSoundAndWaveBanks(): ActivateWaveBank call fails! WAVE(%s)\n", m_sName.CStr());
            ShutDown();
            return FALSE;
        }
        LoadingAdditionalSoundBanks = true;
        Activate("", FALSE);
        LoadingAdditionalSoundBanks = false;
        if (m_pData->m_lProperties.num == 0)
        {
            RenderSystem::Log("ActivateSoundAndWaveBanks(): ActivateWaveBank call fails! SOUND(%s)\n", m_sName.CStr());
            return FALSE;
        }
    }
    return TRUE;
}
