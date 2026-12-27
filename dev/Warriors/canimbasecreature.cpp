///////////////////////////////////////////////////////////////////////////////
//  canimbasecreature.cpp
//
//  The animated model of a creature.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "cobjectid.h"
#include "canimbase.h"

// PC 0x004FFF40
int CAnimBaseCreature::SetSpeedOrAccel(int nType, float fValue)
{
    switch (nType)
    {
    case 0:
        m_fReserved88 = fValue;
        return TRUE;
    case 1:
        m_fReserved92 = fValue;
        return TRUE;
    case 2:
        m_fReserved96 = fValue;
        return TRUE;
    case 3:
        m_fReserved100 = fValue;
        return TRUE;
    default:
        return FALSE;
    }
}

// PC 0x004FFFB0
BOOL CAnimBaseCreature::ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel)
{
    return CAnimBase::ReplaceTexture(cOld, cNew, bAll, nModel);
}

// PC 0x00500010
BOOL CAnimBaseCreature::Wield(const CObjectId* pOid, CExoString sNode, unsigned char nSlot)
{
    return FALSE;
}
