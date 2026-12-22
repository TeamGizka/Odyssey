#include "exoresman.h"
#ifndef _XBOX
#include "mss.h"
#endif
// PC 0x0062B4B0 GOG 0x0062B380 Xbox 0x00339DA0
CResWave::CResWave()
{
    m_bServiced = FALSE;
    m_bDataOwned = FALSE;
    m_bLegacyHeader = FALSE;
    m_nDataSize = 0;
#ifndef _XBOX
    m_nUnknown38 = 0;
#endif
}
// PC 0x0062B4E0 GOG 0x0062B3B0
CResWave::~CResWave()
{
}

// Dead code: not in the PC executable
unsigned long CResWave::GetWaveSize()
{
    return m_nDataSize;
}

// Dead code: not in the PC executable
BOOL CResWave::IsLoaded()
{
    return m_bServiced;
}

// Dead code: not in the PC executable
BOOL CResWave::IsCompressed()
{
    return m_bDataOwned;
}

// Dead code: not in the PC executable
BOOL CResWave::IsModifiedWav()
{
    return m_bLegacyHeader;
}

#ifdef _XBOX

BOOL CResWave::OnResourceFreed()  // Xbox 0x00339DC0
{
    m_bServiced = FALSE;
    m_bDataOwned = FALSE;
    m_bLegacyHeader = FALSE;
    m_nDataSize = 0;
    return TRUE;
}

BOOL CResWave::OnResourceServiced()  // Xbox 0x00339DE0
{
    m_bServiced = TRUE;
    return TRUE;
}

void* CResWave::GetData()  // Xbox 0x002CEDA0
{
    return m_pResource;
}
#else
BOOL CResWave::OnResourceFreed()  // PC 0x0062B4F0 GOG 0x0062B3C0
{
    if (m_bDataOwned != FALSE)
    {
        AIL_mem_free_lock(m_pResource);
        m_pResource = 0;
    }

    m_bServiced = FALSE;
    m_bDataOwned = FALSE;
    m_bLegacyHeader = FALSE;
    m_nDataSize = 0;
    m_nUnknown38 = 0;
    return TRUE;
}
// PC 0x0062B530 GOG 0x0062B400
BOOL CResWave::OnResourceServiced()
{
    AILSOUNDINFO SoundInfo;
    void* pOutput;
    if (g_bModifiedSound)
    {
        CBMUFileHeader* pBMU = (CBMUFileHeader*) m_pResource;
        if (pBMU->m_nFileType == BMU_FILE_TYPE)
        {
            if (pBMU->m_nVersion == BMU_FILE_VERSION)
            {
                if (AIL_decompress_ASI((char*) m_pResource + sizeof(CBMUFileHeader),
                                       GetSize() - sizeof(CBMUFileHeader), ".mp3", &pOutput,
                                       &m_nDataSize, 0) != 0)
                {
        
                    m_bDataOwned = TRUE;
                    g_pExoResMan->FreeResourceData(this);
                    m_pResource = pOutput;
                    m_bServiced = TRUE;
                    return TRUE;
                }
                else
                {
                    return FALSE;
                }
            }
        }
        else if (pBMU->m_nFileType == WAVE_RIFF_FILE_TYPE)
        {
            if (AIL_WAV_info(m_pResource, &SoundInfo) == 1)
            {
                if (SoundInfo.format == WAVE_FORMAT_IMA_ADPCM)
                {
                    if (AIL_decompress_ADPCM(&SoundInfo, &pOutput, &m_nDataSize) == 0)
                    {
                        return FALSE;
                    }
    
                    m_bDataOwned = TRUE;
                    g_pExoResMan->FreeResourceData(this);
                    m_pResource = pOutput;
                }
                m_bServiced = TRUE;
                return TRUE;
            }
            else
            {
                return FALSE;
            }
        }
        CLegacyWaveHeader* pLegacy = (CLegacyWaveHeader*) m_pResource;
        unsigned long* pOffsetData = (unsigned long*) (pLegacy + 1);
        if (*pOffsetData != WAVE_RIFF_FILE_TYPE)
        {
            return FALSE;
        }

        m_bLegacyHeader = TRUE;
        if (AIL_WAV_info(pOffsetData, &SoundInfo) == 1)
        {
            if (SoundInfo.format == WAVE_FORMAT_IMA_ADPCM)
            {
                if (AIL_decompress_ADPCM(&SoundInfo, &pOutput, &m_nDataSize) == 0)
                {
                    return FALSE;
                }

                m_bDataOwned = TRUE;
                g_pExoResMan->FreeResourceData(this);
                m_pResource = pOutput;
            }
        }
    }
    else
    {
        CBMUFileHeader* pBMU = (CBMUFileHeader*) m_pResource;
        if (pBMU->m_nFileType == BMU_FILE_TYPE && pBMU->m_nVersion == BMU_FILE_VERSION)
        {
            if (AIL_decompress_ASI((char*) m_pResource + sizeof(CBMUFileHeader),
                                   GetSize() - sizeof(CBMUFileHeader), ".mp3", &pOutput,
                                   &m_nDataSize, 0) != 0)
            {
                m_bDataOwned = TRUE;
                g_pExoResMan->FreeResourceData(this);
                m_pResource = pOutput;
            }
            else
            {
                return FALSE;
            }
        }
        else
        {
            if (AIL_WAV_info(m_pResource, &SoundInfo) == 1)
            {
                if (SoundInfo.format == WAVE_FORMAT_IMA_ADPCM)
                {
                    if (AIL_decompress_ADPCM(&SoundInfo, &pOutput, &m_nDataSize) == 0)
                    {
                        return FALSE;
                    }
    
                    m_bDataOwned = TRUE;
                    g_pExoResMan->FreeResourceData(this);
                    m_pResource = pOutput;
                }
            }
            else
            {
                return FALSE;
            }
        }
    }

    m_bServiced = TRUE;
    return TRUE;
}
// PC 0x0062B660 GOG 0x0062B530
void* CResWave::GetData()
{
    if (m_bDataOwned == FALSE && m_bLegacyHeader == TRUE)
    {
        return (CLegacyWaveHeader*) m_pResource + 1;
    }

    return m_pResource;
}
#endif
