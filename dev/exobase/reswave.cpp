#include "exoresman.h"

#define WAVE_FILE_TYPE  0x45564157          // "WAVE"
#define WAVE_FORMAT_TAG 0x20746D66          // "fmt "
#define WAVE_DATA_TAG   0x61746164          // "data"

unsigned int CResWave::m_snWaveDataCount = 0;
float CResWave::m_sfFudgeFactor = 4.0f;

unsigned int CResWave::GetWaveDataCount()
{
    return (unsigned int)(1.0f / m_sfFudgeFactor * m_snWaveDataCount);
}

CResWave::CResWave()
{
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nWaveSize = 0;
    m_nCompressedSize = 0;
    m_pWaveData = NULL;
    m_pWaveFormat = NULL;
}

CResWave::CResWave(unsigned long nResId)
{
}

CResWave::~CResWave()
{
}

BOOL CResWave::CopyWaveData(unsigned char* pWaveData)
{
    memcpy(pWaveData, m_pWaveData, m_nWaveSize);
    return TRUE;
}

unsigned char* CResWave::GetWaveDataPtr()
{
    return m_pWaveData;
}

unsigned char* CResWave::GetWaveFormatPtr()
{
    return m_pWaveFormat;
}

unsigned long CResWave::GetWaveSize()
{
    return m_nWaveSize;
}

BOOL CResWave::IsLoaded()
{
    return m_bLoaded;
}

BOOL CResWave::IsCompressed()
{
    return m_bCompressed;
}

BOOL CResWave::OnResourceFreed()
{
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nWaveSize = 0;
    m_nCompressedSize = 0;
    m_pWaveData = NULL;
    m_pWaveFormat = NULL;
    return TRUE;
}

BOOL CResWave::OnResourceServiced()
{
    if (m_bLoaded)
    {
        return TRUE;
    }
    if (m_pWaveFormat != NULL || m_pWaveData != NULL)
    {
        return FALSE;
    }

    unsigned char* pData = (unsigned char*)m_pResource;
    if (*(unsigned int*)pData != WAVE_RIFF_FILE_TYPE)
    {
        return FALSE;
    }
    if (*(unsigned int*)(pData + 8) != WAVE_FILE_TYPE)
    {
        return FALSE;
    }
    if (*(unsigned int*)(pData + 12) != WAVE_FORMAT_TAG)
    {
        return FALSE;
    }
    unsigned int nChunkSize = *(unsigned int*)(pData + 16);
    pData += 20;
    m_pWaveFormat = pData;
    pData += nChunkSize;

    unsigned int nChunk = *(unsigned int*)pData;
    nChunkSize = *(unsigned int*)(pData + 4);
    pData += 8;
    while (nChunk != WAVE_DATA_TAG)
    {
        pData += nChunkSize;
        nChunk = *(unsigned int*)pData;
        nChunkSize = *(unsigned int*)(pData + 4);
        pData += 8;
    }
    m_nWaveSize = nChunkSize;
    m_snWaveDataCount += nChunkSize;
    m_nCompressedSize = nChunkSize;
    m_bCompressed = FALSE;
    m_pWaveData = pData;
    m_bLoaded = TRUE;
    return TRUE;
}
