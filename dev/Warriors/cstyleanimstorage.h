#ifndef _CSTYLEANIMSTORAGE_H_
#define _CSTYLEANIMSTORAGE_H_

#include "exobase.h"

//
#define STYLEANIM_COLUMN_ANIM                       1
#define STYLEANIM_COLUMN_ANIM_SPEED                 2
#define STYLEANIM_COLUMN_MIN_RANGE                  3
#define STYLEANIM_COLUMN_MAX_RANGE                  4
#define STYLEANIM_COLUMN_HDAMAGE                    5
#define STYLEANIM_COLUMN_CDAMAGE                    6
#define STYLEANIM_COLUMN_FDAMAGE                    7
#define STYLEANIM_COLUMN_DDAMAGE                    8
#define STYLEANIM_COLUMN_EDAMAGE                    9
#define STYLEANIM_COLUMN_SWING_SOUND                10
#define STYLEANIM_COLUMN_HIT_SOUND                  11
#define STYLEANIM_COLUMN_ACTIVE_PARTS               12
#define STYLEANIM_COLUMN_AI_MOVE_TYPE               13
#define STYLEANIM_COLUMN_CONTINUE_ANIM              14
#define STYLEANIM_COLUMN_REFRACT_TIME               15
#define STYLEANIM_COLUMN_TIME_BUFFER                16
#define STYLEANIM_COLUMN_SPELL_ID                   17
#define STYLEANIM_COLUMN_IMPACT_SCRIPT              18
#define STYLEANIM_COLUMN_EFFECT_ID                  19
#define STYLEANIM_COLUMN_EFFECT_DURATION            20
#define STYLEANIM_COLUMN_EFFECT_PARAMETER           21
#define STYLEANIM_COLUMN_IMPACT_VISUAL_EFFECT_ID    22
#define STYLEANIM_COLUMN_IMPACT_VISUAL_VFX_ID       23
#define STYLEANIM_COLUMN_MOVE_VISUAL_EFFECT_ID      24
#define STYLEANIM_COLUMN_UNBLOCKABLE                25
#define STYLEANIM_COLUMN_WEAPON_STREAK              26
#define STYLEANIM_COLUMN_TRANS_TIME                 27
#define STYLEANIM_COLUMN_BLEND_TYPE                 28
#define STYLEANIM_COLUMN_START_FRAME                29
#define STYLEANIM_COLUMN_GRAB_SUCCESS               30
#define STYLEANIM_COLUMN_GRAB_FAIL                  31
#define STYLEANIM_COLUMN_GRAB_MONSTER               32
#define STYLEANIM_COLUMN_THROWN_ANIM                33
#define STYLEANIM_COLUMN_SYNERGY_PRESTATE           34
#define STYLEANIM_COLUMN_SYNERGY_START              35
#define STYLEANIM_COLUMN_SYNERGY_DURATION           36
#define STYLEANIM_COLUMN_SYNERGY_EFFECT             37
#define STYLEANIM_COLUMN_PLAY_FULL_SPEED            38
#define STYLEANIM_COLUMN_CAMERA_BEHAVIOR            39
#define STYLEANIM_COLUMN_KNOCKDOWN_AVAILABLE        40
#define STYLEANIM_COLUMN_KNOCKBACK_EFFECT           41

//
//
//
//
//
//

class CAnimMoveStorage
{
public:
    CAnimMoveStorage();
    void SetAnim(const CExoString& sAnim) { m_sAnim = sAnim; }
    void SetAnimSpeed(float fAnimSpeed) { m_fAnimSpeed = fAnimSpeed; }
    void SetMinRange(float fMinRange) { m_fMinRange = fMinRange; }
    void SetMaxRange(float fMaxRange) { m_fMaxRange = fMaxRange; }
    void SetHealthDamage(int nHealthDamage) { m_nHealthDamage = nHealthDamage; }
    void SetChiDamage(int nChiDamage) { m_nChiDamage = nChiDamage; }
    void SetFocusDamage(int nFocusDamage) { m_nFocusDamage = nFocusDamage; }
    void SetDrunkDamage(int nDrunkDamage) { m_nDrunkDamage = nDrunkDamage; }
    void SetEnergyDamage(int nEnergyDamage) { m_nEnergyDamage = nEnergyDamage; }
    void SetSwingSound(const CExoString& sSwingSound) { m_sSwingSound = sSwingSound; }
    const char* GetSwingSound() { return m_sSwingSound.CStr(); }
    void SetHitSound(int nHitSound) { m_nHitSound = nHitSound; }
    void SetActiveParts(int nActiveParts) { m_nActiveParts = nActiveParts; }
    void SetAIMoveType(int nAIMoveType) { m_nAIMoveType = nAIMoveType; }
    int GetAIMoveType() { return m_nAIMoveType; }
    void SetContinueAnim(int nContinueAnim) { m_nContinueAnim = nContinueAnim; }
    void SetRefractTime(int nRefractTime) { m_nRefractTime = nRefractTime; }
    void SetTimeBuffer(int nTimeBuffer) { m_nTimeBuffer = nTimeBuffer; }
    void SetSpellId(int nSpellId) { m_nSpellId = nSpellId; }
    void SetImpactScript(const CExoString& sImpactScript) { m_cImpactScript = sImpactScript; }
    const char* GetImpactScript() { return m_cImpactScript.GetResRefStr(); }
    void SetImpactScriptText(const CExoString& sImpactScript) { m_sImpactScript = sImpactScript; }
    void SetEffectId(int nEffectId) { m_nEffectId = nEffectId; }
    int GetEffectId() { return m_nEffectId; }
    void SetEffectDuration(float fEffectDuration) { m_fEffectDuration = fEffectDuration; }
    void SetEffectParameter(int nEffectParameter) { m_nEffectParameter = nEffectParameter; }
    void SetImpactVisualEffectId(int nImpactVisualEffectId) { m_nImpactVisualEffectId = nImpactVisualEffectId; }
    void SetImpactVisualVFXId(int nImpactVisualVFXId) { m_nImpactVisualVFXId = nImpactVisualVFXId; }
    void SetMoveVisualEffectId(int nMoveVisualEffectId) { m_nMoveVisualEffectId = nMoveVisualEffectId; }
    void SetUnblockable(BOOL bUnblockable) { m_bUnblockable = bUnblockable; }
    void SetWeaponStreak(BOOL bWeaponStreak) { m_bWeaponStreak = bWeaponStreak; }
    void SetTransitionTime(float fTransitionTime) { m_fTransitionTime = fTransitionTime; }
    void SetBlendType(int nBlendType) { m_nBlendType = nBlendType; }
    void SetStartFrame(int nStartFrame) { m_nStartFrame = nStartFrame; }
    void SetGrabSuccess(BOOL bGrabSuccess) { m_bGrabSuccess = bGrabSuccess; }
    void SetGrabFail(BOOL bGrabFail) { m_bGrabFail = bGrabFail; }
    void SetGrabMonster(int nGrabMonster) { m_nGrabMonster = nGrabMonster; }
    void SetThrownAnimation(int nThrownAnimation) { m_nThrownAnimation = nThrownAnimation; }
    void SetSynergyPrestate(int nSynergyPrestate) { m_nSynergyPrestate = nSynergyPrestate; }
    void SetSynergyStart(int nSynergyStart) { m_nSynergyStart = nSynergyStart; }
    void SetSynergyDuration(float fSynergyDuration) { m_fSynergyDuration = fSynergyDuration; }
    void SetSynergyEffect(int nSynergyEffect) { m_nSynergyEffect = nSynergyEffect; }
    void SetPlayFullSpeed(BOOL bPlayFullSpeed) { m_bPlayFullSpeed = bPlayFullSpeed; }
    void SetCameraBehavior(int nCameraBehavior) { m_nCameraBehavior = nCameraBehavior; }
    void SetKnockdownAvailable(int nKnockdownAvailable) { m_nKnockdownAvailable = nKnockdownAvailable; }
    void SetKnockbackEffect(int nKnockbackEffect) { m_nKnockbackEffect = nKnockbackEffect; }
    int GetKnockbackEffect() { return m_nKnockbackEffect; }
    //

    CExoString m_sAnim;                     // +0
    float m_fAnimSpeed;                     // +12
    float m_fMinRange;                      // +16
    float m_fMaxRange;                      // +20
    int m_nHealthDamage;                    // +24
    int m_nChiDamage;                       // +28
    int m_nFocusDamage;                     // +32
    int m_nDrunkDamage;                     // +36
    int m_nEnergyDamage;                    // +40
    CExoString m_sSwingSound;               // +44
    int m_nHitSound;                        // +56
    int m_nActiveParts;                     // +60
    int m_nAIMoveType;                      // +64
    int m_nContinueAnim;                    // +68
    int m_nRefractTime;                     // +72
    int m_nTimeBuffer;                      // +76
    int m_nSpellId;                         // +80
    CResRef m_cImpactScript;                // +84
    CExoString m_sImpactScript;             // +100
    int m_nEffectId;                        // +112
    float m_fEffectDuration;                // +116
    int m_nEffectParameter;                 // +120
    int m_nImpactVisualVFXId;               // +124
    int m_nImpactVisualEffectId;            // +128
    int m_nMoveVisualEffectId;              // +132
    BOOL m_bUnblockable;                    // +136
    BOOL m_bWeaponStreak;                   // +140
    float m_fTransitionTime;                // +144
    int m_nBlendType;                       // +148
    int m_nStartFrame;                      // +152
    BOOL m_bGrabSuccess;                    // +156
    BOOL m_bGrabFail;                       // +160
    int m_nGrabMonster;                     // +164
    int m_nThrownAnimation;                 // +168
    int m_nSynergyPrestate;                 // +172
    int m_nSynergyStart;                    // +176
    float m_fSynergyDuration;               // +180
    int m_nSynergyEffect;                   // +184
    BOOL m_bPlayFullSpeed;                  // +188
    int m_nCameraBehavior;                  // +192
    int m_nKnockdownAvailable;              // +196
    int m_nKnockbackEffect;                 // +200
};

//
//
//
//
//
//

class CStyleAnimStorage
{
public:
    CStyleAnimStorage(int nStyle, BOOL bUseShared);
    ~CStyleAnimStorage();

    CAnimMoveStorage* GetMoveByIndex(int nIndex);
    BOOL LoadAnimArrayImage(unsigned char* pImage);
    BOOL DumpAnimArrayImage(const char* szFileName);
    int GetNumMoves() const { return m_nNumMoves; }

    CAnimMoveStorage* m_pMoves;             // +0
    int m_nNumMoves;                        // +4
    int m_nStyle;                           // +8
    BOOL m_bUseShared;                      // +12
};

#endif
