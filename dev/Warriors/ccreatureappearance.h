#ifndef _CCREATUREAPPEARANCE_H_
#define _CCREATUREAPPEARANCE_H_

#include "exobase.h"
#include "exoresman.h"

class CAnimBaseHead;
class CAurObject;

//
#define SKELETON_TYPE_NONE                  -1
#define SKELETON_TYPE_HUMAN                 0
#define SKELETON_TYPE_GOLEM                 1
#define SKELETON_TYPE_RAT                   2
#define SKELETON_TYPE_TOAD                  3
#define SKELETON_TYPE_ELEPHANT              4
#define SKELETON_TYPE_BULL                  5
#define SKELETON_TYPE_HORSE                 6
#define SKELETON_TYPE_FOX                   7
#define SKELETON_TYPE_DWELLER               8

//
//
//
//

class CCreatureAppearance
{
public:
    static const unsigned char CREATURE_APPEARANCE_INVALID_BYTE;
    static const unsigned short CREATURE_APPEARANCE_INVALID_WORD;

    CCreatureAppearance(CAnimBaseHead* pAnimBase);
    ~CCreatureAppearance() {}

    BOOL EnableHalfShadows();
    BOOL EnableFullShadows();
    CAurObject* GetCameraFollowPart();
    float GetHeight();
    void SetSkeletonType(const CExoString& sSkeleton);
    BOOL CreateSpawnCrust(int nAppearance);
    BOOL InitShadowSets(int nAppearance);
    BOOL CreateBodyAppearance(int nAppearance);
    BOOL CreateHeadAppearance(int nHead, BOOL bRandom);
    float GetHeadHeightOffset();
    CAnimBaseHead* GetAnimBase() { return m_pAnimBase; }
    int GetAppearance() { return m_nAppearance; }
    int GetHeadAppearance() { return m_nHeadAppearance; }
    int GetSkeletonType() { return m_nSkeletonType; }

    CAnimBaseHead* m_pAnimBase;             // +0
    int m_nAppearance;                      // +4
    int m_nHeadAppearance;                  // +8
    BOOL m_bBodyChanged;                    // +12
    float m_fVisualEffectScale;             // +16
    CResRef m_cSkeleton;                    // +20
    BOOL m_bFullShadows;                    // +36
    int m_nSkeletonRow;                     // +40
    int GetSkeletonRow() { return m_nSkeletonRow; }
    int m_nSpawnCrust;                      // +44
    float m_fDriveAcceleration;             // +48
    float m_fRunSpeed;                      // +52
    float m_fDriveMaxSpeed;                 // +56
    float m_fBaseDriveMaxSpeed;             // +60
    float m_fDriveAnimSneak;                // +64
    float m_fDriveAnimWalk;                 // +68
    float GetDriveAnimWalk() { return m_fDriveAnimWalk; }
    float m_fDriveAnimJog;                  // +72
    float m_fDriveAnimRun;                  // +76
    float GetDriveAnimRun() { return m_fDriveAnimRun; }
    int m_nSpinRate;                        // +80
    int m_nSkeletonType;                    // +84
    unsigned long m_nAnimModFlags;          // +88
    unsigned long m_nAnimGroupsBlocked;     // +92
    float m_fAnimationScale;                // +96
    BOOL m_bPlayDamageAnimations;           // +100
    CExoString GetFloatyHook() { return m_sFloatyHook; } // PC 0x0046F0C0
    CExoString m_sFloatyHook;               // +104
    BOOL m_bEvadeAI;                        // +116
};

#endif
