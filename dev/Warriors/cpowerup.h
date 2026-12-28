#ifndef _CPOWERUP_H_
#define _CPOWERUP_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cgameobject_positional.h"
#include "cgameobject_visualeffects.h"

class CAnimBase;
class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CPowerUp
//
//  A power-up lying on the ground (136 bytes). The ground piles have taken its
//  place: what is left warns when it is used.
///////////////////////////////////////////////////////////////////////////////

class CPowerUp
{
public:
    CPowerUp();
    ~CPowerUp();

    BOOL Init(unsigned short nPowerUpType, const Vector& vPosition, const Vector& vOrientation);
    BOOL SetPowerUpType(unsigned short nPowerUpType);
    void LoadAnimBase(const CResRef& cResRef, unsigned char nType);
    void SetAnimationState(unsigned char nState);
    BOOL SetAnimation(unsigned short nAnimation);
    BOOL Activate();
    BOOL Deactivate();
    void SetPositionFar(const Vector& vPosition);
    void Update();
    void PickUp(CCreature* pCreature);

    CExoString m_sModel;                    // +0
    CResRef m_cResRef;                      // +12
    int m_nReserved28;                      // +28, not named yet
    CGameObject_VisualEffects m_cVisualEffects; // +32
    CGameObject_Positional m_cPositional;   // +48
    CAnimBase* m_pAnimBase;                 // +88
    unsigned char m_nAnimationState;        // +92
    unsigned short m_nAnimation;            // +94
    unsigned short m_nPowerUpType;          // +96, a row of powerups.2da
    unsigned long m_nStartDay;              // +100
    unsigned long m_nStartTime;             // +104
    unsigned long m_nExpireDay;             // +108
    unsigned long m_nExpireTime;            // +112
    unsigned int m_nDuration;               // +116
    unsigned char m_nDurationType;          // +120
    int m_nReserved124;                     // +124, not named yet
    BOOL m_bActive;                         // +128
    BOOL m_bAnimationDone;                  // +132
};

#endif
