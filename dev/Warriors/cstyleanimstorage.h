#ifndef _CSTYLEANIMSTORAGE_H_
#define _CSTYLEANIMSTORAGE_H_

#include "exobase.h"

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
    void SetNextMove(int nValue) { m_nNextMove = nValue; }
    int GetNextMove() { return m_nNextMove; }  // name inferred: getter of SetNextMove, no symbol in the Android or Mac builds
    void SetEffectDuration(float fValue) { m_fEffectDuration = fValue; }
    void SetEffectParameter(int nValue) { m_nEffectParameter = nValue; }
    void SetImpactCrust(int nValue) { m_nImpactCrust = nValue; }
    void SetImpactEffect(int nValue) { m_nImpactEffect = nValue; }
    void SetCrustEffect(int nValue) { m_nCrustEffect = nValue; }
    void SetBreaksSlam(int nValue) { m_bBreaksSlam = nValue; }
    void SetWeaponStreak(int nValue) { m_nWeaponStreak = nValue; }
    void SetReserved144(float fValue) { m_fReserved144 = fValue; }
    void SetReserved148(int nValue) { m_nReserved148 = nValue; }
    void SetReserved152(int nValue) { m_nReserved152 = nValue; }
    void SetUninterruptible(int nValue) { m_bUninterruptible = nValue; }
    void SetFixedSpeed(int nValue) { m_bFixedSpeed = nValue; }
    void SetReserved164(int nValue) { m_nReserved164 = nValue; }
    void SetReserved168(int nValue) { m_nReserved168 = nValue; }
    void SetHarmonicFinish(int nValue) { m_nHarmonicFinish = nValue; }
    void SetHarmonicSetup(int nValue) { m_nHarmonicSetup = nValue; }
    void SetHarmonicDuration(float fValue) { m_fHarmonicDuration = fValue; }
    void SetReserved184(int nValue) { m_nReserved184 = nValue; }
    void SetIgnoreTimeFactor(int nValue) { m_bIgnoreTimeFactor = nValue; }
    void SetCameraBehavior(int nValue) { m_nCameraBehavior = nValue; }
    void SetDamageReaction(int nValue) { m_nDamageReaction = nValue; }
    void SetKnockback(int nValue) { m_nKnockback = nValue; }
    int GetKnockback() { return m_nKnockback; }  // name inferred: getter of SetKnockback, no symbol in the Android or Mac builds
    // PC 0x0046A510
    ~CAnimMoveStorage() {}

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
    int m_nNextMove;                        // +112, -1 when the move ends a chain
    float m_fEffectDuration;                // +116
    int m_nEffectParameter;                 // +120
    int m_nImpactEffect;                    // +124
    int m_nImpactCrust;                     // +128
    int m_nCrustEffect;                     // +132
    BOOL m_bBreaksSlam;                      // +136
    int m_nWeaponStreak;                    // +140, the streak of the weapon during the move
    float m_fReserved144;                   // +144, not named yet
    int m_nReserved148;                     // +148, not named yet
    int m_nReserved152;                     // +152, not named yet
    BOOL m_bUninterruptible;                 // +156, no damage animation cuts it off
    BOOL m_bFixedSpeed;                      // +160, the style does not change the speed
    int m_nReserved164;                     // +164, not named yet
    int m_nReserved168;                     // +168, not named yet
    int m_nHarmonicFinish;                  // +172
    int m_nHarmonicSetup;                   // +176
    float m_fHarmonicDuration;              // +180
    int m_nReserved184;                     // +184, not named yet
    BOOL m_bIgnoreTimeFactor;                // +188
    int m_nCameraBehavior;                  // +192
    int m_nDamageReaction;                  // +196
    int m_nKnockback;                       // +200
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
    int LoadAnimArrayImage(unsigned char* pImage);
    BOOL DumpAnimArrayImage(const char*);
    int GetNumMoves() const { return m_nNumMoves; }

    CAnimMoveStorage* m_pMoves;             // +0
    int m_nNumMoves;                        // +4
    int m_nStyle;                           // +8
    BOOL m_bUseShared;                       // +12
};

#endif
