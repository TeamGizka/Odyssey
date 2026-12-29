#ifndef _CCOMBATDAMAGE_H_
#define _CCOMBATDAMAGE_H_

#include "exobase.h"
#include "cobjectid.h"
#include "../Math3D/math3d.h"

class CCreature;

// The side a creature is knocked to
#define KNOCKBACK_DIRECTION_BACK            0
#define KNOCKBACK_DIRECTION_FRONT           1
#define KNOCKBACK_DIRECTION_RIGHT           2
#define KNOCKBACK_DIRECTION_LEFT            3

// The side a knockback effect asks for (0: away from its source)
#define KNOCKBACK_FORCE_BACK                1
#define KNOCKBACK_FORCE_FRONT               2
#define KNOCKBACK_FORCE_LEFT                3
#define KNOCKBACK_FORCE_RIGHT               4

#define KNOCKBACK_SIDE_LIMIT                0.7071067811865
#define KNOCKBACK_SOURCE_OFFSET             0.1f

#define RINGOUT_DISTANCE                    3.0f
#define RINGOUT_FALL_STEP                   0.2f
#define RINGOUT_FADE_STEP                   0.02f

#define GETUP_TYPE_FRONT                    5
#define GETUP_TYPE_BACK                     6
#define GETUP_TYPE_NONE                     16

// The knockback that does not stop the damage animation
#define KNOCKBACK_KEEP_REACTION             27

// The damage animations of a creature (the heavy one follows the light one)
#define DAMAGE_ANIMATION_TYPE_HIT           1
#define DAMAGE_ANIMATION_TYPE_BLOCK         13
#define DAMAGE_ANIMATION_HEAVY              2
#define DAMAGE_ANIMATION_STAGGER            4
#define DAMAGE_ANIMATION_FLINCH             10
#define DAMAGE_ANIMATION_RECOIL             12
#define DAMAGE_ANIMATION_FRONT              14
#define DAMAGE_ANIMATION_BACK               18
#define DAMAGE_ANIMATION_LEFT               22
#define DAMAGE_ANIMATION_RIGHT              26
#define DAMAGE_ANIMATION_BLOCK              72
#define DAMAGE_ANIMATION_BLOCK_FOCUS        73
#define DAMAGE_ANIMATION_BLOCK_LARGE        75
#define DAMAGE_ANIMATION_BLOCK_LARGE_FOCUS  76
#define DAMAGE_ANIMATION_KNOCKDOWN          158
#define DAMAGE_ANIMATION_KNOCKDOWN_BACK     162

///////////////////////////////////////////////////////////////////////////////
//  CCombatDamageInfo
//  One damage a creature has taken in combat.
///////////////////////////////////////////////////////////////////////////////

class CCombatDamageInfo
{
public:
    static const int COMBAT_DAMAGE_HOLD_DURATION;

    int m_nDamage;
    unsigned __int64 m_nEndTime;
};

///////////////////////////////////////////////////////////////////////////////
//  CCombatDamageStack
//  The damage a creature has taken of late, oldest first.
///////////////////////////////////////////////////////////////////////////////

class CCombatDamageStack
{
public:
    void AddDamage(int nDamage, int nDuration);
    void Update();
    int GetStackSize();
    CCombatDamageInfo* GetStackElement(int nElement);
    void FreeStackElement(int nElement);
    int GetTotalDamage();

    CExoArrayList<CCombatDamageInfo*> m_lDamage;
};

///////////////////////////////////////////////////////////////////////////////
//  CKnockbackInfo
//  The knockback state of a creature (96 bytes).
///////////////////////////////////////////////////////////////////////////////

class CKnockbackInfo
{
public:
    static const int KNOCKBACK_DAMAGE_THRESHOLD;

    // PC 0x004B60E0
    CKnockbackInfo(CCreature* pCreature)
        : m_nRow(0),
          m_nReserved4(0),
          m_fDistance(0.0f),
          m_fSpeed(0.0f),
          m_nReserved16(0),
          m_vStartPosition(0.0f, 0.0f, 0.0f),
          m_vEndPosition(0.0f, 0.0f, 0.0f),
          m_vDirection(0.0f, 0.0f, 0.0f),
          m_pCreature(pCreature),
          m_bMove(FALSE),
          m_nGetUpAnimation(-1),
          m_nGetUpType(GETUP_TYPE_BACK),
          m_nLandAnimation(-1),
          m_nDirection(KNOCKBACK_DIRECTION_BACK),
          m_bMoving(FALSE),
          m_fWallFactor(0.0f)
    {
    }

    void Clean();
    void ResolveOrientation(int nDirection);
    float GetTotalAnimLength();
    BOOL UseShortKnockback();
    void SetMoving(BOOL bMoving);
    void ResolveKnockbackDirection(int nDirection);
    int GetTargetDirection(Vector vOrientation, Vector vDirection);
    void ResolveKnockbackAnimation(int nDirection);

    void ApplyKnockbackInRadius(float fRadius, BOOL bSlam, BOOL bMainTarget);
    BOOL CreateKnockbackEffect(int, const CObjectId&, int);

    int m_nRow;                             // +0, the row of knockbackinfo.2da
    int m_nReserved4;                       // +4, not named yet
    float m_fDistance;                      // +8
    float m_fSpeed;                         // +12
    int m_nReserved16;                      // +16, not named yet
    Vector m_vStartPosition;                // +20
    Vector m_vEndPosition;                  // +32
    Vector m_vDirection;                    // +44
    CCreature* m_pCreature;                 // +56
    CObjectId m_oidKnockbackSource;         // +60
    BOOL m_bMove;                            // +64
    int m_nGetUpAnimation;                  // +68
    int m_nGetUpType;                       // +72
    int m_nLandAnimation;                   // +76
    int m_nDirection;                       // +80, KNOCKBACK_DIRECTION_
    float m_fAnimLength;                    // +84
    BOOL m_bMoving;                          // +88
    float m_fWallFactor;                    // +92
    float GetWallFactor() const { return m_fWallFactor; }
};

///////////////////////////////////////////////////////////////////////////////
//  CRingOutInfo
//  The ring out state of a creature (48 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRingOutInfo
{
public:
    CRingOutInfo(CCreature* pCreature)
        : m_pCreature(pCreature),
          m_oidSource(CObjectId::INVALID_OID),
          m_nRow(0),
          m_fDuration(0.0f),
          m_nAnimation(-1),
          m_nCameraBehavior(0),
          m_nVisualEffect(0),
          m_nSteps(0),
          m_vPosition(0.0f, 0.0f, 0.0f)
    {
    }

    void ControlRingOut();

    CCreature* m_pCreature;                 // +0
    CObjectId m_oidSource;                  // +4
    int m_nRow;                             // +8, the row of the ring out effect
    float m_fDuration;                      // +12
    int m_nAnimation;                       // +16
    int m_nCameraBehavior;                  // +20
    int m_nVisualEffect;                    // +24
    float m_fTime;                          // +28
    int m_nSteps;                           // +32
    Vector m_vPosition;                     // +36
};

#endif
