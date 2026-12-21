#ifndef _CCOMBAT_H_
#define _CCOMBAT_H_

#include "exobase.h"
#include "ccombatstyles.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"

class CCombatInput;
class CCombatStyles;
class CCombatCD;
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
    void DeactivatePlayerCombatAreas(int bAll); unsigned short GetCombatState();
    // PC 0x004367B0
    int GetMoveAIMoveType(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nAIMoveType : 0;
    }
    // PC 0x00436800
    int GetMoveHealthDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHealthDamage : 0;
    }
    // PC 0x00436850
    float GetMoveMinRange(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_fMinRange : 0.0f;
    }
    // PC 0x004368B0
    float GetMoveMaxRange(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_fMaxRange : 0.0f;
    }
    float GetMoveAnimSpeed(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_fAnimSpeed : 0.0f;
    }
    int GetMoveRefractTime(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nRefractTime : 0;
    }
    int GetMoveTimeBuffer(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nTimeBuffer : 0;
    }
    int GetMove2DAEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nNextMove : 0;
    }
    // PC 0x00423C10
    float GetMoveEffectDuration(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_fEffectDuration : 0.0f;
    }
    // PC 0x00423C70
    int GetMoveEffectParameter(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nEffectParameter : 0;
    }
    // PC 0x00423CC0
    int GetMoveBreaksSlam(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_bBreaksSlam : 0;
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
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nSpellId : 0;
    }
    // PC 0x00444BE0
    int GetMoveChiDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nChiDamage : 0;
    }
    // PC 0x00444C30
    int GetMoveFocusDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nFocusDamage : 0;
    }
    // PC 0x00444C80
    int GetMoveDrunkDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nDrunkDamage : 0;
    }
    // PC 0x00444CD0
    int GetMoveEnergyDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nEnergyDamage : 0;
    }
    // PC 0x00444D20
    int GetMoveHitSound(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHitSound : 0;
    }
    // PC 0x00444D70
    int GetMoveImpactEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nImpactEffect : 0;
    }
    // PC 0x00444DC0
    int GetMoveImpactCrust(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nImpactCrust : 0;
    }
    // PC 0x00444E10
    int GetMoveActiveParts(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nActiveParts : 0;
    }
    int GetMoveDamageReaction(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nDamageReaction : 0;
    }
    int GetMoveKnockback(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nKnockback : 0;
    }
    // PC 0x00444E60
    const char* GetMoveImpactScript(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_cImpactScript.GetResRefStr() : NULL;
    }

    unsigned char m_pReserved0[8];          // +0, not named yet
    CCombatInput* m_pCombatInput;           // +8
    CCombatStyles* m_pCombatStyles;         // +12
    CCombatCD* m_pCombatCD;                 // +16
    CCutsceneMoveSystem* m_pCutsceneMoveSystem; // +20
    CExoString m_sReserved24;               // +24, not named yet
    unsigned char m_pReserved36[4];         // +36, not named yet
    int m_nMonitoredButton;                 // +40
    int m_bSignalBlockBroken;               // +44
    unsigned char m_pReserved48[12];        // +48, not named yet
};

#endif
