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

// TODO 0x0046A5F0 CStyleAnimStorage::LoadAnimArrayImage(unsigned char*)

// TODO 0x0046A930 CStyleAnimStorage::CStyleAnimStorage(int, int)

// PC 0x0046B370
CStyleAnimStorage::~CStyleAnimStorage()
{
    delete[] m_pMoves;
}
