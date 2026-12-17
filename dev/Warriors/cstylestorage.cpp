///////////////////////////////////////////////////////////////////////////////
//  cstylestorage.cpp
//
//  The moves of a style, loaded from the style's move table.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"

// TODO 0x0046DEF0 CStyleStorage::LoadMoveArrayImage(unsigned char*)

// PC 0x0046DF90
BOOL CStyleStorage::GetMoveExists(int nMove)
{
    if (m_pMoves[nMove].m_nAnimation)
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x0046DFB0 CStyleStorage::CStyleStorage(int, int, CExoString const&)

// PC 0x0046E5D0
CStyleStorage::~CStyleStorage()
{
    if (m_pMoves)
    {
        delete[] m_pMoves;
        m_pMoves = NULL;
    }
    if (m_pAnimStorage)
    {
        delete m_pAnimStorage;
        m_pAnimStorage = NULL;
    }
}
