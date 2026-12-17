#ifndef _CGAMEOPTIONS_H_
#define _CGAMEOPTIONS_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CGameOptions
//
//  The options of the game: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

#define GAMEOPTIONS_NUM_DIFFICULTIES    11

class CGameOptions
{
public:
    CGameOptions();

    void AddMGWeapon(int nWeapon);
    void SetCombatDifficulty(unsigned int nDifficulty);
    void RestoreCombatDifficulty();

    unsigned char m_pReserved0[64];         // +0, not named yet
    float m_afDamageGivenModifier[GAMEOPTIONS_NUM_DIFFICULTIES]; // +64
    unsigned char m_pReserved108[68];       // +108, not named yet
    unsigned long m_nCombatDifficulty;      // +176
    unsigned char m_pReserved180[32];       // +180, not named yet
    int m_bGore;                            // +212
};

#endif
