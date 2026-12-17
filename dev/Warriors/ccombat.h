#ifndef _CCOMBAT_H_
#define _CCOMBAT_H_

#include "exobase.h"

class CCombatInput;
class CCombatStyles;
class CCombatCollisionManager;
class CCutsceneMoveSystem;

///////////////////////////////////////////////////////////////////////////////
//  CCombat
//
//  The combat system of the game (60 bytes): input, styles, weapon collision
//  and the cutscene moves.
///////////////////////////////////////////////////////////////////////////////

class CCombat
{
public:
    CCombat();
    ~CCombat();

    int GetMoveCrustEffect(int nAnimation, unsigned int nStyle);
    void DisableCombatAI(int bDisable);
    int GetMoveBlockAmount(int nAnimation, unsigned int nStyle);
    BOOL IsStyleHidden(unsigned int nStyle);
    int GetMoveType(int nAnimation, unsigned int nStyle);
    void DeactivatePlayerCombatAreas(int bAll);

    unsigned char m_pReserved0[8];          // +0, not named yet
    CCombatInput* m_pCombatInput;           // +8
    CCombatStyles* m_pCombatStyles;         // +12
    CCombatCollisionManager* m_pCollisionManager; // +16
    CCutsceneMoveSystem* m_pCutsceneMoveSystem; // +20
    CExoString m_sReserved24;               // +24, not named yet
    unsigned char m_pReserved36[4];         // +36, not named yet
    int m_nMonitoredButton;                 // +40
    int m_bSignalBlockBroken;               // +44
    unsigned char m_pReserved48[12];        // +48, not named yet
};

#endif
