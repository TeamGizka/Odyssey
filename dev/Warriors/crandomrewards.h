#ifndef _CRANDOMREWARDS_H_
#define _CRANDOMREWARDS_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CRandomRewards
//
//  What a creature leaves behind when it is defeated.
///////////////////////////////////////////////////////////////////////////////

class CRandomRewards
{
public:
    CRandomRewards();

    CExoString m_sTreasureTable;            // +0
    int m_nXP;                              // +12
    int m_nSilver;                          // +16
    int m_nTreasure;                        // +20
    int m_nReserved24;                      // +24, not named yet
    CExoString m_sPowerUpClass;             // +28
    int m_nPowerUpChance;                   // +40
    int m_nWeight;                          // +44
    int m_nRefresh;                         // +48
    int m_nVictoryAnimation;                // +52
    int m_nVictoryMusic;                    // +56
    int m_bWeightOverride;                  // +60
    int m_bActive;                          // +64
};

#endif
