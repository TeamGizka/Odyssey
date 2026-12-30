#ifndef _CRANDOMREWARDS_H_
#define _CRANDOMREWARDS_H_

#include "exobase.h"

class C2DA;
class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CRandomRewards
//
//  What a creature leaves behind when it is defeated.
///////////////////////////////////////////////////////////////////////////////

class CRandomRewards
{
public:
    // PC 0x00479FC0
    CRandomRewards()
    {
        m_nRefresh = 1;
        m_bActive = TRUE;
        m_nVictoryAnimation = -2;
        m_nVictoryMusic = -2;
        m_nWeight = 0;
        m_bWeightOverride = FALSE;
    }
    ~CRandomRewards() {}

    int GivePlayerSilver(int nWeight);
    int GivePlayerXP(int nWeight);
    void Load(C2DA* p2DA, const CExoString& sRow);
    int CreateTreasure(int nWeight, CGameObject* pObject);
    void CreatePowerup(CGameObject* pObject);
    void DoRewardPass(CGameObject* pObject, int nWeight, BOOL bScripted);
    void Load(CGameObject* pObject);

    CExoString m_sTreasureTable;            // +0
    int m_nXP;                              // +12
    int m_nSilver;                          // +16
    int m_nTreasure;                        // +20
    int m_nMaxItem;                         // +24
    CExoString m_sPowerUpClass;             // +28
    int m_nPowerUpChance;                   // +40
    int m_nWeight;                          // +44
    int m_nRefresh;                         // +48
    int m_nVictoryAnimation;                // +52
    int m_nVictoryMusic;                    // +56
    BOOL m_bWeightOverride;                  // +60
    BOOL m_bActive;                          // +64
};

#endif
