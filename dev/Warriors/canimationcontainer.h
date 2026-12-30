#ifndef _CANIMATIONCONTAINER_H_
#define _CANIMATIONCONTAINER_H_

#include "exobase.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CAnimationContainer
//
//  The table of the animations (animations.2da), 20 bytes.
///////////////////////////////////////////////////////////////////////////////

#define ANIMATION_PRIORITY_DEATH    13

struct CAnimationStruct
{
    // PC 0x00404E70
    CAnimationStruct() {}

    CExoString m_sName;                     // +0
    float m_fSpeed;                         // +12
    float m_fTransTime;                     // +16
    int m_nNeutralVersion;                  // +20, what plays instead in the neutral combat walk
    int m_nInjuredVersion;                  // +24, what plays instead when badly injured
    int m_nPriorityType;                    // +28
    BOOL m_bLooping;                         // +32
    BOOL m_bNoLookAt;                        // +36
    BOOL m_bMale;                            // +40
    BOOL m_bFemale;                          // +44
    int m_nReserved48;                      // +48, not named yet
    int m_nModFlags;                        // +52
    int m_nNextModification;                // +56
    int m_nNextTwitchAnim;                  // +60
    float m_fTwitchWeight;                  // +64
    BOOL m_bTwitchOverplayed;                // +68
    float m_fMoveSpeedFactor;               // +72
    BOOL m_bIgnoreWalkmesh;                  // +76
};

struct CTwitchGroupStruct
{
    int m_nGroup;                           // +0
    float m_fTotalWeight;                   // +4
    int m_nFirstAnim;                       // +8
};

class CAnimationContainer
{
public:
    CAnimationContainer();
    ~CAnimationContainer();

    void Load();

    BOOL GetTwitchOverplayed(int nAnimation);
    void SetTwitchOverplayed(int nAnimation, BOOL bOverplayed);

    int ConvertAnimVersion(int nAnimation, CCreature* pCreature);
    CExoString& GetAnimName(int nAnimation, CCreature* pCreature);
    float GetAnimSpeed(int nAnimation, CCreature* pCreature);
    float GetTransTime(int nAnimation, CCreature* pCreature);
    int GetPriorityType(int nAnimation, CCreature* pCreature);
    BOOL GetLooping(int nAnimation, CCreature* pCreature);
    BOOL GetNoLookAt(int nAnimation, CCreature* pCreature);
    BOOL GetIgnoreWalkmesh(int nAnimation, CCreature* pCreature);
    int GetNextModification(int nAnimation, CCreature* pCreature);
    int GetModFlags(int nAnimation, CCreature* pCreature);
    int GetNextTwitchAnim(int nAnimation, CCreature* pCreature);
    float GetTwitchWeight(int nAnimation, CCreature* pCreature);
    float GetMoveSpeedFactor(int nAnimation, CCreature* pCreature);
    BOOL GetMale(int nAnimation, CCreature* pCreature);
    BOOL GetFemale(int nAnimation, CCreature* pCreature);

    CAnimationStruct* m_pAnimations;        // +0
    int m_nNumAnimations;                   // +4
    CExoArrayList<CTwitchGroupStruct> m_lTwitchGroups; // +8
};

#endif
