///////////////////////////////////////////////////////////////////////////////
//  ccombatcd.cpp
//
//  The collisions of the weapons in combat: the targets an attack may reach,
//  the parts it hits and the damage, the effects and the sounds of the hit.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ccombatcd.h"
#include "aimaster.h"
#include "artplaceable.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "ccombat.h"
#include "ccrusteffect.h"
#include "ccutscenemoves.h"
#include "cdfighter.h"
#include "ceffectlodmanager.h"
#include "cgameeffect.h"
#include "cplayercreature.h"
#include "crules.h"
#include "scriptevent.h"
#include "cstyledescriptor.h"
#include "ctargetingsystem.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurdraw.h"
#include "../Aurora/auremitter.h"
#include "../Aurora/partcollision.h"
#include "../script/script.h"

#define FACTION_DEFAULT                 0
#define FACTION_FRIENDLY                2
#define FACTION_NEUTRAL                 4
#define FACTION_HOSTILE                 5
#define FACTION_PASSIVE                 7

//
//

#define STATUS_HELD                     2
#define STATUS_HELPLESS_HIT             59
#define STATUS_HEAD_HIT                 95

#define EFFECT_2DA_KNOCKBACK            5
#define EFFECT_2DA_DAMAGEHEALTH         22
#define VISUAL_EFFECT_OUT_OF_COMBAT_COLLISION 8008
#define OUT_OF_COMBAT_COLLISION_RANGE   1.0f
#define OUT_OF_COMBAT_COLLISION_ANGLE   (PI / 3.0f)
#define EFFECT_TYPE_DAMAGEREACTION      1
#define EFFECT_TYPE_HELD                29
#define EFFECT_SUBTYPE_STYLE            0x08
#define EFFECT_SUBTYPE_DAMAGE           0x10
#define EFFECT_SUBTYPE_UNBLOCKABLE      0x20

#define TWODA_HITSOUNDS                 45
#define TWODA_BLOCKSOUNDS               46
#define HITSOUND_COLUMN_PLACEABLE       3

#define STYLE_WEAPON_HAMMERS            42
#define STYLE_WEAPON_LARGE_METAL        43
#define STYLE_WEAPON_SMALL_METAL        44
#define STYLE_WEAPON_WOOD               45

#define VISUALEFFECT_DUST_PUFF          8777
#define DUST_PUFF_OFFSET                0.1f
#define SOUND_LIMITER_HIT               4
#define SOUND_HIT                       4
#define SOUNDSET_BLOCKED                27
#define BLOCKED_SOUND_CHANCE            0.1f
#define RAND_SCALE                      (1.0f / RAND_MAX)
#define COMBAT_EVENT_FRIENDLY_HIT       1021
#define SCRIPTEVENT_TYPE_ATTACKED       4

#define CDTREE_PART_TORSO_UPPER         8
#define CDTREE_PART_TORSO_LOWER         9
#define CDTREE_PART_HEAD                10

#define COLLISION_RANGE_EVASION         7.4f
#define COLLISION_RANGE_MARGIN          2.4f
#define COLLISION_RANGE_PLAYER          0.3f
#define COLLISION_RANGE_CUTSCENE        1.0f

#define DAMAGEARMOR_COLUMN_HEALTH       2
#define DAMAGEARMOR_NUM_TYPES           4

BOOL bEvadeDebug = FALSE;
CCombat* CCombatCD::m_pCombatParent = NULL;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

CCombatCDElement::CCombatCDElement()
{
    Init();
}

// PC 0x00444EC0
int CCombatCDElement::Init()
{
    m_oidAttacker = CObjectId::INVALID_ID;
    m_oidTarget = CObjectId::INVALID_ID;
    m_nAnimation = 0;
    m_nMove = -1;
    m_nStyle = 0;
    m_nStyleLevel = 1;
    m_bActive = FALSE;
    m_bEnabled = FALSE;
    return 0;
}

// PC 0x00445950
CCombatCD::CCombatCD(CCombat* pCombat)
{
    m_pCombatParent = pCombat;
}

// PC 0x00445A10
void CCombatCD::CollisionCheckAllInRange(CObjectId oidAttacker, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel)
{
    if (g_pAppBase->GetCombat()->GetMoveActiveParts(nAnimation, nStyle) == 0)
    {
        return;
    }

    CCreature* pAttacker = g_pAppBase->GetCampaign()->GetGameObject(oidAttacker)->AsCCreature();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    float fRange;
    if (pAttacker->GetStatus(STATUS_EVASION))
    {
        fRange = COLLISION_RANGE_EVASION;
    }
    else
    {
        fRange = g_pAppBase->GetCombat()->GetMoveMaxRange(nAnimation, nStyle) + COLLISION_RANGE_MARGIN;
    }
    float fRangeSquared = fRange * fRange;
    if (pAttacker)
    {
        CObjectId* pTargets = NULL;
        int nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pAttacker->m_cPositional.GetPosition(), OBJECT_TYPE_CREATURE, fRange, &pTargets, TRUE);
        if (nTargets)
        {
            AddTargetsToList(oidAttacker, nTargets, pTargets, nAnimation, nMove, nStyle, nStyleLevel);
        }
        if (pPlayer)
        {
            Vector vDistance;
            vDistance = pAttacker->m_cPositional.GetPosition() - pPlayer->m_cPositional.GetPosition();
            if (vDistance * vDistance < fRangeSquared)
            {
                AddPlayerCreatureToList(oidAttacker, nAnimation, nMove, nStyle, nStyleLevel);
            }
        }
        pTargets = NULL;
        nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pAttacker->m_cPositional.GetPosition(), OBJECT_TYPE_PLACEABLE, fRange, &pTargets, TRUE);
        if (nTargets)
        {
            AddTargetsToList(oidAttacker, nTargets, pTargets, nAnimation, nMove, nStyle, nStyleLevel);
        }
    }

    CArtPlaceable* pPlaceable = g_pAppBase->GetCampaign()->GetGameObject(oidAttacker)->AsCArtPlaceable();
    if (pPlaceable)
    {
        CObjectId* pTargets = NULL;
        int nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pPlaceable->m_cPositional.GetPosition(), OBJECT_TYPE_CREATURE, fRange, &pTargets, TRUE);
        if (nTargets)
        {
            AddTargetsToList(oidAttacker, nTargets, pTargets, nAnimation, nMove, nStyle, nStyleLevel);
        }
        if (pPlayer)
        {
            Vector vDistance;
            vDistance = pPlaceable->GetPosition() - pPlayer->m_cPositional.GetPosition();
            if (vDistance * vDistance < fRangeSquared)
            {
                AddPlayerCreatureToList(oidAttacker, nAnimation, nMove, nStyle, nStyleLevel);
            }
        }
        pTargets = NULL;
        nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pPlaceable->m_cPositional.GetPosition(), OBJECT_TYPE_PLACEABLE, fRange, &pTargets, TRUE);
        if (nTargets)
        {
            AddTargetsToList(oidAttacker, nTargets, pTargets, nAnimation, nMove, nStyle, nStyleLevel);
        }
    }
}

// PC 0x00444EF0
void CCombatCD::AddPlayerCreatureToList(CObjectId oidAttacker, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel)
{
    if (!g_pAppBase->GetCampaign()->GetGameObject(oidAttacker)->AsCPlayerCreature())
    {
        for (int i = 0; i < COMBATCD_OTHER_ENTRIES; i++)
        {
            if (CGameObject::SameCombatArea(oidAttacker, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId()))
            {
                if (m_aOtherElements[i].m_oidAttacker == CObjectId::INVALID_ID && m_aOtherElements[i].m_oidTarget == CObjectId::INVALID_ID)
                {
                    m_aOtherElements[i].m_oidAttacker.m_nId = oidAttacker.m_nId;
                    m_aOtherElements[i].m_oidTarget.m_nId = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().m_nId;
                    m_aOtherElements[i].m_nAnimation = nAnimation;
                    m_aOtherElements[i].m_nMove = nMove;
                    m_aOtherElements[i].m_nStyle = nStyle;
                    m_aOtherElements[i].m_nStyleLevel = nStyleLevel;
                    return;
                }
            }
        }
    }
}

// PC 0x00444FF0
void CCombatCD::AddTargetsToList(CObjectId oidAttacker, unsigned long nTargets, CObjectId* pTargets, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel)
{
    CObjectId oidTarget;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidAttacker)->AsCPlayerCreature())
    {
        for (unsigned int i = 0; i < nTargets; i++)
        {
            oidTarget = pTargets[i];
            if (CGameObject::SameCombatArea(oidAttacker, oidTarget))
            {
                BOOL bAdded = FALSE;
                for (unsigned int nElement = 0; nElement < COMBATCD_PLAYER_ENTRIES; nElement++)
                {
                    if (m_aPlayerElements[nElement].m_oidAttacker == CObjectId::INVALID_ID && m_aPlayerElements[nElement].m_oidTarget == CObjectId::INVALID_ID && oidAttacker != oidTarget)
                    {
                        m_aPlayerElements[nElement].m_oidAttacker.m_nId = oidAttacker.m_nId;
                        m_aPlayerElements[nElement].m_oidTarget.m_nId = oidTarget.m_nId;
                        m_aPlayerElements[nElement].m_nAnimation = nAnimation;
                        m_aPlayerElements[nElement].m_nMove = nMove;
                        m_aPlayerElements[nElement].m_nStyle = nStyle;
                        m_aPlayerElements[nElement].m_nStyleLevel = nStyleLevel;
                        bEvadeDebug = TRUE;
                        bAdded = TRUE;
                        break;
                    }
                }
                if (!bAdded)
                {
                    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Player collision queue is full. Add more slots.\n");
                    EXOWARNING(FALSE, "Player collision queue is full. Add more slots.");
                    return;
                }
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < nTargets; i++)
        {
            oidTarget = pTargets[i];
            if (CGameObject::SameCombatArea(oidAttacker, oidTarget))
            {
                BOOL bFound = FALSE;
                for (unsigned int nElement = 0; nElement < COMBATCD_OTHER_ENTRIES; nElement++)
                {
                    if (m_aOtherElements[nElement].m_oidAttacker == CObjectId::INVALID_ID && m_aOtherElements[nElement].m_oidTarget == CObjectId::INVALID_ID)
                    {
                        if (oidAttacker != oidTarget)
                        {
                            m_aOtherElements[nElement].m_oidAttacker.m_nId = oidAttacker.m_nId;
                            m_aOtherElements[nElement].m_oidTarget.m_nId = pTargets[i].m_nId;
                            m_aOtherElements[nElement].m_nAnimation = nAnimation;
                            m_aOtherElements[nElement].m_nMove = nMove;
                            m_aOtherElements[nElement].m_nStyle = nStyle;
                            m_aOtherElements[nElement].m_nStyleLevel = nStyleLevel;
                        }
                        bFound = TRUE;
                        break;
                    }
                }
                if (!bFound)
                {
                    return;
                }
            }
        }
    }
}

// PC 0x004478B0
void CCombatCD::Update()
{
    g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    ResolvePendingPlayerCollisions();
    g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    ResolvePendingCreatureCollisions();
    g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
}

// PC 0x00446F70
void CCombatCD::ResolvePendingPlayerCollisions()
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < COMBATCD_PLAYER_ENTRIES; i++)
    {
        if (m_aPlayerElements[i].m_oidAttacker != CObjectId::INVALID_ID && m_aPlayerElements[i].m_oidTarget != CObjectId::INVALID_ID && m_aPlayerElements[i].m_bActive == TRUE)
        {
            CPlayerCreature* pAttacker = g_pAppBase->GetCampaign()->GetGameObject(m_aPlayerElements[i].m_oidAttacker)->AsCPlayerCreature();
            if (pAttacker == NULL || pAttacker->AsCCreature()->GetStatus(STATUS_HELPLESS) || pAttacker->AsCCreature()->GetStatus(STATUS_POISON_HELPLESS))
            {
                return;
            }

            CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(m_aPlayerElements[i].m_oidTarget);
            if (pTarget)
            {
                if (pTarget->AsCCreature() && pTarget->AsCCreature()->GetCdFighter() && pTarget->AsCCreature()->GetDead() != TRUE && !pTarget->AsCCreature()->GetStatus(STATUS_NO_COLLISION))
                {
                    CCombat* pCombat = g_pAppBase->GetCombat();
                    CCdTree* pTargetTree = pTarget->AsCCreature()->GetCdFighter();
                    CCdTree* pAttackerTree = pAttacker->AsCPlayerCreature()->GetCdFighter();
                    int nHit = pAttackerTree->Attack(*pTargetTree, pCombat->GetMoveActiveParts(m_aPlayerElements[i].m_nAnimation, m_aPlayerElements[i].m_nStyle), COLLISION_RANGE_PLAYER);
                    if (nHit)
                    {
                        int nPart = 0;
                        for (int j = 0; j < pTarget->AsCCreature()->GetCdFighter()->GetParts(); j++)
                        {
                            if ((1 << j) & nHit)
                            {
                                switch (j)
                                {
                                case CDTREE_PART_FOOT_LEFT:
                                case CDTREE_PART_FOOT_RIGHT:
                                    if (nPart != CDTREE_PART_HEAD)
                                    {
                                        nPart = j;
                                    }
                                    break;
                                case CDTREE_PART_HEAD:
                                    nPart = CDTREE_PART_HEAD;
                                    pTarget->AsCCreature()->SetStatus(STATUS_HEAD_HIT, TRUE, (unsigned int)-1, 2.0f);
                                    break;
                                }
                                if (nPart != CDTREE_PART_HEAD && nPart != CDTREE_PART_FOOT_LEFT && nPart != CDTREE_PART_FOOT_RIGHT)
                                {
                                    nPart = j;
                                }
                            }
                        }
                        DoImpact(i, nPart, m_aPlayerElements);
                        m_aPlayerElements[i].m_bActive = FALSE;
                        m_aPlayerElements[i].m_bEnabled = FALSE;
                    }
                }
                else if (pTarget->AsCArtPlaceable())
                {
                    CCdTree* pTargetTree = pTarget->AsCArtPlaceable()->GetCdTree();
                    if (pTargetTree)
                    {
                        CCombat* pCombat = g_pAppBase->GetCombat();
                        CCdTree* pAttackerTree = pAttacker->AsCPlayerCreature()->GetCdFighter();
                        int nHit = pAttackerTree->Attack(*pTargetTree, pCombat->GetMoveActiveParts(m_aPlayerElements[i].m_nAnimation, m_aPlayerElements[i].m_nStyle), COLLISION_RANGE_PLAYER);
                        if (nHit)
                        {
                            for (int j = 0; j < pTarget->AsCArtPlaceable()->GetCdTree()->GetParts(); j++)
                            {
                                if ((1 << j) & nHit)
                                {
                                    if (CEffectLodManager::AllowDustpuffs())
                                    {
                                        vPosition = pTarget->AsCArtPlaceable()->GetCdTree()->GetPartList()[j]->m_vIntersectionPoint;
                                        vPosition = vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetOrientation().ydir() * DUST_PUFF_OFFSET;
                                        g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(VISUALEFFECT_DUST_PUFF, TRUE, (EffectLodability)1, vPosition, 0, 0);
                                        PlayPlaceableHitSound(pAttacker->AsCCreature(), pTarget->AsCArtPlaceable(), m_aPlayerElements[i].m_nAnimation, pAttacker->AsCCreature()->GetCurrentStyle());
                                    }
                                    if (pTarget->AsCArtPlaceable()->m_nHealth > 0)
                                    {
                                        CScriptEvent* pScriptEvent = new CScriptEvent();
                                        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ATTACKED;
                                        pScriptEvent->SetObjectID(0, pAttacker->GetId().GetId());
                                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pAttacker->GetId(), pTarget->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
                                    }
                                    break;
                                }
                            }
                            m_aPlayerElements[i].Init();
                        }
                    }
                }
            }
        }
    }
}

// PC 0x00445200
void CCombatCD::StopCollisionCheck(CObjectId oidAttacker)
{
    CGameObject* pAttacker = g_pAppBase->GetCampaign()->GetGameObject(oidAttacker);
    if (pAttacker && pAttacker->AsCPlayerCreature())
    {
        for (int i = 0; i < COMBATCD_PLAYER_ENTRIES; i++)
        {
            m_aPlayerElements[i].Init();
        }
        bEvadeDebug = FALSE;
    }
    else
    {
        for (int i = 0; i < COMBATCD_OTHER_ENTRIES; i++)
        {
            if (m_aOtherElements[i].m_oidAttacker == oidAttacker)
            {
                m_aOtherElements[i].Init();
            }
        }
        bEvadeDebug = FALSE;
    }
}

// PC 0x00447410
void CCombatCD::ResolvePendingCreatureCollisions()
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < COMBATCD_OTHER_ENTRIES; i++)
    {
        if (m_aOtherElements[i].m_oidAttacker != CObjectId::INVALID_ID && m_aOtherElements[i].m_oidTarget != CObjectId::INVALID_ID && m_aOtherElements[i].m_bActive == TRUE)
        {
            CGameObject* pAttacker = g_pAppBase->GetCampaign()->GetGameObject(m_aOtherElements[i].m_oidAttacker);
            CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(m_aOtherElements[i].m_oidTarget);
            if (pAttacker && pTarget && pAttacker->AsCCreature() && !pAttacker->AsCCreature()->GetStatus(STATUS_HELPLESS) && !pAttacker->AsCCreature()->GetStatus(STATUS_POISON_HELPLESS))
            {
                if (pTarget->AsCCreature() && pTarget->AsCCreature()->GetCdFighter() && pTarget->AsCCreature()->GetDead() != TRUE && !pTarget->AsCCreature()->GetStatus(STATUS_NO_COLLISION))
                {
                    float fRange = 0.0f;
                    if (pAttacker->AsCCreature()->m_nCutsceneMove != -1)
                    {
                        fRange = COLLISION_RANGE_CUTSCENE;
                    }
                    CCombat* pCombat = g_pAppBase->GetCombat();
                    CCdTree* pTargetTree = pTarget->AsCCreature()->GetCdFighter();
                    CCdTree* pAttackerTree = pAttacker->AsCCreature()->GetCdFighter();
                    int nHit = pAttackerTree->Attack(*pTargetTree, pCombat->GetMoveActiveParts(m_aOtherElements[i].m_nAnimation, m_aOtherElements[i].m_nStyle), fRange);
                    if (nHit)
                    {
                        int nPart = 0;
                        for (int j = 0; j < pTarget->AsCCreature()->GetCdFighter()->GetParts(); j++)
                        {
                            if ((1 << j) & nHit)
                            {
                                switch (j)
                                {
                                case CDTREE_PART_FOOT_LEFT:
                                case CDTREE_PART_FOOT_RIGHT:
                                    if (nPart != CDTREE_PART_HEAD)
                                    {
                                        nPart = j;
                                    }
                                    break;
                                case CDTREE_PART_HEAD:
                                    nPart = CDTREE_PART_HEAD;
                                    pTarget->AsCCreature()->SetStatus(STATUS_HEAD_HIT, TRUE, (unsigned int)-1, 2.0f);
                                    break;
                                }
                                if (nPart != CDTREE_PART_HEAD && nPart != CDTREE_PART_FOOT_LEFT && nPart != CDTREE_PART_FOOT_RIGHT)
                                {
                                    nPart = j;
                                }
                            }
                        }
                        DoImpact(i, nPart, m_aOtherElements);
                        m_aOtherElements[i].m_bActive = FALSE;
                        m_aOtherElements[i].m_bEnabled = FALSE;
                    }
                }
                else if (pTarget->AsCArtPlaceable())
                {
                    CCdTree* pTargetTree = pTarget->AsCArtPlaceable()->GetCdTree();
                    if (pTargetTree)
                    {
                        CCombat* pCombat = g_pAppBase->GetCombat();
                        CCdTree* pAttackerTree = pAttacker->AsCCreature()->GetCdFighter();
                        int nHit = pAttackerTree->Attack(*pTargetTree, pCombat->GetMoveActiveParts(m_aOtherElements[i].m_nAnimation, m_aOtherElements[i].m_nStyle), 0.0f);
                        if (nHit)
                        {
                            for (int j = 0; j < pTarget->AsCArtPlaceable()->GetCdTree()->GetParts(); j++)
                            {
                                if ((1 << j) & nHit)
                                {
                                    PartCollision** ppParts = pTarget->AsCArtPlaceable()->GetCdTree()->GetPartList();
                                    vPosition = ppParts[j]->m_vIntersectionPoint;
                                    vPosition = vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetOrientation().ydir() * DUST_PUFF_OFFSET;
                                    g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(VISUALEFFECT_DUST_PUFF, TRUE, (EffectLodability)1, vPosition, 0, 0);
                                    PlayPlaceableHitSound(pAttacker->AsCCreature(), pTarget->AsCArtPlaceable(), m_aOtherElements[i].m_nAnimation, pAttacker->AsCCreature()->GetCurrentStyle());

                                    CScriptEvent* pScriptEvent = new CScriptEvent();
                                    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ATTACKED;
                                    pScriptEvent->SetObjectID(0, pAttacker->GetId().GetId());
                                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pAttacker->GetId(), pTarget->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
                                    break;
                                }
                            }
                            m_aOtherElements[i].Init();
                        }
                    }
                }
            }
        }
    }
}

// PC 0x00446BD0
void CCombatCD::DoImpact(int nIndex, int nPart, CCombatCDElement* pElements)
{
    Vector vPosition;
    CCdParallelogram cParallelogram;
    BOOL bFacing = FALSE;

    CCreature* pAttacker = g_pAppBase->GetCampaign()->GetGameObject(pElements[nIndex].m_oidAttacker)->AsCCreature();
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetGameObject(pElements[nIndex].m_oidTarget)->AsCCreature();
    if (pAttacker && pTarget)
    {
        Vector vIntersection = pTarget->GetCdFighter()->m_ppParts[nPart]->m_vIntersectionPoint;
        vPosition = vIntersection - g_pAppBase->GetCampaign()->m_pCamera->GetOrientation().ydir() * DUST_PUFF_OFFSET;
        if (pAttacker->AsCPlayerCreature() || CEffectLodManager::AllowDustpuffs())
        {
            g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(VISUALEFFECT_DUST_PUFF, TRUE, (EffectLodability)1, vPosition, 0, 0);
        }

        PartCollisionLozenge* pLozenge = NULL;
        if (nPart == CDTREE_PART_TORSO_LOWER || nPart == CDTREE_PART_TORSO_UPPER)
        {
            PartCollision* pPart = NULL;
            switch (nPart)
            {
            case CDTREE_PART_TORSO_LOWER:
                pPart = pTarget->GetCdFighter()->m_ppParts[CDTREE_PART_TORSO_LOWER];
                break;
            case CDTREE_PART_TORSO_UPPER:
                pPart = pTarget->GetCdFighter()->m_ppParts[CDTREE_PART_TORSO_UPPER];
                break;
            }
            pLozenge = pPart->AsPartCollisionLozenge();
        }

        float fFacing;
        if (pLozenge)
        {
            const CCdParallelogram* pParallelogram = pLozenge->GetParallelogram();
            cParallelogram = *pParallelogram;
            AurDrawLine(vIntersection, cross(cParallelogram.GetVertex(1) - cParallelogram.GetVertex(2), cParallelogram.GetVertex(0) - cParallelogram.GetVertex(1)));
            fFacing = normalize(pAttacker->m_cPositional.GetPosition() - pTarget->m_cPositional.GetPosition()) * pTarget->m_cPositional.GetOrientation();
        }
        else
        {
            fFacing = normalize(pAttacker->m_cPositional.GetPosition() - pTarget->m_cPositional.GetPosition()) * pTarget->m_cPositional.GetOrientation();
        }
        if (fFacing > 0.0f && fFacing < 1.0f)
        {
            bFacing = TRUE;
        }
        if (pTarget->GetStatus(STATUS_HELD))
        {
            pTarget->ClearEffect(EFFECT_TYPE_HELD);
        }
        ApplyAllDamageEffects(nIndex, pElements, vPosition, bFacing, nPart);
        if (pAttacker->m_bTemporaryStyle == 1 && !pAttacker->GetStatus(STATUS_EVASION))
        {
            pAttacker->DecrementTemporaryStyleDuration();
        }
    }
}

// PC 0x00445F70
void CCombatCD::ApplyAllDamageEffectsWork(const CObjectId& oidAttacker, const CObjectId& oidTarget, int nAnimation, int nStyle, int nMove, BOOL bDamage, const Vector& vPosition, BOOL bFacing, int nPart, int nDamageReaction, int nChiMode, BOOL bNoArmor)
{
    BOOL bWasHelpless = FALSE;
//
    CCreature* pTarget = NULL;
    CCreature* pAttacker = NULL;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidAttacker);
    if (pObject)
    {
        pAttacker = pObject->AsCCreature();
    }
    pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject)
    {
        pTarget = pObject->AsCCreature();
    }
    if (pAttacker && pTarget && CheckFactionValidity(pAttacker, pTarget, nAnimation, nStyle, nMove))
    {
        if (pTarget->GetStatus(STATUS_POISON_HELPLESS))
        {
            bWasHelpless = TRUE;
        }
        pAttacker->AsCPlayerCreature();

        int nHealthDamage = g_pAppBase->GetCombat()->GetMoveHealthDamage(nAnimation, nStyle);
        int nChiDamage = g_pAppBase->GetCombat()->GetMoveChiDamage(nAnimation, nStyle);
        int nFocusDamage = g_pAppBase->GetCombat()->GetMoveFocusDamage(nAnimation, nStyle);
        int nDrunkDamage = g_pAppBase->GetCombat()->GetMoveDrunkDamage(nAnimation, nStyle);
        int nEnergyDamage = g_pAppBase->GetCombat()->GetMoveEnergyDamage(nAnimation, nStyle);
        BOOL bHealthDamage = nHealthDamage > 0;
        BOOL bChiDamage = nChiDamage > 0;
        BOOL bFocusDamage = nFocusDamage > 0;
        BOOL bDrunkDamage = nDrunkDamage > 0;
        if (!bDamage)
        {
            nHealthDamage = 0;
            nChiDamage = 0;
            nFocusDamage = 0;
            nDrunkDamage = 0;
            nEnergyDamage = 0;
        }
        else
        {
            pTarget->ResolveSound(SOUND_HIT);
        }

        BOOL bUnblockable = g_pAppBase->GetCombat()->GetMoveUnblockable(nAnimation, nStyle) || pAttacker->GetStatus(STATUS_UNBLOCKABLE);
        PlayBlockOrHitSound(pTarget, pAttacker, nAnimation, nStyle, bUnblockable);

        int nImpactEffect = g_pAppBase->GetCombat()->GetMoveImpactVisualVFXId(nAnimation, nStyle);
        if (nImpactEffect == -1)
        {
            nImpactEffect = pAttacker->GetCurrentStyleDescriptor()->m_nImpactEffect;
        }
        if (nImpactEffect != -1)
        {
            g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(nImpactEffect, TRUE, (EffectLodability)1, vPosition, 0, 0);
        }

        int nImpactCrust = g_pAppBase->GetCombat()->GetMoveImpactVisualEffectId(nAnimation, nStyle);
        if (nImpactCrust != -1)
        {
            CCrustEffect::Create(nImpactCrust, pTarget->GetId(), (EffectLodability)1, CRUST_DURATION_ANIMATION, TRUE, FALSE, FALSE);
        }

        const char* szScript = m_pCombatParent->GetMoveImpactScript(nAnimation, nStyle);
        if (szScript && stricmp(szScript, "") != 0)
        {
            pTarget->SetLastHitPosition(vPosition);
            CExoString sScript(szScript);
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, pTarget->GetId().GetId(), TRUE);
        }

        int nEffect = m_pCombatParent->GetMove2DAEffect(nAnimation, nStyle);
        int nEffectParam = 0;
        BOOL bCutscene = FALSE;
        if (pAttacker->m_nCutsceneMove != -1)
        {
            CCutsceneStyleMove* pCutsceneMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(pAttacker->m_nCutsceneMove);
            if (pCutsceneMove && pCutsceneMove->m_nEffect >= 0)
            {
                nEffect = pCutsceneMove->m_nEffect;
                nEffectParam = pCutsceneMove->m_nEffectParam;
                bCutscene = TRUE;
            }
        }
        if (nEffect > 0)
        {
            CGameEffect* pEffect;
            if (bCutscene)
            {
                pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nEffectParam);
                if (pEffect->m_nSubType & CGameEffect::DURATION_MASK)
                {
                    int nCutsceneMove = pAttacker->m_nCutsceneMove;
                    pEffect->SetDuration(g_pAppBase->GetCombat()->m_pCutsceneMoveSystem->GetCutsceneMove(nCutsceneMove)->m_fEffectDuration / (double)(g_pAppBase->m_fFrameTime * 1000.0f));
                }
                pEffect->m_bScripted = TRUE;
            }
            else
            {
                pEffect = g_pAppBase->GetCampaign()->Create2DAEffectByAnimation(nAnimation, nStyle);
                pEffect->SetDuration(pEffect->GetDuration() + pAttacker->GetCurrentStyleDescriptor()->m_fDurationMod);
            }
            pEffect->SetCreator(oidAttacker);
            pEffect->m_nEffectiveDamage = pAttacker->ModifyDamageEffectGiven(nEnergyDamage);
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_STYLE;
            if (bUnblockable)
            {
                pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
            }
            else
            {
                pEffect->m_nSubType &= ~EFFECT_SUBTYPE_UNBLOCKABLE;
            }
            pEffect->m_nSpellId = nStyle;
            if (pEffect->GetType() == EFFECT_TYPE_DAMAGEREACTION)
            {
                pEffect->SetInteger(1, nPart);
                pEffect->SetInteger(2, bFacing);
            }
            pEffect->SetObjectID(0, pTarget->GetId());
            pEffect->SetObjectID(1, pAttacker->GetId());
            pTarget->ApplyEffect(pEffect, FALSE, FALSE);
        }
        if (!pAttacker->ResolveHarmonicCombos(pTarget->GetId(), nAnimation, nStyle))
        {
            if (!bCutscene)
            {
                ResolveKnockbackEffect(pAttacker, pTarget, nAnimation, nStyle);
            }

            if (pTarget->GetStatus(STATUS_DAMAGE_ARMOR) && !pTarget->GetStatus(STATUS_BLOCKING) && !bNoArmor)
            {
                int nArmor = pTarget->GetStatusFlag(STATUS_DAMAGE_ARMOR);
                C2DA* pDamageArmor = g_pRules->Get2DArrays()->Get2DA(TWODA_DAMAGEARMOR);
                for (int i = 0; i < DAMAGEARMOR_NUM_TYPES; i++)
                {
                    int nDamage = 0;
                    pDamageArmor->GetINTEntry(nArmor, i + DAMAGEARMOR_COLUMN_HEALTH, &nDamage);
                    if (nDamage > 0)
                    {
                        int nDamageEffect = 0;
                        switch (i)
                        {
                        case STAT_HEALTH:
                            nDamageEffect = EFFECT_2DA_DAMAGEHEALTHNOANIM;
                            break;
                        case STAT_CHI:
                            nDamageEffect = EFFECT_2DA_DAMAGECHI;
                            break;
                        case STAT_FOCUS:
                            nDamageEffect = EFFECT_2DA_DAMAGEFOCUS;
                            break;
                        case STAT_DRUNK:
                            nDamageEffect = EFFECT_2DA_DAMAGEDRUNK;
                            break;
                        }

                        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nDamageEffect, 0);
                        pEffect->SetCreator(pTarget->GetId());
                        pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                        pEffect->SetInteger(0, nDamage);
                        pEffect->SetDuration(pEffect->GetDuration() + pTarget->GetCurrentStyleDescriptor()->m_fDurationMod);
                        pAttacker->ApplyEffect(pEffect, FALSE, FALSE);

                        int nVisualEffect = 0;
                        pDamageArmor->GetINTEntry(nArmor, "ImpactVisualEffect", &nVisualEffect);
                        if (nVisualEffect > 0)
                        {
                            g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(nVisualEffect, TRUE, (EffectLodability)1, vPosition, 0, 0);
                        }
                        int nCrustEffect = 0;
                        pDamageArmor->GetINTEntry(nArmor, "ImpactCrustEffect", &nCrustEffect);
                        if (nCrustEffect > 0)
                        {
                            CCrustEffect::Create(nCrustEffect, pAttacker->GetId(), (EffectLodability)1, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                        }
                    }
                }
            }

            if (pAttacker->GetStatus(STATUS_VIRAL))
            {
                int nVirus = pAttacker->GetStatusFlag(STATUS_VIRAL);
                if (nVirus > 0)
                {
                    C2DA* pViral = g_pRules->Get2DArrays()->Get2DA(TWODA_VIRAL);
                    int nContagiousEffect = 0;
                    pViral->GetINTEntry(nVirus, "ContagiousEffect", &nContagiousEffect);
                    if (nContagiousEffect > 0)
                    {
                        int nContagiousParameter = 0;
                        pViral->GetINTEntry(nVirus, "ContagiousParameter", &nContagiousParameter);
                        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nContagiousEffect, nContagiousParameter);
                        pEffect->SetCreator(pAttacker->GetId());
                        pEffect->SetDuration(pEffect->GetDuration() + pAttacker->GetCurrentStyleDescriptor()->m_fDurationMod);
                        pTarget->ApplyEffect(pEffect, FALSE, FALSE);
                    }
                }
            }

            if (!bWasHelpless && pTarget->GetStatus(STATUS_POISON_HELPLESS))
            {
                pTarget->SetStatus(STATUS_HELPLESS_HIT, TRUE, (unsigned int)-1, 2.0f);
            }

            if (bHealthDamage)
            {
                pTarget->m_oidLastTarget.m_nId = pAttacker->GetId().GetId();
                pTarget->m_nLastHitStyle = pAttacker->GetCurrentStyle();
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DAMAGEHEALTH, 0);
                pEffect->SetCreator(oidAttacker);
                pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_DAMAGE;
                pEffect->SetInteger(0, pAttacker->ModifyDamageHealthGiven(nHealthDamage));
                pEffect->SetInteger(1, nPart);
                pEffect->SetInteger(2, bFacing);
                pEffect->SetInteger(3, nDamageReaction);
                pEffect->SetInteger(4, pAttacker->GetCurrentStyle());
                if (bUnblockable)
                {
                    pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                else
                {
                    pEffect->m_nSubType &= ~EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                pEffect->m_nSpellId = nStyle;
                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }

            if (pAttacker->GetStatus(STATUS_CHI_MODE) && nAnimation >= g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetSharedAnimStorage()->GetNumMoves())
            {
                int nChiCost = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetStyleGroup(nStyle)->m_nChargeQuanta;
                if (nChiCost > 0 && pAttacker->GetChi() > 0)
                {
                    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYCHI, -nChiCost);
                    pEffect->SetCreator(pAttacker->GetId());
                    pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                    pEffect->SetFloat(0, pAttacker->GetCurrentStyleDescriptor()->m_fChiChargeMod);
                    pAttacker->ApplyEffect(pEffect, FALSE, FALSE);

                    pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DAMAGEHEALTH, nChiCost);
                    pEffect->SetCreator(pAttacker->GetId());
                    pEffect->m_nSpellId = pAttacker->GetCurrentStyle();
                    pEffect->SetFloat(0, pAttacker->GetCurrentStyleDescriptor()->m_fChiChargeMod);
                    pEffect->SetInteger(4, pAttacker->GetCurrentStyle());
                    pTarget->ApplyEffect(pEffect, FALSE, FALSE);
                }
            }

            if (bChiDamage)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DAMAGECHI, 0);
                pEffect->SetCreator(oidAttacker);
                pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_DAMAGE;
                pEffect->SetInteger(0, pAttacker->ModifyDamageChiGiven(nChiDamage));
                pEffect->SetInteger(3, nDamageReaction);
                if (bUnblockable)
                {
                    pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                else
                {
                    pEffect->m_nSubType &= ~EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                pEffect->m_nSpellId = nStyle;
                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }
            if (bFocusDamage)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DAMAGEFOCUS, 0);
                pEffect->SetCreator(oidAttacker);
                pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_DAMAGE;
                pEffect->SetInteger(0, pAttacker->ModifyDamageFocusGiven(nFocusDamage));
                pEffect->SetInteger(3, nDamageReaction);
                if (bUnblockable)
                {
                    pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                else
                {
                    pEffect->m_nSubType &= ~EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                pEffect->m_nSpellId = nStyle;
                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }
            if (bDrunkDamage)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DAMAGEDRUNK, 0);
                pEffect->SetCreator(oidAttacker);
                pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_DAMAGE;
                pEffect->SetInteger(0, pAttacker->ModifyDamageDrunkGiven(nDrunkDamage));
                pEffect->SetInteger(3, nDamageReaction);
                if (bUnblockable)
                {
                    pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                else
                {
                    pEffect->m_nSubType &= ~EFFECT_SUBTYPE_UNBLOCKABLE;
                }
                pEffect->m_nSpellId = nStyle;
                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }

            if (!bWasHelpless && pTarget->GetStatus(STATUS_POISON_HELPLESS))
            {
                pTarget->SetStatus(STATUS_HELPLESS_HIT, FALSE, (unsigned int)-1, 2.0f);
            }
        }
    }
}

// PC 0x00445DC0
BOOL CCombatCD::CheckFactionValidity(CCreature* pAttacker, CCreature* pTarget, int nAnimation, int nStyle, int nMove)
{
    BOOL bValid = TRUE;
    int nFaction = pAttacker->GetCGameObject_AI()->GetFaction();
    if (pAttacker != pTarget && (nFaction == FACTION_DEFAULT || nFaction == FACTION_HOSTILE || nFaction == FACTION_FRIENDLY || nFaction == FACTION_NEUTRAL || nFaction == FACTION_PASSIVE))
    {
        int nValidity = pTarget->m_cTargetingSystem.GetCombatTargetValidity(pAttacker, FALSE);
        if (pAttacker->AsCPlayerCreature() && nValidity == TARGET_VALIDITY_NEUTRAL && pTarget->GetIsSelectedHenchman())
        {
            bValid = FALSE;
        }
        else if (nValidity == TARGET_VALIDITY_FRIENDLY || (nValidity == TARGET_VALIDITY_NEUTRAL && pAttacker->AsCPlayerCreature()))
        {
            bValid = FALSE;
        }
    }
    else if (pTarget->m_cTargetingSystem.GetCombatTargetValidity(pAttacker, FALSE) == TARGET_VALIDITY_FRIENDLY)
    {
        ResolveKnockbackEffect(pAttacker, pTarget, nAnimation, nStyle);

        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_COMBAT;
        pScriptEvent->SetInteger(0, COMBAT_EVENT_FRIENDLY_HIT);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, pAttacker->GetId(), pTarget->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        pTarget->SetLastCombatTarget(pAttacker->GetId());
        bValid = FALSE;
    }
    return bValid;
}

// PC 0x00445390
void CCombatCD::ResolveKnockbackEffect(CCreature* pAttacker, CCreature* pTarget, int nAnimation, int nStyle)
{
    int nKnockback = m_pCombatParent->GetMoveKnockbackEffect(nAnimation, nStyle);
    if (nKnockback > 0)
    {
        BOOL bUnblockable = g_pAppBase->GetCombat()->GetMoveUnblockable(nAnimation, nStyle) || pAttacker->GetStatus(STATUS_UNBLOCKABLE);
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_KNOCKBACK, nKnockback);
        pEffect->SetCreator(pAttacker->GetId());
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | EFFECT_SUBTYPE_STYLE;
        pEffect->m_nSpellId = nStyle;
        pEffect->SetInteger(1, 0);
        pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
        pEffect->SetInteger(2, !bUnblockable);
        pTarget->ApplyEffect(pEffect, FALSE, FALSE);
    }
}

void CCombatCD::OutOfCombatCollisionCheck(CObjectId oidObject)
{
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(oidObject)->AsCCreature();
    if (pCreature)
    {
        CObjectId oidTarget = CObjectId::INVALID_ID;
        CObjectId* pTargets = NULL;
        int i;
        int nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInArc(pCreature->m_cPositional.m_vPosition, pCreature->m_cPositional.m_vOrientation, OBJECT_TYPE_CREATURE, OUT_OF_COMBAT_COLLISION_RANGE, OUT_OF_COMBAT_COLLISION_ANGLE, TRUE, &pTargets);
        for (i = 0; i < nTargets; i++)
        {
            oidTarget = pTargets[i];
            if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget)->HasCollisionVolume())
            {
                CCreature* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)->AsCCreature();
                g_pAppBase->GetCampaign()->GetActiveArea()->VisualEffect_CreateInArea(VISUAL_EFFECT_OUT_OF_COMBAT_COLLISION, TRUE, EFFECT_LOD_ALWAYS, pTarget->m_cPositional.m_vPosition, 0, 0);
            }
        }
        pTargets = NULL;
        nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInArc(pCreature->m_cPositional.m_vPosition, pCreature->m_cPositional.m_vOrientation, OBJECT_TYPE_PLACEABLE, OUT_OF_COMBAT_COLLISION_RANGE, OUT_OF_COMBAT_COLLISION_ANGLE, TRUE, &pTargets);
        for (i = 0; i < nTargets; i++)
        {
            oidTarget = pTargets[i];
            if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget)->HasCollisionVolume())
            {
                CScriptEvent* pEvent = new CScriptEvent();
                pEvent->m_nType = SCRIPTEVENT_TYPE_DAMAGED;
                pEvent->SetObjectID(0, oidObject.GetId());
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, oidObject, oidTarget, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
}

// PC 0x00445490
void CCombatCD::PlayBlockOrHitSound(CCreature* pTarget, CCreature* pAttacker, int nAnimation, unsigned long nStyle, BOOL bUnblockable)
{
    CExoString sSound;
    int nHitSoundType = 0;
    CExoString sWeaponSound;

    if (pTarget->AsCPlayerCreature() && pTarget->GetCurrentStyle() == STYLE_WEAPON_HAMMERS)
    {
        sWeaponSound = "hams";
    }
    else if (pTarget->AsCPlayerCreature() && pTarget->GetCurrentStyle() == STYLE_WEAPON_LARGE_METAL)
    {
        sWeaponSound = "cb_hit_lmetal_wood";
    }
    else if (pTarget->AsCPlayerCreature() && pTarget->GetCurrentStyle() == STYLE_WEAPON_SMALL_METAL)
    {
        sWeaponSound = "cb_hit_smetal_gen";
    }
    else if (pTarget->AsCPlayerCreature() && pTarget->GetCurrentStyle() == STYLE_WEAPON_WOOD)
    {
        sWeaponSound = "cb_hit_wood_wood";
    }

    if (!pTarget->GetStatus(STATUS_BLOCKING))
    {
        if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_HIT, pTarget))
        {
            int nHitSound = g_pAppBase->GetCombat()->GetMoveHitSound(nAnimation, nStyle);
            if (!g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(pTarget->GetAppearanceType(), "HitSoundType", &nHitSoundType))
            {
                nHitSoundType = 1;
            }
            if (sWeaponSound.GetLength() != 0)
            {
                pTarget->SoundSource_PlayOneShotCue(sWeaponSound, (unsigned long)-1);
            }
            else if (g_pRules->Get2DArrays()->Get2DA(TWODA_HITSOUNDS)->GetCExoStringEntry(nHitSound, nHitSoundType + 1, &sSound))
            {
                pTarget->SoundSource_PlayOneShotCue(sSound, (unsigned long)-1);
            }
            g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_HIT);
        }
    }
    else
    {
        if (bUnblockable && pAttacker->AsCPlayerCreature() && rand() * RAND_SCALE <= BLOCKED_SOUND_CHANCE)
        {
            pAttacker->AsCPlayerCreature()->PlaySoundSetOnHenchman(SOUNDSET_BLOCKED);
        }
        if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_HIT, pTarget))
        {
            CCombat* pCombat = g_pAppBase->GetCombat();
            CStyleTreeStorage* pStyleTree = &pCombat->m_pCombatStyles->m_cStyleTree;
            int nBlockSound = pStyleTree->GetSharedAnimStorage()->GetNumMoves();
            int nHitSound = pCombat->GetMoveHitSound(nBlockSound, pTarget->GetCurrentStyle());
            if (g_pRules->Get2DArrays()->Get2DA(TWODA_BLOCKSOUNDS)->GetCExoStringEntry(nHitSound, "sound", &sSound))
            {
                pTarget->SoundSource_PlayOneShotCue(sSound, (unsigned long)-1);
            }
            g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_HIT);
        }
    }
}

// PC 0x00445780
void CCombatCD::PlayPlaceableHitSound(CCreature* pAttacker, CArtPlaceable* pPlaceable, int nAnimation, unsigned long nStyle)
{
    CExoString sSound;
    CExoString sWeaponSound;

    if (pAttacker->AsCPlayerCreature() && pAttacker->GetCurrentStyle() == STYLE_WEAPON_HAMMERS)
    {
        sWeaponSound = "hams";
    }
    else if (pAttacker->AsCPlayerCreature() && pAttacker->GetCurrentStyle() == STYLE_WEAPON_LARGE_METAL)
    {
        sWeaponSound = "cb_hit_lmetal_wood";
    }
    else if (pAttacker->AsCPlayerCreature() && pAttacker->GetCurrentStyle() == STYLE_WEAPON_SMALL_METAL)
    {
        sWeaponSound = "cb_hit_smetal_gen";
    }
    else if (pAttacker->AsCPlayerCreature() && pAttacker->GetCurrentStyle() == STYLE_WEAPON_WOOD)
    {
        sWeaponSound = "cb_hit_wood_wood";
    }

    int nHitSound = g_pAppBase->GetCombat()->GetMoveHitSound(nAnimation, nStyle);
    if (sWeaponSound.GetLength() != 0)
    {
        pPlaceable->SoundSource_PlayOneShotCue(sWeaponSound, (unsigned long)-1);
    }
    else if (g_pRules->Get2DArrays()->Get2DA(TWODA_HITSOUNDS)->GetCExoStringEntry(nHitSound, HITSOUND_COLUMN_PLACEABLE, &sSound))
    {
        pPlaceable->SoundSource_PlayOneShotCue(sSound, (unsigned long)-1);
    }
}

// PC 0x00446B20
void CCombatCD::ApplyAllDamageEffects(int nIndex, CCombatCDElement* pElements, const Vector& vPosition, BOOL bFacing, int nPart)
{
    int nAnimation = pElements[nIndex].m_nAnimation;
    int nMove = pElements[nIndex].m_nMove;
    unsigned int nStyle = pElements[nIndex].m_nStyle;
    BOOL bDamage = pElements[nIndex].m_bEnabled;
    ApplyAllDamageEffectsWork(pElements[nIndex].m_oidAttacker, pElements[nIndex].m_oidTarget, nAnimation, nStyle, nMove, bDamage, vPosition, bFacing, nPart, g_pAppBase->GetCombat()->GetMoveKnockdownAvailable(nAnimation, nStyle), 0, FALSE);
}
