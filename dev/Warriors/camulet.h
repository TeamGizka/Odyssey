#ifndef _CAMULET_H_
#define _CAMULET_H_

#include "exobase.h"

class CPlayerCreature;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CAmulet
//
//  The amulet of the player and the gems set in it: the declaration the
//  player creature needs (68 bytes).
///////////////////////////////////////////////////////////////////////////////

// the gem slots of the amulet
#define AMULET_NUM_PERMANENT_SLOTS  5
#define AMULET_NUM_OPEN_SLOTS       7

class CGem;

class CAmulet
{
public:
    CAmulet();
    virtual ~CAmulet();

    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    int GetGemCount(int nGem);
    int SetGem(CGem* pGem, int nSlot);
    void SubtractGemEffects();
    float AdjustDamage(float fDamage, unsigned char nDamageType);
    void AddPermanentGem(CGem* pGem);
    int GetMaxNumOpenSlots();
    int GetNumEmptySlots();
    void ResolveCombatGems(BOOL bEquip);
    void SetState(int nState);
    unsigned char GetState() { return m_nType; }
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    void AddGemEffects();
    void CrackGem(int);
    BOOL GetHealActive(unsigned char);
    BOOL GetShieldActive(unsigned char);

    BOOL m_bActive;                                     // +4
    CGem* m_pPermanentGems[AMULET_NUM_PERMANENT_SLOTS]; // +8
    CGem* m_pGems[AMULET_NUM_OPEN_SLOTS];               // +28
    CPlayerCreature* m_pPlayer;                         // +56
    unsigned char m_nType;                              // +60
    BOOL m_bChanged;                                    // +64
};

#endif
