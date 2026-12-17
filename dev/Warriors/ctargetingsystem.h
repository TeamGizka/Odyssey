#ifndef _CTARGETINGSYSTEM_H_
#define _CTARGETINGSYSTEM_H_

#include "exobase.h"
#include "cobjectid.h"

class CCreature;
class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CTargetingSystem
//
//  The target a creature has selected and the visual effect that marks it.
///////////////////////////////////////////////////////////////////////////////

class CTargetingSystem
{
public:
    CTargetingSystem();
    ~CTargetingSystem();

    void Init(CCreature* pCreature);

    CObjectId m_oidTarget;                  // +0
    unsigned short m_nTargetType;           // +4
    int m_nReserved8;                       // +8, not named yet
    int m_nReserved12;                      // +12, not named yet
    int m_bTargetEffect;                    // +16
    int m_nReserved20;                      // +20, not named yet
    CObjectId m_oidLastTarget;              // +24
    int m_nReserved28;                      // +28, not named yet
    int m_nReserved32;                      // +32, not named yet
    int m_nReserved36;                      // +36, not named yet
    CCreature* m_pCreature;                 // +40
};

#endif
