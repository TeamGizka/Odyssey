#ifndef _CCOMBAT_H_
#define _CCOMBAT_H_

#include "exobase.h"
#include "ccombatstyles.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"
#include "ccombatcd.h"

class CCombatInput;
class CCombatStyles;
class CCombatCD;
class CCutsceneMoveSystem;
class CPlayerCreature;

///////////////////////////////////////////////////////////////////////////////
//  CProbabilityModifiers
//
//  The modifiers of the decisions of the combat AI (12 bytes): a list for
//  each combat state, seven entries a row.
///////////////////////////////////////////////////////////////////////////////

// combataiprob.2da: a thousand row labels for each state
#define PROBABILITY_MODIFIER_STATES     6
#define PROBABILITY_MODIFIER_TARGETS    6
#define PROBABILITY_MODIFIER_STATE_ROWS 1000

class CProbabilityModifiers
{
public:
    ~CProbabilityModifiers() { m_lModifiers.SetSize(0); }

    void LoadProbabilityModifiers();
    int GetModifierPriority(int nState, int nRow);
    int GetModifierProbability(int nState, int nRow, int nTarget);

    CExoArrayList<CExoArrayList<int> > m_lModifiers; // +0
};

///////////////////////////////////////////////////////////////////////////////
//  CCombat
//
//  The combat system of the game (60 bytes): input, styles, weapon collision
//  and the cutscene moves.
///////////////////////////////////////////////////////////////////////////////

class CCombat
{
public:
    static const int LOG_ANIMATIONS;        // whether the animations played are written to the log
    CCombat();
    ~CCombat();

    void Update();
    void ResetCombatSystem();
    int GetSignalBlockBroken() { return m_bSignalBlockBroken; }
    BOOL CheckSelectNewTarget();
    // PC 0x0043F600
    void StopCollisionCheck(CObjectId oidAttacker) { m_pCombatCD->StopCollisionCheck(oidAttacker); }
    // PC 0x0043F410
    const char* GetMoveName(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveName(nAnimation, nStyle);
    }
    // PC 0x0043F4C0
    int GetMoveCrustEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveCrustEffect(nAnimation, nStyle);
    }
    // PC 0x0043F3C0
    void AddStuntModel(unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle))
        {
            m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nStuntModelCount++;
        }
    }
    // PC 0x0043F460
    const char* GetMoveSwingSound(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveSwingSound(nAnimation, nStyle);
    }
    // PC 0x0043F510
    int GetMoveWeaponStreak(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveWeaponStreak(nAnimation, nStyle);
    }
    // PC 0x0043F5B0
    int GetMoveFixedSpeed(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveFixedSpeed(nAnimation, nStyle);
    }
    // PC 0x0043F700
    int GetMoveIgnoreTimeFactor(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveIgnoreTimeFactor(nAnimation, nStyle);
    }
    // PC 0x0043F750
    int GetMoveCameraBehavior(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveCameraBehavior(nAnimation, nStyle);
    }
    void DisableCombatAI(int bDisable);

    // PC 0x0043F620
    void CollisionCheckAllInRange(CObjectId oidAttacker, int nAnimation, int nMove, unsigned int nStyle, unsigned char nStyleLevel) { m_pCombatCD->CollisionCheckAllInRange(oidAttacker, nAnimation, nMove, nStyle, nStyleLevel); }
    void GetReadyAnimInfo(int nRow, CExoString& sAnimation, float* pfSpeed, float* pfBlendTime, int* pnTransition);
    // PC 0x0043F560
    int GetMoveUninterruptible(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveUninterruptible(nAnimation, nStyle);
    }

    // PC 0x00423BC0
    int GetMoveNextMove(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveNextMove(nAnimation, nStyle);
    }
    int GetMoveType(int nAnimation, unsigned int nStyle);
    void DeactivatePlayerCombatAreas(int bStopFight);
    unsigned short GetCombatState();
    // PC 0x004367B0
    int GetMoveAIMoveType(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveAIMoveType(nAnimation, nStyle);
    }
    // PC 0x00436800
    int GetMoveHealthDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveHealthDamage(nAnimation, nStyle);
    }
    // PC 0x00436850
    float GetMoveMinRange(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveMinRange(nAnimation, nStyle);
    }
    // PC 0x004368B0
    float GetMoveMaxRange(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveMaxRange(nAnimation, nStyle);
    }
    float GetMoveAnimSpeed(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveAnimSpeed(nAnimation, nStyle);
    }
    int GetMoveRefractTime(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveRefractTime(nAnimation, nStyle);
    }
    int GetMoveTimeBuffer(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveTimeBuffer(nAnimation, nStyle);
    }
    int GetMove2DAEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMove2DAEffect(nAnimation, nStyle);
    }
    // PC 0x00423C10
    float GetMoveEffectDuration(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveEffectDuration(nAnimation, nStyle);
    }
    // PC 0x00423C70
    int GetMoveEffectParameter(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveEffectParameter(nAnimation, nStyle);
    }
    // PC 0x00423CC0
    int GetMoveBreaksSlam(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveBreaksSlam(nAnimation, nStyle);
    }
    // PC 0x00436910
    CStyleGroup* GetStyleGroup(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle);
    }
    unsigned int GetStyleNameStrRef(unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nNameStrRef : 0; }  // PC 0x0046B3A0
    unsigned int GetStyleDescriptionStrRef(unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nDescriptionStrRef : 0; }  // PC 0x0046B3E0
    CResRef& GetStyleIcon(unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_cIcon : m_pCombatStyles->m_cDefaultResRef; }  // PC 0x0046B420
    int GetStyleDuration(unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nDuration : 0; }
    void CombatCameraUpdate();
    void SelectNextCombatTarget(int bLeft);
    int GetNextTarget(class CCombatTargetInfo** ppTargets, int nNumTargets, int nCurrent, const Vector& vCenter, bool bClockwise, int bWideRange);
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
        return m_pCombatStyles->GetMoveSpellId(nAnimation, nStyle);
    }
    // PC 0x00444BE0
    int GetMoveChiDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveChiDamage(nAnimation, nStyle);
    }
    // PC 0x00444C30
    int GetMoveFocusDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveFocusDamage(nAnimation, nStyle);
    }
    // PC 0x004B6060
    int GetMoveHarmonicSetup(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHarmonicSetup : 0; }
    // PC 0x004B6010
    int GetMoveHarmonicFinish(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHarmonicFinish : 0; }
    // PC 0x00444C80
    int GetMoveDrunkDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveDrunkDamage(nAnimation, nStyle);
    }
    // PC 0x00444CD0
    int GetMoveEnergyDamage(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveEnergyDamage(nAnimation, nStyle);
    }
    // PC 0x00444D20
    int GetMoveHitSound(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveHitSound(nAnimation, nStyle);
    }
    // PC 0x00444D70
    int GetMoveImpactEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveImpactEffect(nAnimation, nStyle);
    }
    // PC 0x00444DC0
    int GetMoveImpactCrust(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveImpactCrust(nAnimation, nStyle);
    }
    // PC 0x00444E10
    int GetMoveActiveParts(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveActiveParts(nAnimation, nStyle);
    }
    int GetMoveDamageReaction(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveDamageReaction(nAnimation, nStyle);
    }
    int GetMoveKnockback(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveKnockback(nAnimation, nStyle);
    }
    // PC 0x00444E60
    const char* GetMoveImpactScript(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveImpactScript(nAnimation, nStyle);
    }

    int m_nReserved0;                       // +0, not named yet
    int m_nReserved4;                       // +4, not named yet
    CCombatInput* m_pCombatInput;           // +8
    CCombatStyles* m_pCombatStyles;         // +12
    CCombatStyles* GetCombatStyles() const { return m_pCombatStyles; }
    CCombatCD* m_pCombatCD;                 // +16
    CCutsceneMoveSystem* m_pCutsceneMoveSystem; // +20
    CCutsceneMoveSystem* GetCutsceneMoveSystem() { return m_pCutsceneMoveSystem; }
    CExoString m_sReserved24;               // +24, not named yet
    int m_nReserved36;                      // +36, not named yet
    int m_nMonitoredButton;                 // +40
    int m_bSignalBlockBroken;               // +44
    CProbabilityModifiers m_cProbabilityModifiers; // +48
};

#endif
