#ifndef _MGPROJECTILE_H_
#define _MGPROJECTILE_H_

#include "mgobject.h"

class CMGWeaponParams;
class Part;

///////////////////////////////////////////////////////////////////////////////
//  CMGProjectile
//
//  What a weapon of the mini-game fires (244 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGProjectile : public CMGObject
{
public:
    CMGProjectile();

    virtual bool IsProjectile() { return true; }
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual void Deactivate();
    virtual bool TakeDamage(int nDamage);
    virtual void SetOwner(CMGObject* pOwner, Part* pOwnerPart);
    virtual void CompensateScrollSpeed(bool bCompensate);

    int Spawn(CMGWeaponParams* pParams, Vector& vPosition, int nTeam, CMGElement eElement);

    int m_nAreaDamage;                      // +212
    int m_nWeaponDamage;                    // +216
    char* m_sFireSound;                     // +220
    CMGObject* m_pOwner;                    // +224
    bool m_bCompensateScrollSpeed;          // +228
    Part* m_pOwnerPart;                     // +232
    CMGWeaponParams* m_pParams;             // +236
    CAurObject* m_pTrail;                   // +240
};

#endif
