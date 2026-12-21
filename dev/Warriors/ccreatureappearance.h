#ifndef _CCREATUREAPPEARANCE_H_
#define _CCREATUREAPPEARANCE_H_

#include "exobase.h"
#include "exoresman.h"

class CAnimBaseHead; class CAurObject;

///////////////////////////////////////////////////////////////////////////////
//  CCreatureAppearance
//
//  The appearance of a creature: models, skeleton and shadows (120 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCreatureAppearance
{
public:
    CCreatureAppearance(CAnimBaseHead* pAnimBase);

    int EnableHalfShadows();
    int EnableFullShadows();
    CAurObject* GetCameraFollowPart();
    float GetHeight();
    void SetSkeletonType(const CExoString& sSkeleton);
    BOOL CreateSpawnCrust(int bCreate);
    int InitShadowSets(int bFull);
    int CreateBodyAppearance(int nAppearance);
    int CreateHeadAppearance(int nAppearance, int nHead);
    float GetHeadHeightOffset();

    CAnimBaseHead* m_pAnimBase;             // +0
    int m_nAppearance;                      // +4
    int m_nHeadAppearance; int m_nReserved12; // +8, +12 not named yet
    float m_fVisualEffectScale;             // +16
    CResRef m_cSkeleton;                    // +20
    int m_bFullShadows;                     // +36
    int m_nSkeletonRow;                     // +40, the row of the bone names
    int m_nSpawnCrust;                      // +44, -1 without one
    float m_fRunAcceleration;               // +48
    float m_fRunSpeed;                      // +52
    float m_fReserved56; float m_fReserved60; // +56, +60 not named yet
    float m_fCombatSlowSpeed;               // +64
    float m_fWalkSpeed;                     // +68
    float m_fInjuredSpeed;                  // +72
    float m_fCombatRunSpeed;                // +76
    int m_nSpinRate;                        // +80, degrees a second
    int m_bNoCombatWalk;                    // +84
    unsigned long m_nAnimModFlags;          // +88
    unsigned long m_nAnimGroupsBlocked;     // +92
    float m_fAnimationScale; int m_nReserved100; // +96, +100 not named yet
    CExoString m_sSkeletonType;             // +104
    int m_bCanSkipBlock;                    // +116
};

#endif
