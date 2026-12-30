#ifndef _CSTYLEANIMSTORAGE_H_
#define _CSTYLEANIMSTORAGE_H_

#include "exobase.h"

// Columns of a style's animation table (*as.2da)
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

///////////////////////////////////////////////////////////////////////////////
//  CAnimMoveStorage
//
//  One animation of a style (204 bytes): a row of the style's animation
//  table (the *as.2da columns), loaded from the animation array image.
///////////////////////////////////////////////////////////////////////////////

class CAnimMoveStorage
{
public:
    CAnimMoveStorage();
    void SetAnim(const CExoString& sValue) { m_sAnim = sValue; }
    void SetAnimSpeed(float fValue) { m_fAnimSpeed = fValue; }
    void SetMinRange(float fValue) { m_fMinRange = fValue; }
    void SetMaxRange(float fValue) { m_fMaxRange = fValue; }
    void SetHealthDamage(int nValue) { m_nHealthDamage = nValue; }
    void SetChiDamage(int nValue) { m_nChiDamage = nValue; }
    void SetFocusDamage(int nValue) { m_nFocusDamage = nValue; }
    void SetDrunkDamage(int nValue) { m_nDrunkDamage = nValue; }
    void SetEnergyDamage(int nValue) { m_nEnergyDamage = nValue; }
    void SetSwingSound(const CExoString& sValue) { m_sSwingSound = sValue; }
    const char* GetSwingSound() { return m_sSwingSound.CStr(); }
    void SetHitSound(int nValue) { m_nHitSound = nValue; }
    void SetActiveParts(int nValue) { m_nActiveParts = nValue; }
    void SetAIMoveType(int nValue) { m_nAIMoveType = nValue; }
    int GetAIMoveType() { return m_nAIMoveType; }  // name inferred: getter of SetAIMoveType, no symbol in the Android or Mac builds
    void SetContinueAnim(int nValue) { m_nContinueAnim = nValue; }
    void SetRefractTime(int nValue) { m_nRefractTime = nValue; }
    void SetTimeBuffer(int nValue) { m_nTimeBuffer = nValue; }
    void SetSpellId(int nValue) { m_nSpellId = nValue; }
    void SetImpactScript(const CExoString& sValue) { m_cImpactScript = sValue; }
    const char* GetImpactScript() { return m_cImpactScript.GetResRefStr(); }
    void SetReserved100(const CExoString& sValue) { m_sReserved100 = sValue; }
    void SetEffectId(int nValue) { m_nEffectId = nValue; }
    int GetEffectId() { return m_nEffectId; }  // name inferred: getter of SetEffectId, no symbol in the Android or Mac builds
    void SetEffectDuration(float fValue) { m_fEffectDuration = fValue; }
    void SetEffectParameter(int nValue) { m_nEffectParameter = nValue; }
    void SetImpactVisualEffectId(int nValue) { m_nImpactVisualEffectId = nValue; }
    void SetImpactVisualVFXId(int nValue) { m_nImpactVisualVFXId = nValue; }
    void SetMoveVisualEffectId(int nValue) { m_nMoveVisualEffectId = nValue; }
    void SetUnblockable(BOOL bValue) { m_bUnblockable = bValue; }
    void SetWeaponStreak(BOOL bValue) { m_bWeaponStreak = bValue; }
    void SetReserved144(float fValue) { m_fReserved144 = fValue; }
    void SetReserved148(int nValue) { m_nReserved148 = nValue; }
    void SetReserved152(int nValue) { m_nReserved152 = nValue; }
    void SetGrabSuccess(BOOL bValue) { m_bGrabSuccess = bValue; }
    void SetGrabFail(BOOL bValue) { m_bGrabFail = bValue; }
    void SetReserved164(int nValue) { m_nReserved164 = nValue; }
    void SetReserved168(int nValue) { m_nReserved168 = nValue; }
    void SetSynergyPrestate(int nValue) { m_nSynergyPrestate = nValue; }
    void SetSynergyStart(int nValue) { m_nSynergyStart = nValue; }
    void SetSynergyDuration(float fValue) { m_fSynergyDuration = fValue; }
    void SetReserved184(int nValue) { m_nReserved184 = nValue; }
    void SetPlayFullSpeed(int nValue) { m_bPlayFullSpeed = nValue; }
    void SetCameraBehavior(int nValue) { m_nCameraBehavior = nValue; }
    void SetKnockdownAvailable(int nValue) { m_nKnockdownAvailable = nValue; }
    void SetKnockbackEffect(int nValue) { m_nKnockbackEffect = nValue; }
    int GetKnockbackEffect() { return m_nKnockbackEffect; }  // name inferred: getter of SetKnockbackEffect, no symbol in the Android or Mac builds
    // PC 0x0046A510: the destructor is the compiler's own

    CExoString m_sAnim;                     // +0, anim
    float m_fAnimSpeed;                     // +12, animspeed
    float m_fMinRange;                      // +16, minrange
    float m_fMaxRange;                      // +20, maxrange
    int m_nHealthDamage;                    // +24, hdamage
    int m_nChiDamage;                       // +28, cdamage
    int m_nFocusDamage;                     // +32, fdamage
    int m_nDrunkDamage;                     // +36, ddamage
    int m_nEnergyDamage;                    // +40, edamage
    CExoString m_sSwingSound;               // +44, swingsound
    int m_nHitSound;                        // +56, hitsound
    int m_nActiveParts;                     // +60, activeparts
    int m_nAIMoveType;                      // +64, aimovetype
    int m_nContinueAnim;                    // +68, continueanim
    int m_nRefractTime;                     // +72, refracttime
    int m_nTimeBuffer;                      // +76, timebuffer
    int m_nSpellId;                         // +80, spellid
    CResRef m_cImpactScript;                // +84, impactscript
    CExoString m_sReserved100;              // +100, not named yet
    int m_nEffectId;                        // +112, -1 when the move ends a chain
    float m_fEffectDuration;                // +116
    int m_nEffectParameter;                 // +120
    int m_nImpactVisualVFXId;                    // +124
    int m_nImpactVisualEffectId;                     // +128
    int m_nMoveVisualEffectId;                     // +132
    BOOL m_bUnblockable;                      // +136
    BOOL m_bWeaponStreak;                   // +140, the streak of the weapon during the move
    float m_fReserved144;                   // +144, not named yet
    int m_nReserved148;                     // +148, not named yet
    int m_nReserved152;                     // +152, not named yet
    BOOL m_bGrabSuccess;                 // +156, no damage animation cuts it off
    BOOL m_bGrabFail;                      // +160, the style does not change the speed
    int m_nReserved164;                     // +164, not named yet
    int m_nReserved168;                     // +168, not named yet
    int m_nSynergyPrestate;                  // +172
    int m_nSynergyStart;                   // +176
    float m_fSynergyDuration;              // +180
    int m_nReserved184;                     // +184, not named yet
    BOOL m_bPlayFullSpeed;                // +188
    int m_nCameraBehavior;                  // +192
    int m_nKnockdownAvailable;                  // +196
    int m_nKnockbackEffect;                       // +200
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleAnimStorage
//
//  The animations of a style; a style that uses the shared animations
//  numbers its own after them.
///////////////////////////////////////////////////////////////////////////////

class CStyleAnimStorage
{
public:
    CStyleAnimStorage(int nStyle, BOOL bUseShared);
    ~CStyleAnimStorage();

    CAnimMoveStorage* GetMoveByIndex(int nIndex);
    BOOL LoadAnimArrayImage(unsigned char* pImage);
    BOOL DumpAnimArrayImage(const char*);
    int GetNumMoves() const { return m_nNumMoves; }

    CAnimMoveStorage* m_pMoves;             // +0
    int m_nNumMoves;                        // +4
    int m_nStyle;                           // +8
    BOOL m_bUseShared;                       // +12
};

#endif
