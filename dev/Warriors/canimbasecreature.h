#ifndef _CANIMBASECREATURE_H_
#define _CANIMBASECREATURE_H_

#include "canimbase.h"

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseCreature
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseCreature : public CAnimBase
{
public:
    virtual BOOL LoadModel(CResRef cResRef, unsigned char nType)
    {
        return CAnimBase::LoadModel(cResRef, nType);
    }
    virtual BOOL ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel);
    // PC 0x00500010
    virtual BOOL Wield(const CObjectId* pOid, CExoString sNode, unsigned char nSlot)
    {
        return FALSE;
    }
    virtual int SetSpeedOrAccel(int nType, float fValue);

    float m_fReserved88;                    // +88, not named yet
    float m_fReserved92;                    // +92, not named yet
    float m_fReserved96;                    // +96, not named yet
    float m_fReserved100;                   // +100, not named yet
};

#endif
