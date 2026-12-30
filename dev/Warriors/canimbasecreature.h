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
    virtual BOOL RestoreTexture()
    {
        return CAnimBase::RestoreTexture();
    }
    virtual void UnloadModel(unsigned char nSlot)
    {
        CAnimBase::UnloadModel(nSlot);
    }
    virtual BOOL SetEnvMap(int nType, BOOL bAll, CResRef cEnvMap, unsigned char nModel)
    {
        return CAnimBase::SetEnvMap(nType, bAll, cEnvMap, nModel);
    }
    virtual BOOL RestoreEnvMap()
    {
        return CAnimBase::RestoreEnvMap();
    }
    // PC 0x00500010
    virtual BOOL Wield(const CObjectId* pOid, CExoString sNode, unsigned char nSlot)
    {
        return FALSE;
    }
    virtual BOOL SetSpeedOrAccel(int nType, float fValue);

    float m_fWalkSpeed;                     // +88
    float m_fRunSpeed;                      // +92
    float m_fWalkAcceleration;              // +96
    float m_fRunAcceleration;               // +100
};

#endif
