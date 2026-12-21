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
    void ResetCombatSystem(); int GetSignalBlockBroken() { return m_bSignalBlockBroken; }
    BOOL CheckSelectNewTarget();
    // PC 0x0043F600
    void StopCollisionCheck(CObjectId oidAttacker) { m_pCombatCD->StopCollisionCheck(oidAttacker); }
    // PC 0x0043F410
    const char* GetMoveName(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_sAnim.CStr() : NULL;
    }
    // PC 0x0043F4C0
    int GetMoveCrustEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nCrustEffect : 0;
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
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetSwingSound() : NULL;
    }
    // PC 0x0043F510
    int GetMoveWeaponStreak(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nWeaponStreak : 0;
    }
    // PC 0x0043F5B0
    int GetMoveFixedSpeed(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_bFixedSpeed : 0;
    }
    // PC 0x0043F700
    int GetMoveIgnoreTimeFactor(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_bIgnoreTimeFactor : 0;
    }
    // PC 0x0043F750
    int GetMoveCameraBehavior(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nCameraBehavior : 0;
    }
    void DisableCombatAI(int bDisable);

    // PC 0x0043F620
    void CollisionCheckAllInRange(CObjectId oidAttacker, int nAnimation, int nMove, unsigned int nStyle, unsigned char nStyleLevel) { m_pCombatCD->CollisionCheckAllInRange(oidAttacker, nAnimation, nMove, nStyle, nStyleLevel); }
    void GetReadyAnimInfo(int nRow, CExoString& sAnimation, float* pfSpeed, float* pfBlendTime, int* pnTransition);
    // PC 0x0043F560
    int GetMoveUninterruptible(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_bUninterruptible : 0;
    }

    // PC 0x00423BC0
    int GetMoveNextMove(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nNextMove : 0;
    }
    int GetMoveType(int nAnimation, unsigned int nStyle);
    void DeactivatePlayerCombatAreas(int bStopFight);
    unsigned short GetCombatState();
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
    int GetStyleDuration(unsigned int nStyle); void CombatCameraUpdate(); void SelectNextCombatTarget(int bLeft); int GetNextTarget(class CCombatTargetInfo** ppTargets, int nNumTargets, int nCurrent, const Vector& vCenter, bool bClockwise, int bWideRange);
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
    // PC 0x004B6060
    int GetMoveHarmonicSetup(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHarmonicSetup : 0; }
    // PC 0x004B6010
    int GetMoveHarmonicFinish(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nHarmonicFinish : 0; }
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
        return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->GetImpactScript() : NULL;
    }

    int m_nReserved0;                       // +0, not named yet
    int m_nReserved4;                       // +4, not named yet
    CCombatInput* m_pCombatInput;           // +8
    CCombatStyles* m_pCombatStyles; CCombatStyles* GetCombatStyles() const { return m_pCombatStyles; }         // +12
    CCombatCD* m_pCombatCD;                 // +16
    CCutsceneMoveSystem* m_pCutsceneMoveSystem; CCutsceneMoveSystem* GetCutsceneMoveSystem() { return m_pCutsceneMoveSystem; } // +20
    CExoString m_sReserved24;               // +24, not named yet
    int m_nReserved36;                      // +36, not named yet
    int m_nMonitoredButton;                 // +40
    int m_bSignalBlockBroken;               // +44
    CProbabilityModifiers m_cProbabilityModifiers; // +48
};

#endif
