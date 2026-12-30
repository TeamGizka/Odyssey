#include "lip.h"
#include "../Warriors/lipparser.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include <stdio.h>
#include <string.h>

#define LIP_FRAMES_PER_SECOND 30.0f

CAurObject* AurGetObjectByName(char* sName);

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

unsigned char* CLIP::GetVisemeIndex(unsigned long nIndex)
{
    return nIndex < (unsigned int)m_nNumVisemes ? &m_pVisemes[nIndex * LIP_FRAME_BYTES] : NULL;
}

float CLIP::GetAnimLength()
{
    return m_AnimLength;
}

float* CLIP::GetTimeIndex(unsigned long nIndex)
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

unsigned char* CBIP::GetVisemeIndex(unsigned long nIndex)
{
    return nIndex < (unsigned int)m_nEntryCount ? &m_pVisemes[nIndex * LIP_FRAME_BYTES] : NULL;
}

float CBIP::GetAnimLength()
{
    return m_AnimLength;
}

float* CBIP::GetTimeIndex(unsigned long nIndex)
{
    return nIndex < (unsigned int)m_nEntryCount ? &m_pHeadMoves[nIndex * LIP_FRAME_FLOATS] : NULL;
}

char* lip(char* sArguments)
{
    static char sResult[128];
    char sGob[32];
    char sLip[32];
    char sVoiceOver[32];
    char sSoundBank[32];
    if (sArguments == NULL || *sArguments == 0)
        return "lip <gobname> <lip> <audio> <emotion> <shout (1/0)>";
    int nEmotion = 0;
    BOOL bShout = FALSE;
    if (sscanf(sArguments, "%s%s%s%s%d%d", sGob, sLip, sSoundBank, sVoiceOver, &nEmotion, &bShout) != 6)
        return "lip <gobname> <lip> <bank> <audio> <emotion> <shout (1/0)>";
    CExoString sLipName(sLip);
    CExoString sError;
    CAurObject* pObject = AurGetObjectByName(sGob);
    if (pObject == NULL)
    {
        sprintf(sResult, "Could Not Find Gob: %s", sGob);
        return sResult;
    }
    pObject->SetEmotionalState(nEmotion);
    CLIP* pLip = NULL;
    CBIP* pBip = new CBIP;
    if (!pBip->LoadLip(sLipName))
    {
        delete pBip;
        pBip = NULL;
        pLip = new CLIP;
        if (!pLip->LoadLip(sLipName))
        {
            delete pLip;
            sprintf(sResult, "Could Not Find Lip: %s", sLipName.CStr());
            return sResult;
        }
    }
    CVOSoundBank* pSoundBank = NULL;
    g_pExoSound->AcquireVOSoundBank(sSoundBank, &pSoundBank);
    if (pSoundBank == NULL)
        return "Could Not Acquire VO Soundbank.";
    while (!pSoundBank->IsPrepared())
    {
        g_pExoSound->Update(NULL, FALSE);
        Sleep(10);
    }
    static CSoundCue cSoundCue;
    cSoundCue.Stop(TRUE);
    if (!g_pExoSound->PlayVOCue(pSoundBank, &cSoundCue, sVoiceOver))
        return "Could Not Play VO Cue.";
    int nCount = pLip != NULL ? pLip->GetNumVisemes() : pBip->GetNumVisemes();
    float* pfWeights = new float[nCount];
    float fCount = (float)(unsigned int)nCount;
    for (int i = 0; i < nCount; i++)
        pfWeights[i] = i / fCount;
    pfWeights[nCount - 1] = 1.0f;
    char* sAnimation = "talk";
    if (bShout)
        sAnimation = "talkloud";
    pObject->PlayWeightedOutOfOrderAnimation(sAnimation, pfWeights,
                                             pLip != NULL ? pLip->m_pVisemes : pBip->m_pVisemes,
                                             pLip != NULL ? pLip->m_pHeadMoves : pBip->m_pHeadMoves,
                                             nCount, fCount / LIP_FRAMES_PER_SECOND, 6);
    delete[] pfWeights;
    delete pLip;
    delete pBip;
    return "Success.";
}
