#ifndef _CCOMBAT_H_
#define _CCOMBAT_H_

#include "exobase.h"
#include "ccombatstyles.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"
#include "ccombatcd.h"
#include "crules.h"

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
    ~CProbabilityModifiers();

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
    CCombat();
    ~CCombat();

    void Update();
    void ResetCombatSystem();
    BOOL GetSignalBlockBroken() { return m_bSignalBlockBroken; }
    BOOL CheckSelectNewTarget();
    // PC 0x0043F3C0
    void AddStuntModel(unsigned int nStyle)
    {
        if (m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle))
        {
            m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle)->m_nStuntModelCount++;
        }
    }
    // PC 0x0043F410
    const char* GetMoveName(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveName(nAnimation, nStyle);
    }
    // PC 0x0043F460
    const char* GetMoveSwingSound(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveSwingSound(nAnimation, nStyle);
    }
    // PC 0x0043F4C0
    int GetMoveVisualEffectId(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveVisualEffectId(nAnimation, nStyle);
    }
    int GetContinuingAnimation(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
    }
    // PC 0x0043F510
    int GetMoveWeaponStreak(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveWeaponStreak(nAnimation, nStyle);
    }
    // PC 0x0043F560
    BOOL GetMoveGrabSuccess(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveGrabSuccess(nAnimation, nStyle);
    }
    // PC 0x0043F5B0
    BOOL GetMoveGrabFail(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveGrabFail(nAnimation, nStyle);
    }
    // PC 0x0043F600
    void StopCollisionCheck(CObjectId oidAttacker) { m_pCombatCD->StopCollisionCheck(oidAttacker); }
    // PC 0x0043F620
    void CollisionCheckAllInRange(CObjectId oidAttacker, int nAnimation, int nMove, unsigned int nStyle, unsigned char nStyleLevel) { m_pCombatCD->CollisionCheckAllInRange(oidAttacker, nAnimation, nMove, nStyle, nStyleLevel); }
    // PC 0x0043F650
    void GetReadyAnimInfo(int nRow, CExoString& sAnimation, float* pfSpeed, float* pfBlendTime, int* pnTransition)
    {
        g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetCExoStringEntry(nRow, READYANIMATIONS_COLUMN_NAME, &sAnimation);
        if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, READYANIMATIONS_COLUMN_ANIMSPEED, pfSpeed))
        {
            *pfSpeed = 1.0f;
        }
        if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, READYANIMATIONS_COLUMN_TRANSTIME, pfBlendTime))
        {
            *pfBlendTime = -1.0f;
        }
        if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetINTEntry(nRow, READYANIMATIONS_COLUMN_BACKUPANIM, pnTransition))
        {
            *pnTransition = -1;
        }
    }
    // PC 0x0043F700
    BOOL GetMovePlayFullSpeed(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMovePlayFullSpeed(nAnimation, nStyle);
    }
    // PC 0x0043F750
    int GetMoveCameraBehavior(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveCameraBehavior(nAnimation, nStyle);
    }
    void DisableCombatAI(BOOL bDisable);


    // PC 0x00423BC0
    int GetMoveEffectId(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveEffectId(nAnimation, nStyle);
    }
    int GetMoveType(int nAnimation, unsigned int nStyle);
    void DeactivatePlayerCombatAreas(BOOL bStopFight);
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
    BOOL GetMoveUnblockable(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveUnblockable(nAnimation, nStyle);
    }
    // PC 0x00436910
    CStyleGroup* GetStyleGroup(unsigned int nStyle)
    {
        return m_pCombatStyles->m_cStyleTree.GetStyleGroup(nStyle);
    }
    STRREF GetStyleNameStrRef(unsigned int nStyle) { return m_pCombatStyles->GetStyleNameStrRef(nStyle); }        // PC 0x0046B3A0
    STRREF GetStyleDescriptionStrRef(unsigned int nStyle) { return m_pCombatStyles->GetStyleDescriptionStrRef(nStyle); }        // PC 0x0046B3E0
    CResRef& GetStyleIcon(unsigned int nStyle) { return m_pCombatStyles->GetStyleIcon(nStyle); }  // PC 0x0046B420
    int GetStyleDuration(unsigned int nStyle) { return m_pCombatStyles->GetStyleDuration(nStyle); }
    void CombatCameraUpdate();
    void SelectNextCombatTarget(BOOL bLeft);
    int GetNextTarget(class CCombatTargetInfo** ppTargets, int nNumTargets, int nCurrent, const Vector& vCenter, bool bClockwise, BOOL bWideRange);
    void LoadYootles(int);
    float GetStyleHealRate(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleHealRate(nStyle);
    }
    float GetStyleChiHealCost(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleChiHealCost(nStyle);
    }
    int GetStyleWeaponCount(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleWeaponCount(nStyle);
    }
    CResRef& GetStyleWeapon(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleWeapon(nStyle);
    }
    int GetStyleSecondaryWeaponCount(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleSecondaryWeaponCount(nStyle);
    }
    CResRef& GetStyleSecondaryWeapon(unsigned int nStyle)
    {
        return m_pCombatStyles->GetStyleSecondaryWeapon(nStyle);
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
    // PC 0x004B6010
    int GetMoveSynergyPrestate(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nSynergyPrestate : 0; }
    // PC 0x004B6060
    int GetMoveSynergyStart(int nAnimation, unsigned int nStyle) { return m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_nSynergyStart : 0; }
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
    int GetMoveImpactVisualVFXId(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveImpactVisualVFXId(nAnimation, nStyle);
    }
    // PC 0x00444DC0
    int GetMoveImpactVisualEffectId(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveImpactVisualEffectId(nAnimation, nStyle);
    }
    // PC 0x00444E10
    int GetMoveActiveParts(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveActiveParts(nAnimation, nStyle);
    }
    int GetMoveKnockdownAvailable(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveKnockdownAvailable(nAnimation, nStyle);
    }
    int GetMoveKnockbackEffect(int nAnimation, unsigned int nStyle)
    {
        return m_pCombatStyles->GetMoveKnockbackEffect(nAnimation, nStyle);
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
    BOOL m_bSignalBlockBroken;               // +44
    CProbabilityModifiers m_cProbabilityModifiers; // +48
};

#endif
