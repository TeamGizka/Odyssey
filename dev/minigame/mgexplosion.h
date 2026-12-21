#ifndef _MGEXPLOSION_H_
#define _MGEXPLOSION_H_

#include "mgobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGExplosion: the model of an impact, which stays with its object
//  (220 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGExplosion : public CMGObject
{
public:
    CMGExplosion();
    // PC 0x00681770
    virtual ~CMGExplosion() { m_bOwnsModel = false; }

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }

    int Spawn(char* sModel, Vector& vPosition, CMGObject* pOwner);

    static void DoneImpact(CAurObject* pObject, char* sEvent, void* pData, void* pUserData);

    CMGObject* m_pOwner;                    // +212
    StringCallBack* m_pDoneImpactCallBack;  // +216
};

#endif
