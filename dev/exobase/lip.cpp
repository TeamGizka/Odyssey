#include "exoresman.h"
#include "../Warriors/lipparser.h"
#include "../Math3D/math3d.h"
#include <string.h>

// PC 0x0065F7F0
CLIP::CLIP()
{
    m_nNumVisemes = 0;
    m_AnimLength = 0.0f;
    m_pVisemes = NULL;
    m_bLipLoaded = FALSE;
    m_pHeadMoves = NULL;
}

// PC 0x0065F840
CLIP::~CLIP()
{
    UnloadLip();
    m_pVisemes = NULL;
}

// PC 0x0065F8F0
BOOL CLIP::LoadLip(const CExoString& sLip)
{
    CLipParser cParser;

    SetResRef(sLip, FALSE);

    char* pData = (char*)m_pRes->Demand();

    if (pData == NULL)
    {
        return FALSE;
    }
    cParser.LoadRawLipFile(pData, pData + m_pRes->GetSize());
    m_AnimLength = cParser.m_fLength / 1000.0f + 0.3f;
    m_nNumVisemes = cParser.m_nEndFrame - cParser.m_nStartFrame;
    m_pVisemes = cParser.m_pVisemes;
    m_pHeadMoves = cParser.m_pHeadMoves;
    m_bLipLoaded = TRUE;
    return TRUE;
}

void CLIP::UnloadLip()
{
    if (m_bLipLoaded)
    {
        m_pRes->Release();
        m_bLipLoaded = FALSE;
        delete[] m_pVisemes;
        delete[] m_pHeadMoves;
    }
}

int CLIP::GetNumVisemes()
{
    return m_nNumVisemes;
}

unsigned char* CLIP::GetVisemeIndex(unsigned int nIndex)
{
    return nIndex < (unsigned int)m_nNumVisemes ? &m_pVisemes[nIndex * LIP_FRAME_BYTES] : NULL;
}

float CLIP::GetAnimLength()
{
    return m_AnimLength;
}

float* CLIP::GetTimeIndex(unsigned int nIndex)
{
    return nIndex < (unsigned int)m_nNumVisemes ? &m_pHeadMoves[nIndex * LIP_FRAME_FLOATS] : NULL;
}

// PC 0x0065F980
CBIP::CBIP()
{
    m_nEntryCount = 0;
    m_AnimLength = 0.0f;
    m_pVisemes = NULL;
    m_bLipLoaded = FALSE;
    m_pHeadMoves = NULL;
}

// PC 0x0065F9D0
CBIP::~CBIP()
{
    UnloadLip();
    m_pVisemes = NULL;
}

// PC 0x0065FA80
BOOL CBIP::LoadLip(CExoString sLip)
{
    CLipParser cParser;

    SetResRef(sLip, FALSE);

    char* pData = (char*)m_pRes->Demand();

    if (pData == NULL)
    {
        return FALSE;
    }
    m_pRes->GetSize();
    cParser.LoadBinaryLipFile(pData);
    m_AnimLength = cParser.m_fLength / 1000.0f + 0.3f;
    m_nEntryCount = cParser.m_nEndFrame - cParser.m_nStartFrame;
    m_pVisemes = cParser.m_pVisemes;
    m_pHeadMoves = cParser.m_pHeadMoves;
    m_bLipLoaded = TRUE;
    return TRUE;
}

void CBIP::UnloadLip()
{
    if (m_bLipLoaded)
    {
        m_pRes->Release();
        m_bLipLoaded = FALSE;
        delete[] m_pVisemes;
        delete[] m_pHeadMoves;
    }
}

int CBIP::GetNumVisemes()
{
    return m_nEntryCount;
}

unsigned char* CBIP::GetVisemeIndex(unsigned int nIndex)
{
    return nIndex < (unsigned int)m_nEntryCount ? &m_pVisemes[nIndex * LIP_FRAME_BYTES] : NULL;
}

float CBIP::GetAnimLength()
{
    return m_AnimLength;
}

float* CBIP::GetTimeIndex(unsigned int nIndex)
{
    return nIndex < (unsigned int)m_nEntryCount ? &m_pHeadMoves[nIndex * LIP_FRAME_FLOATS] : NULL;
}
