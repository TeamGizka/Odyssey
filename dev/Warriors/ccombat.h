#ifndef _CCOMBAT_H_
#define _CCOMBAT_H_

#include "exobase.h"
#include "ccombatstyles.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"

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
    // PC 0x004367B0
    int GetMoveAIMoveType(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nAIMoveType;
        }
        return 0;
    }
    // PC 0x00436800
    int GetMoveHealthDamage(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nHealthDamage;
        }
        return 0;
    }
    // PC 0x00436850
    float GetMoveMinRange(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_fMinRange;
        }
        return 0.0f;
    }
    // PC 0x004368B0
    float GetMoveMaxRange(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_fMaxRange;
        }
        return 0.0f;
    }
    float GetMoveAnimSpeed(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_fAnimSpeed;
        }
        return 0.0f;
    }
    int GetMoveRefractTime(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nRefractTime;
        }
        return 0;
    }
    int GetMoveTimeBuffer(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nTimeBuffer;
        }
        return 0;
    }
    int GetMove2DAEffect(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nNextMove;
        }
        return 0;
    }
    // PC 0x00423C10
    float GetMoveEffectDuration(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_fEffectDuration;
        }
        return 0.0f;
    }
    // PC 0x00423C70
    int GetMoveEffectParameter(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nEffectParameter;
        }
        return 0;
    }
    // PC 0x00423CC0
    int GetMoveBreaksSlam(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_bBreaksSlam;
        }
        return 0;
    }
    // PC 0x00436910
    CStyleGroup* GetStyleGroup(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle);
    }
    unsigned int GetStyleNameStrRef(unsigned int nStyle);
    unsigned int GetStyleDescriptionStrRef(unsigned int nStyle);
    CResRef& GetStyleIcon(unsigned int nStyle);
    int GetStyleDuration(unsigned int nStyle);
    float GetStyleHealRate(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_fHealRate : 0.0f;
    }
    float GetStyleChiHealCost(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_fChiHealCost : 0.0f;
    }
    int GetStyleWeaponCount(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nWeaponCount : 0;
    }
    CResRef& GetStyleWeapon(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_cWeapon : m_pCombatStyles->m_cDefaultResRef;
    }
    int GetStyleSecondaryWeaponCount(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nSecondaryWeaponCount : 0;
    }
    CResRef& GetStyleSecondaryWeapon(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_cSecondaryWeaponModel : m_pCombatStyles->m_cDefaultResRef;
    }
    // PC 0x00436940
    int GetMoveSpellId(int nAnimation, unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) != NULL)
        {
            return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_pAnimStorage->GetMoveByIndex(nAnimation)->m_nSpellId;
        }
        return 0;
    }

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
