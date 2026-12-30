///////////////////////////////////////////////////////////////////////////////
//  ceffectlisthandlereffects.cpp
//  The handlers of the effect list: what each type of game effect does to a
//  game object when it is applied, pulsed and removed.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "ceffectlisthandler.h"
#include "cgameobject.h"
#include "cgameeffect.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "canimbase.h"
#include "ccombatanimation.h"
#include "ccrusteffect.h"
#include "cfloatymanager.h"
#include "cstyledescriptor.h"
#include "scriptevent.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "crules.h"
#include "ctrigger.h"
#include "carea.h"
#include "exotlktable.h"
#include "ccutscenemoves.h"
#include "ccombat.h"
#include "cdfighter.h"
#include "ccombat.h"
#include "ccombatinput.h"
#include "cpanelcurrenthenchman.h"
#include "cguimanager.h"
#include "cgroundpile.h"
#include "ctargetingsystem.h"
#include "ccombatdamage.h"
#include "ccombatai_npc.h"
#include "worldtimer.h"
#include "ctransformationlist.h"
#include "cgameobject_positional.h"
#include "cgameobject_ai.h"
#include "cgameobject_soundsource.h"
#include "ccreatureappearance.h"
#include "cgameoptions.h"
#include "cprojectile.h"
#include "../Aurora/aurmodel.h"
#include "../script/script.h"
#include <stdlib.h>
#include <string.h>

// Columns of damagearmor.2da
#define DAMAGEARMOR_COLUMN_DURATIONVFX          6

// The script event of a creature that dies
#define SCRIPTEVENT_TYPE_DEATH                  39

// The sub types of an effect
#define EFFECT_SUBTYPE_MAGICAL                  8
#define EFFECT_SUBTYPE_SUPERNATURAL             16

// The floaties and strings of a hit that does not do its full damage
#define FLOATY_TYPE_IMMUNE                      9
#define FLOATY_TYPE_UNBLOCKABLE                 13
#define STRREF_FLOATY_BLOCKED                   9244
#define STRREF_FLOATY_BLOCKED_PART              25647
#define STRREF_FLOATY_UNBLOCKABLE               34765
#define STRREF_FLOATY_ABSORBED                  34766
#define STRREF_FLOATY_IMMUNE                    60210

// A creature with this status shows no damage animation
#define STATUS_NO_DAMAGE_ANIMATION              59

// The row of areaeffect.2da, and the effect that stops the AI of the creatures in range
#define TWODA_AREAEFFECT                        70
#define AREAEFFECT_DISABLE_EFFECT               14
#define AREAEFFECT_STATMODIFY_EFFECT            5

// The columns of poison.2da
#define POISON_COLUMN_PERIOD                    2
#define POISON_COLUMN_DAMAGE                    3
#define POISON_COLUMN_CRUST                     7
int g_nShowFloaties = 0;
int g_nFirstTransform = 0;
#define POISON_COLUMN_CRUST_LARGE               8
#define POISON_COLUMN_SOUND                     13
#define POISON_COLUMN_FLOATY                    15
#define STATUS_POISON_DRUNK                     14
#define FLOATY_TYPE_POISON                      12
// The columns of floaty.2da
#define FLOATY_COLUMN_STARTHEIGHT               4
#define FLOATY_COLUMN_ENDHEIGHT                 5
#define FLOATY_COLUMN_RANDOMHEIGHT              14

// The delayed effect that ends a transformation (2DA number)
#define EFFECT_2DA_TRANSFORMATION               54

// Columns of modstatovertime.2da
#define MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS 14

// Columns of statmodifybase.2da
#define STATMODIFYBASE_COLUMN_DURATION          1
#define STATMODIFYBASE_COLUMN_COMPOUND          2
#define STATMODIFYBASE_COLUMN_HEALTH            3
#define STATMODIFYBASE_COLUMN_INVULNERABLE      10
#define STATMODIFYBASE_COLUMN_UNLIMITEDCHI      11
#define STATMODIFYBASE_COLUMN_MODIFYSTAT        12
#define STATMODIFYBASE_COLUMN_FLOATY            13
#define STATMODIFYBASE_COLUMN_CRUSTEFFECT       14
#define STATMODIFYBASE_COLUMN_STATUS            15
#define STATMODIFYBASE_NUM_STATS                7

// Floaty texts
#define TLK_STRREF_INVULNERABLE                 60210
#define TLK_STRREF_UNLIMITED_CHI                60211

// Columns of effectsovertime.2da
#define CONFUSION_ROW_KNOCKDOWN                 5
#define CONFUSION_GETUP_ANIMATION               180
#define KNOCKBACK_COLUMN_MOVE                   1
#define KNOCKBACK_COLUMN_DISTANCE               2
#define KNOCKBACK_COLUMN_SPEED                  3
#define KNOCKBACK_COLUMN_ANIMATION              4
#define KNOCKBACK_COLUMN_GETUPTYPE              5
#define KNOCKBACK_COLUMN_DIRECTION              6
#define KNOCKBACK_COLUMN_NOTPLAYER              7
#define KNOCKBACK_COLUMN_LANDANIMATION          8
#define KNOCKBACK_LARGE_PERSONAL_SPACE          1.0f
#define KNOCKBACK_HELPLESS_SPEED                10.0f
#define CREATURE_SOUND_KNOCKBACK                13
#define RINGOUT_COLUMN_ANIMATION                1
#define RINGOUT_COLUMN_CAMERA                   2
#define RINGOUT_COLUMN_VISUALEFFECT             3
#define RINGOUT_COLUMN_DURATION                 4
#define EFFECTSOVERTIME_COLUMN_DURATION         1
#define EFFECTSOVERTIME_COLUMN_PERIOD           2
#define EFFECTSOVERTIME_COLUMN_EFFECT           3
#define EFFECTSOVERTIME_COLUMN_EFFECTDURATION   4
#define EFFECTSOVERTIME_COLUMN_PARAMETER        5
#define EFFECTSOVERTIME_COLUMN_IMMEDIATEPULSE   7

// The stats a damage over time effect drains: health, chi, focus, drunk
#define DAMAGEOVERTIME_NUM_STATS                4

// How likely a decapitation keeps the head on
#define DECAPITATION_CHANCE                     0.2f

// How likely the follower comments on the death of a boss
#define BOSS_KILL_COMMENT_CHANCE                1.0f
// Why a transformation ended
#define TLK_STRREF_INSUFFICIENT_CHI             113474
#define TLK_STRREF_OUT_OF_FOCUS                 75430
// Columns of statmodify.2da
#define STATMODIFY_COLUMN_SCALED                1
#define STATMODIFY_COLUMN_DAMAGE                2
#define STATMODIFY_COLUMN_HEALTH                3
#define STATMODIFY_COLUMN_FLOATY                7
#define STATMODIFY_COLUMN_ANIMATION             8
#define STATMODIFY_COLUMN_DAMAGEDEVENT          9
#define STATMODIFY_NUM_STATS                    4
// Columns of poison.2da
#define POISON_COLUMN_DURATIONVFX               7
#define POISON_COLUMN_LARGEVFX                  8
#define POISON_COLUMN_ADDITIONALSTATUS          14
// Why the floaties are hidden while a transformation starts
#define TRANSFORMATION_HIDE_REASON              16

int CEffectListHandler::OnApplyLink(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    pEffect->UpdateLinked();
    CGameEffect* pLeftEffect = pEffect->m_pLinkLeft;
    if (pLeftEffect != NULL)
    {
        pObject->Effects_ApplyEffect(pLeftEffect, FALSE, FALSE);
    }
    CGameEffect* pRightEffect = pEffect->m_pLinkRight;
    if (pRightEffect != NULL)
    {
        pObject->Effects_ApplyEffect(pRightEffect, FALSE, FALSE);
    }
    pEffect->SetLinked(NULL, NULL);
    return DELETE_EFFECT;
}

// PC 0x0050CF70
int CEffectListHandler::OnApplyEffectStatModify(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (!pObject || !pObject->AsCCreature() || !pEffect)
    {
        return DELETE_EFFECT;
    }
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_STATMODIFY);
    int nRow = pEffect->GetRowIndex();
    CCreature* pCreature = pObject->AsCCreature();
    BOOL bUnblockable;
    if (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL)
    {
        bUnblockable = TRUE;
    }
    else
    {
        bUnblockable = FALSE;
    }
    BOOL bScaled = FALSE;
    pTable->GetINTEntry(nRow, STATMODIFY_COLUMN_SCALED, &bScaled);
    BOOL bDamage = FALSE;
    pTable->GetINTEntry(nRow, STATMODIFY_COLUMN_DAMAGE, &bDamage);
    int nFloaty = 0;
    pTable->GetINTEntry(nRow, STATMODIFY_COLUMN_FLOATY, &nFloaty);
    BOOL bAnimation = FALSE;
    pTable->GetINTEntry(nRow, STATMODIFY_COLUMN_ANIMATION, &bAnimation);
    BOOL bDamagedEvent = FALSE;
    pTable->GetINTEntry(nRow, STATMODIFY_COLUMN_DAMAGEDEVENT, &bDamagedEvent);
    BOOL bAnimationPlayed = FALSE;
    BOOL bEventSent = FALSE;
    for (int nStat = 0; nStat < STATMODIFY_NUM_STATS; nStat++)
    {
        float fAmount = 0.0f;
        BOOL bAbsorbed = FALSE;
        pTable->GetFLOATEntry(nRow, STATMODIFY_COLUMN_HEALTH + nStat, &fAmount);
        if (fAmount != 0.0f)
        {
            if (bScaled > 0)
            {
                fAmount *= pEffect->GetInteger(0);
                if (pEffect->GetFloat(0) != 0.0f)
                {
                    fAmount *= pEffect->GetFloat(0);
                }
            }
            float fModified = fAmount;
            if (bDamage)
            {
                fModified = pCreature->ModifyDamageTaken(nStat, fAmount, pEffect->GetSpellId(), pEffect->m_oidCreator, pEffect->GetSubType() == EFFECT_SUBTYPE_SUPERNATURAL, bUnblockable, bAbsorbed);
            }
            if (nFloaty > 0)
            {
                if (CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->m_oidSelf))
                {
                    CExoString sText;
                    STR_RES strRes;
                    sText.Format("%d", (int)fModified);
                    if (pCreature->GetBit(GAMEOBJECT_BIT_PLOT))
                    {
                        g_pExoBase->GetTlkTable()->Fetch(STRREF_FLOATY_IMMUNE, strRes, 0, TRUE, TRUE);
                        sText = strRes.m_sString;
                        nFloaty = FLOATY_TYPE_IMMUNE;
                    }
                    else if (pCreature->GetStatus(STATUS_BLOCKING))
                    {
                        if (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL)
                        {
                            if (pEffect->GetInteger(5) == 0)
                            {
                                g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
                                g_pExoBase->GetTlkTable()->Fetch(STRREF_FLOATY_UNBLOCKABLE, strRes, 0, TRUE, TRUE);
                                sText = strRes.m_sString;
                                nFloaty = FLOATY_TYPE_UNBLOCKABLE;
                            }
                        }
                        else if (fModified > 0.0f)
                        {
                            g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_FLOATY_BLOCKED_PART, strRes, 0, TRUE, TRUE);
                            sText = strRes.m_sString;
                        }
                        else
                        {
                            g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_FLOATY_BLOCKED, strRes, 0, TRUE, TRUE);
                            sText = strRes.m_sString;
                        }
                    }
                    else if (fAmount != 0.0f && fModified == 0.0f && bAbsorbed && (!pCreature->GetStatus(STATUS_BLOCKING) || (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL)))
                    {
                        g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
                        g_pExoBase->GetTlkTable()->Fetch(STRREF_FLOATY_ABSORBED, strRes, 0, TRUE, TRUE);
                        sText = strRes.m_sString;
                    }
                    if (g_nShowFloaties > 0)
                    {
                    if (CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->m_oidSelf))
                    {
                            CFloatyManager().CreateFloatyTextFireAndForget(pCreature, nFloaty, sText);
                    }
                    }
                }
            }
            pCreature->ModifyStat(nStat, bDamage ? -fModified : fModified);
            if (!pCreature->GetStatus(STATUS_KNOCKED_DOWN))
            {
                if (bDamage)
                {
                    pCreature->SetLastDamageAmount(nStat, -(int)fModified);
                    pCreature->m_nLastHitStyle = pEffect->GetSpellId();
                    if (bDamagedEvent > 0 && !bEventSent)
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = SCRIPTEVENT_TYPE_DAMAGED;
                        pEvent->SetObjectID(0, pEffect->m_oidCreator.m_nId);
                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pEffect->m_oidCreator, pCreature->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        bEventSent = TRUE;
                    }
                }
                if (bAnimation > 0 && !bAnimationPlayed)
                {
                    int nType = -1;
                    int nAnimation = 1;
                    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
                    BOOL bReaction = FALSE;
                    if (pCreator && pCreator->m_nCutsceneMove != -1)
                    {
                        CCutsceneStyleMove* pMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(pCreator->m_nCutsceneMove);
                        if (pMove->m_nReactionAnim > 0)
                        {
                            nAnimation = pMove->m_nReactionAnim;
                            nType = 1;
                            pMove->m_bReactionPlayed = TRUE;
                            bReaction = TRUE;
                        }
                    }
                    if (!bReaction)
                    {
                        pCreature->ResolveDamageAnimation((int)fModified, pEffect->GetInteger(1), pEffect->GetInteger(2), pEffect->GetInteger(3), &nType, &nAnimation);
                    }
                    if (!pCreature->GetStatus(STATUS_NO_DAMAGE_ANIMATION))
                    {
                        pCreature->SetStatus(STATUS_DAMAGE_REACTION, TRUE, -1, 2.0f);
                        pCreature->GetCombatAnimation()->PlayDamageAnimation(nAnimation, nType, (int)fModified, FALSE);
                    }
                    bAnimationPlayed = TRUE;
                }
            }
        }
    }
    return DELETE_EFFECT;
}

// Columns of multipleeffects.2da: effect_N, parameter_N and overrideduration_N for five effects
// (effect_N is column 3N - 2)
#define MULTIPLEEFFECTS_NUM_EFFECTS             5
#define MULTIPLEEFFECTS_COLUMNS_PER_EFFECT      3

// the managed floaty of an effect made of several effects
#define FLOATY_TYPE_EFFECT                      12
// PC 0x00505A70
int CEffectListHandler::OnRemoveEffectStatModify(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}
// PC 0x00505A80
int CEffectListHandler::OnApplyEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        C2DA* pStatModifyBase = g_pRules->Get2DArrays()->Get2DA(TWODA_STATMODIFYBASE);
        int nRow = pEffect->GetRowIndex();

        float fDuration = 0.0f;
        pStatModifyBase->GetFLOATEntry(nRow, STATMODIFYBASE_COLUMN_DURATION, &fDuration);
        pEffect->m_fDuration = fDuration;

        int nFloaty = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_FLOATY, &nFloaty);
        BOOL bCompound = FALSE;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_COMPOUND, &bCompound);
        BOOL bModifyStat = FALSE;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_MODIFYSTAT, &bModifyStat);

        for (int nStat = 0; nStat < STATMODIFYBASE_NUM_STATS; nStat++)
        {
            int nAmount = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_HEALTH + nStat, &nAmount);
            if (nAmount > 0)
            {
                if (bCompound > 0)
                {
                    nAmount *= pEffect->GetInteger(0);
                }

                if (pObject->AsCPlayerCreature() != NULL)
                {
                    pCreature->ModifyStatBase(nStat, nAmount, bModifyStat);
                }
                else
                {
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "OnApplyEffectStatModifyBase : Can only modify a stat base for the PLAYER");
                }
            }
        }

        BOOL bInvulnerable = FALSE;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_INVULNERABLE, &bInvulnerable);
        if (bInvulnerable > 0)
        {
            pCreature->SetBit(GAMEOBJECT_BIT_PLOT);
            bool bShowFloaty = nFloaty > 0 && CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->GetId());
            if (bShowFloaty)
            {
                CFloatyManager().CreateFloatyTextFireAndForget(pCreature, nFloaty, TLK_STRREF_INVULNERABLE);
            }
        }

        BOOL bUnlimitedChi = FALSE;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_UNLIMITEDCHI, &bUnlimitedChi);
        if (bUnlimitedChi > 0)
        {
            bool bShowFloaty = nFloaty > 0 && CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->GetId());
            if (bShowFloaty)
            {
                CFloatyManager().CreateFloatyTextFireAndForget(pCreature, nFloaty, TLK_STRREF_UNLIMITED_CHI);
            }
        }

        int nCrustEffect = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_CRUSTEFFECT, &nCrustEffect);
        if (nCrustEffect > 0)
        {
            CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
        }

        int nStatus = 0;
        pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_STATUS, &nStatus);
        if (nStatus > 0)
        {
            pCreature->SetStatus(nStatus, TRUE, nRow, 2.0f);
        }

        if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_TEMPORARY ||
            pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_TEMPORARY2 ||
            pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT ||
            pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT2)
        {
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x00505DD0
int CEffectListHandler::OnRemoveEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            C2DA* pStatModifyBase = g_pRules->Get2DArrays()->Get2DA(TWODA_STATMODIFYBASE);
            int nRow = pEffect->GetRowIndex();

            if (pEffect->GetGemSlot() >= 0 && pCreature->AsCPlayerCreature() != NULL)
            {
                pCreature->AsCPlayerCreature()->MoveGemFromAmuletToInventory(pEffect->GetGemSlot());
            }

            BOOL bInvulnerable = FALSE;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_INVULNERABLE, &bInvulnerable);
            if (bInvulnerable > 0)
            {
                pCreature->ClearBit(GAMEOBJECT_BIT_PLOT);
            }

            BOOL bUnlimitedChi = FALSE;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_UNLIMITEDCHI, &bUnlimitedChi);
            if (bUnlimitedChi > 0)
            {
                pCreature->SetStatus(STATUS_CHI_LOCKED, FALSE, (unsigned long)-1, 2.0f);
                pCreature->SetStatus(STATUS_CHI_MODE, FALSE, (unsigned long)-1, 2.0f);
            }

            int nStatus = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_STATUS, &nStatus);
            if (nStatus > 0)
            {
                pCreature->SetStatus(nStatus, FALSE, (unsigned long)-1, 2.0f);
            }

            int nCrustEffect = 0;
            pStatModifyBase->GetINTEntry(nRow, STATMODIFYBASE_COLUMN_CRUSTEFFECT, &nCrustEffect);
            if (nCrustEffect > 0)
            {
                CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00505F20
int CEffectListHandler::OnApplyEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
        if (pCreator != NULL)
        {
            int nRow = pEffect->GetRowIndex();
            C2DA* pStatTransfer = g_pRules->Get2DArrays()->Get2DA(TWODA_STATTRANSFER);

            int nTargetAmount = 0;
            int nAttackerAmount = 0;
            BOOL bCompound = FALSE;
            pStatTransfer->GetINTEntry(nRow, "Compound", &bCompound);
            if (bCompound > 0)
            {
                nTargetAmount = pEffect->GetInteger(0);
                nAttackerAmount = pEffect->GetInteger(0);
            }

            int nStatToCheck = -1;
            pStatTransfer->GetINTEntry(nRow, "StatToCheck", &nStatToCheck);
            int nStatValue = 1;
            if (nStatToCheck >= 0)
            {
                nStatValue = pCreature->GetStat(nStatToCheck);
            }
            if (nStatValue > 0)
            {
                int nTargetEffect = 0;
                pStatTransfer->GetINTEntry(nRow, "TargetEffect", &nTargetEffect);
                CGameEffect* pTargetEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_STATMODIFY, nTargetEffect);
                pTargetEffect->m_nSpellId = pEffect->GetSpellId();
                pTargetEffect->SetCreator(pEffect->m_oidCreator);
                pTargetEffect->SetInteger(0, nTargetAmount);
                pTargetEffect->SetFloat(0, pEffect->GetFloat(0));
                pCreature->ApplyEffect(pTargetEffect, FALSE, FALSE);

                int nAttackerEffect = 0;
                pStatTransfer->GetINTEntry(nRow, "AttackerEffect", &nAttackerEffect);
                CGameEffect* pAttackerEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_STATMODIFY, nAttackerEffect);
                pAttackerEffect->m_nSpellId = pEffect->GetSpellId();
                pAttackerEffect->SetCreator(pEffect->m_oidCreator);
                pAttackerEffect->SetInteger(0, nAttackerAmount);
                pAttackerEffect->SetFloat(0, pEffect->GetFloat(1));
                pCreator->ApplyEffect(pAttackerEffect, FALSE, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectStatTransfer(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0050D6A0
int CEffectListHandler::OnApplyEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, "NULL effect passed to OnApplyEffectStyleDescriptorMod");
        return STORE_EFFECT;
    }

    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature != NULL)
        {
            int nStyle = pEffect->GetInteger(0);
            int nStat = pEffect->GetRowIndex();
            float fAmount = pEffect->GetFloat(0);
            for (int nIndex = 0; nIndex < pCreature->m_lStyles.num; nIndex++)
            {
                if (pCreature->m_lStyles[nIndex]->m_nStyle == nStyle)
                {
                    pCreature->m_lStyles[nIndex]->ModStat(nStat, fAmount, FALSE);
                }
            }
        }
    }

    if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_PERMANENT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INNATE)
    {
        return DELETE_EFFECT;
    }
    return STORE_EFFECT;
}

// PC 0x0050D7A0
int CEffectListHandler::OnRemoveEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_PERMANENT || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INNATE)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature != NULL)
    {
        int nStyle = pEffect->GetInteger(0);
        int nStat = pEffect->GetRowIndex();
        float fAmount = pEffect->GetFloat(0);
        for (int nIndex = 0; nIndex < pCreature->m_lStyles.num; nIndex++)
        {
            if (pCreature->m_lStyles[nIndex]->m_nStyle == nStyle)
            {
                pCreature->m_lStyles[nIndex]->ModStat(nStat, fAmount * -1.0f, FALSE);
            }
        }
        return DELETE_EFFECT;
    }
    return DELETE_EFFECT;
}

// PC 0x005061C0
int CEffectListHandler::OnApplyEffectDebilitation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject && pObject->AsCCreature() && pEffect)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (!pCreature->GetBit(GAMEOBJECT_BIT_PLOT) && !pCreature->GetIsStunnedOrKnockedDown())
        {
            C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_DEBILITATION);
            int nRow = pEffect->GetRowIndex();
            int nStatus = 0;
            pTable->GetINTEntry(nRow, "Status", &nStatus);
            BOOL bStackable = FALSE;
            pTable->GetINTEntry(nRow, "Stackable", &bStackable);
            BOOL bValid = TRUE;
            if ((nStatus == 0 || (nStatus > 0 && !bStackable)) && pCreature->GetStatus((unsigned short)nStatus, nRow))
            {
                bValid = FALSE;
            }
            if (bValid)
            {
                pCreature->SetStatus((unsigned short)nStatus, TRUE, nRow, 2.0f);
                if (nStatus == STATUS_NO_PAIN_SOUND)
                {
                    pCreature->SetStatus(STATUS_HELPLESS, TRUE, nRow, 0.0f);
                }
                if (pCreature->m_pCdFighter)
                {
                    pCreature->m_pCdFighter->SetIdle();
                }
                CExoString sReady("");
                float fBlendTime = 0.0f;
                float fSpeed = 0.0f;
                pCreature->GetCombatAnimation()->GetReadyAnimInfo(sReady, &fSpeed, &fBlendTime);
                if (sReady != "ready")
                {
                    pCreature->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                    pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
                }
                float fTimeFactor = 0.0f;
                pTable->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
                if (fTimeFactor > 0.0f)
                {
                    pCreature->SetTimeFactorOverall(fTimeFactor);
                }
                BOOL bDisableAI = FALSE;
                pTable->GetINTEntry(nRow, "DisableAI", &bDisableAI);
                if (bDisableAI > 0)
                {
                    pCreature->m_bDisableCombatAI = TRUE;
                }
                int nImpactEffect = 0;
                pTable->GetINTEntry(nRow, "ImpactVisualEffect", &nImpactEffect);
                if (nImpactEffect > 0)
                {
                    pCreature->VisualEffect_Create(nImpactEffect, TRUE, EFFECT_LOD_ALWAYS, 0, 0, -1, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
                }
                int nCrust = 0;
                if (pCreature->IsLarge())
                {
                    pTable->GetINTEntry(nRow, "LargeCrustEffect", &nCrust);
                }
                else
                {
                    pTable->GetINTEntry(nRow, "DurationCrustEffect", &nCrust);
                }
                if (nCrust > 0)
                {
                    CCrustEffect::Create(nCrust, pCreature->m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, FALSE, FALSE, TRUE);
                }
                int nTexture = 0;
                pTable->GetINTEntry(nRow, "TextureReplace", &nTexture);
                if (nTexture > 0)
                {
                    pCreature->ResolveTextureReplace(nTexture);
                }
                if (pEffect->GetShowFloaties(pObject) && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
                {
                    int nFloaty = 0;
                    pTable->GetINTEntry(nRow, "FloatyStrRef", &nFloaty);
                    if (pCreature->GetIsSelectedHenchman())
                    {
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
                        {
                            g_pAppBase->GetGuiManager()->GetCurrentSelectedHenchman()->SetHenchmanStatus(nFloaty, TRUE);
                            pEffect->m_nManagedFloatyID = nFloaty;
                        }
                    }
                    else
                    {
                        unsigned int nFloatyID = CFloatyManager().CreateFloatyTextManaged(pCreature, FLOATY_TYPE_POISON, nFloaty);
                        pEffect->m_nManagedFloatyID = nFloatyID;
                    }
                }
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x00506700
int CEffectListHandler::OnRemoveEffectDebilitation(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL || pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    int nRow = pEffect->GetRowIndex();
    C2DA* pDebilitation = g_pRules->Get2DArrays()->Get2DA(TWODA_DEBILITATION);
    int nStatus = 0;
    pDebilitation->GetINTEntry(nRow, "Status", &nStatus);
    if (nStatus == 0 || (nStatus > 0 && pCreature->m_cStatusList.HasStatus((unsigned short)nStatus, nRow)))
    {
        pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
        if (nStatus == STATUS_NO_PAIN_SOUND)
        {
            pCreature->SetStatus(STATUS_HELPLESS, FALSE, (unsigned long)-1, 2.0f);
        }
    }

    float fTimeFactor = 0.0f;
    pDebilitation->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
    if (fTimeFactor > 0.0f)
    {
        pCreature->SetTimeFactorOverall(1.0f / fTimeFactor);
    }

    BOOL bDisableAI = FALSE;
    pDebilitation->GetINTEntry(nRow, "DisableAI", &bDisableAI);
    if (bDisableAI > 0)
    {
        pCreature->m_bDisableCombatAI = FALSE;
    }

    int nCrustEffect = 0;
    if (pCreature->IsLarge())
    {
        pDebilitation->GetINTEntry(nRow, "LargeCrustEffect", &nCrustEffect);
    }
    else
    {
        pDebilitation->GetINTEntry(nRow, "DurationCrustEffect", &nCrustEffect);
    }
    if (nCrustEffect > 0)
    {
        CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
    }

    int nAnimation = 0;
    pDebilitation->GetINTEntry(nRow, "Animation", &nAnimation);
    if (nAnimation > 0 && pCreature->GetCombatAnimation() != NULL)
    {
        pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
    }

    BOOL bTextureReplace = FALSE;
    pDebilitation->GetINTEntry(nRow, "TextureReplace", &bTextureReplace);
    if (bTextureReplace > 0)
    {
        pCreature->ResolveTextureReplace(FALSE);
    }

    if (pCreature->GetIsSelectedHenchman())
    {
        if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN) != NULL)
        {
            ((CPanelCurrentSelectedHenchman*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))->SetHenchmanStatus(pEffect->m_nManagedFloatyID, FALSE);
        }
    }
    else
    {
        unsigned long nFloatyID = pEffect->m_nManagedFloatyID;
        if (nFloatyID > 0)
        {
            CFloatyManager().KillElementManaged(nFloatyID, pCreature->GetId());
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00506A60
int CEffectListHandler::OnApplyEffectMultipleEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL || pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    C2DA* pMultipleEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_MULTIPLEEFFECTS);
    int nRow = pEffect->GetRowIndex();
    unsigned int nFloatyID = 0;
    BOOL bTimed = FALSE;
    BOOL bShowFloaty = CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->GetId()) || pCreature->GetIsSelectedHenchman();
    int nFloatyStrRef = 0;
    pMultipleEffects->GetINTEntry(nRow, "FloatyStrRef", &nFloatyStrRef);
    if (bShowFloaty)
    {
        if (nFloatyStrRef <= 0)
        {
            bShowFloaty = FALSE;
        }
        else if (pCreature->GetIsSelectedHenchman())
        {
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN) != NULL)
            {
                g_pAppBase->GetGuiManager()->GetCurrentSelectedHenchman()->SetHenchmanStatus(nFloatyStrRef, TRUE);
                nFloatyID = nFloatyStrRef;
            }
        }
        else
        {
            nFloatyID = CFloatyManager().CreateFloatyTextManaged(pCreature, FLOATY_TYPE_EFFECT, nFloatyStrRef);
        }
    }

    pCreature->GetCGameObject_Effects()->m_bEffectsChanged = TRUE;
    for (int nIndex = 1; nIndex <= MULTIPLEEFFECTS_NUM_EFFECTS; nIndex++)
    {
        int nEffect = 0;
        int nParameter = 0;
        pMultipleEffects->GetINTEntry(nRow, nIndex * MULTIPLEEFFECTS_COLUMNS_PER_EFFECT - 2, &nEffect);
        if (nEffect > 0)
        {
            pMultipleEffects->GetINTEntry(nRow, nIndex * MULTIPLEEFFECTS_COLUMNS_PER_EFFECT - 1, &nParameter);
            CGameEffect* pNewEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nParameter);
            float fOverrideDuration;
            pMultipleEffects->GetFLOATEntry(nRow, nIndex * MULTIPLEEFFECTS_COLUMNS_PER_EFFECT, &fOverrideDuration);
            if (fOverrideDuration > 0.0f)
            {
                pNewEffect->m_fOverrideDuration = fOverrideDuration;
            }
            else
            {
                pNewEffect->m_fDuration = pEffect->GetDuration();
            }
            if (bShowFloaty)
            {
                pNewEffect->m_bShowFloaties = FALSE;
                pNewEffect->m_nManagedFloatyID = nFloatyID;
                if (pNewEffect->m_fOverrideDuration > 0.0f || pNewEffect->m_fDuration > 0.0f)
                {
                    bTimed = TRUE;
                }
            }
            BOOL bScripted = pEffect->m_bScripted;
            pNewEffect->m_bScripted = bScripted;
            pNewEffect->m_nSpellId = pEffect->GetSpellId();
            pNewEffect->SetCreator(pEffect->m_oidCreator);
            pNewEffect->SetObjectID(0, pEffect->GetObjectID(0));
            pNewEffect->SetObjectID(1, pEffect->GetObjectID(1));
            pCreature->ApplyEffect(pNewEffect, FALSE, FALSE);
        }
    }
    pCreature->GetCGameObject_Effects()->m_bEffectsChanged = FALSE;

    if (!bTimed && bShowFloaty)
    {
        CFloatyManager().KillElementManaged(nFloatyID, pCreature->GetId());
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectMultipleEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x00506DB0
int CEffectListHandler::OnApplyEffectDecapitation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nRow = pEffect->GetRowIndex();
            C2DA* pDecapitation = g_pRules->Get2DArrays()->Get2DA(TWODA_DECAPITATION);
            BOOL bDecapitate = TRUE;
            int nAppearance = pCreature->GetAppearanceType();
            int nNeckSocketType = 0;
            g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(nAppearance, "NeckSocketType", &nNeckSocketType);
            int nNeckSocket = 0;
            pDecapitation->GetINTEntry(nRow, "NeckSocket", &nNeckSocket);
            if (nNeckSocketType != nNeckSocket)
            {
                bDecapitate = FALSE;
            }
            if ((float)rand() * (1.0f / RAND_MAX) <= DECAPITATION_CHANCE)
            {
                bDecapitate = FALSE;
            }
            else
            {
                if (bDecapitate && g_pAppBase->GetGameOptions()->m_bGore)
                {
                    int nReplacementHead = 0;
                    pDecapitation->GetINTEntry(nRow, "ReplacementHead", &nReplacementHead);
                    if (nReplacementHead > 0)
                    {
                        pCreature->m_nHeadType = nReplacementHead;
                        pCreature->GetAppearance()->CreateHeadAppearance(pCreature->GetHeadType(), FALSE);
                    }
                }
            }
            int nDyingEffect = 1;
            if (bDecapitate)
            {
                pDecapitation->GetINTEntry(nRow, "DyingEffect", &nDyingEffect);
            }
            if (nDyingEffect > 0)
            {
                CGameEffect* pDying = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DEATH, nDyingEffect);
                pDying->SetCreator(pCreature->GetId());
                pDying->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                pDying->m_nSpellId = pEffect->m_nSpellId;
                pDying->m_bScripted = pEffect->m_bScripted;
                pCreature->ApplyEffect(pDying, FALSE, FALSE);
            }
        }
    }
    return nResult;
}

int CEffectListHandler::OnRemoveEffectDecapitation(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050D8C0
int CEffectListHandler::OnApplyEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject && pObject->AsCCreature() && pEffect)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        if (nRow > 0 && !pCreature->GetStatus(STATUS_POISONED, nRow))
        {
            float fPeriod = 0.0f;
            C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_POISON);
            pTable->GetFLOATEntry(nRow, POISON_COLUMN_PERIOD, &fPeriod);
            pEffect->m_fHeartbeatInterval = fPeriod;
            CStyleDescriptor* pStyle = NULL;
            CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
            if (pCreator)
            {
                int nStyle = pCreator->GetStyleIndex(pEffect->GetSpellId());
                if (nStyle >= 0)
                {
                    pStyle = pCreator->m_lStyles[nStyle];
                }
            }
            for (int nDamageType = 0; nDamageType < 4; nDamageType++)
            {
                int nDamage = 0;
                pTable->GetINTEntry(nRow, nDamageType + POISON_COLUMN_DAMAGE, &nDamage);
                if (nDamage > 0)
                {
                    pEffect->SetInteger(nDamageType + 1, nDamage);
                    unsigned short nStatus = 0;
                    float fModifier = 1.0f;
                    switch (nDamageType)
                    {
                        case STAT_HEALTH:
                            nStatus = STATUS_POISON_HEALTH;
                            fModifier = pStyle ? pStyle->m_fHealthDamageModifier : 0.0f;
                            break;
                        case STAT_CHI:
                            nStatus = STATUS_POISON_CHI;
                            fModifier = pStyle ? pStyle->m_fChiDamageModifier : 0.0f;
                            break;
                        case STAT_FOCUS:
                            nStatus = STATUS_POISON_FOCUS;
                            fModifier = pStyle ? pStyle->m_fFocusDamageModifier : 0.0f;
                            break;
                        case STAT_DRUNK:
                            nStatus = STATUS_POISON_DRUNK;
                            fModifier = pStyle ? pStyle->m_fDrunkDamageModifier : 0.0f;
                            break;
                    }
                    pCreature->SetStatus(nStatus, TRUE, nRow, 2.0f);
                    pEffect->SetFloat(0, fModifier);
                }
            }
            int nCrust = 0;
            int nColumn = POISON_COLUMN_CRUST;
            if (pCreature->IsLarge())
            {
                nColumn = POISON_COLUMN_CRUST_LARGE;
            }
            pTable->GetINTEntry(nRow, nColumn, &nCrust);
            if (nCrust > 0)
            {
                CCrustEffect::Create(nCrust, pCreature->m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
            }
            int nSound = 0;
            pTable->GetINTEntry(nRow, POISON_COLUMN_SOUND, &nSound);
            if (nSound > 0)
            {
                pCreature->SoundSource_PlaySoundSet(nSound);
            }
            pCreature->SetStatus(STATUS_POISONED, TRUE, nRow, 2.0f);
            int nAdditionalStatus = 0;
            pTable->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS, &nAdditionalStatus);
            if (nAdditionalStatus > 0)
            {
                pCreature->SetStatus((unsigned short)nAdditionalStatus, TRUE, nRow, 2.0f);
                if (!pCreature->AsCPlayerCreature())
                {
                    pCreature->m_bDisplayStatusFloaties = FALSE;
                    pCreature->SetStatus(STATUS_POISON_HELPLESS, TRUE, nRow, 2.0f);
                    pCreature->m_bDisplayStatusFloaties = TRUE;
                }
                pCreature->RemoveSlamVisualEffect();
                pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
            }
            BOOL bSelected = pCreature->GetIsSelectedHenchman();
            bool bShowFloaty = bSelected || CFloatyManager().ResolveFloatyDisplayed(pEffect->m_oidCreator, pCreature->m_oidSelf);
            if (bShowFloaty && pEffect->GetShowFloaties(pObject))
            {
                int nFloaty = 0;
                pTable->GetINTEntry(nRow, POISON_COLUMN_FLOATY, &nFloaty);
                if (pCreature->GetIsSelectedHenchman())
                {
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
                    {
                        g_pAppBase->GetGuiManager()->GetCurrentSelectedHenchman()->SetHenchmanStatus(nFloaty, TRUE);
                        pEffect->m_nManagedFloatyID = nFloaty;
                    }
                }
                else
                {
                    pEffect->m_nManagedFloatyID = CFloatyManager().CreateFloatyTextManaged(pCreature, FLOATY_TYPE_POISON, nFloaty);
                }
            }
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x00507060
int CEffectListHandler::OnPulseEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (!pCreature->GetIsStunnedOrKnockedDown())
        {
            for (int nStat = 0; nStat < DAMAGEOVERTIME_NUM_STATS; nStat++)
            {
                int nAmount = pEffect->GetInteger(nStat + 1);
                if (nAmount > 0)
                {
                    int n2DAEffect = 0;
                    switch (nStat)
                    {
                        case STAT_HEALTH:
                            n2DAEffect = EFFECT_2DA_DAMAGEHEALTHNOANIM;
                            break;
                        case STAT_CHI:
                            n2DAEffect = EFFECT_2DA_DAMAGECHI;
                            break;
                        case STAT_FOCUS:
                            n2DAEffect = EFFECT_2DA_DAMAGEFOCUS;
                            break;
                        case STAT_DRUNK:
                            n2DAEffect = EFFECT_2DA_DAMAGEDRUNK;
                            break;
                    }

                    CGameEffect* pDamage = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, nAmount);
                    pDamage->SetCreator(pEffect->m_oidCreator);
                    pDamage->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                    pDamage->m_bKeepBlockEffect = TRUE;
                    pDamage->SetInteger(0, nAmount);
                    pDamage->SetInteger(4, pEffect->m_nSpellId);
                    pDamage->SetInteger(5, TRUE);
                    pDamage->SetFloat(0, pEffect->GetFloat(0));
                    pCreature->ApplyEffect(pDamage, FALSE, FALSE);
                }
            }
        }
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x005071B0
int CEffectListHandler::OnRemoveEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject && pObject->AsCCreature())
    {
        if (pEffect)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nRow = pEffect->GetRowIndex();
            for (int nStat = 0; nStat < DAMAGEOVERTIME_NUM_STATS; nStat++)
            {
                int nDamage = pEffect->GetInteger(nStat + 1);
                if (nDamage > 0)
                {
                    int nStatus = 0;
                    switch (nStat)
                    {
                        case STAT_HEALTH:
                            nStatus = STATUS_POISON_HEALTH;
                            break;
                        case STAT_CHI:
                            nStatus = STATUS_POISON_CHI;
                            break;
                        case STAT_FOCUS:
                            nStatus = STATUS_POISON_FOCUS;
                            break;
                        case STAT_DRUNK:
                            EXOLOG("OnRemoveEffectDamageOverTime: drunk damage %d\n", nDamage);
                            break;
                    }
                    pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
                }
            }

            int nCrustEffect = 0;
            int nColumn = POISON_COLUMN_DURATIONVFX;
            if (pCreature->IsLarge())
            {
                nColumn = POISON_COLUMN_LARGEVFX;
            }
            g_pRules->Get2DArrays()->Get2DA(TWODA_POISON)->GetINTEntry(nRow, nColumn, &nCrustEffect);
            if (nCrustEffect > 0)
            {
                CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
            }
            pCreature->SetStatus(STATUS_POISONED, FALSE, nRow, 2.0f);

            int nStatus = 0;
            g_pRules->Get2DArrays()->Get2DA(TWODA_POISON)->GetINTEntry(nRow, POISON_COLUMN_ADDITIONALSTATUS, &nStatus);
            if (nStatus > 0)
            {
                pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
            }
            if (pCreature->GetStatus(STATUS_POISON_HELPLESS, nRow) || pCreature->AsCPlayerCreature())
            {
                pCreature->SetStatus(STATUS_POISON_HELPLESS, FALSE, nRow, 2.0f);
                if (pCreature->GetCombatAnimation())
                {
                    pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
                }
            }

            if (pCreature->GetIsSelectedHenchman())
            {
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
                {
                    ((CPanelCurrentSelectedHenchman*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))->SetHenchmanStatus(pEffect->GetManagedFloatyID(), FALSE);
                }
            }
            else
            {
                unsigned long nFloatyID = pEffect->GetManagedFloatyID();
                if (nFloatyID > 0)
                {
                    CFloatyManager().KillElementManaged(nFloatyID, pCreature->GetId());
                }
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x005073E0
int CEffectListHandler::OnApplyEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (!pCreature->GetIsStunnedOrKnockedDown())
        {
            int nRow = pEffect->GetRowIndex();
            if (nRow >= 0 && !pCreature->GetStatus(STATUS_EFFECT_OVER_TIME, nRow))
            {
                float fDuration = 0.0f;
                float fPeriod = 0.0f;
                C2DA* pEffectsOverTime = g_pRules->Get2DArrays()->Get2DA(TWODA_EFFECTSOVERTIME);
                pEffectsOverTime->GetFLOATEntry(nRow, EFFECTSOVERTIME_COLUMN_DURATION, &fDuration);
                pEffectsOverTime->GetFLOATEntry(nRow, EFFECTSOVERTIME_COLUMN_PERIOD, &fPeriod);
                pEffect->m_fDuration = fDuration;
                pEffect->m_fHeartbeatInterval = fPeriod;

                int n2DAEffect = 0;
                pEffectsOverTime->GetINTEntry(nRow, EFFECTSOVERTIME_COLUMN_EFFECT, &n2DAEffect);
                pEffect->SetInteger(0, n2DAEffect);

                float fEffectDuration = 0.0f;
                pEffectsOverTime->GetFLOATEntry(nRow, EFFECTSOVERTIME_COLUMN_EFFECTDURATION, &fEffectDuration);
                pEffect->SetFloat(0, fEffectDuration);

                CExoString sParameter;
                pEffectsOverTime->GetCExoStringEntry(nRow, EFFECTSOVERTIME_COLUMN_PARAMETER, &sParameter);
                pEffect->SetString(0, sParameter);

                BOOL bImmediatePulse = FALSE;
                pEffectsOverTime->GetINTEntry(nRow, EFFECTSOVERTIME_COLUMN_IMMEDIATEPULSE, &bImmediatePulse);
                if (bImmediatePulse > 0)
                {
                    pEffect->m_bImmediatePulse = TRUE;
                }

                pCreature->SetStatus(STATUS_EFFECT_OVER_TIME, TRUE, nRow, 2.0f);
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x005075E0
int CEffectListHandler::OnPulseEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int n2DAEffect = pEffect->GetInteger(0);
        CExoString sRowIndex = pEffect->GetString(0);
        CGameEffect* pNewEffect = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, sRowIndex.AsINT());
        if (pNewEffect != NULL)
        {
            pNewEffect->SetCreator(pEffect->m_oidCreator);
            pNewEffect->m_nSpellId = pEffect->GetSpellId();
            pObject->AsCCreature()->ApplyEffect(pNewEffect, FALSE, FALSE);
        }
    }
    return STORE_EFFECT;
}

// PC 0x005076C0
int CEffectListHandler::OnRemoveEffectEffectOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        pCreature->SetStatus(STATUS_EFFECT_OVER_TIME, FALSE, pEffect->GetRowIndex(), 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x00507710
int CEffectListHandler::OnApplyEffectTransformation(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_TRANSFORMATION);
            int nRow = pEffect->GetRowIndex();
            float fDuration = 0.0f;
            pTable->GetFLOATEntry(nRow, "Duration", &fDuration);
            pEffect->m_fDuration = fDuration;
            float fDelay = 0.0f;
            pTable->GetFLOATEntry(nRow, "Delay", &fDelay);
            int nAppearance = -1;
            if (pCreature->GetStatus(STATUS_TRANSFORMING))
            {
                CTemporaryStyle* pTransformation = pCreature->m_cTransformations.GetCurrentTransformation();
                if (pTransformation && pTransformation->AsCTransformation())
                {
                    nAppearance = pTransformation->AsCTransformation()->m_nPreviousAppearance;
                }
                pCreature->SetStatus(STATUS_TRANSFORMED, FALSE, (unsigned int)-1, 2.0f);
            }
            else
            {
                if (pCreature->AsCPlayerCreature())
                {
                    pCreature->AsCPlayerCreature()->SetTargetLock(TRUE);
                }
                pTable->GetINTEntry(nRow, "Appearance", &nAppearance);
                pCreature->SetStatus(STATUS_TRANSFORMED, TRUE, (unsigned int)-1, 2.0f);
                CCrustEffect::Finish(pCreature->m_oidSelf, pCreature->GetAppearance()->m_nSpawnCrust, TRUE);
                CCrustEffect::PostponeAllEffects(pCreature->m_oidSelf);
            }
            int nVisualEffect = 0;
            pTable->GetINTEntry(nRow, "VisualEffect", &nVisualEffect);
            if (nVisualEffect > 0)
            {
                pCreature->GetArea()->VisualEffect_CreateInArea(nVisualEffect, TRUE, EFFECT_LOD_NEVER, pCreature->m_cPositional.m_vPosition, 0, 0);
            }
            int nFlareEffect = 0;
            pTable->GetINTEntry(nRow, "StartFlareEffect", &nFlareEffect);
            if (nVisualEffect > 0)
            {
                pCreature->VisualEffect_Create(nFlareEffect, TRUE, EFFECT_LOD_NEVER, 0, 0, -1, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
                CFloatyManager().ShowAllElements(FALSE, TRANSFORMATION_HIDE_REASON);
            }
            pCreature->SetStatus(STATUS_NO_TRANSFORMATION, TRUE, nAppearance, 2.0f);
            pCreature->SetStatus(STATUS_TRANSFORM_START, TRUE, pEffect->GetInteger(1), 2.0f);
            pCreature->GetCombatAnimation()->Reset(FALSE, FALSE);
            CGameEffect* pDelayedEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_TRANSFORMATION, 0);
            pDelayedEffect->SetCreator(pCreature->m_oidSelf);
            pDelayedEffect->m_nRowIndex = nRow;
            pDelayedEffect->m_fDelay = fDelay;
            pDelayedEffect->SetInteger(0, nAppearance);
            pDelayedEffect->SetInteger(1, pEffect->GetInteger(1));
            pDelayedEffect->SetInteger(2, pEffect->GetInteger(2));
            pDelayedEffect->m_bScripted = TRUE;
            pCreature->ApplyEffect(pDelayedEffect, FALSE, FALSE);
            pEffect->m_bScripted = TRUE;
            pCreature->m_pTriggerList->TimeStopAllCombatAreas(TRUE);
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x00507B60
int CEffectListHandler::OnRemoveEffectTransformation(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->GetStatus(STATUS_TRANSFORMING))
        {
            pCreature->SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned long)-1, 2.0f);
            CCrustEffect::RestorePostponedEffects(pCreature->GetId());
        }
        pCreature->SetStatus(STATUS_NO_TRANSFORMATION, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_HELPLESS, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_HEALING, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_TRANSFORMATION_DONE, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x00507C20
int CEffectListHandler::OnApplyEffectTransform(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            int nRow = pEffect->GetRowIndex();
            int nAppearance = pEffect->GetInteger(0);
            CCreature* pCreature = pObject->AsCCreature();
            pCreature->Transform(nAppearance, -1);
            if (pCreature->GetStatus(STATUS_TRANSFORMING))
            {
                pCreature->SetOverrideBodyMaterial(pCreature->GetOverrideBody());
                pCreature->SetOverrideHeadMaterial(pCreature->GetOverrideHead());
            }
            int nStyle = pEffect->GetInteger(1);
            pCreature->StartStyleSwitch(nStyle, TRUE, TRUE);
            int nEndFlareEffect = 0;
            g_pRules->Get2DArrays()->Get2DA(TWODA_TRANSFORMATION)->GetINTEntry(nRow, "EndFlareEffect", &nEndFlareEffect);
            if (nEndFlareEffect > 0)
            {
                pCreature->VisualEffect_Create((unsigned short)nEndFlareEffect, TRUE, EFFECT_LOD_NEVER, 0, 0, (unsigned long)-1, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
                CFloatyManager().ShowAllElements(TRUE, TRANSFORMATION_HIDE_REASON);
            }
            pCreature->SetStatus(STATUS_TRANSFORM_START, FALSE, (unsigned long)-1, 2.0f);
            pCreature->SetStatus(STATUS_TRANSFORMATION, TRUE, nRow, 2.0f);
            pCreature->SetStatus(STATUS_HELPLESS, FALSE, (unsigned long)-1, 2.0f);
            g_pAppBase->GetCombat()->m_pCombatInput->Reset();
            pCreature->m_pTriggerList->TimeStopAllCombatAreas(FALSE);
            if (pCreature->GetStatus(STATUS_TRANSFORMATION_DEPLETED))
            {
                switch (pCreature->GetStatusFlag(STATUS_TRANSFORMATION_DEPLETED))
                {
                    case TRANSFORMATION_DEPLETED_FOCUS:
                        CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_FOCUS, TLK_STRREF_OUT_OF_FOCUS);
                        break;
                    case TRANSFORMATION_DEPLETED_CHI:
                        CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_CHI, TLK_STRREF_INSUFFICIENT_CHI);
                        break;
                }
                pCreature->SetStatus(STATUS_TRANSFORMATION_DEPLETED, FALSE, (unsigned long)-1, 2.0f);
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectTransform(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x00507EE0
int CEffectListHandler::OnApplyEffectTransformed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int nRow = pEffect->GetRowIndex();
        C2DA* pStyleCost = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLECOST);
        float fDuration = 0.0f;
        float fPeriod = 0.0f;
        pStyleCost->GetFLOATEntry(nRow, "Duration", &fDuration);
        pStyleCost->GetFLOATEntry(nRow, "Period", &fPeriod);
        pEffect->m_fDuration = fDuration;
        pEffect->m_fHeartbeatInterval = fPeriod;

        int nHeartbeatEffect = 0;
        pStyleCost->GetINTEntry(nRow, "HeartbeatEffect", &nHeartbeatEffect);
        if (nHeartbeatEffect > 0)
        {
            pEffect->SetInteger(0, nHeartbeatEffect);
            int nHeartbeatParameter = 0;
            pStyleCost->GetINTEntry(nRow, "HeartbeatParameter", &nHeartbeatParameter);
            pEffect->SetInteger(1, nHeartbeatParameter);
        }
        nResult = STORE_EFFECT;
    }
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005080B0
int CEffectListHandler::OnPulseEffectTransformed(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;

    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        if (pEffect->GetDuration() == -1.0f)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nRow = pEffect->GetRowIndex();

            BOOL bOnlyCheckForRemove = FALSE;
            g_pRules->Get2DArrays()->Get2DA(TWODA_STYLECOST)->GetINTEntry(nRow, "OnlyCheckForRemove", &bOnlyCheckForRemove);
            if (bOnlyCheckForRemove <= 0)
            {
                int n2DAEffect = pEffect->GetInteger(0);
                int nParameter = pEffect->GetInteger(1);

                CGameEffect* pHeartbeat = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, 0);
                EXOASSERTMSG(pHeartbeat, "Bad effect tag in CGameEffect passed to OnPulseEffectTransformed");
                pHeartbeat->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                pHeartbeat->m_bKeepBlockEffect = TRUE;
                pHeartbeat->SetInteger(0, nParameter);
                pHeartbeat->SetFloat(0, pCreature->GetCurrentStyleDescriptor()->m_fChiMod);
                pHeartbeat->SetCreator(pCreature->GetId());
                pCreature->ApplyEffect(pHeartbeat, FALSE, FALSE);
            }

            int nStat = -1;
            g_pRules->Get2DArrays()->Get2DA(TWODA_STYLECOST)->GetINTEntry(nRow, "Stat", &nStat);
            if (nStat > -1)
            {
                if (pCreature->GetStat(nStat) > 0)
                {
                    nResult = STORE_EFFECT;
                }
                else
                {
                    pCreature->SetStatus(STATUS_TRANSFORMING, TRUE, 1, 2.0f);
                    pCreature->SetStatus(STATUS_TRANSFORMATION_DEPLETED, TRUE, nStat, 2.0f);
                }
            }
        }
        else
        {
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x00508300
int CEffectListHandler::OnRemoveEffectTransformed(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        CTemporaryStyle* pTransformation = pCreature->m_cTransformations.GetCurrentTransformation();
        if (pTransformation != NULL && pCreature->GetStatus(STATUS_TRANSFORMING) && pCreature->GetStatusFlag(STATUS_TRANSFORMING) == 1)
        {
            int nStyle = pCreature->m_cTransformations.GetCurrentTransformation()->m_nStyle;
            pCreature->StartStyleSwitch(nStyle, FALSE, TRUE);
            pCreature->SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned long)-1, 2.0f);
            if (pTransformation->AsCTransformation() == NULL && pCreature->GetStatus(STATUS_TRANSFORMATION_DEPLETED))
            {
                switch (pCreature->GetStatusFlag(STATUS_TRANSFORMATION_DEPLETED))
                {
                    case TRANSFORMATION_DEPLETED_FOCUS:
                        CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_FOCUS, TLK_STRREF_OUT_OF_FOCUS);
                        break;
                    case TRANSFORMATION_DEPLETED_CHI:
                        CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_CHI, TLK_STRREF_INSUFFICIENT_CHI);
                        break;
                }
                pCreature->SetStatus(STATUS_TRANSFORMATION_DEPLETED, FALSE, (unsigned long)-1, 2.0f);
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00508460
int CEffectListHandler::OnApplyEffectViralEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        C2DA* pViral = g_pRules->Get2DArrays()->Get2DA(TWODA_VIRAL);
        if (nRow > 0 && !pCreature->GetStatus(STATUS_VIRAL, nRow))
        {
            int nHostEffect = 0;
            pViral->GetINTEntry(nRow, "HostEffect", &nHostEffect);
            if (nHostEffect > 0)
            {
                int nHostParameter = 0;
                pViral->GetINTEntry(nRow, "HostParameter", &nHostParameter);
                CGameEffect* pHostEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nHostEffect, nHostParameter);
                pHostEffect->SetCreator(pCreature->GetId());
                pCreature->ApplyEffect(pHostEffect, FALSE, FALSE);
                pCreature->SetStatus(STATUS_VIRAL, TRUE, nRow, 2.0f);
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x00508610
int CEffectListHandler::OnRemoveEffectViralEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_VIRAL, FALSE, pEffect->GetRowIndex(), 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x00508660
int CEffectListHandler::OnApplyEffectArmor(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->m_nCombatState != 0)
        {
            int nRow = pEffect->GetRowIndex();
            if (nRow > 0)
            {
                C2DA* pDamageArmor = g_pRules->Get2DArrays()->Get2DA(TWODA_DAMAGEARMOR);
                int nCrustEffect = 0;
                pDamageArmor->GetINTEntry(nRow, DAMAGEARMOR_COLUMN_DURATIONVFX, &nCrustEffect);
                if (nCrustEffect > 0)
                {
                    CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                }
                pCreature->SetStatus(STATUS_DAMAGE_ARMOR, TRUE, nRow, 2.0f);
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x00508730
int CEffectListHandler::OnRemoveEffectArmor(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pCreature->GetStatusFlag(STATUS_DAMAGE_ARMOR);
        int nCrustEffect = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_DAMAGEARMOR)->GetINTEntry(nRow, DAMAGEARMOR_COLUMN_DURATIONVFX, &nCrustEffect);
        CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
        pCreature->SetStatus(STATUS_DAMAGE_ARMOR, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050E1B0
int CEffectListHandler::OnApplyEffectAreaEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (!pObject || !pObject->AsCCreature() || !pEffect)
    {
        return DELETE_EFFECT;
    }
    CCreature* pCreature = pObject->AsCCreature();
    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
    int nRow = pEffect->GetRowIndex();
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_AREAEFFECT);
    Vector vPosition = pCreature->m_cPositional.m_vPosition;
    if (nRow > 0)
    {
        float fRadius = 0.0f;
        float fDurationMod = 0.0f;
        pTable->GetFLOATEntry(nRow, "Radius", &fRadius);
        CCreature* pOwner = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
        if (pOwner)
        {
            int nStyle = pOwner->GetStyleIndex(pEffect->GetSpellId());
            if (nStyle >= 0)
            {
                CStyleDescriptor* pStyle = pOwner->m_lStyles[nStyle];
                if (pStyle)
                {
                    fRadius *= pStyle->m_fAreaMod;
                    if (pEffect->IsTemporaryDuration())
                    {
                        fDurationMod = pStyle->m_fDurationMod;
                    }
                }
            }
        }
        float fOffset = 0.0f;
        pTable->GetFLOATEntry(nRow, "Offset", &fOffset);
        if (fOffset > 0.0f)
        {
            vPosition = vPosition + pCreature->m_cPositional.m_vOrientation * fOffset;
        }
        int nEffect = 0;
        pTable->GetINTEntry(nRow, "Effect", &nEffect);
        if (nEffect > 0)
        {
            int nParameter = 0;
            pTable->GetINTEntry(nRow, "Parameter", &nParameter);
            BOOL bIncludeApplier = FALSE;
            pTable->GetINTEntry(nRow, "IncludeApplier", &bIncludeApplier);
            float fDisableAI = 0.0f;
            pTable->GetFLOATEntry(nRow, "DisableAI", &fDisableAI);
            BOOL bCombatAreaOnly = FALSE;
            pTable->GetINTEntry(nRow, "CombatAreaOnly", &bCombatAreaOnly);
            BOOL bApplyToCorpses = FALSE;
            pTable->GetINTEntry(nRow, "ApplyToCorpses", &bApplyToCorpses);
            float fMaxDelay = 0.0f;
            float fMinDelay = 0.0f;
            pTable->GetFLOATEntry(nRow, "MaxDelay", &fMaxDelay);
            if (fMaxDelay > 0.0f)
            {
                pTable->GetFLOATEntry(nRow, "MinDelay", &fMinDelay);
            }
            float fSpeed = 0.0f;
            pTable->GetFLOATEntry(nRow, "Speed", &fSpeed);
            CObjectId* pInRange = NULL;
            int nInRange = g_pAppBase->GetCampaign()->GetAllInRange(pCreature->m_oidSelf.GetArea(), vPosition, OBJECT_TYPE_CREATURE, fRadius, &pInRange, TRUE, FALSE);
            CExoArrayList<CObjectId> lTargets;
            for (int nFound = 0; nFound < nInRange; nFound++)
            {
                lTargets.Add(pInRange[nFound]);
            }
            pInRange = NULL;
            if (bIncludeApplier || pEffect->m_oidCreator != g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
            {
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                if (pPlayer)
                {
                    Vector vDistance = pPlayer->m_cPositional.m_vPosition - vPosition;
                    float fDistance = vDistance * vDistance;
                    if (fDistance < fRadius * fRadius)
                    {
                        lTargets.Add(pPlayer->m_oidSelf);
                    }
                }
            }
            BOOL bIncludeCaster = FALSE;
            pTable->GetINTEntry(nRow, "IncludeCaster", &bIncludeCaster);
            for (int nTarget = 0; nTarget < lTargets.num; nTarget++)
            {
                if (bIncludeCaster || lTargets[nTarget] != pEffect->m_oidCreator)
                {
                    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(lTargets[nTarget]);
                    if (pTarget)
                    {
                        if ((bApplyToCorpses || (!pTarget->GetIsStunnedOrKnockedDown())) && (bIncludeApplier || pCreature != pTarget))
                        {
                            BOOL bValidTarget = TRUE;
                            if (bCombatAreaOnly > 0 && !pTarget->SameCombatArea(pCreature))
                            {
                                bValidTarget = FALSE;
                            }
                            int nValidity = pTarget->GetTargetingSystem()->GetCombatTargetValidity(pCreator, FALSE);
                            if (nValidity == TARGET_VALIDITY_FRIENDLY || (nValidity == TARGET_VALIDITY_NEUTRAL && pCreature->AsCPlayerCreature()) ||
                                (pCreature->AsCPlayerCreature() && nValidity == TARGET_VALIDITY_NEUTRAL && pTarget->GetIsSelectedHenchman()))
                            {
                                bValidTarget = FALSE;
                            }
                            if (bValidTarget)
                            {
                                CGameEffect* pNew = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nParameter);
                                pNew->SetCreator(pCreature->m_oidSelf);
                                int nEffectiveDamage = pEffect->m_nEffectiveDamage;
                                pNew->m_nEffectiveDamage = nEffectiveDamage;
                                pNew->SetSubType(EFFECT_SUBTYPE_MAGICAL);
                                if (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL)
                                {
                                    pNew->SetUnblockable(TRUE);
                                }
                                else
                                {
                                    pNew->SetUnblockable(FALSE);
                                }
                                pNew->m_nSpellId = pEffect->GetSpellId();
                                if (pEffect->IsTemporaryDuration())
                                {
                                    pNew->m_fDuration = pEffect->GetDuration() + fDurationMod;
                                }
                                BOOL bShowFloaties = pEffect->GetShowFloaties(pTarget);
                                pNew->m_bShowFloaties = bShowFloaties;
                                if (nEffect == AREAEFFECT_STATMODIFY_EFFECT)
                                {
                                    pNew->SetInteger(1, pEffect->GetInteger(1));
                                    pNew->SetInteger(2, pEffect->GetInteger(2));
                                }
                                pNew->SetObjectID(0, pEffect->GetObjectID(0));
                                pNew->SetObjectID(1, pEffect->GetObjectID(1));
                                float fDelay = 0.0f;
                                if (fSpeed > 0.0f)
                                {
                                    Vector vDistance = vPosition - pTarget->m_cPositional.m_vPosition;
                                    fDelay = (float)sqrt(vDistance * vDistance) / fSpeed;
                                }
                                else if (fMaxDelay > 0.0f)
                                {
                                    fDelay = (fMaxDelay - fMinDelay) * (rand() / 32767.0f) + fMinDelay;
                                }
                                pNew->m_fDelay = fDelay;
                                pTarget->ApplyEffect(pNew, FALSE, FALSE);
                                if (fDisableAI > 0.0f)
                                {
                                    CGameEffect* pDisable = g_pAppBase->GetCampaign()->Create2DAEffect(AREAEFFECT_DISABLE_EFFECT, 0);
                                    pDisable->SetCreator(pCreature->m_oidSelf);
                                    pDisable->m_fDuration = fDisableAI + fDurationMod;
                                    pTarget->ApplyEffect(pDisable, FALSE, FALSE);
                                }
                            }
                        }
                    }
                    else
                    {
                        CGameObject* pPlaceable = g_pAppBase->GetCampaign()->GetGameObject(lTargets[nTarget]);
                        if (pPlaceable && pPlaceable->AsCArtPlaceable())
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = SCRIPTEVENT_TYPE_DAMAGED;
                            pEvent->SetObjectID(0, lTargets[nTarget].GetId());
                            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pEffect->m_oidCreator, lTargets[nTarget], CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        }
                    }
                }
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAreaEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// The attribute an ability effect changes
#define ABILITY_BODY                            0
#define ABILITY_MIND                            1
#define ABILITY_SPIRIT                          2

// The icons of the attribute and movement effects
#define EFFECT_ICON_ABILITY_INCREASE_BODY       1
#define EFFECT_ICON_ABILITY_INCREASE_MIND       2
#define EFFECT_ICON_ABILITY_INCREASE_SPIRIT     3
#define EFFECT_ICON_ABILITY_DECREASE_BODY       4
#define EFFECT_ICON_ABILITY_DECREASE_MIND       5
#define EFFECT_ICON_ABILITY_DECREASE_SPIRIT     6
#define EFFECT_ICON_MOVEMENT_SPEED_INCREASE     7
#define EFFECT_ICON_MOVEMENT_SPEED_DECREASE     8

// The effect icons of the player (CPlayerCreature::m_aEffectIcons)
#define EFFECT_ICONS                            30
#define EFFECT_ICON_FLAGS                       0
#define EFFECT_ICON_COUNT                       1

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyAbilityIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
    if (pPlayer == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Ability Changes can only be applied to the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetInteger(1);
    if (!bLoadingGame && (pPlayer->GetStatus(STATUS_STUNNED) || pPlayer->GetStatus(STATUS_KNOCKED_DOWN)))
    {
        return DELETE_EFFECT;
    }
    if (nAmount <= 0)
    {
        return DELETE_EFFECT;
    }

    int nAbility = pEffect->GetInteger(0);
    CGameEffect* pIcon = new CGameEffect(pEffect, TRUE);
    pIcon->m_nType = EFFECT_EFFECT_ICON;
    pIcon->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
    switch (nAbility)
    {
    case ABILITY_BODY:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_INCREASE_BODY);
        pPlayer->m_nBody += nAmount;
        pPlayer->SetHealthBase(pPlayer->GetHealthBase() + nAmount);
        break;
    case ABILITY_MIND:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_INCREASE_MIND);
        pPlayer->m_nMind += nAmount;
        pPlayer->SetFocusBase(pPlayer->GetFocusBase() + nAmount);
        break;
    case ABILITY_SPIRIT:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_INCREASE_SPIRIT);
        pPlayer->m_nSpirit += nAmount;
        pPlayer->SetChiBase(pPlayer->GetChiBase() + nAmount);
        break;
    }
    pPlayer->ApplyEffect(pIcon, bLoadingGame, FALSE);
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveAbilityIncrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect != NULL)
    {
        CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
        if (pPlayer != NULL)
        {
            int nAmount = pEffect->GetInteger(1);
            switch (pEffect->GetInteger(0))
            {
            case ABILITY_BODY:
                pPlayer->m_nBody -= nAmount;
                pPlayer->SetHealthBase(pPlayer->GetHealthBase() - nAmount);
                break;
            case ABILITY_MIND:
                pPlayer->m_nMind -= nAmount;
                pPlayer->SetFocusBase(pPlayer->GetFocusBase() - nAmount);
                break;
            case ABILITY_SPIRIT:
                pPlayer->m_nSpirit -= nAmount;
                pPlayer->SetChiBase(pPlayer->GetChiBase() - nAmount);
                break;
            }
        }
    }
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyAbilityDecrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
    if (pPlayer == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Ability Changes can only be applied to the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetInteger(1);
    if (!bLoadingGame && (pPlayer->GetStatus(STATUS_STUNNED) || pPlayer->GetStatus(STATUS_KNOCKED_DOWN)))
    {
        return DELETE_EFFECT;
    }
    if (nAmount <= 0 || pPlayer->GetPlotFlag())
    {
        return DELETE_EFFECT;
    }

    int nAbility = pEffect->GetInteger(0);
    CGameEffect* pIcon = new CGameEffect(pEffect, TRUE);
    pIcon->m_nType = EFFECT_EFFECT_ICON;
    pIcon->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
    switch (nAbility)
    {
    case ABILITY_BODY:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_DECREASE_BODY);
        pPlayer->m_nBody -= nAmount;
        pPlayer->SetHealthBase(pPlayer->GetHealthBase() - nAmount);
        break;
    case ABILITY_MIND:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_DECREASE_MIND);
        pPlayer->m_nMind -= nAmount;
        pPlayer->SetFocusBase(pPlayer->GetFocusBase() - nAmount);
        break;
    case ABILITY_SPIRIT:
        pIcon->SetInteger(0, EFFECT_ICON_ABILITY_DECREASE_SPIRIT);
        pPlayer->m_nSpirit -= nAmount;
        pPlayer->SetChiBase(pPlayer->GetChiBase() - nAmount);
        break;
    }
    pPlayer->ApplyEffect(pIcon, bLoadingGame, FALSE);
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveAbilityDecrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect != NULL)
    {
        CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
        if (pPlayer != NULL)
        {
            int nAmount = pEffect->GetInteger(1);
            switch (pEffect->GetInteger(0))
            {
            case ABILITY_BODY:
                pPlayer->m_nBody += nAmount;
                pPlayer->SetHealthBase(pPlayer->GetHealthBase() + nAmount);
                break;
            case ABILITY_MIND:
                pPlayer->m_nMind += nAmount;
                pPlayer->SetFocusBase(pPlayer->GetFocusBase() + nAmount);
                break;
            case ABILITY_SPIRIT:
                pPlayer->m_nSpirit += nAmount;
                pPlayer->SetChiBase(pPlayer->GetChiBase() + nAmount);
                break;
            }
        }
    }
    return DELETE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyEffectIcon(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || !pObject->AsCPlayerCreature())
    {
        return DELETE_EFFECT;
    }
    if (pEffect->GetDurationType() != CGameEffect::DURATION_TYPE_EQUIPPED && !pEffect->m_bShowIcon)
    {
        return DELETE_EFFECT;
    }
    CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
    int nFlags = pEffect->GetInteger(1);
    unsigned int nIcon = pEffect->GetInteger(0);
    if (nIcon < EFFECT_ICONS)
    {
        pPlayer->m_aEffectIcons[nIcon][EFFECT_ICON_COUNT]++;
        pPlayer->m_aEffectIcons[nIcon][EFFECT_ICON_FLAGS] |= nFlags;
    }
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveEffectIcon(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCPlayerCreature() &&
        (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_EQUIPPED || pEffect->m_bShowIcon))
    {
        CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
        unsigned int nIcon = pEffect->GetInteger(0);
        if (nIcon < EFFECT_ICONS)
        {
            pPlayer->m_aEffectIcons[nIcon][EFFECT_ICON_COUNT]--;
        }
    }
    return DELETE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyEffectMovementSpeedIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect->GetInteger(0) < 100)
        {
            pEffect->SetInteger(0, pEffect->GetInteger(0) + 100);
        }
        pCreature->GetAppearance()->m_fDriveMaxSpeed *= pEffect->GetInteger(0) / 100.0f;

        CGameEffect* pIcon = new CGameEffect(pEffect, TRUE);
        pIcon->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
        pIcon->m_nType = EFFECT_EFFECT_ICON;
        pIcon->SetInteger(0, EFFECT_ICON_MOVEMENT_SPEED_INCREASE);
        pCreature->ApplyEffect(pIcon, bLoadingGame, FALSE);
    }
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveEffectMovementSpeedIncrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect != NULL)
        {
            CExoArrayList<CGameEffect*>& lEffects = pCreature->GetCGameObject_Effects()->m_lEffects;
            float fSpeed = 1.0f;
            for (int i = 0; i < lEffects.num; i++)
            {
                if (lEffects[i]->GetType() > EFFECT_MOVEMENT_SPEED_DECREASE)
                {
                    break;
                }
                CGameEffect* pOther = lEffects[i];
                if (pOther->GetID() != pEffect->GetID())
                {
                    if (pOther->GetType() == EFFECT_MOVEMENT_SPEED_INCREASE)
                    {
                        fSpeed += pOther->GetInteger(0) / 100.0f;
                    }
                    else if (pOther->GetType() == EFFECT_MOVEMENT_SPEED_DECREASE)
                    {
                        fSpeed -= pOther->GetInteger(0) / 100.0f;
                    }
                }
            }
            pCreature->GetAppearance()->m_fDriveMaxSpeed = pCreature->GetAppearance()->m_fBaseDriveMaxSpeed * fSpeed;
        }
    }
    return DELETE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyEffectMovementSpeedDecrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect->GetInteger(0) >= 100 || pCreature->GetPlotFlag())
        {
            return DELETE_EFFECT;
        }
        pCreature->GetAppearance()->m_fDriveMaxSpeed *= 1.0f - pEffect->GetInteger(0) / 100.0f;

        CGameEffect* pIcon = new CGameEffect(pEffect, TRUE);
        pIcon->SetSubType(CGameEffect::SUBTYPE_EXTRAORDINARY);
        pIcon->m_nType = EFFECT_EFFECT_ICON;
        pIcon->SetInteger(0, EFFECT_ICON_MOVEMENT_SPEED_DECREASE);
        pCreature->ApplyEffect(pIcon, bLoadingGame, FALSE);
    }
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveEffectMovementSpeedDecrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pEffect != NULL)
        {
            CExoArrayList<CGameEffect*>& lEffects = pCreature->GetCGameObject_Effects()->m_lEffects;
            float fSpeed = 1.0f;
            for (int i = 0; i < lEffects.num; i++)
            {
                if (lEffects[i]->GetType() > EFFECT_MOVEMENT_SPEED_DECREASE)
                {
                    break;
                }
                CGameEffect* pOther = lEffects[i];
                if (pOther->GetID() != pEffect->GetID())
                {
                    if (pOther->GetType() == EFFECT_MOVEMENT_SPEED_INCREASE)
                    {
                        fSpeed += pOther->GetInteger(0) / 100.0f;
                    }
                    else if (pOther->GetType() == EFFECT_MOVEMENT_SPEED_DECREASE)
                    {
                        fSpeed -= pOther->GetInteger(0) / 100.0f;
                    }
                }
            }
            pCreature->GetAppearance()->m_fDriveMaxSpeed = pCreature->GetAppearance()->m_fBaseDriveMaxSpeed * fSpeed;
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050DCC0
int CEffectListHandler::OnApplyEffectKnockback(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->GetStatus(STATUS_NO_TRANSFORMATION) || pCreature->GetStatus(STATUS_TRANSFORMED) || !pCreature->GetAppearance()->m_bPlayDamageAnimations ||
            pCreature->GetStatus(STATUS_NO_REACTION_ANIMATIONS) || (pCreature->GetStatus(STATUS_HELPLESS) && pCreature->GetStatus(STATUS_POISONED)) ||
            (pCreature->GetIsStunnedOrKnockedDown() && pCreature->GetPersonalSpace() >= KNOCKBACK_LARGE_PERSONAL_SPACE))
        {
            return nResult;
        }
        if (pCreature->GetCombatAnimation() != NULL && pCreature->GetCombatAnimation()->IsAnimationPlaying() == TRUE)
        {
            int nAnimation = pCreature->GetCombatAnimation()->GetCurrentAnimationIndex();
            if (nAnimation != -1 && g_pAppBase->GetCombat()->GetMoveGrabSuccess(nAnimation, pCreature->GetCurrentStyle()))
            {
                return nResult;
            }
        }
        if (pEffect == NULL)
        {
            return nResult;
        }
        pCreature->ResolveSound(CREATURE_SOUND_KNOCKBACK);
        int nRow = pEffect->GetRowIndex();
        C2DA* pKnockBackInfo = g_pRules->Get2DArrays()->GetKnockBackInfoTable();
        if (pEffect->GetInteger(2) && pCreature->GetStatus(STATUS_BLOCKING))
        {
            nRow = KNOCKBACK_KEEP_REACTION;
        }
        if (nRow > 0 && nRow < pKnockBackInfo->GetNumRows())
        {
            CKnockbackInfo* pInfo = pCreature->GetKnockbackInfo();
            pInfo->Clean();
            if (pEffect->GetCreator() == pCreature->GetId())
            {
                pInfo->m_oidKnockbackSource = pEffect->GetObjectID(0);
            }
            else
            {
                pInfo->m_oidKnockbackSource = pEffect->GetCreator();
            }
            int nGetUpAnimation = -1;
            BOOL bMove = FALSE;
            int nLandAnimation = -1;
            float fDistance = 0.0f;
            float fSpeed = 0.0f;
            int nGetUpType = GETUP_TYPE_BACK;
            int nDirection = 0;
            BOOL bNotPlayer = FALSE;
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_MOVE, &bMove);
            pKnockBackInfo->GetFLOATEntry(nRow, KNOCKBACK_COLUMN_DISTANCE, &fDistance);
            pKnockBackInfo->GetFLOATEntry(nRow, KNOCKBACK_COLUMN_SPEED, &fSpeed);
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_ANIMATION, &nGetUpAnimation);
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_GETUPTYPE, &nGetUpType);
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_DIRECTION, &nDirection);
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_NOTPLAYER, &bNotPlayer);
            pKnockBackInfo->GetINTEntry(nRow, KNOCKBACK_COLUMN_LANDANIMATION, &nLandAnimation);
            if (!bNotPlayer || !pObject->AsCPlayerCreature())
            {
                pInfo->m_nGetUpAnimation = -1;
                if (pCreature->GetStatus(STATUS_HELPLESS))
                {
                    nGetUpAnimation = -1;
                    fSpeed = KNOCKBACK_HELPLESS_SPEED;
                }
                if (nGetUpAnimation == 0)
                {
                    pInfo->ResolveKnockbackAnimation(pEffect->GetInteger(1));
                }
                else if (nGetUpAnimation != -1)
                {
                    pInfo->m_nGetUpAnimation = nGetUpAnimation;
                    pInfo->m_nGetUpType = nGetUpType;
                    pInfo->m_nDirection = nDirection;
                }
                else
                {
                    nGetUpType = GETUP_TYPE_NONE;
                    pInfo->m_nGetUpType = nGetUpType;
                    pInfo->m_nDirection = nDirection;
                }
                if (pInfo->m_nDirection == -1)
                {
                    pInfo->ResolveKnockbackDirection(pEffect->GetInteger(1));
                }
                pInfo->m_bMove = bMove;
                if (bMove)
                {
                    pInfo->m_fDistance = fDistance;
                    pInfo->m_fSpeed = fSpeed;
                }
                pInfo->m_pCreature = pCreature;
                pInfo->m_vStartPosition = pCreature->m_cPositional.m_vPosition;
                pInfo->m_nRow = nRow;
                pInfo->m_nLandAnimation = nLandAnimation;
                pInfo->SetMoving(TRUE);
            }
        }
    }
    return nResult;
}

int CEffectListHandler::OnRemoveEffectKnockback(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050EB90
int CEffectListHandler::OnApplyEffectFloaty(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject && pObject->AsCCreature() && pEffect)
    {
        if (pObject->AsCCreature()->IsStatChangeAllowed() && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
        {
            CFloatyText cFloaty;
            cFloaty.m_pObject = pObject;
            C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_FLOATY);
            int nRow = pEffect->GetRowIndex();
            float fStartHeight = 0.0f;
            pTable->GetFLOATEntry(nRow, FLOATY_COLUMN_STARTHEIGHT, &fStartHeight);
            cFloaty.m_fStartHeight = fStartHeight;
            float fEndHeight = 0.0f;
            pTable->GetFLOATEntry(nRow, FLOATY_COLUMN_ENDHEIGHT, &fEndHeight);
            cFloaty.m_fEndHeight = fEndHeight;
            {
                BOOL bRandom;
                if (pTable->GetINTEntry(nRow, FLOATY_COLUMN_RANDOMHEIGHT, &bRandom) && bRandom)
                {
                    cFloaty.m_fEndHeight = rand() % 100 * 0.01f + fEndHeight;
                }
            }
            int nFloatyType = 0;
            pTable->GetINTEntry(nRow, "FloatyType", &nFloatyType);
            if (nFloatyType == FLOATY_CONFIG_TEXT)
            {
                cFloaty.m_sText = pEffect->GetString(0);
            }
            int nUniqueID = 0;
            pTable->GetINTEntry(nRow, "UniqueID", &nUniqueID);
            if (nUniqueID)
            {
                cFloaty.m_nID = nUniqueID;
            }
            Vector vColor(0.0f, 0.0f, 0.0f);
            pTable->GetFLOATEntry(nRow, "ColorR", &vColor.m_fX);
            pTable->GetFLOATEntry(nRow, "ColorG", &vColor.m_fY);
            pTable->GetFLOATEntry(nRow, "ColorB", &vColor.m_fZ);
            cFloaty.m_vColor = vColor;
            BOOL bFanX = FALSE;
            pTable->GetINTEntry(nRow, "Fan", &bFanX);
            cFloaty.UseFanX(bFanX);
            CExoString sImage;
            pTable->GetCExoStringEntry(nRow, "Image", &sImage);
            cFloaty.SetImage(sImage);
            BOOL bManaged = FALSE;
            pTable->GetINTEntry(nRow, "Managed", &bManaged);
            if (!bManaged)
            {
                float fDuration = 0.0f;
                if (pEffect->m_fOverrideDuration > 0.0f)
                {
                    fDuration = pEffect->m_fOverrideDuration;
                }
                else if (g_pAppBase->GetCampaign()->m_nConversationCutscenes > 0)
                {
                    pTable->GetFLOATEntry(nRow, "DurationWidescreen", &fDuration);
                }
                else
                {
                    pTable->GetFLOATEntry(nRow, "Duration", &fDuration);
                }
                cFloaty.m_fDuration = fDuration;
                cFloaty.m_bFade = 1;
                CFloatyManager().AddElementFireAndForget(cFloaty);
            }
            else
            {
                CFloatyManager().AddElementManaged(cFloaty);
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectFloaty(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x005087C0
int CEffectListHandler::OnApplyEffectDying(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return nResult;
    }
    CCreature* pCreature = pObject->AsCCreature();
    if ((!pCreature->IsStatChangeAllowed() && !pEffect->m_bScripted) ||
        pCreature->GetBit(GAMEOBJECT_BIT_PLOT) ||
        pCreature->m_nMinimumHealth > 0 ||
        pCreature->GetIsStunnedOrKnockedDown())
    {
        return nResult;
    }

    int nDyingIndex = pCreature->VerifyDyingIndex(pEffect);
    float fDeactivateDelay = 0.0f;
    g_pRules->Get2DArrays()->Get2DA(TWODA_DEATH)->GetFLOATEntry(nDyingIndex, "DeactivateDelay", &fDeactivateDelay);
    pEffect->m_fDuration = fDeactivateDelay;
    pCreature->DoDying(pEffect->m_bScripted, nDyingIndex, FALSE);

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        if (g_pRules->GetReputation(pCreature->GetCGameObject_AI()->GetFaction(), pPlayer->GetCGameObject_AI()->GetFaction()) == 0)
        {
            int nAppearance = -1;
            if (pCreature->m_pAppearance != NULL)
            {
                nAppearance = pCreature->m_pAppearance->m_nAppearance;
            }
            pPlayer->m_cPlayerStats.IncrementDeathCounter(nAppearance);
            int nExperience = pCreature->GetExperienceValue();
            pPlayer->AddCurrentExperience(nExperience, COMBATLOG_MESSAGE_KILL_EXPERIENCE);
            if (pPlayer != pCreature)
            {
                pCreature->m_pTriggerList->DoCombatAreaRewards(pCreature, TRUE);
            }
        }

        CCreature* pHenchman = pPlayer->GetHenchmanObject(pPlayer->m_nCurrentHenchman);
        CCreature* pKiller = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
        if (pKiller == pHenchman)
        {
            pPlayer->PlaySoundSetOnHenchman(SOUNDSET_ENTRY_FOLLOWER_SUCCESSFULKILL);
        }
        if (pKiller != NULL && pKiller->AsCPlayerCreature() != NULL && pCreature->IsBossCreature())
        {
            if ((float)rand() * (1.0f / RAND_MAX) <= BOSS_KILL_COMMENT_CHANCE)
            {
                pKiller->AsCPlayerCreature()->PlaySoundSetOnHenchman(SOUNDSET_ENTRY_FOLLOWER_PLAYERSPECIALMOVE);
            }
        }
    }

    if (pCreature->AsCPlayerCreature() != NULL)
    {
        g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
    }
    return STORE_EFFECT;
}

// PC 0x00508A20
int CEffectListHandler::OnRemoveEffectDying(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    int nRow = pEffect->GetRowIndex();
    BOOL bDeactivate = FALSE;
    g_pRules->Get2DArrays()->Get2DA(TWODA_DEATH)->GetINTEntry(nRow, "Deactivate", &bDeactivate);
    if (bDeactivate > 0 && !pCreature->GetStatus(STATUS_STUNNED))
    {
        pCreature->DoDeath();
        pCreature->Deactivate(FALSE);
    }
    return DELETE_EFFECT;
}

// The status of a creature that was dead when the game was saved
#define STATUS_DEAD_ON_LOAD                     57

// PC 0x00508B20
int CEffectListHandler::OnApplyEffectDeath(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (!pObject || !pObject->AsCCreature() || !pObject->IsActive())
    {
        return nResult;
    }
    CCreature* pCreature = pObject->AsCCreature();
    if (!pCreature->GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_DEATH, -1) &&
        (pCreature->IsStatChangeAllowed() || pEffect->m_bScripted || bLoadingGame) && !pCreature->GetBit(GAMEOBJECT_BIT_PLOT))
    {
        pCreature->m_pTriggerList->RemoveFromCombatAreas(FALSE);
        if (pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->TurnOffShadows();
            if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->TurnOffShadows();
            }
        }
        if (bLoadingGame)
        {
            pCreature->SetStatus(STATUS_DEAD_ON_LOAD, TRUE, (unsigned long)-1, 2.0f);
        }
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = SCRIPTEVENT_TYPE_DEATH;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pCreature->m_oidLastTarget.m_nId, pCreature->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        if (pObject->AsCPlayerCreature())
        {
            pObject->AsCPlayerCreature()->GetTargetingSystem()->SetMainCombatTarget(CObjectId::INVALID_ID, FALSE);
            g_pAppBase->GetCampaign()->StartPlayerIsDeadTimer();
        }
        else if (bLoadingGame)
        {
            pCreature->SetStatus(STATUS_STUNNED, TRUE, (unsigned int)-1, 2.0f);
            if (pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                float fLength = 0.0f;
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("deadbck2", &fLength, NULL);
                if (fLength < 0.0f)
                {
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(TRUE);
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("deadbck2", 1.0f, 0, 0.0f, -1.0f, NULL);
                    if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                    {
                        pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(TRUE);
                        pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->PlayAnimation("deadbck2", 1.0f, 0, 0.0f, -1.0f, NULL);
                    }
                }
            }
        }
        else
        {
            if (!pCreature->GetDead())
            {
                pCreature->SetStatus(STATUS_STUNNED, TRUE, (unsigned int)-1, 2.0f);
            }
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer)
            {
                CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(pPlayer->GetMainCombatTarget());
                if (pTarget && pTarget->AsCArtPlaceable())
                {
                    g_pAppBase->GetCombat()->m_bFindNewTarget = TRUE;
                }
            }
        }
        pCreature->SetEmotion(CREATURE_EMOTION_RESET, FALSE, 0.0f);
        if (pCreature->GetIsSelectedHenchman())
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->SetHenchmanDead(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchman());
        }
        pCreature->SetStatus(STATUS_HARMONIC_COMBO, FALSE, (unsigned int)-1, 2.0f);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

//
//
//
// PC 0x00508F60
int CEffectListHandler::OnRemoveEffectDeath(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAnimBase() != NULL)
    {
        pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(false);
        if (pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) != NULL)
        {
            pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(false);
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00509000
int CEffectListHandler::OnApplyEffectCountdownEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    return STORE_EFFECT;
}

// PC 0x00509010
int CEffectListHandler::OnRemoveEffectCountdownEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pEffect != NULL)
    {
        BOOL bKeepRowIndex = TRUE;
        int n2DAEffect;
        if (pEffect->m_nRowIndex <= 0 || pEffect->GetInteger(0) != 0)
        {
            n2DAEffect = pEffect->GetInteger(0);
        }
        else
        {
            n2DAEffect = pEffect->m_nRowIndex;
            bKeepRowIndex = FALSE;
        }

        CExoString sParameter = pEffect->GetString(0);
        CGameEffect* pNewEffect = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, sParameter.AsINT());
        if (pNewEffect != NULL)
        {
            if (bKeepRowIndex)
            {
                pNewEffect->m_nRowIndex = pEffect->GetRowIndex();
            }
            pNewEffect->m_nSpellId = pEffect->GetSpellId();
            int nParameter = sParameter.AsINT();
            pNewEffect->SetInteger(0, nParameter);
            int nValue = pEffect->GetInteger(1);
            pNewEffect->SetInteger(1, nValue);
            pNewEffect->SetInteger(2, pEffect->GetInteger(2));
            BOOL bScripted = pEffect->m_bScripted;
            pNewEffect->m_bScripted = bScripted;
            if (pObject->AsCCreature() != NULL)
            {
                pObject->AsCCreature()->ApplyEffect(pNewEffect, FALSE, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x00509160
int CEffectListHandler::OnApplyEffectDelayedEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        C2DA* pDelayedEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_DELAYEDEFFECTS);
        int nRow = pEffect->GetRowIndex();

        int n2DAEffect = 0;
        pDelayedEffects->GetINTEntry(nRow, "Effect", &n2DAEffect);
        int nEffectParam = 0;
        pDelayedEffects->GetINTEntry(nRow, "EffectParam", &nEffectParam);
        float fDelay = 0.0f;
        pDelayedEffects->GetFLOATEntry(nRow, "Delay", &fDelay);

        CGameEffect* pDelayedEffect = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, nEffectParam);
        pDelayedEffect->SetCreator(pEffect->m_oidCreator);
        pDelayedEffect->m_nSpellId = pEffect->m_nSpellId;
        pDelayedEffect->m_bScripted = pEffect->m_bScripted;
        pDelayedEffect->m_fDelay = fDelay;
        pDelayedEffect->m_fDuration = pEffect->m_fDuration;
        if (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL)
        {
            pDelayedEffect->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
        }
        else
        {
            pDelayedEffect->m_nSubType &= ~CGameEffect::SUBTYPE_MAGICAL;
        }
        pDelayedEffect->SetObjectID(0, pEffect->GetObjectID(0));
        pDelayedEffect->SetObjectID(1, pEffect->GetObjectID(1));
        pCreature->ApplyEffect(pDelayedEffect, FALSE, FALSE);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectDelayedEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x00509330
int CEffectListHandler::OnApplyEffectRingOut(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    CCreature* pCreature = pObject->AsCCreature();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pEffect && pCreature && !pCreature->GetIsStunnedOrKnockedDown())
    {
        //
        CCreature* pSource = g_pAppBase->GetCampaign()->GetCreature(CObjectId(pCreature->GetKnockbackInfo()->m_oidKnockbackSource));
        if (pSource && !pCreature->IsInvulnerable(TRUE) &&
            (pSource->GetId() == pPlayer->GetId() || !pPlayer->IsCurrentlySelectedHenchman(pCreature)))
        {
            int nAnimation;
            int nCameraBehavior;
            int nVisualEffect;
            float fDuration;
            pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, (unsigned long)-1, 2.0f);
            pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, (unsigned long)-1, 2.0f);
            pCreature->GetCGameObject_AI()->ClearAllActions();
            C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(pEffect->Get2DAEffect());
            int nRow = pEffect->GetRowIndex();
            p2DA->GetINTEntry(nRow, RINGOUT_COLUMN_ANIMATION, &nAnimation);
            p2DA->GetINTEntry(nRow, RINGOUT_COLUMN_CAMERA, &nCameraBehavior);
            p2DA->GetINTEntry(nRow, RINGOUT_COLUMN_VISUALEFFECT, &nVisualEffect);
            p2DA->GetFLOATEntry(nRow, RINGOUT_COLUMN_DURATION, &fDuration);
            pCreature->SetStatus(STATUS_NO_POSITION_CHECK, TRUE, (unsigned long)-1, 2.0f);
            if (nAnimation != -1)
            {
                CCombatAnimationElement cElement;
                cElement.m_nAnimation = nAnimation;
                cElement.m_nStyle = pCreature->GetCurrentStyle();
                cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
                cElement.m_nType = COMBAT_ANIM_TYPE_DAMAGE;
                cElement.m_bHold = PLAYANIMATION_HOLD | PLAYANIMATION_LOOP;
                pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
            }
            if (pSource->AsCPlayerCreature())
            {
                pCreature->VisualEffect_Destroy(VFX_PAUSED_SELECTION);
                CFloatyManager().KillElementManaged(pPlayer->GetTargetFloaty(), CObjectId::INVALID_OID);
                if (nCameraBehavior)
                {
                    pPlayer->SetCombatCameraBehavior(nCameraBehavior);
                }
            }
            if (nVisualEffect > 0)
            {
                pCreature->VisualEffect_Create(nVisualEffect, TRUE, EFFECT_LOD_NEVER, 0, 0, (unsigned long)-1, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
            }
            pCreature->m_pRingOutInfo->m_nAnimation = nAnimation;
            pCreature->m_pRingOutInfo->m_oidSource = CObjectId(pCreature->GetKnockbackInfo()->m_oidKnockbackSource);
            pCreature->m_pRingOutInfo->m_nCameraBehavior = nCameraBehavior;
            pCreature->m_pRingOutInfo->m_fDuration = fDuration;
            pCreature->m_pRingOutInfo->m_nRow = nRow;
            pCreature->m_pRingOutInfo->m_nVisualEffect = nVisualEffect;
            pCreature->m_pRingOutInfo->m_fTime = 0.0f;
            pCreature->m_pRingOutInfo->m_nSteps = 0;
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectRingOut(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// The animations a resurrected creature plays
#define ANIMATION_HENCH_RESURRECT               260
#define ANIMATION_RESET_PAUSE                   313

// PC 0x00509690
int CEffectListHandler::OnApplyEffectResurrection(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }
    CCreature* pCreature = pObject->AsCCreature();
    if (!pCreature->IsActive())
    {
        pCreature->Activate();
    }
    pCreature->RemoveDyingEffect();
    pCreature->RemoveDeathEffect();
    pCreature->m_bFadeBody = 0;
    pCreature->m_cStatusList.ClearAllStatuses(FALSE);
    if (pEffect->GetInteger(0) != 0)
    {
        pCreature->m_pTriggerList->AddToCombatAreas(FALSE);
    }
    unsigned long nHealth = pCreature->GetHealthBase();
    pCreature->SetHealth((float)nHealth, FALSE);
    if (pCreature->m_nCombatState != 0)
    {
        pCreature->GetCombatAnimation()->PlayGetUpAnimation(FALSE, -1);
    }
    else
    {
        char* sAnimation;
        float fTime;
        float fLength;
        int nFlags;
        float fWeight;
        if (pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL &&
            pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetCurrentAnimationState(&sAnimation, &fTime, &fLength, &nFlags, &fWeight) && strcmp(sAnimation, "deadbck2") == 0)
        {
            pCreature->SetAnimation(ANIMATION_HENCH_RESURRECT, 1.0f, Gob::ANIMATION_FLAG_RESTART, 0.0f, NULL);
        }
        else
        {
            pCreature->SetAnimation(ANIMATION_RESET_PAUSE, 1.0f, 0, 0.0f, NULL);
        }
    }
    if (pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL)
    {
        pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->TurnOnFullShadows();
        pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(1.0f);
        if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) != NULL)
        {
            pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->TurnOnFullShadows();
            pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(1.0f);
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectResurrection(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
int CEffectListHandler::OnApplyEffectChiCharged(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
            return DELETE_EFFECT;
        }
        CCrustEffect::Create(pCreature->GetChiEffectID(), pCreature->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
    return DELETE_EFFECT;
}

// Dead code: not in the PC executable
int CEffectListHandler::OnRemoveEffectChiCharged(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005098E0
int CEffectListHandler::OnApplyEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature != NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetIntimidate(pCreature->AsCPlayerCreature()->m_nIntimidate + nAmount);
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00509980
int CEffectListHandler::OnRemoveEffectModIntimidate(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetIntimidate(pCreature->AsCPlayerCreature()->m_nIntimidate - nAmount);
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00509A00
int CEffectListHandler::OnApplyEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetIntuition(pCreature->AsCPlayerCreature()->m_nIntuition + nAmount);
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00509AA0
int CEffectListHandler::OnRemoveEffectModIntuition(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetIntuition(pCreature->AsCPlayerCreature()->m_nIntuition - nAmount);
    return DELETE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00509B20
int CEffectListHandler::OnApplyEffectModCharm(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetCharm(pCreature->AsCPlayerCreature()->m_nCharm + nAmount);
    return (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INSTANTANEOUS) ? DELETE_EFFECT : STORE_EFFECT;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00509BC0
int CEffectListHandler::OnRemoveEffectModCharm(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    int nAmount = pEffect->GetRowIndex();
    pCreature->AsCPlayerCreature()->SetCharm(pCreature->AsCPlayerCreature()->m_nCharm - nAmount);
    return DELETE_EFFECT;
}

// The combat animation an evade plays
#define COMBAT_ANIMATION_TYPE_EVADE             11

// PC 0x00509C40
int CEffectListHandler::OnApplyEffectEvade(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nRow = pEffect->GetRowIndex();
            float fDuration = 0.0f;
            pEffect->SetDurationType(CGameEffect::DURATION_TYPE_TEMPORARY);
            g_pRules->Get2DArrays()->Get2DA(TWODA_EVADE)->GetFLOATEntry(nRow, "Duration", &fDuration);
            pEffect->m_fDuration = fDuration;

            int nStyle = pCreature->GetCurrentStyle();
            BOOL bEvasionAllowed = FALSE;
            g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "EvasionAllowed", &bEvasionAllowed);
            if (bEvasionAllowed > 0 && !pCreature->GetStatus(STATUS_TRANSFORMED))
            {
                CCampaign* pCampaign = g_pAppBase->GetCampaign();
                CGameObject* pAttacker = pCampaign->GetGameObject(pEffect->GetObjectID(0));
                if (pAttacker != NULL)
                {
                    Vector vFacing = normalize(pAttacker->GetCGameObject_Positional()->GetPosition() - pCreature->GetCGameObject_Positional()->GetPosition());
                    pCreature->SetOrientation(vFacing, TRUE, FALSE, 360.0f);

                    int nAnimation = 0;
                    g_pRules->Get2DArrays()->Get2DA(TWODA_EVADE)->GetINTEntry(nRow, "Animation", &nAnimation);
                    pCreature->GetCombatAnimation()->Reset(FALSE, FALSE);
                    CCombatAnimationElement cElement;
                    cElement.m_nAnimation = nAnimation;
                    cElement.m_nType = COMBAT_ANIMATION_TYPE_EVADE;
                    cElement.m_bInputBased = FALSE;
                    if (pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE))
                    {
                        pCreature->SetStatus(STATUS_EVASION, TRUE, (unsigned long)-1, 2.0f);
                        pCreature->SetStatus(STATUS_EVADING, TRUE, (unsigned long)-1, 2.0f);
                    }
                }
            }
        }
    }
    return STORE_EFFECT;
}

// PC 0x00509EF0
int CEffectListHandler::OnRemoveEffectEvade(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature->GetStatus(STATUS_EVADING))
            {
                pCreature->SetStatus(STATUS_EVADING, FALSE, (unsigned long)-1, 2.0f);
            }
            else if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
            {
                CCampaign* pCampaign = g_pAppBase->m_pCampaign;
                CGameObject* pTarget = pCampaign->GetGameObject(pEffect->GetObjectID(0));
                if (pTarget != NULL)
                {
                    float fTeleportDistance = 0.0f;
                    g_pRules->Get2DArrays()->Get2DA(TWODA_EVADE)->GetFLOATEntry(pEffect->GetRowIndex(), "TeleportDistance", &fTeleportDistance);
                    CGameObject_Positional* pPositional = pTarget->GetCGameObject_Positional();
                    Vector vDistance = pPositional->m_vPosition - pCreature->m_cPositional.m_vPosition;
                    if (vDistance * vDistance > fTeleportDistance * fTeleportDistance)
                    {
                        pCreature->SetPositionFar(pTarget->GetCGameObject_Positional()->GetPosition(), TRUE);
                    }
                }
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050A060
int CEffectListHandler::OnApplyEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (!pCreature->GetIsStunnedOrKnockedDown())
        {
            int nRow = pEffect->GetRowIndex();
            if (nRow >= 0 && !pCreature->GetStatus(STATUS_STAT_BATTERY))
            {
                pCreature->SetStatus(STATUS_STAT_BATTERY, TRUE, nRow, 2.0f);
                C2DA* pStatBattery = g_pRules->Get2DArrays()->Get2DA(TWODA_STATBATTERY);
                float fPeriod = 0.0f;
                pStatBattery->GetFLOATEntry(nRow, "Period", &fPeriod);
                pEffect->m_fHeartbeatInterval = fPeriod;
                pEffect->m_bImmediatePulse = TRUE;
                int nCrustEffect = 0;
                pStatBattery->GetINTEntry(nRow, "DurationVFXCrust", &nCrustEffect);
                CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                pCreature->m_bDisplayStatusFloaties = FALSE;
                pCreature->SetStatus(STATUS_HELPLESS, TRUE, (unsigned long)-1, 2.0f);
                pCreature->m_bDisplayStatusFloaties = TRUE;
                pCreature->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x0050A240
int CEffectListHandler::OnPulseEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        CGameEffect* pNewEffect = g_pAppBase->m_pCampaign->Create2DAEffect(EFFECT_2DA_PROJECTILE, pEffect->m_nRowIndex);
        pNewEffect->SetCreator(pEffect->m_oidCreator);
        pNewEffect->SetObjectID(0, pCreature->GetId());
        pNewEffect->SetObjectID(1, pEffect->m_oidCreator);
        pCreature->ApplyEffect(pNewEffect, FALSE, FALSE);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050A2E0
int CEffectListHandler::OnRemoveEffectStatBattery(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        int nCrustEffect = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STATBATTERY)->GetINTEntry(nRow, "DurationVFXCrust", &nCrustEffect);
        CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
        pCreature->SetStatus(STATUS_STAT_BATTERY, FALSE, (unsigned long)-1, 2.0f);
        pCreature->SetStatus(STATUS_HELPLESS, FALSE, (unsigned long)-1, 2.0f);
        if (pCreature->GetCombatAnimation() != NULL)
        {
            pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
        }
    }
    return DELETE_EFFECT;
}

// Columns of statbattery.2da
#define STATBATTERY_COLUMN_TARGETHEALTH          5
#define STATBATTERY_COLUMN_DRAINERCHI            10
#define STATBATTERY_NUM_STATS                    4

// PC 0x0050A3F0
int CEffectListHandler::OnApplyEffectStatBatteryProjectile(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        C2DA* pStatBattery = g_pRules->Get2DArrays()->Get2DA(TWODA_STATBATTERY);
        int nRow = pEffect->GetRowIndex();

        int nAmount = 0;
        for (int nStat = 0; nStat < STATBATTERY_NUM_STATS; nStat++)
        {
            pStatBattery->GetINTEntry(nRow, STATBATTERY_COLUMN_TARGETHEALTH + nStat, &nAmount);
            if (nAmount > 0)
            {
                int n2DAEffect = 0;
                switch (nStat)
                {
                    case STAT_HEALTH:
                        n2DAEffect = EFFECT_2DA_DAMAGEHEALTHNOANIM;
                        break;
                    case STAT_CHI:
                        n2DAEffect = EFFECT_2DA_DAMAGECHI;
                        break;
                    case STAT_FOCUS:
                        n2DAEffect = EFFECT_2DA_DAMAGEFOCUS;
                        break;
                    case STAT_DRUNK:
                        n2DAEffect = EFFECT_2DA_DAMAGEDRUNK;
                        break;
                }

                CGameEffect* pDamage = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, 0);
                pDamage->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                pDamage->SetCreator(pEffect->m_oidCreator);
                pDamage->SetInteger(0, nAmount);
                pCreature->ApplyEffect(pDamage, FALSE, FALSE);
            }
        }

        CProjectile* pProjectile = g_pAppBase->GetCampaign()->CreateDynamicProjectile();
        if (pProjectile != NULL)
        {
            pProjectile->m_oidCreator = pCreature->m_oidSelf;
            pProjectile->m_oidTarget = pEffect->GetObjectID(1);
            pProjectile->m_nStyle = -1;
            pProjectile->m_nMove = -1;
            pProjectile->m_nSpellId = -1;
            if (pProjectile->ResolveBehaviors(PROJECTILE_BEHAVIOR_STAT_BATTERY, pCreature->m_oidSelf, pEffect->GetObjectID(1), 0.25f, 100.0f))
            {
                pProjectile->Activate();
            }
            else
            {
                g_pAppBase->GetCampaign()->DeleteGameObject(pProjectile->m_oidSelf);
            }

            CGameEffect* pDrain = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYCHI, 0);
            pDrain->SetCreator(pEffect->GetObjectID(1));
            pDrain->SetInteger(0, pStatBattery->GetINTEntry(nRow, STATBATTERY_COLUMN_DRAINERCHI));
            pProjectile->m_pImpactEffect = pDrain;

            float fPeriod = 0.0f;
            pStatBattery->GetFLOATEntry(nRow, "Period", &fPeriod);
            pCreature->m_cDurationStatusList.AddStatus(STATUS_STAT_BATTERY_PROJECTILE, fPeriod, (unsigned long)-1, (unsigned long)-1, FALSE);
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectStatBatteryProjectile(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// The animations of a confused creature, and the appearance that lacks the first
#define ANIMATION_CONFUSED                      253
#define ANIMATION_CONFUSED_ALTERNATE            249
#define APPEARANCE_NO_CONFUSED_ANIMATION        55

// PC 0x0050A690
int CEffectListHandler::OnApplyEffectConfusion(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject && pObject->AsCCreature() && pEffect)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (!pCreature->GetBit(GAMEOBJECT_BIT_PLOT) && !pCreature->GetIsStunnedOrKnockedDown())
        {
            C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_CONFUSION);
            int nRow = pEffect->GetRowIndex();
            int nStatus = 0;
            pTable->GetINTEntry(nRow, "Status", &nStatus);
            BOOL bStackable = FALSE;
            pTable->GetINTEntry(nRow, "Stackable", &bStackable);
            BOOL bValid = TRUE;
            if ((nStatus == 0 || (nStatus > 0 && !bStackable)) && pCreature->GetStatus((unsigned short)nStatus, nRow))
            {
                bValid = FALSE;
            }
            if (bValid)
            {
                int nAnimation = 0;
                pTable->GetINTEntry(nRow, "Animation", &nAnimation);
                if (nAnimation > 0 && pCreature->GetCombatAnimation()->GetCurrentAnimationType() != COMBAT_ANIM_TYPE_KNOCKDOWN &&
                    pCreature->GetCombatAnimation()->GetCurrentAnimationType() != COMBAT_ANIM_TYPE_GET_UP)
                {
                    if (pCreature->m_nCombatState)
                    {
                        pCreature->GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
                    }
                    if (nAnimation == ANIMATION_CONFUSED && pCreature->GetAppearanceType() == APPEARANCE_NO_CONFUSED_ANIMATION)
                    {
                        nAnimation = ANIMATION_CONFUSED_ALTERNATE;
                    }
                    pCreature->SetAnimation(nAnimation, 1.0f, 0, 0.0f, NULL);
                }
                pCreature->SetStatus((unsigned short)nStatus, TRUE, nRow, 2.0f);
                if (pCreature->m_pCdFighter)
                {
                    pCreature->m_pCdFighter->SetIdle();
                }
                float fTimeFactor = 0.0f;
                pTable->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
                if (fTimeFactor > 0.0f)
                {
                    pCreature->SetTimeFactorOverall(fTimeFactor);
                }
                BOOL bDisableAI = FALSE;
                pTable->GetINTEntry(nRow, "DisableAI", &bDisableAI);
                if (bDisableAI > 0)
                {
                    pCreature->m_bDisableCombatAI = TRUE;
                }
                int nImpactEffect = 0;
                pTable->GetINTEntry(nRow, "ImpactVisualEffect", &nImpactEffect);
                if (nImpactEffect > 0)
                {
                    pCreature->VisualEffect_Create(nImpactEffect, TRUE, EFFECT_LOD_ALWAYS, 0, 0, -1, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
                }
                int nCrust = 0;
                pTable->GetINTEntry(nRow, "DurationCrustEffect", &nCrust);
                if (nCrust > 0)
                {
                    int nDuration = (int)(pEffect->GetDuration() * CWorldTimer::MILLISECONDS_IN_SECOND);
                    if (nDuration <= 0)
                    {
                        nDuration = -1;
                    }
                    CCrustEffect::Create(nCrust, pCreature->m_oidSelf, EFFECT_LOD_ALWAYS, nDuration, TRUE, FALSE, TRUE);
                }
                BOOL bChangeFaction = FALSE;
                pTable->GetINTEntry(nRow, "ChangeFaction", &bChangeFaction);
                if (bChangeFaction)
                {
                    int nFaction = pCreature->GetCGameObject_AI()->GetFaction();
                    if (nFaction != STANDARD_FACTION_LAST)
                    {
                        pCreature->GetCombatAI()->m_nPreviousFaction = nFaction;
                        int nAggressiveness = pCreature->GetCombatAI()->m_nAggressiveness;
                        pCreature->GetCombatAI()->m_nPreviousAggressiveness = nAggressiveness;
                        pCreature->GetCGameObject_AI()->SetFaction(STANDARD_FACTION_LAST);
                        pCreature->GetCombatAI()->m_nAggressiveness = 9;
                    }
                    pCreature->SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
                }
                if (pEffect->GetShowFloaties(pObject) && pEffect->m_fDuration > 0.0f)
                {
                    int nFloaty = 0;
                    pTable->GetINTEntry(nRow, "FloatyStrRef", &nFloaty);
                    if (pCreature->GetIsSelectedHenchman())
                    {
                        if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
                        {
                            g_pAppBase->m_pGuiManager->GetCurrentSelectedHenchman()->SetHenchmanStatus(nFloaty, TRUE);
                            pEffect->m_nManagedFloatyID = nFloaty;
                        }
                    }
                    else
                    {
                        pEffect->m_nManagedFloatyID = CFloatyManager().CreateFloatyTextManaged(pCreature, FLOATY_TYPE_POISON, nFloaty);
                    }
                }
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// PC 0x0050AC90
int CEffectListHandler::OnRemoveEffectConfusion(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL || pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    int nRow = pEffect->GetRowIndex();
    C2DA* pConfusion = g_pRules->Get2DArrays()->Get2DA(TWODA_CONFUSION);
    int nStatus = 0;
    pConfusion->GetINTEntry(nRow, "Status", &nStatus);
    if (nStatus == 0 || (nStatus > 0 && pCreature->m_cStatusList.HasStatus((unsigned short)nStatus, nRow)))
    {
        pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
        float fTimeFactor = 0.0f;
        pConfusion->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
        if (fTimeFactor > 0.0f)
        {
            pCreature->SetTimeFactorOverall(1.0f / fTimeFactor);
        }
    }

    int nAnimation = 0;
    pConfusion->GetINTEntry(nRow, "Animation", &nAnimation);
    if (nAnimation > 0)
    {
        if (nRow != CONFUSION_ROW_KNOCKDOWN)
        {
            if (pCreature->AsCPlayerCreature() == NULL)
            {
                CCombatAnimation* pCombatAnimation = pCreature->GetCombatAnimation();
                pCombatAnimation->PlayReadyAnimation(-1.0f);
            }
        }
        else
        {
            if (pCreature->m_nCombatState)
            {
                if (!pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
                {
                    CCombatAnimation* pCombatAnimation = pCreature->GetCombatAnimation();
                    if (pCreature->m_cAnimationController.GetCurrentAnimation() == nAnimation)
                    {
                        pCombatAnimation->PlayGetUpAnimation(FALSE, CONFUSION_GETUP_ANIMATION);
                    }
                    else
                    {
                        pCombatAnimation->PlayReadyAnimation(-1.0f);
                    }
                }
            }
            else
            {
                pCreature->SetAnimation(ANIMATION_RESET_PAUSE, 1.0f, FALSE, 0.0f, NULL);
            }
        }
    }

    BOOL bDisableAI = FALSE;
    pConfusion->GetINTEntry(nRow, "DisableAI", &bDisableAI);
    if (bDisableAI > 0)
    {
        pCreature->m_bDisableCombatAI = FALSE;
    }

    int nCrustEffect = 0;
    pConfusion->GetINTEntry(nRow, "DurationCrustEffect", &nCrustEffect);
    if (nCrustEffect > 0)
    {
        CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
    }

    int nChangeFaction = 0;
    pConfusion->GetINTEntry(nRow, "ChangeFaction", &nChangeFaction);
    if (nChangeFaction > 0)
    {
        pCreature->GetCGameObject_AI()->SetFaction(pCreature->GetCombatAI()->m_nPreviousFaction);
        pCreature->m_pCombatAI->m_nAggressiveness = pCreature->m_pCombatAI->m_nPreviousAggressiveness;
        if (pEffect->m_oidCreator.GetId() != CObjectId::INVALID_ID)
        {
            pCreature->SetMainCombatTarget(pEffect->m_oidCreator, FALSE);
        }
    }

    if (pCreature->GetIsSelectedHenchman())
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN) != NULL)
        {
            ((CPanelCurrentSelectedHenchman*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))->SetHenchmanStatus(pEffect->GetManagedFloatyID(), FALSE);
        }
    }
    else
    {
        unsigned long nFloatyID = pEffect->m_nManagedFloatyID;
        if (nFloatyID > 0)
        {
            CFloatyManager().KillElementManaged(nFloatyID, pCreature->GetId());
        }
    }
    return DELETE_EFFECT;
}

// Columns of modstatovertime.2da
#define MODSTATOVERTIME_COLUMN_DURATION         1
#define MODSTATOVERTIME_COLUMN_PERIOD           2
#define MODSTATOVERTIME_COLUMN_HEALTH           3
#define MODSTATOVERTIME_NUM_STATS               4

// PC 0x0050B060
int CEffectListHandler::OnApplyEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject == NULL || pObject->AsCCreature() == NULL || pEffect == NULL)
    {
        return nResult;
    }
    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature->AsCPlayerCreature() == NULL || pCreature->AsCPlayerCreature()->GetCurrentHenchmenObjectId() == pEffect->m_oidCreator)
    {
        if (!pCreature->GetIsStunnedOrKnockedDown())
        {
            int nRow = pEffect->GetRowIndex();
            if (nRow > 0)
            {
                float fDuration = 0.0f;
                float fPeriod = 0.0f;
                C2DA* pModStatOverTime = g_pRules->Get2DArrays()->Get2DA(TWODA_MODSTATOVERTIME);
                pModStatOverTime->GetFLOATEntry(nRow, MODSTATOVERTIME_COLUMN_DURATION, &fDuration);
                pModStatOverTime->GetFLOATEntry(nRow, MODSTATOVERTIME_COLUMN_PERIOD, &fPeriod);
                pEffect->m_fDuration = fDuration;
                pEffect->m_fHeartbeatInterval = fPeriod;

                for (int nStat = 0; nStat < MODSTATOVERTIME_NUM_STATS; nStat++)
                {
                    int nAmount = 0;
                    pModStatOverTime->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_HEALTH + nStat, &nAmount);
                    if (nAmount > 0)
                    {
                        pEffect->SetInteger(nStat + 1, nAmount);
                    }
                }

                int nStatus = 0;
                pModStatOverTime->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS, &nStatus);
                if (nStatus > 0)
                {
                    pCreature->SetStatus(nStatus, TRUE, nRow, 2.0f);
                }
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// How long a heartbeat visual of modstatovertime.2da plays, in milliseconds
#define MODSTATOVERTIME_VFX_DURATION            1000

// More columns of modstatovertime.2da
#define MODSTATOVERTIME_COLUMN_HEARTBEATVFX     7
#define MODSTATOVERTIME_COLUMN_LARGEBEATVFX     8
#define MODSTATOVERTIME_COLUMN_CREATORVFX       9
#define MODSTATOVERTIME_COLUMN_HEARTBEATANIM    11
#define MODSTATOVERTIME_COLUMN_SOUNDSET         13

// The combat animation a power up plays
#define COMBAT_ANIMATION_TYPE_POWER_UP          12

// PC 0x0050B1C0
int CEffectListHandler::OnPulseEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature->m_nCombatState != 0)
            {
                for (int nStat = 0; nStat < MODSTATOVERTIME_NUM_STATS; nStat++)
                {
                    int nAmount = pEffect->GetInteger(nStat + 1);
                    if (nAmount > 0)
                    {
                        int n2DAEffect = 0;
                        switch (nStat)
                        {
                            case STAT_HEALTH:
                                n2DAEffect = EFFECT_2DA_MODIFYHEALTH;
                                break;
                            case STAT_CHI:
                                n2DAEffect = EFFECT_2DA_MODIFYCHI;
                                break;
                            case STAT_FOCUS:
                                n2DAEffect = EFFECT_2DA_MODIFYFOCUS;
                                break;
                            case STAT_DRUNK:
                                n2DAEffect = EFFECT_2DA_MODIFYDRUNK;
                                break;
                        }
                        CGameEffect* pModify = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, nAmount);
                        pModify->SetCreator(pEffect->m_oidCreator);
                        pModify->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                        pModify->m_bKeepBlockEffect = TRUE;
                        pCreature->ApplyEffect(pModify, FALSE, FALSE);
                    }
                    C2DA* pModStatOverTime = g_pRules->Get2DArrays()->Get2DA(TWODA_MODSTATOVERTIME);
                    int nRow = pEffect->GetRowIndex();
                    int nHeartbeatVFX = 0;
                    int nColumn = MODSTATOVERTIME_COLUMN_HEARTBEATVFX;
                    if (pCreature->IsLarge())
                    {
                        nColumn = MODSTATOVERTIME_COLUMN_LARGEBEATVFX;
                    }
                    pModStatOverTime->GetINTEntry(nRow, nColumn, &nHeartbeatVFX);
                    if (nHeartbeatVFX > 0)
                    {
                        CCrustEffect::Create(nHeartbeatVFX, pCreature->GetId(), EFFECT_LOD_ALWAYS, MODSTATOVERTIME_VFX_DURATION, TRUE, FALSE, TRUE);
                    }
                    int nHeartbeatAnim = 0;
                    pModStatOverTime->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_HEARTBEATANIM, &nHeartbeatAnim);
                    if (nHeartbeatAnim > 0)
                    {
                        CCombatAnimationElement cElement;
                        cElement.m_nAnimation = nHeartbeatAnim;
                        cElement.m_nType = COMBAT_ANIMATION_TYPE_POWER_UP;
                        cElement.m_bInputBased = FALSE;
                        cElement.m_bHold = FALSE;
                        pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement, FALSE);
                    }
                    int nSoundSet = 0;
                    pModStatOverTime->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_SOUNDSET, &nSoundSet);
                    if (nSoundSet > 0)
                    {
                        pCreature->SoundSource_PlaySoundSet(nSoundSet);
                    }
                    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
                    if (pCreator != NULL)
                    {
                        pCreator->m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                        int nCreatorVFX = 0;
                        pModStatOverTime->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_CREATORVFX, &nCreatorVFX);
                        if (nCreatorVFX > 0)
                        {
                            CCrustEffect::Create(nCreatorVFX, pEffect->m_oidCreator, EFFECT_LOD_ALWAYS, MODSTATOVERTIME_VFX_DURATION, TRUE, FALSE, TRUE);
                        }
                        if (pCreator->GetIsSelectedHenchman())
                        {
                            if (!CCrustEffect::IsEffectActive(pCreator->GetId(), CRUST_EFFECT_HEALING_DURATION, TRUE))
                            {
                                CCrustEffect::Create(CRUST_EFFECT_HEALING_DURATION, pCreator->GetId(), EFFECT_LOD_HIGH, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                            }
                        }
                    }
                }
            }
            return STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x0050B470
int CEffectListHandler::OnRemoveEffectModStatOverTime(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    int nRow = pEffect->GetRowIndex();
    int nStatus = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_MODSTATOVERTIME)->GetINTEntry(nRow, MODSTATOVERTIME_COLUMN_ADDITIONALSTATUS, &nStatus);
    if (nStatus > 0)
    {
        pCreature->SetStatus(nStatus, FALSE, nRow, 2.0f);
    }

    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
    if (pCreator != NULL)
    {
        pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
    }
    return DELETE_EFFECT;
}

// PC 0x0050B520
int CEffectListHandler::OnApplyEffectModStatPercentageBased(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int n2DAEffect = 0;
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (!pCreature->GetIsStunnedOrKnockedDown())
            {
                C2DA* pStatModify = g_pRules->Get2DArrays()->Get2DA(TWODA_STATMODIFY);
                int nRow = pEffect->GetRowIndex();
                int nPercentage = pEffect->GetInteger(0);
                for (int nStat = 0; nStat < STATMODIFY_NUM_STATS; nStat++)
                {
                    BOOL bModify = FALSE;
                    pStatModify->GetINTEntry(nRow, STATMODIFY_COLUMN_HEALTH + nStat, &bModify);
                    if (bModify != FALSE)
                    {
                        int nAmount = 0;
                        switch (nStat)
                        {
                            case STAT_HEALTH:
                                n2DAEffect = EFFECT_2DA_MODIFYHEALTH;
                                nAmount = (int)(pCreature->GetHealthBase() * (nPercentage * 0.01f));
                                break;
                            case STAT_CHI:
                                n2DAEffect = EFFECT_2DA_MODIFYCHI;
                                nAmount = (int)(pCreature->GetChiBase() * (nPercentage * 0.01f));
                                break;
                            case STAT_FOCUS:
                                n2DAEffect = EFFECT_2DA_MODIFYFOCUS;
                                nAmount = (int)(pCreature->GetFocusBase() * (nPercentage * 0.01f));
                                break;
                            case STAT_DRUNK:
                                n2DAEffect = EFFECT_2DA_MODIFYDRUNK;
                                nAmount = (int)(pCreature->GetDrunkBase() * (nPercentage * 0.01f));
                                break;
                            default:
                                n2DAEffect = 0;
                                break;
                        }
                        CGameEffect* pModify = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, nAmount);
                        pModify->SetCreator(pEffect->m_oidCreator);
                        pModify->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                        pCreature->ApplyEffect(pModify, FALSE, FALSE);
                        n2DAEffect = 0;
                    }
                }
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectModStatPercentageBased(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// Columns of modstyletypedam.2da
#define MODSTYLETYPEDAM_COLUMN_STYLETYPE        1
#define MODSTYLETYPEDAM_COLUMN_DAMAGEMOD        2
#define MODSTYLETYPEDAM_COLUMN_ANIMATION        3

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0050B770
int CEffectListHandler::OnApplyEffectModStyleTypeDamage(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    if (pCreature == NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "pObject MUST be the player creature!\n");
        return DELETE_EFFECT;
    }

    if (pCreature->AsCPlayerCreature()->GetCurrentHenchmenObjectId() != pEffect->m_oidCreator)
    {
        return DELETE_EFFECT;
    }

    int nRow = pEffect->GetRowIndex();
    int nStyleType = 0;
    float fDamageMod = 0.0f;
    int nAnimation = 0;
    C2DA* pModStyleTypeDamage = g_pRules->Get2DArrays()->Get2DA(TWODA_MODSTYLETYPEDAM);
    pModStyleTypeDamage->GetINTEntry(nRow, MODSTYLETYPEDAM_COLUMN_STYLETYPE, &nStyleType);
    pModStyleTypeDamage->GetFLOATEntry(nRow, MODSTYLETYPEDAM_COLUMN_DAMAGEMOD, &fDamageMod);
    pModStyleTypeDamage->GetINTEntry(nRow, MODSTYLETYPEDAM_COLUMN_ANIMATION, &nAnimation);
    pCreature->AsCPlayerCreature()->SetBonusStyle(nStyleType, fDamageMod);

    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
    if (pCreator != NULL && nAnimation > 0)
    {
        CCombatAnimationElement cElement;
        cElement.m_nAnimation = nAnimation;
        cElement.m_nType = COMBAT_ANIMATION_TYPE_POWER_UP;
        cElement.m_bInputBased = FALSE;
        cElement.m_bHold = FALSE;
        pCreator->m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
    }
    return STORE_EFFECT;
}

// PC 0x0050B8E0
int CEffectListHandler::OnRemoveEffectModStyleTypeDamage(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CPlayerCreature* pPlayer = pObject->AsCPlayerCreature();
    pPlayer->m_nBonusStyleType = -1;
    pPlayer->m_fBonusStyleDamageModifier = -1.0f;

    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
    if (pCreator != NULL)
    {
        pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
    }
    return DELETE_EFFECT;
}

// Columns of releasepowerups.2da
#define RELEASEPOWERUPS_COLUMN_DURATION         1
#define RELEASEPOWERUPS_COLUMN_PERIOD           2

// PC 0x0050B960
int CEffectListHandler::OnApplyEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->AsCPlayerCreature() != NULL)
        {
            if (pCreature->AsCPlayerCreature()->GetCurrentHenchmenObjectId() != pEffect->m_oidCreator)
            {
                return DELETE_EFFECT;
            }
        }
        if (!pCreature->GetIsStunnedOrKnockedDown())
        {
            int nRow = pEffect->GetRowIndex();
            pEffect->m_bImmediatePulse = TRUE;
            if (nRow > 0)
            {
                float fDuration = 0.0f;
                float fPeriod = 0.0f;
                C2DA* pReleasePowerUps = g_pRules->Get2DArrays()->Get2DA(TWODA_RELEASEPOWERUPS);
                pReleasePowerUps->GetFLOATEntry(nRow, RELEASEPOWERUPS_COLUMN_DURATION, &fDuration);
                pReleasePowerUps->GetFLOATEntry(nRow, RELEASEPOWERUPS_COLUMN_PERIOD, &fPeriod);
                pEffect->m_fDuration = fDuration;
                pEffect->m_fHeartbeatInterval = fPeriod;
                nResult = STORE_EFFECT;
            }
        }
    }
    return nResult;
}

// How far in front of the creator a released power up lands
#define RELEASEPOWERUP_DROP_DISTANCE            1.5f

// The column of releasepowerups.2da with the item dropped
#define RELEASEPOWERUPS_COLUMN_POWERUP          3

// PC 0x0050BA40
int CEffectListHandler::OnPulseEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        if (pObject->AsCCreature()->m_nCombatState != 0)
        {
            CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
            C2DA* pReleasePowerUps = g_pRules->Get2DArrays()->Get2DA(TWODA_RELEASEPOWERUPS);
            int nRow = pEffect->GetRowIndex();
            if (pCreator != NULL)
            {
                int nPowerUp = 0;
                pReleasePowerUps->GetINTEntry(nRow, RELEASEPOWERUPS_COLUMN_POWERUP, &nPowerUp);
                CGroundPile* pGroundPile = new CGroundPile();
                Vector vPosition = pCreator->m_cPositional.m_vPosition;
                Vector vOrientation = pCreator->m_cPositional.m_vOrientation;
                vPosition = vPosition + vOrientation * RELEASEPOWERUP_DROP_DISTANCE;
                pGroundPile->Init(nPowerUp, 1, vPosition, vOrientation, 0, (unsigned int)-1);
                pGroundPile->Activate();
                pCreator->m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                if (pCreator->GetIsSelectedHenchman())
                {
                    if (!CCrustEffect::IsEffectActive(pCreator->GetId(), CRUST_EFFECT_HEALING_DURATION, TRUE))
                    {
                        CCrustEffect::Create(CRUST_EFFECT_HEALING_DURATION, pCreator->GetId(), EFFECT_LOD_HIGH, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                    }
                }
            }
        }
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050BC60
int CEffectListHandler::OnRemoveEffectReleasePowerUp(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidCreator);
        if (pCreator != NULL)
        {
            pCreator->m_pCombatAnimation->Reset(FALSE, FALSE);
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050BCB0
int CEffectListHandler::OnApplyEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCrustEffect::Create(pEffect->GetRowIndex(), pObject->GetId(), EFFECT_LOD_HIGH, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectCrustEffect(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050BD00
int CEffectListHandler::OnApplyEffectStealth(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        C2DA* pStealth = g_pRules->Get2DArrays()->Get2DA(TWODA_STEALTH);
        int nRow = pEffect->GetRowIndex();
        float fAlpha = 0.0f;
        pStealth->GetFLOATEntry(nRow, "Alpha", &fAlpha);
        if (pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL)
        {
            pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fAlpha);
            if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) != NULL)
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fAlpha);
            }
            if (pCreature->AsCPlayerCreature() != NULL)
            {
                pCreature->AsCPlayerCreature()->GetCamTransitionManager()->m_fPlayerAlpha = fAlpha;
            }
        }

        int nCrustEffect = 0;
        pStealth->GetINTEntry(nRow, "CrustEffect", &nCrustEffect);
        if (nCrustEffect > 0)
        {
            int nDuration;
            if (pEffect->m_fDuration > 0.0f)
            {
                nDuration = (int)(CWorldTimer::MILLISECONDS_IN_SECOND * pEffect->GetDuration());
            }
            else
            {
                nDuration = (int)(CWorldTimer::MILLISECONDS_IN_SECOND * pEffect->GetOverrideDuration());
            }
            if (nDuration <= 0)
            {
                nDuration = -1;
            }
            CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_NEVER, nDuration, TRUE, FALSE, TRUE);
            pCreature->GetTargetingSystem()->m_bStealthed = TRUE;
            pCreature->SetStatus(STATUS_STEALTHED, TRUE, (unsigned long)-1, 2.0f);
        }
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050BFB0
int CEffectListHandler::OnRemoveEffectStealth(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL)
            {
                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(1.0f);
                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) != NULL)
                {
                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(1.0f);
                }
                if (pCreature->AsCPlayerCreature() != NULL)
                {
                    pCreature->AsCPlayerCreature()->GetCamTransitionManager()->m_fPlayerAlpha = 1.0f;
                }
            }
            C2DA* pStealth = g_pRules->Get2DArrays()->Get2DA(TWODA_STEALTH);
            int nRow = pEffect->GetRowIndex();
            int nCrustEffect = 0;
            pStealth->GetINTEntry(nRow, "CrustEffect", &nCrustEffect);
            if (nCrustEffect > 0)
            {
                CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
            }
            pCreature->GetTargetingSystem()->m_bStealthed = FALSE;
            pCreature->SetStatus(STATUS_STEALTHED, FALSE, (unsigned long)-1, 2.0f);
            pCreature->m_pTriggerList->AddToCombatAreas(TRUE);
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050C170
int CEffectListHandler::OnApplyEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int nTexture = pEffect->GetRowIndex();
        if (pObject->AsCCreature()->ResolveTextureReplace(nTexture))
        {
            return STORE_EFFECT;
        }
        return DELETE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C1D0
int CEffectListHandler::OnRemoveEffectTextureReplace(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->ResolveTextureReplace(0);
    }
    return DELETE_EFFECT;
}

// PC 0x0050C210
int CEffectListHandler::OnApplyEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pEffect->m_fDuration = 10.0f;
        pEffect->m_fHeartbeatInterval = 0.033f;
        pEffect->SetFloat(0, 1.0f);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C260
int CEffectListHandler::OnPulseEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return STORE_EFFECT;
    }

    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL)
        {
            Gob* pModel = pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            float fScale = pEffect->GetFloat(0) - 0.025f;
            pModel->SetObjectScale(fScale, true);
            pEffect->SetFloat(0, fScale);
            return STORE_EFFECT;
        }
    }
    return STORE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectScaleObject(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050C320
int CEffectListHandler::OnApplyEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int nEventNumber = pEffect->GetRowIndex();
        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_USERDEFINED;
        pScriptEvent->SetInteger(0, nEventNumber);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pEffect->m_oidCreator, pEffect->m_oidCreator, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectSignalEvent(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050C3F0
int CEffectListHandler::OnApplyEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_UNBLOCKABLE, TRUE, (unsigned long)-1, 2.0f);
        if (CCrustEffect::IsEffectActive(pObject->GetId(), CRUST_EFFECT_GENERIC_UNBLOCKABLE, TRUE))
        {
            CCrustEffect::Finish(pObject->GetId(), CRUST_EFFECT_GENERIC_UNBLOCKABLE, FALSE);
        }
        CCrustEffect::Create(CRUST_EFFECT_UNBLOCKABLE_STATUS, pObject->GetId(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C4B0
int CEffectListHandler::OnRemoveEffectUnblockable(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_UNBLOCKABLE, FALSE, (unsigned long)-1, 2.0f);
        CCrustEffect::Finish(pObject->GetId(), CRUST_EFFECT_UNBLOCKABLE_STATUS, FALSE);
    }
    return DELETE_EFFECT;
}

// Stats statshield.2da shields, one column each from the first
#define STATSHIELD_NUM_STATS                    4

// PC 0x0050C510
int CEffectListHandler::OnApplyEffectStatShield(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        C2DA* pStatShield = g_pRules->Get2DArrays()->Get2DA(TWODA_STATSHIELD);
        for (int nStat = 0; nStat < STATSHIELD_NUM_STATS; nStat++)
        {
            int nShield = 0;
            pStatShield->GetINTEntry(nRow, nStat + 1, &nShield);
            if (nShield > 0)
            {
                pCreature->SetStatus(STATUS_STAT_SHIELD + nStat, TRUE, nShield, 2.0f);
            }
        }

        int nCrustEffect = 0;
        pStatShield->GetINTEntry(nRow, "DurationCrust", &nCrustEffect);
        if (nCrustEffect > 0)
        {
            CCrustEffect::Create(nCrustEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
        }
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050C660
int CEffectListHandler::OnRemoveEffectStatShield(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nRow = pEffect->GetRowIndex();
            C2DA* pStatShield = g_pRules->Get2DArrays()->Get2DA(TWODA_STATSHIELD);
            pCreature->SetStatus(STATUS_STAT_SHIELD, FALSE, (unsigned long)-1, 2.0f);
            int nCrustEffect = 0;
            pStatShield->GetINTEntry(nRow, "DurationCrust", &nCrustEffect);
            if (nCrustEffect > 0)
            {
                CCrustEffect::Finish(pCreature->GetId(), nCrustEffect, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

// PC 0x0050C760
int CEffectListHandler::OnApplyEffectTimeStop(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        float fTimeFactor = 0.0f;
        g_pRules->Get2DArrays()->Get2DA(TWODA_DEBILITATION)->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
        if (fTimeFactor > 0.0f)
        {
            pCreature->SetTimeFactorOverall(fTimeFactor);
            if (pEffect->GetInteger(0) == 0)
            {
                pCreature->SetTimeFactorProjectiles(fTimeFactor);
            }
            pCreature->SetStatus(STATUS_TIME_STOPPED, TRUE, (unsigned long)-1, 2.0f);
            nResult = STORE_EFFECT;
        }
    }
    return nResult;
}

// PC 0x0050C8A0
int CEffectListHandler::OnRemoveEffectTimeStop(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }
    if (pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nRow = pEffect->GetRowIndex();
        float fTimeFactor = 0.0f;
        g_pRules->Get2DArrays()->Get2DA(TWODA_DEBILITATION)->GetFLOATEntry(nRow, "TimeFactor", &fTimeFactor);
        pCreature->SetTimeFactorOverall(1.0f / fTimeFactor);
        if (pEffect->GetInteger(0) == 0)
        {
            pCreature->SetTimeFactorProjectiles(1.0f / fTimeFactor);
        }
        pCreature->SetStatus(STATUS_TIME_STOPPED, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050C9B0
int CEffectListHandler::OnApplyEffectHarmonicStart(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        int nStatus = pEffect->GetRowIndex();
        float fDuration = 5.0f;

        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        Vector vDistance = pPlayer->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition;
        if (vDistance * vDistance <= 31.4721f)
        {
            pCreature->m_cDurationStatusList.ClearAllStatuses(FALSE);
            pCreature->m_cDurationStatusList.AddStatus(nStatus, fDuration, (unsigned long)-1, (unsigned long)-1, FALSE);
            CCrustEffect::Finish(pCreature->GetId(), CRUST_EFFECT_HARMONIC_START, TRUE);
            CCrustEffect::Create(CRUST_EFFECT_HARMONIC_START, pCreature->GetId(), EFFECT_LOD_NEVER, 5000, TRUE, FALSE, TRUE);

            if (Kiosk)
            {
                unsigned long oidCreature = pCreature->GetId().m_nId;
                unsigned char nGender = pCreature->GetGender();
                CExoLocString lsText;
                lsText.SetStringRef(117112);
                g_pAppBase->GetCampaign()->GetPlayerCreature()->DisplayFloatingText(lsText, oidCreature, nGender, "", FALSE, fDuration, TRUE, FALSE, TRUE, TRUE, FALSE);
            }
        }
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectHarmonicStart(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CB90
int CEffectListHandler::OnApplyEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_NO_WEAPON_DRAIN, TRUE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CBD0
int CEffectListHandler::OnRemoveEffectNoWeaponDrain(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_NO_WEAPON_DRAIN, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CC10
int CEffectListHandler::OnApplyEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        int nRow = pEffect->GetRowIndex();
        pObject->AsCCreature()->SetStatus(STATUS_DAMAGE_BONUS, TRUE, nRow, 2.0f);
    }
    return nResult;
}

// PC 0x0050CC60
int CEffectListHandler::OnRemoveEffectDamageIncrease(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        pObject->AsCCreature()->SetStatus(STATUS_DAMAGE_BONUS, FALSE, (unsigned long)-1, 2.0f);
    }
    return DELETE_EFFECT;
}

// PC 0x0050CCA0
int CEffectListHandler::OnApplyEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        CCreature* pCreature = pObject->AsCCreature();
        float fPackets = pEffect->GetFloat(0);
        pCreature->m_cFocus.SetPacketsMax((int)pCreature->m_cFocus.m_fPacketsMax + (int)fPackets);
    }
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusPacket(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CD30
int CEffectListHandler::OnApplyEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    pCreature->m_cFocus.m_fDamage = pEffect->GetFloat(0);
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusDamageBonus(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CD80
int CEffectListHandler::OnApplyEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    pCreature->m_cFocus.m_fTimeFactor = pEffect->GetFloat(0);
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusSpeed(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CDD0
int CEffectListHandler::OnApplyEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    pCreature->m_cFocus.m_bInvulnerable = (pEffect->GetFloat(0) > 0.0f) ? TRUE : FALSE;
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusInvul(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CE40
int CEffectListHandler::OnApplyEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    pCreature->m_cFocus.m_bVulnerable = (pEffect->GetFloat(0) > 0.0f) ? TRUE : FALSE;
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusVul(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CEB0
int CEffectListHandler::OnApplyEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    if (pObject == NULL || pObject->AsCCreature() == NULL)
    {
        return DELETE_EFFECT;
    }

    if (pEffect == NULL)
    {
        return DELETE_EFFECT;
    }

    CCreature* pCreature = pObject->AsCCreature();
    pCreature->m_cFocus.m_fDazed = pEffect->GetFloat(0);
    return DELETE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectAddFocusDazed(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}

// PC 0x0050CF00
int CEffectListHandler::OnApplyEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    int nResult = DELETE_EFFECT;
    if (pObject != NULL && pObject->AsCCreature() != NULL && pEffect != NULL)
    {
        nResult = STORE_EFFECT;
    }
    return nResult;
}

// PC 0x0050DFF0
int CEffectListHandler::OnPulseEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (pEffect != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            int nEffectType = pEffect->GetInteger(0);
            int nEffects = pCreature->GetCGameObject_Effects()->GetEffectList()->GetSize();
            for (int nEffect = 0; nEffect < nEffects; nEffect++)
            {
                CGameEffect* pShown = pCreature->GetCGameObject_Effects()->GetEffect(nEffect);
                if ((pEffect->GetInteger(0) > 0 && pEffect->m_nType == nEffectType) ||
                    pShown->GetDurationType() == CGameEffect::DURATION_TYPE_TEMPORARY ||
                    pShown->GetDurationType() == CGameEffect::DURATION_TYPE_HEARTBEAT)
                {
                    unsigned long nExpiryDay = 0;
                    unsigned long nExpiryTime = 0;
                    pShown->GetExpiryTime(&nExpiryDay, &nExpiryTime);
                    CWorldTimer* pWorldTimer = g_pAppBase->GetWorldTimer();
                    unsigned long nWorldDay = 0;
                    unsigned long nWorldTime = 0;
                    pWorldTimer->GetWorldTime(&nWorldDay, &nWorldTime);
                    float fTimeLeft = (float)(nExpiryTime - nWorldTime) / (float)CWorldTimer::MILLISECONDS_IN_SECOND;
                    int nType = pShown->GetType();
                    int nRow = pShown->GetRowIndex();
                    CExoString sDuration;
                    sDuration.Format("Effect %d Row %d Time %f", nType, nRow, fTimeLeft);
                    AurPostString(sDuration.CStr(), 5, 5, 0.5f);
                    break;
                }
            }
        }
    }
    return STORE_EFFECT;
}

int CEffectListHandler::OnRemoveEffectDEBUGShowDuration(CGameObject* pObject, CGameEffect* pEffect)
{
    return DELETE_EFFECT;
}
