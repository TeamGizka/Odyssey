///////////////////////////////////////////////////////////////////////////////
//  ceffectlisthandler.cpp
//
//  The table of effect handlers: which function applies, removes and pulses
//  each type of game effect.
///////////////////////////////////////////////////////////////////////////////

#include "ceffectlisthandler.h"
#include "cgameeffect.h"
#include "../Math3D/math3d.h"

// The places of the handlers in the table
#define HANDLER_AREAEFFECT              1
#define HANDLER_ARMOR                   2
#define HANDLER_DAMAGEOVERTIME          3
#define HANDLER_DEATH                   4
#define HANDLER_DEBILITATION            5
#define HANDLER_EFFECTOVERTIME          6
#define HANDLER_KNOCKBACK               8
#define HANDLER_RESURRECTION            11
#define HANDLER_STATBATTERY             12
#define HANDLER_STATMODIFY              13
#define HANDLER_STATTRANSFER            14
#define HANDLER_TRANSFORM               15
#define HANDLER_TRANSFORMATION          16
#define HANDLER_COUNTDOWNEFFECT         17
#define HANDLER_FLOATY                  18
#define HANDLER_STATMODIFYBASE          19
#define HANDLER_DECAPITATION            20
#define HANDLER_DYING                   21
#define HANDLER_EVADE                   22
#define HANDLER_TRANSFORMED             23
#define HANDLER_VIRALEFFECT             24
#define HANDLER_MODINTIMIDATE           25
#define HANDLER_MODINTUITION            26
#define HANDLER_MODCHARM                27
#define HANDLER_RINGOUT                 28
#define HANDLER_CONFUSION               29
#define HANDLER_MODSTATOVERTIME         30
#define HANDLER_STYLEDESCRIPTORMOD      31
#define HANDLER_MULTIPLEEFFECT          32
#define HANDLER_MODSTYLETYPEDAMAGE      33
#define HANDLER_RELEASEPOWERUP          34
#define HANDLER_ADDFOCUSPACKET          35
#define HANDLER_STEALTH                 36
#define HANDLER_DELAYEDEFFECT           37
#define HANDLER_CRUSTEFFECT             38
#define HANDLER_STATBATTERYPROJECTILE   39
#define HANDLER_TEXTUREREPLACE          40
#define HANDLER_ADDFOCUSDAMAGEBONUS     41
#define HANDLER_ADDFOCUSSPEED           42
#define HANDLER_ADDFOCUSINVUL           43
#define HANDLER_ADDFOCUSVUL             44
#define HANDLER_ADDFOCUSDAZED           45
#define HANDLER_SCALEOBJECT             46
#define HANDLER_MODSTATPERCENTAGEBASED  47
#define HANDLER_SIGNALEVENT             48
#define HANDLER_UNBLOCKABLE             49
#define HANDLER_STATSHIELD              50
#define HANDLER_TIMESTOP                51
#define HANDLER_HARMONICSTART           52
#define HANDLER_NOWEAPONDRAIN           53
#define HANDLER_DEBUGSHOWDURATION       54
#define HANDLER_DAMAGEINCREASE          55
#define NUM_EFFECT_HANDLERS             56

const int CEffectListHandler::STORE_EFFECT = 0;
const int CEffectListHandler::DELETE_EFFECT = 1;
const int CEffectListHandler::EFFECT_INVALIDEFFECT = 0;
const int CEffectListHandler::EFFECT_LINK = 1;
const int CEffectListHandler::EFFECT_ABILITY_INCREASE = 7;
const int CEffectListHandler::EFFECT_ABILITY_DECREASE = 8;
const int CEffectListHandler::EFFECT_EFFECT_ICON = 9;
const int CEffectListHandler::EFFECT_MOVEMENT_SPEED_INCREASE = 10;
const int CEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE = 11;
const int CEffectListHandler::EFFECT_DYING = 31;
const int CEffectListHandler::EFFECT_DEATH = 32;
const int CEffectListHandler::EFFECT_CHICHARGED = 35;
const int CEffectListHandler::EFFECT_MODIFY_DIALOG_SKILLS = 40;
const int CEffectListHandler::EFFECT_COUNTDOWNEFFECT = 41;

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
    m_pEffectApplied = new EffectAppliedHandler[NUM_EFFECT_HANDLERS];
    m_pEffectRemoved = new EffectRemovedHandler[NUM_EFFECT_HANDLERS];
    m_pEffectPulsed = new EffectPulsedHandler[NUM_EFFECT_HANDLERS];
    for (int nEffect = 0; nEffect < NUM_EFFECT_HANDLERS; nEffect++)
    {
        m_pEffectApplied[nEffect] = NULL;
        m_pEffectRemoved[nEffect] = NULL;
        m_pEffectPulsed[nEffect] = NULL;
    }

    m_pEffectApplied[HANDLER_AREAEFFECT] = &CEffectListHandler::OnApplyEffectAreaEffect;
    m_pEffectRemoved[HANDLER_AREAEFFECT] = &CEffectListHandler::OnRemoveEffectAreaEffect;
    m_pEffectApplied[HANDLER_ARMOR] = &CEffectListHandler::OnApplyEffectArmor;
    m_pEffectRemoved[HANDLER_ARMOR] = &CEffectListHandler::OnRemoveEffectArmor;
    m_pEffectApplied[HANDLER_CONFUSION] = &CEffectListHandler::OnApplyEffectConfusion;
    m_pEffectRemoved[HANDLER_CONFUSION] = &CEffectListHandler::OnRemoveEffectConfusion;
    m_pEffectApplied[HANDLER_COUNTDOWNEFFECT] = &CEffectListHandler::OnApplyEffectCountdownEffect;
    m_pEffectRemoved[HANDLER_COUNTDOWNEFFECT] = &CEffectListHandler::OnRemoveEffectCountdownEffect;
    m_pEffectApplied[HANDLER_CRUSTEFFECT] = &CEffectListHandler::OnApplyEffectCrustEffect;
    m_pEffectRemoved[HANDLER_CRUSTEFFECT] = &CEffectListHandler::OnRemoveEffectCrustEffect;
    m_pEffectApplied[HANDLER_DAMAGEINCREASE] = &CEffectListHandler::OnApplyEffectDamageIncrease;
    m_pEffectRemoved[HANDLER_DAMAGEINCREASE] = &CEffectListHandler::OnRemoveEffectDamageIncrease;
    m_pEffectApplied[HANDLER_DAMAGEOVERTIME] = &CEffectListHandler::OnApplyEffectDamageOverTime;
    m_pEffectPulsed[HANDLER_DAMAGEOVERTIME] = &CEffectListHandler::OnPulseEffectDamageOverTime;
    m_pEffectRemoved[HANDLER_DAMAGEOVERTIME] = &CEffectListHandler::OnRemoveEffectDamageOverTime;
    m_pEffectApplied[HANDLER_DEATH] = &CEffectListHandler::OnApplyEffectDeath;
    m_pEffectRemoved[HANDLER_DEATH] = &CEffectListHandler::OnRemoveEffectDeath;
    m_pEffectApplied[HANDLER_DEBUGSHOWDURATION] = &CEffectListHandler::OnApplyEffectDEBUGShowDuration;
    m_pEffectPulsed[HANDLER_DEBUGSHOWDURATION] = &CEffectListHandler::OnPulseEffectDEBUGShowDuration;
    m_pEffectRemoved[HANDLER_DEBUGSHOWDURATION] = &CEffectListHandler::OnRemoveEffectDEBUGShowDuration;
    m_pEffectApplied[HANDLER_DEBILITATION] = &CEffectListHandler::OnApplyEffectDebilitation;
    m_pEffectRemoved[HANDLER_DEBILITATION] = &CEffectListHandler::OnRemoveEffectDebilitation;
    m_pEffectApplied[HANDLER_DECAPITATION] = &CEffectListHandler::OnApplyEffectDecapitation;
    m_pEffectRemoved[HANDLER_DECAPITATION] = &CEffectListHandler::OnRemoveEffectDecapitation;
    m_pEffectApplied[HANDLER_DELAYEDEFFECT] = &CEffectListHandler::OnApplyEffectDelayedEffect;
    m_pEffectRemoved[HANDLER_DELAYEDEFFECT] = &CEffectListHandler::OnRemoveEffectDelayedEffect;
    m_pEffectApplied[HANDLER_DYING] = &CEffectListHandler::OnApplyEffectDying;
    m_pEffectRemoved[HANDLER_DYING] = &CEffectListHandler::OnRemoveEffectDying;
    m_pEffectApplied[HANDLER_EFFECTOVERTIME] = &CEffectListHandler::OnApplyEffectEffectOverTime;
    m_pEffectPulsed[HANDLER_EFFECTOVERTIME] = &CEffectListHandler::OnPulseEffectEffectOverTime;
    m_pEffectRemoved[HANDLER_EFFECTOVERTIME] = &CEffectListHandler::OnRemoveEffectEffectOverTime;
    m_pEffectApplied[HANDLER_EVADE] = &CEffectListHandler::OnApplyEffectEvade;
    m_pEffectRemoved[HANDLER_EVADE] = &CEffectListHandler::OnRemoveEffectEvade;
    m_pEffectApplied[HANDLER_FLOATY] = &CEffectListHandler::OnApplyEffectFloaty;
    m_pEffectRemoved[HANDLER_FLOATY] = &CEffectListHandler::OnRemoveEffectFloaty;
    m_pEffectApplied[HANDLER_HARMONICSTART] = &CEffectListHandler::OnApplyEffectHarmonicStart;
    m_pEffectRemoved[HANDLER_HARMONICSTART] = &CEffectListHandler::OnRemoveEffectHarmonicStart;
    m_pEffectApplied[HANDLER_KNOCKBACK] = &CEffectListHandler::OnApplyEffectKnockback;
    m_pEffectRemoved[HANDLER_KNOCKBACK] = &CEffectListHandler::OnRemoveEffectKnockback;
    m_pEffectApplied[HANDLER_MODINTIMIDATE] = &CEffectListHandler::OnApplyEffectModIntimidate;
    m_pEffectRemoved[HANDLER_MODINTIMIDATE] = &CEffectListHandler::OnRemoveEffectModIntimidate;
    m_pEffectApplied[HANDLER_MODINTUITION] = &CEffectListHandler::OnApplyEffectModIntuition;
    m_pEffectRemoved[HANDLER_MODINTUITION] = &CEffectListHandler::OnRemoveEffectModIntuition;
    m_pEffectApplied[HANDLER_MODCHARM] = &CEffectListHandler::OnApplyEffectModCharm;
    m_pEffectRemoved[HANDLER_MODCHARM] = &CEffectListHandler::OnRemoveEffectModCharm;
    m_pEffectApplied[HANDLER_MODSTATOVERTIME] = &CEffectListHandler::OnApplyEffectModStatOverTime;
    m_pEffectPulsed[HANDLER_MODSTATOVERTIME] = &CEffectListHandler::OnPulseEffectModStatOverTime;
    m_pEffectRemoved[HANDLER_MODSTATOVERTIME] = &CEffectListHandler::OnRemoveEffectModStatOverTime;
    m_pEffectApplied[HANDLER_MODSTATPERCENTAGEBASED] = &CEffectListHandler::OnApplyEffectModStatPercentageBased;
    m_pEffectRemoved[HANDLER_MODSTATPERCENTAGEBASED] = &CEffectListHandler::OnRemoveEffectModStatPercentageBased;
    m_pEffectApplied[HANDLER_MODSTYLETYPEDAMAGE] = &CEffectListHandler::OnApplyEffectModStyleTypeDamage;
    m_pEffectRemoved[HANDLER_MODSTYLETYPEDAMAGE] = &CEffectListHandler::OnRemoveEffectModStyleTypeDamage;
    m_pEffectApplied[HANDLER_MULTIPLEEFFECT] = &CEffectListHandler::OnApplyEffectMultipleEffect;
    m_pEffectRemoved[HANDLER_MULTIPLEEFFECT] = &CEffectListHandler::OnRemoveEffectMultipleEffect;
    m_pEffectApplied[HANDLER_NOWEAPONDRAIN] = &CEffectListHandler::OnApplyEffectNoWeaponDrain;
    m_pEffectRemoved[HANDLER_NOWEAPONDRAIN] = &CEffectListHandler::OnRemoveEffectNoWeaponDrain;
    m_pEffectApplied[HANDLER_RELEASEPOWERUP] = &CEffectListHandler::OnApplyEffectReleasePowerUp;
    m_pEffectPulsed[HANDLER_RELEASEPOWERUP] = &CEffectListHandler::OnPulseEffectReleasePowerUp;
    m_pEffectRemoved[HANDLER_RELEASEPOWERUP] = &CEffectListHandler::OnRemoveEffectReleasePowerUp;
    m_pEffectApplied[HANDLER_RESURRECTION] = &CEffectListHandler::OnApplyEffectResurrection;
    m_pEffectRemoved[HANDLER_RESURRECTION] = &CEffectListHandler::OnRemoveEffectResurrection;
    m_pEffectApplied[HANDLER_RINGOUT] = &CEffectListHandler::OnApplyEffectRingOut;
    m_pEffectRemoved[HANDLER_RINGOUT] = &CEffectListHandler::OnRemoveEffectRingOut;
    m_pEffectApplied[HANDLER_SCALEOBJECT] = &CEffectListHandler::OnApplyEffectScaleObject;
    m_pEffectRemoved[HANDLER_SCALEOBJECT] = &CEffectListHandler::OnRemoveEffectScaleObject;
    m_pEffectPulsed[HANDLER_SCALEOBJECT] = &CEffectListHandler::OnPulseEffectScaleObject;
    m_pEffectApplied[HANDLER_SIGNALEVENT] = &CEffectListHandler::OnApplyEffectSignalEvent;
    m_pEffectRemoved[HANDLER_SIGNALEVENT] = &CEffectListHandler::OnRemoveEffectSignalEvent;
    m_pEffectApplied[HANDLER_STATBATTERY] = &CEffectListHandler::OnApplyEffectStatBattery;
    m_pEffectPulsed[HANDLER_STATBATTERY] = &CEffectListHandler::OnPulseEffectStatBattery;
    m_pEffectRemoved[HANDLER_STATBATTERY] = &CEffectListHandler::OnRemoveEffectStatBattery;
    m_pEffectApplied[HANDLER_STATBATTERYPROJECTILE] = &CEffectListHandler::OnApplyEffectStatBatteryProjectile;
    m_pEffectRemoved[HANDLER_STATBATTERYPROJECTILE] = &CEffectListHandler::OnRemoveEffectStatBatteryProjectile;
    m_pEffectApplied[HANDLER_STATMODIFY] = &CEffectListHandler::OnApplyEffectStatModify;
    m_pEffectRemoved[HANDLER_STATMODIFY] = &CEffectListHandler::OnRemoveEffectStatModify;
    m_pEffectApplied[HANDLER_STATMODIFYBASE] = &CEffectListHandler::OnApplyEffectStatModifyBase;
    m_pEffectRemoved[HANDLER_STATMODIFYBASE] = &CEffectListHandler::OnRemoveEffectStatModifyBase;
    m_pEffectApplied[HANDLER_STATSHIELD] = &CEffectListHandler::OnApplyEffectStatShield;
    m_pEffectRemoved[HANDLER_STATSHIELD] = &CEffectListHandler::OnRemoveEffectStatShield;
    m_pEffectApplied[HANDLER_STATTRANSFER] = &CEffectListHandler::OnApplyEffectStatTransfer;
    m_pEffectRemoved[HANDLER_STATTRANSFER] = &CEffectListHandler::OnRemoveEffectStatTransfer;
    m_pEffectApplied[HANDLER_STEALTH] = &CEffectListHandler::OnApplyEffectStealth;
    m_pEffectRemoved[HANDLER_STEALTH] = &CEffectListHandler::OnRemoveEffectStealth;
    m_pEffectApplied[HANDLER_STYLEDESCRIPTORMOD] = &CEffectListHandler::OnApplyEffectStyleDescriptorMod;
    m_pEffectRemoved[HANDLER_STYLEDESCRIPTORMOD] = &CEffectListHandler::OnRemoveEffectStyleDescriptorMod;
    m_pEffectApplied[HANDLER_TEXTUREREPLACE] = &CEffectListHandler::OnApplyEffectTextureReplace;
    m_pEffectRemoved[HANDLER_TEXTUREREPLACE] = &CEffectListHandler::OnRemoveEffectTextureReplace;
    m_pEffectApplied[HANDLER_TIMESTOP] = &CEffectListHandler::OnApplyEffectTimeStop;
    m_pEffectRemoved[HANDLER_TIMESTOP] = &CEffectListHandler::OnRemoveEffectTimeStop;
    m_pEffectApplied[HANDLER_TRANSFORM] = &CEffectListHandler::OnApplyEffectTransform;
    m_pEffectRemoved[HANDLER_TRANSFORM] = &CEffectListHandler::OnRemoveEffectTransform;
    m_pEffectApplied[HANDLER_TRANSFORMATION] = &CEffectListHandler::OnApplyEffectTransformation;
    m_pEffectRemoved[HANDLER_TRANSFORMATION] = &CEffectListHandler::OnRemoveEffectTransformation;
    m_pEffectApplied[HANDLER_TRANSFORMED] = &CEffectListHandler::OnApplyEffectTransformed;
    m_pEffectPulsed[HANDLER_TRANSFORMED] = &CEffectListHandler::OnPulseEffectTransformed;
    m_pEffectRemoved[HANDLER_TRANSFORMED] = &CEffectListHandler::OnRemoveEffectTransformed;
    m_pEffectApplied[HANDLER_UNBLOCKABLE] = &CEffectListHandler::OnApplyEffectUnblockable;
    m_pEffectRemoved[HANDLER_UNBLOCKABLE] = &CEffectListHandler::OnRemoveEffectUnblockable;
    m_pEffectApplied[HANDLER_VIRALEFFECT] = &CEffectListHandler::OnApplyEffectViralEffect;
    m_pEffectRemoved[HANDLER_VIRALEFFECT] = &CEffectListHandler::OnRemoveEffectViralEffect;
    m_pEffectApplied[HANDLER_ADDFOCUSPACKET] = &CEffectListHandler::OnApplyEffectAddFocusPacket;
    m_pEffectRemoved[HANDLER_ADDFOCUSPACKET] = &CEffectListHandler::OnRemoveEffectAddFocusPacket;
    m_pEffectApplied[HANDLER_ADDFOCUSDAMAGEBONUS] = &CEffectListHandler::OnApplyEffectAddFocusDamageBonus;
    m_pEffectRemoved[HANDLER_ADDFOCUSDAMAGEBONUS] = &CEffectListHandler::OnRemoveEffectAddFocusDamageBonus;
    m_pEffectApplied[HANDLER_ADDFOCUSSPEED] = &CEffectListHandler::OnApplyEffectAddFocusSpeed;
    m_pEffectRemoved[HANDLER_ADDFOCUSSPEED] = &CEffectListHandler::OnRemoveEffectAddFocusSpeed;
    m_pEffectApplied[HANDLER_ADDFOCUSINVUL] = &CEffectListHandler::OnApplyEffectAddFocusInvul;
    m_pEffectRemoved[HANDLER_ADDFOCUSINVUL] = &CEffectListHandler::OnRemoveEffectAddFocusInvul;
    m_pEffectApplied[HANDLER_ADDFOCUSVUL] = &CEffectListHandler::OnApplyEffectAddFocusVul;
    m_pEffectRemoved[HANDLER_ADDFOCUSVUL] = &CEffectListHandler::OnRemoveEffectAddFocusVul;
    m_pEffectApplied[HANDLER_ADDFOCUSDAZED] = &CEffectListHandler::OnApplyEffectAddFocusDazed;
    m_pEffectRemoved[HANDLER_ADDFOCUSDAZED] = &CEffectListHandler::OnRemoveEffectAddFocusDazed;
}

// PC 0x00505920
int CEffectListHandler::OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < NUM_EFFECT_HANDLERS && m_pEffectApplied[nEffectID] != NULL)
    {
        return (this->*m_pEffectApplied[nEffectID])(pObject, pEffect, bLoadingGame);
    }
    return TRUE;
}

// PC 0x00505960
int CEffectListHandler::OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < NUM_EFFECT_HANDLERS && m_pEffectRemoved[nEffectID] != NULL)
    {
        return (this->*m_pEffectRemoved[nEffectID])(pObject, pEffect);
    }
    return TRUE;
}

// PC 0x00505990
int CEffectListHandler::OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect)
{
    int nEffectID = pEffect->GetType();
    if (nEffectID > EFFECT_INVALIDEFFECT && nEffectID < NUM_EFFECT_HANDLERS && m_pEffectPulsed[nEffectID] != NULL)
    {
        return (this->*m_pEffectPulsed[nEffectID])(pObject, pEffect);
    }
    return TRUE;
}
