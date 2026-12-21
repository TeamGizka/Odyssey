///////////////////////////////////////////////////////////////////////////////
//  cstyleanimstorage.cpp
//
//  The animations of a style, loaded from the style's animation table; styles
//  that use the shared animations index past the shared ones.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstyleanimstorage.h"
#include "ccrusteffect.h"
#include "cappbase.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include <string.h>

#define ANIM_IMAGE_TEXT_LENGTH          2048

static BOOL s_bInvalidMoveReported = FALSE;
static CAnimMoveStorage s_cInvalidMove;

// PC 0x0046A570
CAnimMoveStorage* CStyleAnimStorage::GetMoveByIndex(int nIndex)
{
    if (m_bUseShared)
    {
        CStyleAnimStorage* pShared = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pSharedAnimStorage;
        if (nIndex < pShared->m_nNumMoves)
        {
            return pShared->GetMoveByIndex(nIndex);
        }
        return &m_pMoves[nIndex - pShared->m_nNumMoves];
    }

    if (nIndex < 0 || nIndex >= m_nNumMoves)
    {
        if (!s_bInvalidMoveReported)
        {
            s_bInvalidMoveReported = TRUE;
        }
        return &s_cInvalidMove;
    }
    return &m_pMoves[nIndex];
}

// PC 0x0046A5F0
int CStyleAnimStorage::LoadAnimArrayImage(unsigned char* pImage)
{
    CExoString sText;
    m_nNumMoves = *(int*)pImage;
    pImage += sizeof(int);
    if (m_nNumMoves > 0)
    {
        m_pMoves = new CAnimMoveStorage[m_nNumMoves];
        for (int i = 0; i < m_nNumMoves; i++)
        {
            char szText[ANIM_IMAGE_TEXT_LENGTH];
            memcpy(&m_pMoves[i], pImage, sizeof(CAnimMoveStorage));
            pImage += sizeof(CAnimMoveStorage);
            int nAnimLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nAnimLength > 0)
            {
                memcpy(szText, pImage, nAnimLength);
                pImage += nAnimLength;
                szText[nAnimLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_sAnim, 0, sizeof(CExoString));
                m_pMoves[i].m_sAnim = sText;
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_sAnim, 0, sizeof(CExoString));
                m_pMoves[i].m_sAnim = sText;
            }
            int nSoundLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nSoundLength > 0)
            {
                memcpy(szText, pImage, nSoundLength);
                pImage += nSoundLength;
                szText[nSoundLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_sSwingSound, 0, sizeof(CExoString));
                m_pMoves[i].m_sSwingSound = sText;
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_sSwingSound, 0, sizeof(CExoString));
                m_pMoves[i].m_sSwingSound = sText;
            }
            int nScriptLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nScriptLength > 0)
            {
                memcpy(szText, pImage, nScriptLength);
                pImage += nScriptLength;
                szText[nScriptLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_cImpactScript, 0, sizeof(CResRef));
                memset(&m_pMoves[i].m_sReserved100, 0, sizeof(CExoString));
                m_pMoves[i].m_cImpactScript = sText;
                m_pMoves[i].m_sReserved100 = sText;
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_cImpactScript, 0, sizeof(CResRef));
                memset(&m_pMoves[i].m_sReserved100, 0, sizeof(CExoString));
                m_pMoves[i].m_cImpactScript = sText;
                m_pMoves[i].m_sReserved100 = sText;
            }
        }
    }
    return TRUE;
}

// TODO 0x0046A930 CStyleAnimStorage::CStyleAnimStorage(int, int)

// PC 0x0046B370
CStyleAnimStorage::~CStyleAnimStorage()
{
    delete[] m_pMoves;
}
