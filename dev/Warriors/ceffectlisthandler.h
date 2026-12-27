#ifndef _CEFFECTLISTHANDLER_H_
#define _CEFFECTLISTHANDLER_H_

#include "exobase.h"

class CGameObject;
class CGameEffect;

///////////////////////////////////////////////////////////////////////////////
//  CGameEffectApplierRemover
//
//  What applies, removes and pulses the effects of game objects.
///////////////////////////////////////////////////////////////////////////////

class CGameEffectApplierRemover
{
public:
    CGameEffectApplierRemover() {}
    virtual ~CGameEffectApplierRemover() {}

    virtual void InitializeEffects() = 0;
    virtual int OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame) = 0;
    virtual int OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect) = 0;
    virtual int OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect) = 0;
};

///////////////////////////////////////////////////////////////////////////////
//  CEffectListHandler
//
//  The table of effect handlers: one apply, remove and pulse function per
//  effect type (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CEffectListHandler : public CGameEffectApplierRemover
{
public:
    // What a handler tells its caller to do with the effect
    static const int STORE_EFFECT;
    static const int DELETE_EFFECT;

    // The effect types
    static const int EFFECT_INVALIDEFFECT;
    static const int EFFECT_AREAEFFECT;
    static const int EFFECT_ARMOR;
    static const int EFFECT_DAMAGEOVERTIME;
    static const int EFFECT_DEATH;
    static const int EFFECT_DEBILITATION;
    static const int EFFECT_EFFECTOVERTIME;
    static const int EFFECT_KNOCKBACK;
    static const int EFFECT_ABILITYINCREASE;
    static const int EFFECT_ABILITYDECREASE;
    static const int EFFECT_MOVEMENTSPEEDINCREASE;
    static const int EFFECT_MOVEMENTSPEEDDECREASE;
    static const int EFFECT_LINKEFFECTS;
    static const int EFFECT_EFFECT_ICON;
    static const int EFFECT_RESURRECTION;
    static const int EFFECT_STATBATTERY;
    static const int EFFECT_STATMODIFY;
    static const int EFFECT_STATTRANSFER;
    static const int EFFECT_TRANSFORM;
    static const int EFFECT_TRANSFORMATION;
    static const int EFFECT_COUNTDOWNEFFECT;
    static const int EFFECT_FLOATY;
    static const int EFFECT_STATMODIFYBASE;
    static const int EFFECT_DECAPITATION;
    static const int EFFECT_DYING;
    static const int EFFECT_EVADE;
    static const int EFFECT_TRANSFORMED;
    static const int EFFECT_VIRALEFFECT;
    static const int EFFECT_MODINTIMIDATE;
    static const int EFFECT_MODINTUITION;
    static const int EFFECT_MODCHARM;
    static const int EFFECT_RINGOUT;
    static const int EFFECT_CONFUSION;
    static const int EFFECT_MODSTATOVERTIME;
    static const int EFFECT_STYLEDESCRIPTORMOD;
    static const int EFFECT_MULTIPLEEFFECT;
    static const int EFFECT_MODSTYLETYPEDAMAGE;
    static const int EFFECT_RELEASEPOWERUP;
    static const int EFFECT_CHICHARGED;
    static const int EFFECT_ADDFOCUSPACKET;
    static const int EFFECT_STEALTH;
    static const int EFFECT_DELAYEDEFFECT;
    static const int EFFECT_CRUSTEFFECT;
    static const int EFFECT_STATBATTERYPROJECTILE;
    static const int EFFECT_TEXTUREREPLACE;
    static const int EFFECT_ADDFOCUSDAMAGEBONUS;
    static const int EFFECT_ADDFOCUSSPEED;
    static const int EFFECT_ADDFOCUSINVUL;
    static const int EFFECT_ADDFOCUSVUL;
    static const int EFFECT_ADDFOCUSDAZED;
    static const int EFFECT_SCALEOBJECT;
    static const int EFFECT_MODSTATPERCENTAGEBASED;
    static const int EFFECT_SIGNALEVENT;
    static const int EFFECT_UNBLOCKABLE;
    static const int EFFECT_STATSHIELD;
    static const int EFFECT_TIMESTOP;
    static const int EFFECT_HARMONICSTART;
    static const int EFFECT_NOWEAPONDRAIN;
    static const int EFFECT_DEBUGSHOWDURATION;
    static const int EFFECT_DAMAGEINCREASE;
    static const int MAX_EFFECTS;

    typedef int (CEffectListHandler::*EffectAppliedHandler)(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    typedef int (CEffectListHandler::*EffectRemovedHandler)(CGameObject* pObject, CGameEffect* pEffect);
    typedef int (CEffectListHandler::*EffectPulsedHandler)(CGameObject* pObject, CGameEffect* pEffect);

    CEffectListHandler() {}
    virtual ~CEffectListHandler();

    virtual void InitializeEffects();
    virtual int OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    virtual int OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect);
    virtual int OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect);

    int OnApplyEffectStatModify(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStatModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDebilitation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDebilitation(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectMultipleEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectMultipleEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDecapitation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDecapitation(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTransformation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectTransformation(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTransform(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectTransform(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTransformed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectTransformed(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectTransformed(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectViralEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectViralEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectArmor(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectArmor(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAreaEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAreaEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectKnockback(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectKnockback(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectFloaty(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectFloaty(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDying(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDying(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDeath(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDeath(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectCountdownEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectCountdownEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDelayedEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDelayedEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectRingOut(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectRingOut(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectResurrection(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectResurrection(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModCharm(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectModCharm(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectEvade(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectEvade(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatBatteryProjectile(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStatBatteryProjectile(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectConfusion(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectConfusion(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModStatPercentageBased(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectModStatPercentageBased(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectModStyleTypeDamage(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectModStyleTypeDamage(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStealth(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStealth(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatShield(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectStatShield(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTimeStop(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectTimeStop(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectHarmonicStart(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectHarmonicStart(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnRemoveEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    int OnPulseEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyAbilityDecrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingModule);
    int OnApplyAbilityIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingModule);
    int OnApplyEffectChiCharged(CGameObject*, CGameEffect*, int);
    int OnApplyEffectIcon(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingModule);
    int OnApplyEffectMovementSpeedDecrease(CGameObject*, CGameEffect*, int);
    int OnApplyEffectMovementSpeedIncrease(CGameObject*, CGameEffect*, int);
    int OnApplyLink(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingModule);
    int OnRemoveAbilityDecrease(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveAbilityIncrease(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectChiCharged(CGameObject*, CGameEffect*);
    int OnRemoveEffectIcon(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectMovementSpeedDecrease(CGameObject*, CGameEffect*);
    int OnRemoveEffectMovementSpeedIncrease(CGameObject*, CGameEffect*);

    EffectAppliedHandler* m_pEffectApplied;     // +4
    EffectRemovedHandler* m_pEffectRemoved;     // +8
    EffectPulsedHandler* m_pEffectPulsed;       // +12
};

#endif
