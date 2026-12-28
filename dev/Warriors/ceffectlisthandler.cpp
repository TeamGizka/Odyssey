///////////////////////////////////////////////////////////////////////////////
//  ceffectlisthandler.cpp
//
//  The table of effect handlers: which function applies, removes and pulses
//  each type of game effect.
///////////////////////////////////////////////////////////////////////////////

#include "ceffectlisthandler.h"
#include "cgameeffect.h"
#include "../Math3D/math3d.h"

const int CEffectListHandler::STORE_EFFECT = 0;
const int CEffectListHandler::DELETE_EFFECT = 1;
const int CEffectListHandler::EFFECT_INVALIDEFFECT = 0;
const int CEffectListHandler::EFFECT_LINKEFFECTS = 1;
const int CEffectListHandler::EFFECT_AREAEFFECT = 1;
const int CEffectListHandler::EFFECT_ARMOR = 2;
const int CEffectListHandler::EFFECT_DAMAGEOVERTIME = 3;
const int CEffectListHandler::EFFECT_DEATH = 4;
const int CEffectListHandler::EFFECT_DEBILITATION = 5;
const int CEffectListHandler::EFFECT_EFFECTOVERTIME = 6;
const int CEffectListHandler::EFFECT_ABILITYINCREASE = 7;
const int CEffectListHandler::EFFECT_ABILITYDECREASE = 8;
const int CEffectListHandler::EFFECT_KNOCKBACK = 8;
const int CEffectListHandler::EFFECT_EFFECT_ICON = 9;
const int CEffectListHandler::EFFECT_MOVEMENTSPEEDINCREASE = 10;
const int CEffectListHandler::EFFECT_MOVEMENTSPEEDDECREASE = 11;
const int CEffectListHandler::EFFECT_RESURRECTION = 11;
const int CEffectListHandler::EFFECT_STATBATTERY = 12;
const int CEffectListHandler::EFFECT_STATMODIFY = 13;
const int CEffectListHandler::EFFECT_STATTRANSFER = 14;
const int CEffectListHandler::EFFECT_TRANSFORM = 15;
const int CEffectListHandler::EFFECT_TRANSFORMATION = 16;
const int CEffectListHandler::EFFECT_COUNTDOWNEFFECT = 17;
const int CEffectListHandler::EFFECT_FLOATY = 18;
const int CEffectListHandler::EFFECT_STATMODIFYBASE = 19;
const int CEffectListHandler::EFFECT_DECAPITATION = 20;
const int CEffectListHandler::EFFECT_DYING = 21;
const int CEffectListHandler::EFFECT_EVADE = 22;
const int CEffectListHandler::EFFECT_TRANSFORMED = 23;
const int CEffectListHandler::EFFECT_VIRALEFFECT = 24;
const int CEffectListHandler::EFFECT_MODINTIMIDATE = 25;
const int CEffectListHandler::EFFECT_MODINTUITION = 26;
const int CEffectListHandler::EFFECT_MODCHARM = 27;
const int CEffectListHandler::EFFECT_RINGOUT = 28;
const int CEffectListHandler::EFFECT_CONFUSION = 29;
const int CEffectListHandler::EFFECT_MODSTATOVERTIME = 30;
const int CEffectListHandler::EFFECT_STYLEDESCRIPTORMOD = 31;
const int CEffectListHandler::EFFECT_MULTIPLEEFFECT = 32;
const int CEffectListHandler::EFFECT_MODSTYLETYPEDAMAGE = 33;
const int CEffectListHandler::EFFECT_RELEASEPOWERUP = 34;
const int CEffectListHandler::EFFECT_CHICHARGED = 35;
const int CEffectListHandler::EFFECT_ADDFOCUSPACKET = 35;
const int CEffectListHandler::EFFECT_STEALTH = 36;
const int CEffectListHandler::EFFECT_DELAYEDEFFECT = 37;
const int CEffectListHandler::EFFECT_CRUSTEFFECT = 38;
const int CEffectListHandler::EFFECT_STATBATTERYPROJECTILE = 39;
const int CEffectListHandler::EFFECT_TEXTUREREPLACE = 40;
const int CEffectListHandler::EFFECT_ADDFOCUSDAMAGEBONUS = 41;
const int CEffectListHandler::EFFECT_ADDFOCUSSPEED = 42;
const int CEffectListHandler::EFFECT_ADDFOCUSINVUL = 43;
const int CEffectListHandler::EFFECT_ADDFOCUSVUL = 44;
const int CEffectListHandler::EFFECT_ADDFOCUSDAZED = 45;
const int CEffectListHandler::EFFECT_SCALEOBJECT = 46;
const int CEffectListHandler::EFFECT_MODSTATPERCENTAGEBASED = 47;
const int CEffectListHandler::EFFECT_SIGNALEVENT = 48;
const int CEffectListHandler::EFFECT_UNBLOCKABLE = 49;
const int CEffectListHandler::EFFECT_STATSHIELD = 50;
const int CEffectListHandler::EFFECT_TIMESTOP = 51;
const int CEffectListHandler::EFFECT_HARMONICSTART = 52;
const int CEffectListHandler::EFFECT_NOWEAPONDRAIN = 53;
const int CEffectListHandler::EFFECT_DEBUGSHOWDURATION = 54;
const int CEffectListHandler::EFFECT_DAMAGEINCREASE = 55;
const int CEffectListHandler::MAX_EFFECTS = 56;

// PC 0x00505340
CEffectListHandler::~CEffectListHandler()
{
    if (m_pEffectApplied != NULL)
    {
        delete[] m_pEffectApplied;
        m_pEffectApplied = NULL;
    }

    if (m_pEffectRemoved != NULL)
    {
        delete[] m_pEffectRemoved;
        m_pEffectRemoved = NULL;
    }

    if (m_pEffectPulsed != NULL)
    {
        delete[] m_pEffectPulsed;
        m_pEffectPulsed = NULL;
    }
}

// PC 0x005053C0
void CEffectListHandler::InitializeEffects()
{
    m_pEffectApplied = new EffectAppliedHandler[MAX_EFFECTS];
    m_pEffectRemoved = new EffectRemovedHandler[MAX_EFFECTS];
    m_pEffectPulsed = new EffectPulsedHandler[MAX_EFFECTS];
    for (int nEffect = 0; nEffect < MAX_EFFECTS; nEffect++)
    {
        m_pEffectApplied[nEffect] = NULL;
        m_pEffectRemoved[nEffect] = NULL;
        m_pEffectPulsed[nEffect] = NULL;
    }

    m_pEffectApplied[EFFECT_AREAEFFECT] = &CEffectListHandler::OnApplyEffectAreaEffect;
    m_pEffectRemoved[EFFECT_AREAEFFECT] = &CEffectListHandler::OnRemoveEffectAreaEffect;
    m_pEffectApplied[EFFECT_ARMOR] = &CEffectListHandler::OnApplyEffectArmor;
    m_pEffectRemoved[EFFECT_ARMOR] = &CEffectListHandler::OnRemoveEffectArmor;
    m_pEffectApplied[EFFECT_CONFUSION] = &CEffectListHandler::OnApplyEffectConfusion;
    m_pEffectRemoved[EFFECT_CONFUSION] = &CEffectListHandler::OnRemoveEffectConfusion;
    m_pEffectApplied[EFFECT_COUNTDOWNEFFECT] = &CEffectListHandler::OnApplyEffectCountdownEffect;
    m_pEffectRemoved[EFFECT_COUNTDOWNEFFECT] = &CEffectListHandler::OnRemoveEffectCountdownEffect;
    m_pEffectApplied[EFFECT_CRUSTEFFECT] = &CEffectListHandler::OnApplyEffectCrustEffect;
    m_pEffectRemoved[EFFECT_CRUSTEFFECT] = &CEffectListHandler::OnRemoveEffectCrustEffect;
    m_pEffectApplied[EFFECT_DAMAGEINCREASE] = &CEffectListHandler::OnApplyEffectDamageIncrease;
    m_pEffectRemoved[EFFECT_DAMAGEINCREASE] = &CEffectListHandler::OnRemoveEffectDamageIncrease;
    m_pEffectApplied[EFFECT_DAMAGEOVERTIME] = &CEffectListHandler::OnApplyEffectDamageOverTime;
    m_pEffectPulsed[EFFECT_DAMAGEOVERTIME] = &CEffectListHandler::OnPulseEffectDamageOverTime;
    m_pEffectRemoved[EFFECT_DAMAGEOVERTIME] = &CEffectListHandler::OnRemoveEffectDamageOverTime;
    m_pEffectApplied[EFFECT_DEATH] = &CEffectListHandler::OnApplyEffectDeath;
    m_pEffectRemoved[EFFECT_DEATH] = &CEffectListHandler::OnRemoveEffectDeath;
    m_pEffectApplied[EFFECT_DEBUGSHOWDURATION] = &CEffectListHandler::OnApplyEffectDEBUGShowDuration;
    m_pEffectPulsed[EFFECT_DEBUGSHOWDURATION] = &CEffectListHandler::OnPulseEffectDEBUGShowDuration;
    m_pEffectRemoved[EFFECT_DEBUGSHOWDURATION] = &CEffectListHandler::OnRemoveEffectDEBUGShowDuration;
    m_pEffectApplied[EFFECT_DEBILITATION] = &CEffectListHandler::OnApplyEffectDebilitation;
    m_pEffectRemoved[EFFECT_DEBILITATION] = &CEffectListHandler::OnRemoveEffectDebilitation;
    m_pEffectApplied[EFFECT_DECAPITATION] = &CEffectListHandler::OnApplyEffectDecapitation;
    m_pEffectRemoved[EFFECT_DECAPITATION] = &CEffectListHandler::OnRemoveEffectDecapitation;
    m_pEffectApplied[EFFECT_DELAYEDEFFECT] = &CEffectListHandler::OnApplyEffectDelayedEffect;
    m_pEffectRemoved[EFFECT_DELAYEDEFFECT] = &CEffectListHandler::OnRemoveEffectDelayedEffect;
    m_pEffectApplied[EFFECT_DYING] = &CEffectListHandler::OnApplyEffectDying;
    m_pEffectRemoved[EFFECT_DYING] = &CEffectListHandler::OnRemoveEffectDying;
    m_pEffectApplied[EFFECT_EFFECTOVERTIME] = &CEffectListHandler::OnApplyEffectEffectOverTime;
    m_pEffectPulsed[EFFECT_EFFECTOVERTIME] = &CEffectListHandler::OnPulseEffectEffectOverTime;
    m_pEffectRemoved[EFFECT_EFFECTOVERTIME] = &CEffectListHandler::OnRemoveEffectEffectOverTime;
    m_pEffectApplied[EFFECT_EVADE] = &CEffectListHandler::OnApplyEffectEvade;
    m_pEffectRemoved[EFFECT_EVADE] = &CEffectListHandler::OnRemoveEffectEvade;
    m_pEffectApplied[EFFECT_FLOATY] = &CEffectListHandler::OnApplyEffectFloaty;
    m_pEffectRemoved[EFFECT_FLOATY] = &CEffectListHandler::OnRemoveEffectFloaty;
    m_pEffectApplied[EFFECT_HARMONICSTART] = &CEffectListHandler::OnApplyEffectHarmonicStart;
    m_pEffectRemoved[EFFECT_HARMONICSTART] = &CEffectListHandler::OnRemoveEffectHarmonicStart;
    m_pEffectApplied[EFFECT_KNOCKBACK] = &CEffectListHandler::OnApplyEffectKnockback;
    m_pEffectRemoved[EFFECT_KNOCKBACK] = &CEffectListHandler::OnRemoveEffectKnockback;
    m_pEffectApplied[EFFECT_MODINTIMIDATE] = &CEffectListHandler::OnApplyEffectModIntimidate;
    m_pEffectRemoved[EFFECT_MODINTIMIDATE] = &CEffectListHandler::OnRemoveEffectModIntimidate;
    m_pEffectApplied[EFFECT_MODINTUITION] = &CEffectListHandler::OnApplyEffectModIntuition;
    m_pEffectRemoved[EFFECT_MODINTUITION] = &CEffectListHandler::OnRemoveEffectModIntuition;
    m_pEffectApplied[EFFECT_MODCHARM] = &CEffectListHandler::OnApplyEffectModCharm;
    m_pEffectRemoved[EFFECT_MODCHARM] = &CEffectListHandler::OnRemoveEffectModCharm;
    m_pEffectApplied[EFFECT_MODSTATOVERTIME] = &CEffectListHandler::OnApplyEffectModStatOverTime;
    m_pEffectPulsed[EFFECT_MODSTATOVERTIME] = &CEffectListHandler::OnPulseEffectModStatOverTime;
    m_pEffectRemoved[EFFECT_MODSTATOVERTIME] = &CEffectListHandler::OnRemoveEffectModStatOverTime;
    m_pEffectApplied[EFFECT_MODSTATPERCENTAGEBASED] = &CEffectListHandler::OnApplyEffectModStatPercentageBased;
    m_pEffectRemoved[EFFECT_MODSTATPERCENTAGEBASED] = &CEffectListHandler::OnRemoveEffectModStatPercentageBased;
    m_pEffectApplied[EFFECT_MODSTYLETYPEDAMAGE] = &CEffectListHandler::OnApplyEffectModStyleTypeDamage;
    m_pEffectRemoved[EFFECT_MODSTYLETYPEDAMAGE] = &CEffectListHandler::OnRemoveEffectModStyleTypeDamage;
    m_pEffectApplied[EFFECT_MULTIPLEEFFECT] = &CEffectListHandler::OnApplyEffectMultipleEffect;
    m_pEffectRemoved[EFFECT_MULTIPLEEFFECT] = &CEffectListHandler::OnRemoveEffectMultipleEffect;
    m_pEffectApplied[EFFECT_NOWEAPONDRAIN] = &CEffectListHandler::OnApplyEffectNoWeaponDrain;
    m_pEffectRemoved[EFFECT_NOWEAPONDRAIN] = &CEffectListHandler::OnRemoveEffectNoWeaponDrain;
    m_pEffectApplied[EFFECT_RELEASEPOWERUP] = &CEffectListHandler::OnApplyEffectReleasePowerUp;
    m_pEffectPulsed[EFFECT_RELEASEPOWERUP] = &CEffectListHandler::OnPulseEffectReleasePowerUp;
    m_pEffectRemoved[EFFECT_RELEASEPOWERUP] = &CEffectListHandler::OnRemoveEffectReleasePowerUp;
    m_pEffectApplied[EFFECT_RESURRECTION] = &CEffectListHandler::OnApplyEffectResurrection;
    m_pEffectRemoved[EFFECT_RESURRECTION] = &CEffectListHandler::OnRemoveEffectResurrection;
    m_pEffectApplied[EFFECT_RINGOUT] = &CEffectListHandler::OnApplyEffectRingOut;
    m_pEffectRemoved[EFFECT_RINGOUT] = &CEffectListHandler::OnRemoveEffectRingOut;
    m_pEffectApplied[EFFECT_SCALEOBJECT] = &CEffectListHandler::OnApplyEffectScaleObject;
    m_pEffectRemoved[EFFECT_SCALEOBJECT] = &CEffectListHandler::OnRemoveEffectScaleObject;
    m_pEffectPulsed[EFFECT_SCALEOBJECT] = &CEffectListHandler::OnPulseEffectScaleObject;
    m_pEffectApplied[EFFECT_SIGNALEVENT] = &CEffectListHandler::OnApplyEffectSignalEvent;
    m_pEffectRemoved[EFFECT_SIGNALEVENT] = &CEffectListHandler::OnRemoveEffectSignalEvent;
    m_pEffectApplied[EFFECT_STATBATTERY] = &CEffectListHandler::OnApplyEffectStatBattery;
    m_pEffectPulsed[EFFECT_STATBATTERY] = &CEffectListHandler::OnPulseEffectStatBattery;
    m_pEffectRemoved[EFFECT_STATBATTERY] = &CEffectListHandler::OnRemoveEffectStatBattery;
    m_pEffectApplied[EFFECT_STATBATTERYPROJECTILE] = &CEffectListHandler::OnApplyEffectStatBatteryProjectile;
    m_pEffectRemoved[EFFECT_STATBATTERYPROJECTILE] = &CEffectListHandler::OnRemoveEffectStatBatteryProjectile;
    m_pEffectApplied[EFFECT_STATMODIFY] = &CEffectListHandler::OnApplyEffectStatModify;
    m_pEffectRemoved[EFFECT_STATMODIFY] = &CEffectListHandler::OnRemoveEffectStatModify;
    m_pEffectApplied[EFFECT_STATMODIFYBASE] = &CEffectListHandler::OnApplyEffectStatModifyBase;
    m_pEffectRemoved[EFFECT_STATMODIFYBASE] = &CEffectListHandler::OnRemoveEffectStatModifyBase;
    m_pEffectApplied[EFFECT_STATSHIELD] = &CEffectListHandler::OnApplyEffectStatShield;
    m_pEffectRemoved[EFFECT_STATSHIELD] = &CEffectListHandler::OnRemoveEffectStatShield;
    m_pEffectApplied[EFFECT_STATTRANSFER] = &CEffectListHandler::OnApplyEffectStatTransfer;
    m_pEffectRemoved[EFFECT_STATTRANSFER] = &CEffectListHandler::OnRemoveEffectStatTransfer;
    m_pEffectApplied[EFFECT_STEALTH] = &CEffectListHandler::OnApplyEffectStealth;
    m_pEffectRemoved[EFFECT_STEALTH] = &CEffectListHandler::OnRemoveEffectStealth;
    m_pEffectApplied[EFFECT_STYLEDESCRIPTORMOD] = &CEffectListHandler::OnApplyEffectStyleDescriptorMod;
    m_pEffectRemoved[EFFECT_STYLEDESCRIPTORMOD] = &CEffectListHandler::OnRemoveEffectStyleDescriptorMod;
    m_pEffectApplied[EFFECT_TEXTUREREPLACE] = &CEffectListHandler::OnApplyEffectTextureReplace;
    m_pEffectRemoved[EFFECT_TEXTUREREPLACE] = &CEffectListHandler::OnRemoveEffectTextureReplace;
    m_pEffectApplied[EFFECT_TIMESTOP] = &CEffectListHandler::OnApplyEffectTimeStop;
    m_pEffectRemoved[EFFECT_TIMESTOP] = &CEffectListHandler::OnRemoveEffectTimeStop;
    m_pEffectApplied[EFFECT_TRANSFORM] = &CEffectListHandler::OnApplyEffectTransform;
    m_pEffectRemoved[EFFECT_TRANSFORM] = &CEffectListHandler::OnRemoveEffectTransform;
    m_pEffectApplied[EFFECT_TRANSFORMATION] = &CEffectListHandler::OnApplyEffectTransformation;
    m_pEffectRemoved[EFFECT_TRANSFORMATION] = &CEffectListHandler::OnRemoveEffectTransformation;
    m_pEffectApplied[EFFECT_TRANSFORMED] = &CEffectListHandler::OnApplyEffectTransformed;
    m_pEffectPulsed[EFFECT_TRANSFORMED] = &CEffectListHandler::OnPulseEffectTransformed;
    m_pEffectRemoved[EFFECT_TRANSFORMED] = &CEffectListHandler::OnRemoveEffectTransformed;
    m_pEffectApplied[EFFECT_UNBLOCKABLE] = &CEffectListHandler::OnApplyEffectUnblockable;
    m_pEffectRemoved[EFFECT_UNBLOCKABLE] = &CEffectListHandler::OnRemoveEffectUnblockable;
    m_pEffectApplied[EFFECT_VIRALEFFECT] = &CEffectListHandler::OnApplyEffectViralEffect;
    m_pEffectRemoved[EFFECT_VIRALEFFECT] = &CEffectListHandler::OnRemoveEffectViralEffect;
    m_pEffectApplied[EFFECT_ADDFOCUSPACKET] = &CEffectListHandler::OnApplyEffectAddFocusPacket;
    m_pEffectRemoved[EFFECT_ADDFOCUSPACKET] = &CEffectListHandler::OnRemoveEffectAddFocusPacket;
    m_pEffectApplied[EFFECT_ADDFOCUSDAMAGEBONUS] = &CEffectListHandler::OnApplyEffectAddFocusDamageBonus;
    m_pEffectRemoved[EFFECT_ADDFOCUSDAMAGEBONUS] = &CEffectListHandler::OnRemoveEffectAddFocusDamageBonus;
    m_pEffectApplied[EFFECT_ADDFOCUSSPEED] = &CEffectListHandler::OnApplyEffectAddFocusSpeed;
    m_pEffectRemoved[EFFECT_ADDFOCUSSPEED] = &CEffectListHandler::OnRemoveEffectAddFocusSpeed;
    m_pEffectApplied[EFFECT_ADDFOCUSINVUL] = &CEffectListHandler::OnApplyEffectAddFocusInvul;
    m_pEffectRemoved[EFFECT_ADDFOCUSINVUL] = &CEffectListHandler::OnRemoveEffectAddFocusInvul;
    m_pEffectApplied[EFFECT_ADDFOCUSVUL] = &CEffectListHandler::OnApplyEffectAddFocusVul;
    m_pEffectRemoved[EFFECT_ADDFOCUSVUL] = &CEffectListHandler::OnRemoveEffectAddFocusVul;
    m_pEffectApplied[EFFECT_ADDFOCUSDAZED] = &CEffectListHandler::OnApplyEffectAddFocusDazed;
    m_pEffectRemoved[EFFECT_ADDFOCUSDAZED] = &CEffectListHandler::OnRemoveEffectAddFocusDazed;
}

// PC 0x00505920
int CEffectListHandler::OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < MAX_EFFECTS && m_pEffectApplied[nEffectID] != NULL)
    {
        return (this->*m_pEffectApplied[nEffectID])(pObject, pEffect, bLoadingGame);
    }
    return TRUE;
}

// PC 0x00505960
int CEffectListHandler::OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < MAX_EFFECTS && m_pEffectRemoved[nEffectID] != NULL)
    {
        return (this->*m_pEffectRemoved[nEffectID])(pObject, pEffect);
    }
    return TRUE;
}

// PC 0x00505990
int CEffectListHandler::OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < MAX_EFFECTS && m_pEffectPulsed[nEffectID] != NULL)
    {
        return (this->*m_pEffectPulsed[nEffectID])(pObject, pEffect);
    }
    return TRUE;
}
