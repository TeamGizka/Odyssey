///////////////////////////////////////////////////////////////////////////////
//  cmovestorage.cpp
//
//  A move kept until it is carried out.
///////////////////////////////////////////////////////////////////////////////

#include "cmovestorage.h"
#include "../Math3D/math3d.h"

#define MOVESTORAGE_DEFAULT_RESERVED8       200

// PC 0x0045EAF0
CMoveStorage::CMoveStorage()
{
    m_nReserved4 = 0;
    m_nReserved8 = MOVESTORAGE_DEFAULT_RESERVED8;
    m_nReserved16 = 0;
    m_nReserved20 = 0;
    m_nReserved0 = 0;
    m_nReserved12 = 0;
    m_nReserved28 = 0;
    m_nReserved24 = 0;
    m_nReserved32 = 0;
    m_nReserved36 = 0;
    m_nReserved44 = 0;
    m_nReserved40 = -1;
}
