#ifndef _CGROUNDPILE_H_
#define _CGROUNDPILE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cgameobject_positional.h"
#include "cgameobject_inventory.h"

class CAnimBase;
class CCreature;

// How long an item table row says a ground pile lasts (m_nDurationType)
#define GROUNDPILE_DURATION_TEMPORARY   1

///////////////////////////////////////////////////////////////////////////////
//  CGroundPile
//
//  Items lying on the ground (136 bytes): the player picks them up by coming
//  close.
///////////////////////////////////////////////////////////////////////////////

class CGroundPile
{
public:
    CGroundPile();
    ~CGroundPile();

    BOOL Init(CGameObject_Inventory* pInventory, const Vector& vPosition, const Vector& vOrientation);
    BOOL Init(int nItem, int nCount, const Vector& vPosition, const Vector& vOrientation, unsigned char nDurationType, unsigned long nDuration = 0xFFFFFFFF);
    BOOL Activate();
    void Update();
    CAnimBase* GetAnimBase() { return m_pAnimBase; }
    void Hide();
    void UnHide();
    void PickUp(CCreature* pCreature);
    void SetPositionFar(const Vector& vPosition);
    void LoadAnimBase(const CResRef& cResRef, unsigned char nType);
    BOOL Deactivate();
    BOOL SetAnimation(unsigned short);
    void SetAnimationState(unsigned char);

    CExoString m_sModel;                    // +0
    CGameObject_Positional m_cPositional;   // +12
    CGameObject_Inventory m_cInventory;     // +52
    CAnimBase* m_pAnimBase;                 // +72
    unsigned char m_nAnimationState;        // +76
    unsigned short m_nAnimation;            // +78
    unsigned long m_nStartDay;              // +80
    unsigned long m_nStartTime;             // +84
    unsigned long m_nExpireDay;             // +88
    unsigned long m_nExpireTime;            // +92
    unsigned int m_nDuration;               // +96, in seconds
    unsigned char m_nDurationType;          // +100
    unsigned long m_nGravityDay;            // +104
    unsigned long m_nGravityTime;           // +108
    BOOL m_bActive;                          // +112
    BOOL m_bAnimationDone;                   // +116
    BOOL m_bUseableByNPC;                    // +120
    BOOL m_bCombatOnly;                      // +124
    float m_fGravityRange;                  // +128
    BOOL m_bCanUseTransformed;               // +132
};

#endif
