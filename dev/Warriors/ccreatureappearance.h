#ifndef _CCREATUREAPPEARANCE_H_
#define _CCREATUREAPPEARANCE_H_

#include "exobase.h"
#include "exoresman.h"

class CAnimBaseHead;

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
    int GetCameraFollowPart();
    float GetHeight();
    void SetSkeletonType(const CExoString& sSkeleton);
    BOOL CreateSpawnCrust(int bCreate);
    int InitShadowSets(int bFull);
    int CreateBodyAppearance(int nAppearance);
    int CreateHeadAppearance(int nAppearance, int nHead);
    float GetHeadHeightOffset();

    CAnimBaseHead* m_pAnimBase;             // +0
    int m_nAppearance;                      // +4
    unsigned char m_pReserved8[12];         // +8, not named yet
    CResRef m_cSkeleton;                    // +20
    unsigned char m_pReserved36[16];        // +36, not named yet
    float m_fRunSpeed;                      // +52
    unsigned char m_pReserved56[8];         // +56, not named yet
    float m_fCombatSlowSpeed;               // +64
    float m_fWalkSpeed;                     // +68
    float m_fInjuredSpeed;                  // +72
    float m_fCombatRunSpeed;                // +76
    int m_nReserved80;                      // +80, not named yet
    int m_bNoCombatWalk;                    // +84
    unsigned long m_nAnimModFlags;          // +88
    unsigned long m_nAnimGroupsBlocked;     // +92
    unsigned char m_pReserved96[8];         // +96, not named yet
    CExoString m_sSkeletonType;             // +104
    unsigned char m_pReserved116[4];        // +116, not named yet
};

#endif
