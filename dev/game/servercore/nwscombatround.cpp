#include "exobase.h"
#include "resgff.h"
#include <math.h>
#include "appmanager.h"
#include "serverexoapp.h"
#include "swguiabilitieschargen.h"
#include "nwclass.h"
#include "nwitem.h"
#include "nwsitem.h"
#include "nwsdoor.h"
#include "nwsplaceable.h"
#include "nwscript.h"
#include "clientexoapp.h"
#include "swparty.h"
#include "nwscombatround.h"
#include "nwseffect.h"
#include "gameobjectarray.h"
#include "nwrules.h"
#include "nwcanimbase.h"
#include "nwccreature.h"
#include "nwmessage.h"

#define NWSCOMBATROUND_DEBUG 0

BOOL g_bPauseCombatEndOfRound = FALSE;
int g_nCombatStretch = 0;
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CSWSCombatRoundAction::~CSWSCombatRoundAction()
{
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CSWSCombatSubAttack::~CSWSCombatSubAttack()
{
}

// Dead code: not in the PC executable
unsigned short CSWSCombatRound::GetNewAttackID()
{
    if (m_nAttackId == ATTACK_ID_WRAP)
        m_nAttackId = 0;
    return m_nAttackId++;
}

// Dead code: not in the PC executable
void CSWSCombatRound::InsertSpecialAttack(unsigned short nAttack, int nIndex)
{
    m_lstSpecialAttacks.Add(nAttack);
    m_lstSpecialAttackIds.Add(GetNewAttackID());
}

// PC 0x0052AD20 GOG 0x0052AE00 Xbox 0x0022DD70
CSWSCombatAttackData::CSWSCombatAttackData()
{
    ClearAttackData();
}
// PC 0x0052AF50 GOG 0x0052B030 Xbox 0x0022DFA0
void CSWSCombatAttackData::ResolveAttackToMeleeSubAttack(
    int nAttackNumber, unsigned long nAnimationTime)
{
    CSWSCombatSubAttack subAttack;

    subAttack.m_nAttackNumber = nAttackNumber;
    subAttack.m_nAnimationTime = nAnimationTime;
    subAttack.m_nAttackResult = m_nAttackResult;
    subAttack.m_nWeaponAttackType = m_nWeaponAttackType;
    subAttack.m_nAttackType = m_nAttackType;
    subAttack.m_bRangedAttack = FALSE;

    for (int i = 0; i < 15; i++)
    {
        subAttack.m_nDamage[i] = m_nDamage[i];
        m_nDamage[i] = -1;
    }

    subAttack.m_AttackBreakdown = m_AttackBreakdown;
    subAttack.m_ThreatBreakdown = m_ThreatBreakdown;
    subAttack.m_Flags = m_Flags;
    subAttack.m_DamageBreakdown = m_DamageBreakdown;
    subAttack.m_EffectBreakdown = m_EffectBreakdown;

    m_lstSubAttacks.Add(subAttack);
}

// Dead code: not in the PC executable
void CSWSCombatAttackData::AddMeleeSubAttack(unsigned long nAnimationTime)
{
    CSWSCombatSubAttack subAttack;

    subAttack.m_nAnimationTime = nAnimationTime;
    subAttack.m_bRangedAttack = FALSE;

    m_lstSubAttacks.Add(subAttack);
}
// PC 0x0052B060 GOG 0x0052B140 Xbox 0x0022E130
void CSWSCombatAttackData::ResolveAttackToRangedSubAttack(
    int nAttackNumber, unsigned long nAnimationTime, BOOL bAttack, BOOL bHit,
    int nDischargeHand)
{
    CSWSCombatSubAttack subAttack;

    subAttack.m_nAttackNumber = nAttackNumber;
    subAttack.m_nAnimationTime = nAnimationTime;
    subAttack.m_bAttacked = bAttack;
    subAttack.m_bHit = bHit;
    subAttack.m_nDischargeHand = nDischargeHand;
    subAttack.m_nAttackResult = m_nAttackResult;
    subAttack.m_nWeaponAttackType = m_nWeaponAttackType;
    subAttack.m_nAttackType = m_nAttackType;
    subAttack.m_vRangedTarget = m_vRangedTarget;
    subAttack.m_nReactionDelay = m_nReactionDelay;
    subAttack.m_bRangedAttack = TRUE;

    for (int i = 0; i < 15; i++)
    {
        subAttack.m_nDamage[i] = m_nDamage[i];
        m_nDamage[i] = -1;
    }

    subAttack.m_AttackBreakdown = m_AttackBreakdown;
    subAttack.m_ThreatBreakdown = m_ThreatBreakdown;
    subAttack.m_Flags = m_Flags;
    subAttack.m_DamageBreakdown = m_DamageBreakdown;
    subAttack.m_EffectBreakdown = m_EffectBreakdown;

    m_lstSubAttacks.Add(subAttack);
}

// Dead code: not in the PC executable
void CSWSCombatAttackData::AddRangedSubAttack(int nAttackNumber, unsigned char nAttackResult,
                                              unsigned long nAnimationTime, BOOL bHit,
                                              Vector vRangedTarget,
                                              unsigned long nReactionDelay,
                                              int nDischargeHand)
{
    CSWSCombatSubAttack subAttack;

    subAttack.m_nAttackNumber = nAttackNumber;
    subAttack.m_nAttackResult = nAttackResult;
    subAttack.m_nAnimationTime = nAnimationTime;
    subAttack.m_bHit = bHit;
    subAttack.m_vRangedTarget = vRangedTarget;
    subAttack.m_nReactionDelay = nReactionDelay;
    subAttack.m_nDischargeHand = nDischargeHand;
    subAttack.m_bRangedAttack = TRUE;

    m_lstSubAttacks.Add(subAttack);
}
// PC 0x0052B1B0 GOG 0x0052B290 Xbox 0x0022E2F0
CSWSCombatRound::CSWSCombatRound(CSWSCreature* pCreature)
{
    m_nRoundCount = 0;
    m_bRoundStarted = FALSE;
    m_bSpellCastRound = FALSE;
    m_bFakeSpell = FALSE;
    m_bRoundPaused = FALSE;
    m_bUseAttackResult = FALSE;
    m_oidRoundPausedBy = OBJECT_INVALID;
    m_nPauseTimer = 0;
    m_bInfinitePause = FALSE;
    m_pScheduledActions = new CExoLinkedList<CSWSCombatRoundAction>;
    m_nNumAOOs = 1;
    m_nNumCleaves = 1;
#ifdef _XBOX
    m_oidNewAttackTarget = OBJECT_INVALID;
#endif
    m_pBaseCreature = pCreature;
    m_nNumActionsTaken = 0;
    m_nCurrentAttack = 0;
    m_bOffHandAttack = FALSE;
    m_nOnHandAttacks = 0;
    m_nOffHandAttacks = 0;
    m_nOffHandTaken = 0;
    m_nExtraTaken = 0;
    m_nAdditAttacks = 0;
    m_nEffectAttacks = 0;
    m_nParryIndex = 0;
    m_bDeflectArrow = FALSE;
    m_bWeaponSucks = FALSE;
    m_nTimer = 0;
    m_bTargetDebilitated = FALSE;
    m_nRoundLength = 0;
    m_nBleedTimer = 0;
    m_nOverlapAmount = 0;
    m_nParryActions = 0;
#ifndef _XBOX
    m_oidNewAttackTarget = OBJECT_INVALID;
#endif
    m_nAttackId = 0;
    m_oidDodgeTarget = OBJECT_INVALID;
    m_bEngaged = FALSE;
    m_bMaster = FALSE;
    m_pCurrentAction = NULL;
    m_nCurrentRoundActionType = 0;
    m_oidRoundTarget = OBJECT_INVALID;
    m_nCurrentActionTimer = 0;
    m_nCurrentActionType = 0;
    m_nAttackGroup = 255;
    memset(m_Attacks, 0, sizeof(m_Attacks));
}
// PC 0x0052B370 GOG 0x0052B450 Xbox 0x0022E490
CSWSCombatRound::~CSWSCombatRound()
{
    if (m_pScheduledActions != NULL)
    {
        while (!m_pScheduledActions->IsEmpty())
        {
            CSWSCombatRoundAction* pAction = m_pScheduledActions->RemoveHead();
            if (pAction != NULL)
            {
                delete pAction;
            }
        }
        delete m_pScheduledActions;
        m_pScheduledActions = NULL;
    }

    if (m_pCurrentAction != NULL)
    {
        delete m_pCurrentAction;
        m_pCurrentAction = NULL;
    }
}
// PC 0x005299B0 GOG 0x00529A90 Xbox 0x0022CAF0
CSWSCombatAttackData::~CSWSCombatAttackData()
{
}
// PC 0x0052B480 GOG 0x0052B560 Xbox 0x0022E570
void CSWSCombatRound::StartCombatRound(OBJECT_ID oidTarget, BOOL bEngaged,
                                       BOOL bMaster, unsigned short nFeat,
                                       BOOL bUseAttackResult)
{
    m_bEngaged = bEngaged;
    m_bMaster = bMaster;

    if (bEngaged && !bMaster)
    {
        EndCombatRound(m_bRoundStarted);
    }

    if (m_bMaster)
    {
        m_oidMaster = m_pBaseCreature->GetId();
        if (m_bEngaged)
        {
            m_oidMasterTarget = oidTarget;
            CSWSCreature* pTarget =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                    oidTarget);
            if (pTarget != NULL)
            {
                pTarget->m_pcCombatRound->m_oidMaster = m_oidMaster;
                pTarget->m_pcCombatRound->m_oidMasterTarget = m_oidMasterTarget;
                pTarget->m_pcCombatRound->m_nTimer = 0;
            }
        }
    }
    else
    {
        m_oidMaster = oidTarget;
    }

    m_bRoundStarted = TRUE;
    m_nTimer = 0;
    m_bRoundPaused = FALSE;
    m_nPauseTimer = 0;
    m_oidRoundPausedBy = OBJECT_INVALID;
    m_bSpellCastRound = FALSE;
    m_bFakeSpell = FALSE;
    m_bUseAttackResult = bUseAttackResult;
    m_nRoundLength = 3000;

    ClearAllAttacks();

    InitializeNumberOfAttacks(nFeat);

    if (m_pBaseCreature->GetId() != oidTarget)
    {
        m_oidRoundTarget = oidTarget;
    }
    else
    {
        m_oidRoundTarget = OBJECT_INVALID;
    }
    m_oidDodgeTarget = oidTarget;
    m_bDeflectArrow = TRUE;
    m_bWeaponSucks = FALSE;
    m_pBaseCreature->SetLockOrientationToObject(oidTarget, FALSE);
    m_pBaseCreature->m_nAttackAction = 3;
}
// PC 0x00529A90 GOG 0x00529B70 Xbox 0x0022CB60
CSWSCombatSubAttack CSWSCombatAttackData::GetTopSubAttack()
{
    CSWSCombatSubAttack subAttack;

    if (m_lstSubAttacks.num > 0)
    {
        subAttack = m_lstSubAttacks[0];
    }

    return subAttack;
}
// PC 0x00529AE0 GOG 0x00529BC0 Xbox 0x0022CBB0
void CSWSCombatAttackData::ResolveTopSubAttackToAttack()
{
    ResolveSubAttackToAttack(GetTopSubAttack());
}
// PC 0x00529B10 GOG 0x00529BF0 Xbox 0x0022CC10
BOOL CSWSCombatAttackData::IsSubAttackReady(int nTime)
{
    BOOL bReady = FALSE;
    CSWSCombatSubAttack subAttack = GetTopSubAttack();

    if ((unsigned int)(m_nAnimationLength - nTime) > subAttack.m_nAnimationTime)
    {
        bReady = TRUE;
    }
    return bReady;
}
// PC 0x00529B50 GOG 0x00529C30 Xbox 0x0022CC90
void CSWSCombatRound::EndCombatRound(BOOL bNotify)
{
    CSWSCreature* pCreature = m_pBaseCreature;

    m_bRoundStarted = FALSE;
    m_nTimer = 0;
    m_nRoundLength = 0;
    m_bRoundPaused = FALSE;
    m_oidRoundPausedBy = OBJECT_INVALID;
    m_nPauseTimer = 0;
    m_oidDodgeTarget = OBJECT_INVALID;
    m_nAdditAttacks = 0;
    m_nNumActionsTaken = 0;

    if (pCreature != NULL && pCreature->m_bBodyFuel)
    {
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        int nForcePoints = pCreature->GetMaxForcePoints();
        pStats->m_nCurrentForcePoints = nForcePoints;
    }

    BOOL bRunEndRoundScript = TRUE;
    if (m_bMaster)
    {
        CSWSCreature* pSlave = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_oidMasterTarget);
        if (pSlave != NULL)
        {
            pSlave->m_pcCombatRound->SetRoundPaused(FALSE);
            pSlave->m_pcCombatRound->SetPauseTimer(0);
            pSlave->m_pcCombatRound->m_bEngaged = FALSE;
            pSlave->m_pcCombatRound->m_oidMaster = OBJECT_INVALID;
        }
        else
        {
            CExoString sError;
            sError.Format("CSWSCombatRound::EndCombatRound - %x Combat Slave (%x) not found!",
                          m_pBaseCreature->GetId(), m_oidMasterTarget);
        }
    }

    BOOL bTargetDead = FALSE;
    OBJECT_ID oidNextTarget = OBJECT_INVALID;
    if (m_oidRoundTarget != OBJECT_INVALID)
    {
        CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(m_oidRoundTarget);
        if (pTarget != NULL)
        {
            if (pTarget->AsSWSCreature() != NULL)
            {
                CSWSCreature* pTargetCreature = pTarget->AsSWSCreature();
                if (pTargetCreature->GetDead() || pTargetCreature->GetDeadTemp())
                {
                    m_oidRoundTarget = OBJECT_INVALID;
                    bTargetDead = TRUE;
                    if (m_bSpellCastRound)
                        oidNextTarget = m_pBaseCreature->m_oidAttemptedSpellTarget;
                    else
                        oidNextTarget = m_pBaseCreature->m_oidAttemptedAttackTarget;
                }
            }
            else if ((pTarget->AsSWSDoor() != NULL && pTarget->AsSWSDoor()->m_nOpenState != CSWSDoor::OPEN_STATE_CLOSED) ||
                     (pTarget->AsSWSPlaceable() != NULL && pTarget->AsSWSPlaceable()->m_bOpen))
            {
                m_oidRoundTarget = OBJECT_INVALID;
            }
        }
        else
        {
            m_oidRoundTarget = OBJECT_INVALID;
        }
    }

    m_pBaseCreature->SetAnimation(CSWSObject::ANIMATION_COMBAT_READY);
    ClearAllAttacks();

    OBJECT_ID oidTarget = m_pBaseCreature->m_oidAttemptedAttackTarget;
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        m_pBaseCreature->SetAttemptedAttackTarget(OBJECT_INVALID);
    else if (pTarget->AsSWSObject() != NULL && pTarget->AsSWSObject()->GetDead())
        m_pBaseCreature->SetAttemptedAttackTarget(OBJECT_INVALID);

    oidTarget = m_pBaseCreature->m_oidAttemptedSpellTarget;
    pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        m_pBaseCreature->m_oidAttemptedSpellTarget = OBJECT_INVALID;
    else if (pTarget->AsSWSObject() != NULL && pTarget->AsSWSObject()->GetDead())
        m_pBaseCreature->m_oidAttemptedSpellTarget = OBJECT_INVALID;

    oidTarget = m_pBaseCreature->m_oidAttackTarget;
    pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        m_pBaseCreature->m_oidAttackTarget = OBJECT_INVALID;
    else if (pTarget->AsSWSObject() != NULL && pTarget->AsSWSObject()->GetDead())
        m_pBaseCreature->m_oidAttackTarget = OBJECT_INVALID;

    oidTarget = m_pBaseCreature->m_oidSpellTarget;
    pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        m_pBaseCreature->m_oidSpellTarget = OBJECT_INVALID;
    else if (pTarget->AsSWSObject() != NULL && pTarget->AsSWSObject()->GetDead())
        m_pBaseCreature->m_oidSpellTarget = OBJECT_INVALID;

    oidTarget = m_pBaseCreature->m_oidGoingToBeAttackedBy;
    pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        m_pBaseCreature->m_oidGoingToBeAttackedBy = OBJECT_INVALID;
    else if (pTarget->AsSWSObject() != NULL && pTarget->AsSWSObject()->GetDead())
        m_pBaseCreature->m_oidGoingToBeAttackedBy = OBJECT_INVALID;

    m_pBaseCreature->ClearAttackerList();

    BOOL bPlayerCharacter = FALSE;
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    if (pPlayer != NULL)
    {
        OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pPlayer->GetId());
        if (m_pBaseCreature->GetId() == oidPlayer)
            bPlayerCharacter = TRUE;
    }
    if (!bPlayerCharacter)
    {
        m_pBaseCreature->SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
    }

    CExoLinkedListNode* pAction = m_pBaseCreature->m_lQueuedActions.GetHeadPos();
    if (pAction != NULL && bNotify &&
        m_pBaseCreature->m_lQueuedActions.GetAtPos(pAction)->m_nActionId == CSWSObject::ACTION_MOVE_TO_POINT)
    {
        bRunEndRoundScript = FALSE;
    }

    if (bNotify && bRunEndRoundScript && m_bFakeSpell == FALSE &&
        !m_bUseAttackResult && !bPlayerCharacter &&
        !m_pBaseCreature->GetDead() && !m_pBaseCreature->GetDeadTemp())
    {
        g_pVirtualMachine->RunScript(&m_pBaseCreature->m_sScripts[CSWSCreature::SCRIPT_END_ROUND],
                                     m_pBaseCreature->GetId(), TRUE);
    }

    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    if (pClient != NULL && !pClient->GetPausedByCombat() && bNotify && bPlayerCharacter &&
        pClient->GetClientOptions()->m_bAutopauseEndOfCombatRound && pPlayer->m_bCombatMode)
    {
        pClient->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_END_OF_COMBAT_ROUND);
    }

    if (!m_bUseAttackResult && bPlayerCharacter && bNotify)
    {
        m_pBaseCreature->CreateNewAttackActions(bTargetDead, m_bSpellCastRound, oidNextTarget);
    }

    m_pBaseCreature->m_oidLastHostileTarget = m_pBaseCreature->m_oidAttackTarget;
    m_pBaseCreature->m_nLastAttackAction = m_pBaseCreature->m_nAttackAction;
    if (m_bSpellCastRound)
    {
        m_pBaseCreature->m_nLastForcePowerUsed = m_pBaseCreature->m_nCombatSpellId;
        m_pBaseCreature->m_bLastSpellUnReadied = FALSE;
        m_bSpellCastRound = FALSE;
    }
    if (m_pBaseCreature->m_nLastSpecialAttack != 0)
    {
        m_pBaseCreature->m_nLastCombatFeatUsed = m_pBaseCreature->m_nLastSpecialAttack;
    }
    m_nNumAOOs = 1;
    m_nNumCleaves = 1;
}
// PC 0x0052A140 GOG 0x0052A220 Xbox 0x0022D240
void CSWSCombatRound::IncrementTimer(int nAmount)
{
    m_nTimer += nAmount;

    if (m_bRoundStarted && m_nTimer >= m_nRoundLength &&
        m_bSpellCastRound)
    {
        if (m_pBaseCreature->m_lQueuedActions.GetHead() == NULL ||
            m_pBaseCreature->m_lQueuedActions.GetHead()->m_nActionId != 15)
        {
            EndCombatRound(TRUE);
        }
    }
    else if (m_bRoundStarted && m_nTimer >= m_nRoundLength &&
        ((m_bEngaged && m_bMaster) || !m_bEngaged) && !m_bSpellCastRound)
    {
        EndCombatRound(TRUE);
    }
    else if (m_bRoundStarted && m_nTimer >= m_nRoundLength && m_bEngaged &&
        !m_bMaster)
    {
        CExoString sDebug;
        OBJECT_ID oidMaster = m_oidMaster;
        CGameObject* pGameObject =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidMaster);
        if (pGameObject == NULL)
        {
            CSWSCreature* pCreature = m_pBaseCreature;
            sDebug.Format("CSWSCombatRound::IncrementTimer - %s Master cannot "
                          "be found and round has expired; Resetting",
                          pCreature->m_sTag.CStr());
            m_oidMaster = OBJECT_INVALID;
            EndCombatRound(TRUE);
        }
        else
        {
            OBJECT_ID oidFoundMaster = pGameObject->GetId();
            CSWSCreature* pCreature = m_pBaseCreature;
            sDebug.Format("CSWSCombatRound::IncrementTimer - %s Master IS "
                          "found (%x) and round has expired (%d %d); Resetting",
                          pCreature->m_sTag.CStr(),
                          oidFoundMaster, m_nTimer, m_nRoundLength);
            m_oidMaster = OBJECT_INVALID;
            EndCombatRound(TRUE);
        }
    }
    else if (m_nTimer < 0)
    {
        CExoString sDebug;
        CSWSCreature* pCreature = m_pBaseCreature;
        sDebug.Format("CSWSCombatRound::IncrementTimer - %s Timer is negative "
                      "at %d; Ending combat round and resetting",
                      pCreature->m_sTag.CStr(), m_nTimer);
        EndCombatRound(TRUE);
    }
    else if (m_bEngaged && !m_bMaster &&
             m_oidMaster == m_pBaseCreature->GetId())
    {
        m_bEngaged = FALSE;
        m_oidMaster = OBJECT_INVALID;
    }
}
// PC 0x0052A3B0 GOG 0x0052A490 Xbox 0x0022D450
void CSWSCombatRound::DecrementPauseTimer(int nAmount)
{
    CExoString sDebug;

    if (g_pAppManager->m_pServerExoApp->GetGameObject(m_oidMaster) == NULL)
    {
        CSWSCreature* pCreature = m_pBaseCreature;
        sDebug.Format("CSWSCombatRound::DecrementPauseTimer - %s Master cannot "
                      "be found expire the round; Resetting",
                      pCreature->m_sTag.CStr());
        m_oidMaster = OBJECT_INVALID;
        EndCombatRound(TRUE);
    }
    else
    {
        m_nPauseTimer -= nAmount;
        if (m_nPauseTimer <= 0 && !m_bInfinitePause)
        {
            m_nPauseTimer = 0;
            m_bRoundPaused = FALSE;
            m_oidRoundPausedBy = OBJECT_INVALID;
        }
    }
}
// PC 0x0052A490 GOG 0x0052A570 Xbox 0x0022D510
void CSWSCombatRound::ClearAllSpecialAttacks()
{
    for (int i = m_nCurrentAttack;
         i < (unsigned char)(m_nOffHandAttacks + m_nOnHandAttacks); i++)
    {
        if (GetAttack(i)->m_nAttackType != 0)
        {
            GetAttack(i)->m_nAttackType = 0;
        }
    }

    m_lstSpecialAttacks.SetSize(0);
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddReaction(int nReactionDelay, int nAnimationTime, int nPosition)
{
    if (m_bRoundStarted)
    {
        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_PAUSE;
        pAction->m_nActionTimer = m_nTimer + nReactionDelay;
        pAction->m_nAnimationTime = nAnimationTime;
        AddAction(pAction, nPosition);
    }
}
// PC 0x0052A520 GOG 0x0052A600 Xbox 0x0022D5C0
CSWSItem* CSWSCombatRound::GetCurrentAttackWeapon(int nAttackType)
{
    int nType = nAttackType;
    if (nType == WEAPON_ATTACK_AUTOMATIC)
    {
        nType = GetWeaponAttackType();
    }

    if (nType == WEAPON_ATTACK_RIGHTHAND || nType == WEAPON_ATTACK_EXTRA_RIGHTHAND)
    {
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    }

    if (nType == WEAPON_ATTACK_LEFTHAND)
    {
        CSWItem* pItem =
            m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pItem != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())
                    ->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
        {
            return (CSWSItem*)pItem;
        }
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    }

    if (nType == WEAPON_ATTACK_CREATURE1)
    {
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON1);
    }

    if (nType == WEAPON_ATTACK_CREATURE2)
    {
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON2);
    }

    if (nType == WEAPON_ATTACK_CREATURE3)
    {
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON3);
    }

    if (nType == WEAPON_ATTACK_UNARMED || nType == WEAPON_ATTACK_EXTRA_UNARMED)
    {
        CSWInventory* pInventory = m_pBaseCreature->m_pInventory;
        return pInventory->GetItemInSlot(INVENTORY_SLOT_HANDS);
    }

    return NULL;
}
// PC 0x0052A650 GOG 0x0052A730 Xbox 0x0022D6E0
BOOL CSWSCombatRound::LoadCombatRound(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResList resList;
    CResStruct resStruct;
    int i;

    m_bRoundStarted =
        pRes->ReadFieldBYTE(pStruct, "RoundStarted", bSuccess, m_bRoundStarted);
    if (!m_bRoundStarted)
    {
        return FALSE;
    }

    m_bSpellCastRound = pRes->ReadFieldBYTE(pStruct, "SpellCastRound", bSuccess,
                                            m_bSpellCastRound);
    m_bDeflectArrow =
        pRes->ReadFieldBYTE(pStruct, "DeflectArrow", bSuccess, m_bDeflectArrow);
    m_bWeaponSucks =
        pRes->ReadFieldBYTE(pStruct, "WeaponSucks", bSuccess, m_bWeaponSucks);
    m_oidDodgeTarget = pRes->ReadFieldDWORD(pStruct, "DodgeTarget", bSuccess,
                                            m_oidDodgeTarget);
    m_oidNewAttackTarget = pRes->ReadFieldDWORD(pStruct, "NewAttackTarget",
                                                bSuccess, m_oidNewAttackTarget);
    m_bRoundPaused =
        pRes->ReadFieldBYTE(pStruct, "RoundPaused", bSuccess, m_bRoundPaused);
    m_oidRoundPausedBy = pRes->ReadFieldDWORD(pStruct, "RoundPausedBy",
                                              bSuccess, m_oidRoundPausedBy);
    m_bInfinitePause = pRes->ReadFieldBYTE(pStruct, "InfinitePause", bSuccess,
                                           m_bInfinitePause);
    m_nPauseTimer =
        pRes->ReadFieldINT(pStruct, "PauseTimer", bSuccess, m_nPauseTimer);
    m_bInfinitePause = FALSE;
    m_bEngaged = pRes->ReadFieldINT(pStruct, "Engaged", bSuccess);
    m_bMaster = pRes->ReadFieldINT(pStruct, "Master", bSuccess);
    m_oidMaster =
        pRes->ReadFieldDWORD(pStruct, "MasterID", bSuccess, OBJECT_INVALID);
    m_nTimer = pRes->ReadFieldINT(pStruct, "Timer", bSuccess, m_nTimer);
    m_nRoundLength =
        pRes->ReadFieldINT(pStruct, "RoundLength", bSuccess, m_nRoundLength);
    m_nOverlapAmount = pRes->ReadFieldINT(pStruct, "OverlapAmount", bSuccess,
                                          m_nOverlapAmount);
    m_nBleedTimer =
        pRes->ReadFieldINT(pStruct, "BleedTimer", bSuccess, m_nBleedTimer);
    m_nCurrentAttack = pRes->ReadFieldBYTE(pStruct, "CurrentAttack", bSuccess,
                                           m_nCurrentAttack);
    m_nAttackId =
        pRes->ReadFieldWORD(pStruct, "AttackID", bSuccess, m_nAttackId);
    m_nAttackGroup =
        pRes->ReadFieldBYTE(pStruct, "AttackGroup", bSuccess, m_nAttackGroup);
    m_nParryIndex =
        pRes->ReadFieldINT(pStruct, "ParryIndex", bSuccess, m_nParryIndex);
    m_nNumAOOs = pRes->ReadFieldINT(pStruct, "NumAOOs", bSuccess, m_nNumAOOs);
    m_nNumCleaves =
        pRes->ReadFieldINT(pStruct, "NumCleaves", bSuccess, m_nNumCleaves);
    m_nOnHandAttacks = pRes->ReadFieldINT(pStruct, "OnHandAttacks", bSuccess,
                                          m_nOnHandAttacks);
    m_nOffHandAttacks = pRes->ReadFieldINT(pStruct, "OffHandAttacks", bSuccess,
                                           m_nOffHandAttacks);
    m_nAdditAttacks =
        pRes->ReadFieldINT(pStruct, "AdditAttacks", bSuccess, m_nAdditAttacks);
    pRes->ReadFieldINT(pStruct, "EffectAttacks", bSuccess, m_nEffectAttacks);
    m_nEffectAttacks = 0;
    m_nParryActions =
        pRes->ReadFieldBYTE(pStruct, "ParryActions", bSuccess, m_nParryActions);
    m_nOffHandTaken =
        pRes->ReadFieldINT(pStruct, "OffHandTaken", bSuccess, m_nOffHandTaken);
    m_nExtraTaken =
        pRes->ReadFieldINT(pStruct, "ExtraTaken", bSuccess, m_nExtraTaken);

    if (pRes->GetList(&resList, pStruct, "AttackList") == TRUE &&
        (int)pRes->GetListCount(&resList) > 0)
    {
        CSWSCombatAttackData* pAttack = m_Attacks;
        i = 0;
        do
        {
            if (pRes->GetListElement(&resStruct, &resList, i) == TRUE)
            {
                pAttack->LoadData(pRes, &resStruct);
            }
            i++;
            pAttack++;
        } while (i < (int)pRes->GetListCount(&resList));
    }

    if (pRes->GetList(&resList, pStruct, "SpecAttackList") == TRUE)
    {
        m_lstSpecialAttacks.SetSize(pRes->GetListCount(&resList));
        for (i = 0; i < m_lstSpecialAttacks.num; i++)
        {
            if (pRes->GetListElement(&resStruct, &resList, i) == TRUE)
            {
                unsigned short* pnSpecialAttack =
                    &m_lstSpecialAttacks[i];
                *pnSpecialAttack = pRes->ReadFieldWORD(
                    &resStruct, "SpecialAttack", bSuccess);
            }
        }
    }

    if (pRes->GetList(&resList, pStruct, "SpecAttackIdList") == TRUE)
    {
        m_lstSpecialAttackIds.SetSize(pRes->GetListCount(&resList));
        for (i = 0; i < m_lstSpecialAttacks.num; i++)
        {
            if (pRes->GetListElement(&resStruct, &resList, i) == TRUE)
            {
                unsigned short* pnSpecialAttackId =
                    &m_lstSpecialAttackIds[i];
                *pnSpecialAttackId = pRes->ReadFieldWORD(
                    &resStruct, "SpecialAttackId", bSuccess);
            }
        }
    }

    if (pRes->GetList(&resList, pStruct, "SchedActionList") == TRUE)
    {
        for (i = 0; i < (int)pRes->GetListCount(&resList); i++)
        {
            if (pRes->GetListElement(&resStruct, &resList, i) == TRUE)
            {
                CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
                pAction->LoadData(pRes, &resStruct);
                m_pScheduledActions->AddTail(pAction);
            }
        }
    }

    return TRUE;
}
// PC 0x00528310 GOG 0x00528390
CSWSCombatRoundAction::CSWSCombatRoundAction()
{
    ClearData();
}
// PC 0x00527010 GOG 0x00527070 Xbox 0x0022A250
void CSWSCombatRoundAction::ClearData()
{
    m_nActionTimer = 0;
    m_nAnimationTime = 0;
    m_nAnimation = 0;
    m_nActionType = 0;
    m_nNumAttacks = 0;
    m_oidTarget = OBJECT_INVALID;
    m_bRetargettable = TRUE;
    m_nInventorySlot = 0;
    m_oidTargetRepository = OBJECT_INVALID;
    m_nSpellId = 0;
    m_aSpellParams[0] = 0;
    m_aSpellParams[1] = 0;
    m_aSpellParams[2] = 0;
    m_aSpellParams[3] = 0;
    m_oidSpellTarget = OBJECT_INVALID;
    m_bTargetLocation = FALSE;
    m_bFake = FALSE;
    m_nProjectilePath = 0;
    m_nEquipFlags = 0;
    m_nEquipSlot = 0;
    m_nSpecialAttack = 0;
    m_nSpellLikeClass = 0;
    m_oidSpellItem = OBJECT_INVALID;
    m_nItemProperty = 0;
    m_nItemOption = 0;
    m_nFeatId = 0;
    m_nFeatSubType = 0;
    m_bCutsceneAttack = FALSE;
    m_nCutsceneAnimation = 0;
    m_nCutsceneAttackResult = 4;
    m_nCutsceneDamage = 0;
    m_nAttackFlags = 0;
}
// PC 0x00527090 GOG 0x005270F0 Xbox 0x0022A2D0
BOOL CSWSCombatRoundAction::SaveData(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nActionTimer, "ActionTimer");
    pRes->WriteFieldWORD(pStruct, m_nAnimation, "Animation");
    pRes->WriteFieldINT(pStruct, m_nAnimationTime, "AnimationTime");
    pRes->WriteFieldINT(pStruct, m_nNumAttacks, "NumAttacks");
    pRes->WriteFieldBYTE(pStruct, m_nActionType, "ActionType");
    pRes->WriteFieldDWORD(pStruct, m_oidTarget, "Target");
    pRes->WriteFieldBYTE(pStruct, m_bRetargettable, "Retargettable");
    pRes->WriteFieldDWORD(pStruct, m_nInventorySlot, "InventorySlot");
    pRes->WriteFieldDWORD(pStruct, m_oidTargetRepository, "TargetRepository");
    return TRUE;
}
// PC 0x00527150 GOG 0x005271B0 Xbox 0x0022A390
BOOL CSWSCombatRoundAction::LoadData(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_nActionTimer = pRes->ReadFieldINT(pStruct, "ActionTimer", bSuccess);
    m_nAnimation = pRes->ReadFieldWORD(pStruct, "Animation", bSuccess);
    m_nAnimationTime =
        pRes->ReadFieldINT(pStruct, "AnimationTime", bSuccess);
    m_nNumAttacks = pRes->ReadFieldINT(pStruct, "NumAttacks", bSuccess);
    m_nActionType = pRes->ReadFieldBYTE(pStruct, "ActionType", bSuccess);
    m_oidTarget = pRes->ReadFieldDWORD(pStruct, "Target", bSuccess);
    m_bRetargettable =
        pRes->ReadFieldBYTE(pStruct, "Retargettable", bSuccess);
    m_nInventorySlot =
        pRes->ReadFieldDWORD(pStruct, "InventorySlot", bSuccess);
    m_oidTargetRepository =
        pRes->ReadFieldDWORD(pStruct, "TargetRepository", bSuccess);
    return TRUE;
}
// PC 0x00527240 GOG 0x005272A0 Xbox 0x0022A480
int CSWSCombatAttackData::GetDamage(unsigned short nDamageFlags)
{
    if (nDamageFlags & DAMAGE_TYPE_ACID)
    {
        return m_nDamage[4];
    }
    if (nDamageFlags & DAMAGE_TYPE_COLD)
    {
        return m_nDamage[5];
    }
    if (nDamageFlags & DAMAGE_TYPE_LIGHT_SIDE)
    {
        return m_nDamage[6];
    }
    if (nDamageFlags & DAMAGE_TYPE_ELECTRICAL)
    {
        return m_nDamage[7];
    }
    if (nDamageFlags & DAMAGE_TYPE_FIRE)
    {
        return m_nDamage[8];
    }
    if (nDamageFlags & DAMAGE_TYPE_UNIVERSAL)
    {
        return m_nDamage[3];
    }
    if (nDamageFlags & DAMAGE_TYPE_DARK_SIDE)
    {
        return m_nDamage[9];
    }
    if (nDamageFlags & DAMAGE_TYPE_SONIC)
    {
        return m_nDamage[10];
    }
    if (nDamageFlags & DAMAGE_TYPE_ION)
    {
        return m_nDamage[11];
    }
    if (nDamageFlags & DAMAGE_TYPE_BLASTER)
    {
        return m_nDamage[12];
    }
    if (nDamageFlags & DAMAGE_TYPE_BLUDGEONING)
    {
        return m_nDamage[0];
    }
    if (nDamageFlags & DAMAGE_TYPE_PIERCING)
    {
        return m_nDamage[1];
    }
    if (nDamageFlags & DAMAGE_TYPE_SLASHING)
    {
        return m_nDamage[2];
    }
    if (nDamageFlags & DAMAGE_TYPE_POISON)
    {
        return m_nDamage[13];
    }
    return 0;
}
// PC 0x005272F0 GOG 0x00527350 Xbox 0x0022A530
void CSWSCombatAttackData::SetBaseDamage(int nDamage)
{
    if (m_nDamage[BASE_DAMAGE_INDEX] > 0)
    {
        m_nDamage[BASE_DAMAGE_INDEX] += nDamage;
    }
    else
    {
        m_nDamage[BASE_DAMAGE_INDEX] = nDamage;
    }
}
// PC 0x00527320 GOG 0x00527380 Xbox 0x0022A560
int CSWSCombatAttackData::GetBaseDamage()
{
    return m_nDamage[BASE_DAMAGE_INDEX];
}
// PC 0x00527330 GOG 0x00527390 Xbox 0x0022A570
void CSWSCombatAttackData::SetDamage(unsigned short nDamageFlags, int nDamage)
{
    if (nDamage < 0)
    {
        nDamage = 0;
    }

    int nDamageIndex = Log_Base2(nDamageFlags);
    m_nDamage[nDamageIndex] = nDamage;
}
// PC 0x00527390 GOG 0x005273F0 Xbox 0x0022A5C0
void CSWSCombatAttackData::AddDamage(unsigned short nDamageFlags, int nDamage,
                                     BOOL bAddToBase)
{
    int nDamageIndex = Log_Base2(nDamageFlags);

    short nCurrent = m_nDamage[nDamageIndex];
    if (nCurrent > 0)
    {
        int nTotal = nDamage + nCurrent;
        if (nTotal < 1)
        {
            nTotal = 1;
        }
        m_nDamage[nDamageIndex] = nTotal;
    }
    else
    {
        SetDamage(nDamageFlags, nDamage);
    }

    if (bAddToBase)
    {
        SetBaseDamage(nDamage);
    }
}
// PC 0x00527440 GOG 0x005274A0 Xbox 0x0022A670
int CSWSCombatAttackData::GetTotalDamage(BOOL bIncludeBase)
{
    int nTotal = 0;

    for (int i = 0; i < 14; i++)
    {
        if (m_nDamage[i] > -1)
        {
            nTotal += m_nDamage[i];
        }
    }

    return nTotal;
}
// PC 0x00528330 GOG 0x005283B0 Xbox 0x0022B480
void CSWSCombatAttackData::ClearAttackData()
{
    m_nAttackGroup = ATTACK_GROUP_INVALID;
    m_bAttacked = FALSE;
    m_nAnimationLength = 0;
    m_nMissedBy = 0;
    for (int i = 0; i < DAMAGE_COUNT; i++)
    {
        m_nDamage[i] = -1;
    }
    m_nAttackResult = 0;
    m_nUnknown60 = 0;
    m_oidReactObject = OBJECT_INVALID;
    m_nReactionDelay = 0;
    m_nReactionAnimation = CREATURE_ANIMATION_COMBAT_READY;
    m_nReactionAnimationLength = 0;
    m_nConcealment = 0;
    m_nAttackType = 0;
    m_nAttackMode = 0;
    m_nSpecialAttackId = SPECIAL_ATTACK_ID_UNSET;
    m_vRangedTarget = Vector(0.0f, 0.0f, 0.0f);
    m_nWeaponAttackType = CSWSCombatRound::WEAPON_ATTACK_AUTOMATIC;
    m_bSneakAttack = FALSE;
    m_bRangedAttack = FALSE;
    m_bKillingBlow = FALSE;
    m_bCoupDeGrace = FALSE;
    m_bCriticalThreat = FALSE;
    m_nUnknown54 = 0;
    m_bAttackDeflected = FALSE;
    m_oidAmmoItem = OBJECT_INVALID;
    m_sAttackDebugText = "";
    m_sDamageDebugText = "";
    for (int nEffect = 0; nEffect < m_lstEffects.num; nEffect++)
    {
        delete m_lstEffects[nEffect];
    }
    m_lstEffects.num = 0;
    m_lstSpellImpacts.num = 0;
    m_alstPendingFeedback.num = 0;
    m_lstSubAttacks.num = 0;
    m_bUseAttackResult = FALSE;
    m_nForcedAttackResult = 0;
    m_AttackBreakdown.m_nAttackTotal = 0;
    m_AttackBreakdown.m_nAttackRoll = 0;
    m_AttackBreakdown.m_nAttackModifier = 0;
    m_AttackBreakdown.m_nStrengthModifier = 0;
    m_AttackBreakdown.m_nDexterityModifier = 0;
    m_AttackBreakdown.m_nWeaponEnhancementBonus = 0;
    m_AttackBreakdown.m_nSpecialAttackBonus = 0;
    m_AttackBreakdown.m_nBaseAttackBonus = 0;
    m_AttackBreakdown.m_nOffHand = 0;
    m_AttackBreakdown.m_nTwoWeaponPenalty = 0;
    m_AttackBreakdown.m_nWeaponSizeBonus = 0;
    m_AttackBreakdown.m_nTwoWeaponFeatBonus = 0;
    m_AttackBreakdown.m_nTwoWeaponFeat = 0;
    m_AttackBreakdown.m_nDuelingBonus = 0;
    m_AttackBreakdown.m_nDuelingFeat = 0;
    m_AttackBreakdown.m_nGoodAimBonus = 0;
    m_AttackBreakdown.m_nOffensiveTrainingBonus = 0;
    m_AttackBreakdown.m_nWeaponFocusBonus = 0;
    m_AttackBreakdown.m_nEffectAttackBonus = 0;
    m_AttackBreakdown.m_bAutomaticHit = FALSE;
    m_AttackBreakdown.m_bAutomaticMiss = FALSE;
    m_AttackBreakdown.m_nDualStrikeBonus = 0;
    m_AttackBreakdown.m_nTargetingFeat = 0;
    m_AttackBreakdown.m_nTargetingBonus = 0;
    m_AttackBreakdown.m_nCrushOppositionSpell = 0;
    m_AttackBreakdown.m_nCrushOppositionPenalty = 0;
    m_AttackBreakdown.m_nInspireFollowersSpell = 0;
    m_AttackBreakdown.m_nInspireFollowersBonus = 0;
    m_AttackBreakdown.m_nLeaderCharismaBonus = 0;
    m_AttackBreakdown.m_nForm = 0;
    m_AttackBreakdown.m_nFormBonus = 0;
    m_ThreatBreakdown.m_nThreatRange = 0;
    m_ThreatBreakdown.m_bThreat = FALSE;
    m_ThreatBreakdown.m_nCriticalRoll = 0;
    m_ThreatBreakdown.m_bCriticalConfirmed = FALSE;
    m_ThreatBreakdown.m_nCriticalThreatBonus = 0;
    m_ThreatBreakdown.m_nCriticalMultiplier = 0;
    m_Flags.m_nArmorClass = 0;
    m_Flags.m_nArmorModifier = 0;
    m_Flags.m_nDexterityModifier = 0;
    m_Flags.m_nBaseDexterityModifier = 0;
    m_Flags.m_nClassArmorModifier = 0;
    m_Flags.m_nNaturalArmorModifier = 0;
    m_Flags.m_nDodgeDeflectionModifier = 0;
    m_Flags.m_nFeatArmorModifier = 0;
    m_Flags.m_nDebilitatedModifier = 0;
    m_DamageBreakdown.m_nBaseDamage = 0;
    m_DamageBreakdown.m_nDamageBonus = 0;
    m_DamageBreakdown.m_nSpecialAttackDamage = 0;
    m_DamageBreakdown.m_nSneakAttackDamage = 0;
    m_DamageBreakdown.m_nStrengthDamage = 0;
    m_DamageBreakdown.m_nWeaponSpecializationDamage = 0;
    m_DamageBreakdown.m_nToughnessReduction = 0;
    m_DamageBreakdown.m_nEnduranceReduction = 0;
    m_DamageBreakdown.m_nResistedDamageType = 0;
    m_DamageBreakdown.m_nToughnessDamage = 0;
    m_DamageBreakdown.m_nEnduranceDamage = 0;
    m_DamageBreakdown.m_nEffectDamageBonus = 0;
    m_DamageBreakdown.m_nDamageTypeFlags = 0x102;
    m_DamageBreakdown.m_nEffectDamage = 0;
    for (int nDamage = 0; nDamage < 15; nDamage++)
    {
        m_DamageBreakdown.m_nResistedDamage[nDamage] = -1;
    }
    m_EffectBreakdown.m_oidEffectSource = OBJECT_INVALID;
    m_EffectBreakdown.m_nSavingThrowType = 0;
    m_EffectBreakdown.m_nState = 0;
    m_EffectBreakdown.m_nSaveVersusType = 0;
    m_EffectBreakdown.m_nSavingThrowRoll = 0;
    m_EffectBreakdown.m_nSavingThrowEffectBonus = 0;
    m_EffectBreakdown.m_nSavingThrowBonus = 0;
    m_EffectBreakdown.m_nSavingThrowTotal = 0;
    m_EffectBreakdown.m_nSavingThrowDC = 0;
#ifndef _XBOX
    m_EffectBreakdown.m_nSavingThrowResult = 0xFF;
#endif
    m_EffectBreakdown.m_bStateImmune = FALSE;
    m_EffectBreakdown.m_bEffectApplied = FALSE;
#ifdef _XBOX
    m_EffectBreakdown.m_nSavingThrowResult = 0xFF;
#endif
    m_DeflectBreakdown.Clear();
}
// PC 0x00528670 GOG 0x005286F0 Xbox 0x0022B800
void CSWSCombatAttackData::RemoveTopSubAttack()
{
    if (m_lstSubAttacks.num > 0)
    {
        m_lstSubAttacks.DelIndex(0);
    }
}

// Dead code: not in the PC executable
void CSWSCombatAttackData::ClearSubAttacks()
{
    while (m_lstSubAttacks.num > 0)
    {
        RemoveTopSubAttack();
    }
}
// PC 0x00528690 GOG 0x00528710 Xbox 0x0022B820
CSWSCombatSubAttack::CSWSCombatSubAttack()
{
}
// PC 0x005287C0 GOG 0x00528840 Xbox 0x0022B980
void CSWSCombatRound::DecrementRoundLength(int nAmount, BOOL bClamp)
{
    if (m_bRoundStarted)
    {
        if (m_nRoundLength - nAmount >= 0 ||
            1000 - m_nOverlapAmount < nAmount - m_nRoundLength)
        {
            if (m_nRoundLength - nAmount < 0 && bClamp)
            {
                m_nRoundLength = nAmount;
                m_nBleedTimer = m_nBleedTimer - m_nRoundLength + nAmount;
            }
        }
        else
        {
            m_nRoundLength = nAmount + 1;
            m_nOverlapAmount = m_nOverlapAmount - m_nRoundLength + nAmount + 1;
        }

        CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
        while (pPos != NULL)
        {
            CSWSCombatRoundAction* pAction =
                m_pScheduledActions->GetAtPos(pPos);
            if (m_nRoundLength > 0)
            {
                pAction->m_nActionTimer =
                    (int)((float)pAction->m_nActionTimer /
                          (float)m_nRoundLength *
                          (float)(m_nRoundLength - nAmount));
            }
            else
            {
                pAction->m_nActionTimer = 0;
            }
            m_pScheduledActions->GetNext(pPos);
        }

        int nLength = m_nRoundLength;
        float fRatio;
        if (nLength == 0)
        {
            fRatio = 1.0f;
        }
        else
        {
            fRatio = (float)m_nTimer / (float)m_nRoundLength;
        }
        m_nTimer = (int)((float)(nLength - nAmount) * fRatio);

        if (nLength - nAmount < 0)
        {
            m_nRoundLength = nAmount;
            m_nOverlapAmount = m_nOverlapAmount - m_nRoundLength + nAmount;
        }
        m_nRoundLength -= nAmount;
    }
}

// Dead code: not in the PC executable
BOOL CSWSCombatRound::CheckActionLength(OBJECT_ID oidAction, int nLength)
{
    if (m_bRoundPaused == TRUE && m_oidRoundPausedBy != oidAction)
    {
        return FALSE;
    }

    if (m_bRoundStarted != TRUE)
    {
        return TRUE;
    }

    return (m_nRoundLength - m_nTimer - m_nOverlapAmount + 1000) >= nLength;
}
// PC 0x00528900 GOG 0x00528980 Xbox 0x0022BAB0
BOOL CSWSCombatRound::GetActionPending()
{
    return m_pScheduledActions != NULL &&
           m_pScheduledActions->GetHeadPos() != NULL &&
           m_nTimer >=
               m_pScheduledActions->GetAtPos(m_pScheduledActions->GetHeadPos())
                   ->m_nActionTimer;
}

// Dead code: not in the PC executable
BOOL CSWSCombatRound::GetAttackActionPending()
{
    if (m_pScheduledActions != NULL)
    {
        CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
        if (pPos != NULL)
        {
            CSWSCombatRoundAction* pAction = m_pScheduledActions->GetAtPos(pPos);
            if (m_nTimer >= pAction->m_nActionTimer &&
                pAction->m_nActionType == CSWSCombatRoundAction::ACTION_ATTACK)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x00528940 GOG 0x005289C0 Xbox 0x0022BAF0
BOOL CSWSCombatRound::GetSpellActionPending()
{
    if (m_pScheduledActions == NULL)
    {
        return FALSE;
    }

    CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
    if (pPos != NULL)
    {
        CSWSCombatRoundAction* pAction = m_pScheduledActions->GetAtPos(pPos);
        while (pPos != NULL)
        {
            if (pAction != NULL && m_nTimer >= pAction->m_nActionTimer &&
                pAction->m_nActionType == CSWSCombatRoundAction::ACTION_SPELL)
            {
                return TRUE;
            }
            pAction = m_pScheduledActions->GetNext(pPos);
        }
    }
    return FALSE;
}
// PC 0x005289B0 GOG 0x00528A30 Xbox 0x0022BB60
CSWSCombatRoundAction* CSWSCombatRound::GetAction()
{
    if (m_pScheduledActions == NULL)
    {
        return NULL;
    }

    CSWSCombatRoundAction* pAction = m_pScheduledActions->RemoveHead();
    if (pAction == NULL || m_nTimer < pAction->m_nActionTimer)
    {
        return NULL;
    }
    return pAction;
}
// PC 0x005289E0 GOG 0x00528A60 Xbox 0x0022BB90
void CSWSCombatRound::AddAction(CSWSCombatRoundAction* pAction, int nPosition)
{
    CExoLinkedListNode* pPos;

    if (m_pScheduledActions != NULL &&
        m_pScheduledActions->Count() < 4)
    {
        if (nPosition == ACTION_POSITION_BY_TIME)
        {
            pPos = m_pScheduledActions->GetHeadPos();
            while (pPos != NULL)
            {
                if (pAction->m_nActionTimer <
                    m_pScheduledActions->GetAtPos(pPos)->m_nActionTimer)
                {
                    m_pScheduledActions->AddBefore(pAction, pPos);
                    return;
                }
                m_pScheduledActions->GetNext(pPos);
            }
            m_pScheduledActions->AddTail(pAction);
            return;
        }

        pPos = m_pScheduledActions->GetHeadPos();
        int i = 0;
        while (pPos != NULL && i < nPosition)
        {
            m_pScheduledActions->GetNext(pPos);
            i++;
        }

        if (pPos != NULL)
        {
            m_pScheduledActions->AddBefore(pAction, pPos);
        }
        else
        {
            m_pScheduledActions->AddTail(pAction);
        }
    }
    else if (pAction != NULL)
    {
        delete pAction;
    }
}
// PC 0x00528AF0 GOG 0x00528B70 Xbox 0x0022BC90
void CSWSCombatRound::RemoveAllActions()
{
    if (m_pScheduledActions != NULL &&
        !m_pScheduledActions->IsEmpty())
    {
        do
        {
            CSWSCombatRoundAction* pAction = m_pScheduledActions->RemoveHead();
            if (pAction != NULL)
            {
                delete pAction;
            }
        } while (!m_pScheduledActions->IsEmpty());
    }
}
// PC 0x00528B30 GOG 0x00528BB0 Xbox 0x0022BCD0
BOOL CSWSCombatRound::RemoveLastAction()
{
    BOOL bRemoved = FALSE;

    if (m_pScheduledActions != NULL &&
        m_pScheduledActions->GetHeadPos() != NULL)
    {
        CSWSCombatRoundAction* pAction = m_pScheduledActions->RemoveTail();
        if (pAction != NULL)
        {
            delete pAction;
        }
        bRemoved = TRUE;
    }

    return bRemoved;
}
// PC 0x00528B60 GOG 0x00528BE0 Xbox 0x0022BD00
int CSWSCombatRound::CalculateOnHandAttacks(unsigned short nFeat)
{
    if (NWSCOMBATROUND_DEBUG)
    {
        EXOLOG("CSWSCombatRound::CalculateOnHandAttacks() pending %d\n", GetActionPending());
    }
    m_nOnHandAttacks = m_pBaseCreature->m_pStats->GetAttacksPerRound();
    m_nOnHandAttacks += GetFunctionalBonusEffectAttacks();

    if (nFeat == CSWFeat::FEAT_FLURRY)
    {
        m_nOnHandAttacks++;
    }
    else if (nFeat == CSWFeat::FEAT_IMPROVED_FLURRY)
    {
        m_nOnHandAttacks++;
    }
    else if (nFeat == CSWFeat::FEAT_WHIRLWIND_ATTACK)
    {
        m_nOnHandAttacks++;
    }
    else if (nFeat == CSWFeat::FEAT_RAPID_SHOT)
    {
        m_nOnHandAttacks++;
    }
    else if (nFeat == CSWFeat::FEAT_IMPROVED_RAPID_SHOT)
    {
        m_nOnHandAttacks++;
    }
    else if (nFeat == CSWFeat::FEAT_MULTI_SHOT)
    {
        m_nOnHandAttacks++;
    }

    if (m_pBaseCreature->IsWieldingLightsaber() &&
        m_pBaseCreature->m_nCurrentForm == CSWSpell::FORM_SABER_VII_JUYO)
    {
        m_nOnHandAttacks++;
    }

    return m_nOnHandAttacks;
}
// PC 0x00528C00 GOG 0x00528C80 Xbox 0x0022BDA0
void CSWSCombatRound::ClearAllAttacks()
{
    for (int i = 0; i < 5; i++)
    {
        GetAttack(i)->ClearAttackData();
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::SetDeflectArrow(BOOL bDeflectArrow)
{
    m_bDeflectArrow = bDeflectArrow;
}

// Dead code: not in the PC executable
void CSWSCombatRound::SignalCombatRoundStarted()
{
    CSWSPlayer* pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_pBaseCreature->m_nId);
    if (pPlayer != NULL)
    {
        g_pAppManager->m_pServerExoApp->GetSWSMessage()->SendServerToPlayerCombatRoundStarted(pPlayer);
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::StartCombatRoundCast(int nSpellId, BOOL bFake, OBJECT_ID oidTarget,
                                           BOOL bEngaged, BOOL bMaster)
{
    if (!m_bRoundStarted)
    {
        m_bRoundStarted = TRUE;
        m_bSpellCastRound = TRUE;
        m_bFakeSpell = bFake;
        m_nTimer = 0;
        m_nRoundLength = 3000;
        m_bEngaged = bEngaged;
        m_bMaster = bMaster;

        if (m_bMaster)
        {
            m_oidMaster = m_pBaseCreature->GetId();
            if (oidTarget != OBJECT_INVALID && m_bEngaged)
            {
                m_oidMasterTarget = oidTarget;
                CSWSCreature* pTarget =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                        oidTarget);
                pTarget->m_pcCombatRound->m_oidMaster = m_oidMaster;
                pTarget->m_pcCombatRound->m_oidMasterTarget = m_oidMasterTarget;
                pTarget->m_pcCombatRound->m_nTimer = 0;
            }
        }
        else
        {
            m_oidMaster = oidTarget;
        }

        m_bRoundPaused = FALSE;
        m_oidRoundPausedBy = OBJECT_INVALID;
        m_nPauseTimer = 0;
        m_pBaseCreature->m_nAttackAction = 4;
        m_pBaseCreature->m_nCombatSpellId = nSpellId;
        AddSpellAction();
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddSpellAction()
{
    if (m_bRoundStarted)
    {
        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_SPELL;
        AddAction(pAction, ACTION_POSITION_BY_TIME);
    }
}
// PC 0x00528C30 GOG 0x00528CB0 Xbox 0x0022BDE0
void CSWSCombatRound::AddCutsceneAttackAction(OBJECT_ID oidTarget,
                                              int nAnimation, int nAttackResult, int nDamage)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ATTACK;
    pAction->m_oidTarget = oidTarget;
    pAction->m_nAnimation = ATTACK_ANIMATION_DEFAULT;
    pAction->m_nAnimationTime = (g_nCombatStretch + 3000) / 2;
    pAction->m_nCutsceneAnimation = nAnimation;
    pAction->m_bCutsceneAttack = TRUE;
    pAction->m_nCutsceneAttackResult = nAttackResult;
    pAction->m_nCutsceneDamage = nDamage;
    AddAction(pAction, ACTION_POSITION_BY_TIME);

    if (m_pBaseCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
    {
        m_pBaseCreature->SetAttemptedAttackTarget(oidTarget);
    }
}
// PC 0x00528CD0 GOG 0x00528D50 Xbox 0x0022BE80
void CSWSCombatRound::AddAttackAction(OBJECT_ID oidTarget,
                                      unsigned short nSpecialAttack,
                                      int nAttackFlags, int nActionTime,
                                      int nNumAttacks)
{
    CGameObject* pGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        if (pGameObject->AsSWSObject()->GetDead())
            return;

        BOOL bValidTarget = TRUE;
        if (pGameObject->AsSWSDoor() != NULL &&
            (pGameObject->AsSWSDoor()->m_nOpenState != CSWSDoor::OPEN_STATE_CLOSED ||
             pGameObject->AsSWSDoor()->GetCurrentHitPoints() < 1))
        {
            bValidTarget = FALSE;
        }
        if (pGameObject->AsSWSPlaceable() != NULL &&
            pGameObject->AsSWSPlaceable()->GetCurrentHitPoints() < 1)
        {
            bValidTarget = FALSE;
        }
        if (bValidTarget)
        {
            CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

            if (nSpecialAttack != 0)
            {
                pAction->m_nActionType = CSWSCombatRoundAction::ACTION_SPECIAL_ATTACK;
                pAction->m_nSpecialAttack = nSpecialAttack;
            }
            else
            {
                pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ATTACK;
            }

            pAction->m_nAttackFlags = nAttackFlags;
            pAction->m_nAnimation = ATTACK_ANIMATION_DEFAULT;
            pAction->m_nAnimationTime = (g_nCombatStretch + 3000) / 2;
            pAction->m_nNumAttacks = nNumAttacks;
            pAction->m_oidTarget = oidTarget;
            AddAction(pAction, ACTION_POSITION_BY_TIME);

            if (m_pBaseCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
            {
                m_pBaseCreature->SetAttemptedAttackTarget(oidTarget);
            }
        }
    }
}
// PC 0x00528E20 GOG 0x00528EA0 Xbox 0x0022BFE0
void CSWSCombatRound::AddStanceAction(int nNumAttacks, OBJECT_ID oidTarget,
                                      int nAttackFlags)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nAttackFlags = nAttackFlags;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_STANCE;
    pAction->m_nAnimation = 10001;
    pAction->m_nAnimationTime = g_nCombatStretch + 3000;
    pAction->m_nNumAttacks = nNumAttacks;
    pAction->m_oidTarget = oidTarget;
    AddAction(pAction, ACTION_POSITION_BY_TIME);
}
// PC 0x00528E90 GOG 0x00528F10 Xbox 0x0022C060
void CSWSCombatRound::AddSWSpellAction(unsigned long nSpellId, int nMultiClass,
                                       int nSpellLevel, int nMetamagic, BOOL bOverride,
                                       Vector vTarget, OBJECT_ID oidItem,
                                       BOOL bTargetLocation, BOOL bFake,
                                       unsigned char nProjectilePath, BOOL bInstant,
                                       int nFeat, unsigned char nSpellLikeClass,
                                       int nAttackFlags)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_CAST_SPELL;
    pAction->m_nAnimation = 10017;
    pAction->m_nAnimationTime = 500;
    pAction->m_nAttackFlags = nAttackFlags;
    pAction->m_nSpellId = nSpellId;
    pAction->m_aSpellParams[0] = nMultiClass;
    pAction->m_aSpellParams[1] = nSpellLevel;
    pAction->m_aSpellParams[2] = nMetamagic;
    pAction->m_aSpellParams[3] = bOverride;
    pAction->m_vTarget = vTarget;
    pAction->m_oidSpellTarget = oidItem;
    pAction->m_bTargetLocation = bTargetLocation;
    pAction->m_bFake = bFake;
    pAction->m_nProjectilePath = nProjectilePath;
    pAction->m_nEquipFlags = bInstant;
    pAction->m_nSpecialAttack = nFeat;
    pAction->m_nSpellLikeClass = nSpellLikeClass;

    if (m_pBaseCreature->m_oidAttemptedSpellTarget == OBJECT_INVALID)
    {
        m_pBaseCreature->m_oidAttemptedSpellTarget = oidItem;
    }

    AddAction(pAction, ACTION_POSITION_BY_TIME);
}
// PC 0x00528F70 GOG 0x00528FF0 Xbox 0x0022C140
void CSWSCombatRound::AddSwitchWeaponsAction()
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_SWITCH_WEAPONS;
    pAction->m_nAnimationTime = 1000;
    pAction->m_nEquipFlags = 0;
    AddAction(pAction, ACTION_POSITION_BY_TIME);
}
// PC 0x00528FC0 GOG 0x00529040 Xbox 0x0022C1A0
void CSWSCombatRound::AddSWItemSpellAction(OBJECT_ID oidCreator, int nItemProperty,
                                           int nItemOption, Vector vTarget,
                                           OBJECT_ID oidItem, BOOL bTargetLocation,
                                           int nAttackFlags)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nAttackFlags = nAttackFlags;
    pAction->m_oidSpellItem = oidCreator;
    pAction->m_nItemProperty = nItemProperty;
    pAction->m_nItemOption = nItemOption;
    pAction->m_vTarget = vTarget;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ITEM_CAST_SPELL;
    pAction->m_oidSpellTarget = oidItem;
    pAction->m_bTargetLocation = bTargetLocation;

    if (m_pBaseCreature->m_oidAttemptedSpellTarget == OBJECT_INVALID)
    {
        m_pBaseCreature->m_oidAttemptedSpellTarget = oidItem;
    }

    AddAction(pAction, ACTION_POSITION_BY_TIME);
}
// PC 0x00529060 GOG 0x005290E0 Xbox 0x0022C250
void CSWSCombatRound::AddCutsceneMoveActions(OBJECT_ID oidTarget,
                                             Vector vTarget, BOOL bRun)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;

    pAction->m_nEquipFlags = bRun;
    pAction->m_oidTarget = oidTarget;
    pAction->m_vTarget = vTarget;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_CUTSCENE_MOVE;

    AddAction(pAction, ACTION_POSITION_BY_TIME);
}
// PC 0x005290D0 GOG 0x00529150 Xbox 0x0022C2C0
void CSWSCombatRound::RemoveSpellAction()
{
    if (m_pScheduledActions != NULL)
    {
        CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
        while (pPos != NULL)
        {
            CSWSCombatRoundAction* pAction =
                m_pScheduledActions->GetAtPos(pPos);
            if (pAction != NULL && pAction->m_nActionType == CSWSCombatRoundAction::ACTION_SPELL)
            {
                CExoLinkedListNode* pRemove = pPos;
                m_pScheduledActions->GetNext(pPos);
                m_pScheduledActions->Remove(pRemove);
                delete pAction;
            }
            else
            {
                m_pScheduledActions->GetNext(pPos);
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddParryAttack(OBJECT_ID oidTarget)
{
    CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
    int nActionTimer;
    if (m_pScheduledActions != NULL)
    {
        if (!m_pScheduledActions->IsEmpty())
        {
            nActionTimer = m_pScheduledActions->GetHead()->m_nActionTimer - 1;
        }
        else
        {
            nActionTimer = 0;
        }
    }

    int nAnimationTime = 750 * (unsigned char)GetTotalAttacks() + 500;
    if (nAnimationTime > 3000)
    {
        nAnimationTime = 3000;
    }
    nAnimationTime = (int)(nAnimationTime / (((unsigned char)GetTotalAttacks() - 3) * 0.5f + 3.0f));
    DecrementRoundLength(nAnimationTime, TRUE);

    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
    pAction->m_nActionTimer = nActionTimer;
    pAction->m_nAnimation = ATTACK_ANIMATION_DEFAULT;
    pAction->m_nAnimationTime = nAnimationTime;
    pAction->m_nNumAttacks = 1;
    pAction->m_oidTarget = oidTarget;
    pAction->m_bRetargettable = FALSE;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ATTACK;

    if (pPos != NULL)
    {
        m_pScheduledActions->AddBefore(pAction, pPos);
    }
    else
    {
        m_pScheduledActions->AddTail(pAction);
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddParryIndex()
{
    if (m_bRoundStarted)
    {
        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_PARRY;
        AddAction(pAction, ACTION_POSITION_BY_TIME);
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddCleaveAttack(OBJECT_ID oidTarget)
{
    CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
    int nActionTimer;
    if (m_pScheduledActions != NULL)
    {
        nActionTimer = 0;
    }

    int nAnimationTime = 750 * (unsigned char)GetTotalAttacks() + 500;
    if (nAnimationTime > 3000)
    {
        nAnimationTime = 3000;
    }
    nAnimationTime = (int)(nAnimationTime / (((unsigned char)GetTotalAttacks() - 3) * 0.5f + 3.0f));
    DecrementRoundLength(nAnimationTime, TRUE);

    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
    pAction->m_nActionTimer = nActionTimer;
    pAction->m_nAnimation = ATTACK_ANIMATION_DEFAULT;
    pAction->m_nAnimationTime = nAnimationTime;
    pAction->m_nNumAttacks = 1;
    pAction->m_oidTarget = oidTarget;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ATTACK;

    if (pPos != NULL)
    {
        m_pScheduledActions->AddBefore(pAction, pPos);
    }
    else
    {
        m_pScheduledActions->AddTail(pAction);
    }
    m_nAdditAttacks++;
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddAttackOfOpportunity(OBJECT_ID oidTarget)
{
    if (m_bRoundStarted)
    {
        CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
        int nActionTimer;
        if (m_pScheduledActions != NULL)
        {
            nActionTimer = 0;
        }

        int nAnimationTime = 750 * (unsigned char)GetTotalAttacks() + 500;
        if (nAnimationTime > 3000)
        {
            nAnimationTime = 3000;
        }
        nAnimationTime = (int)(nAnimationTime / (((unsigned char)GetTotalAttacks() - 3) * 0.5f + 3.0f));
        DecrementRoundLength(nAnimationTime, TRUE);

        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nActionTimer = nActionTimer;
        pAction->m_nAnimation = ATTACK_ANIMATION_DEFAULT;
        pAction->m_nAnimationTime = nAnimationTime;
        pAction->m_nNumAttacks = 1;
        pAction->m_oidTarget = oidTarget;
        pAction->m_bRetargettable = FALSE;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_ATTACK;

        if (pPos != NULL)
        {
            m_pScheduledActions->AddBefore(pAction, pPos);
        }
        else
        {
            m_pScheduledActions->AddTail(pAction);
        }
    }
    m_nAdditAttacks++;
}
// PC 0x00529160 GOG 0x005291E0 Xbox 0x0022C350
void CSWSCombatRound::AddEquipAction(OBJECT_ID oidItem, unsigned long nSlot,
                                     int nEquipFlags, int nAttackFlags)
{
    if (g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem) != NULL)
    {
        DecrementRoundLength(1500, TRUE);

        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nAttackFlags = nAttackFlags;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_EQUIP_ITEM;
        pAction->m_nActionTimer = 0;
        pAction->m_nAnimationTime = 1500;
        pAction->m_oidTarget = oidItem;
        pAction->m_nInventorySlot = nSlot;
        pAction->m_nEquipFlags = nEquipFlags;

#ifdef _XBOX
        CExoLinkedListNode* pHead = m_pScheduledActions->GetHeadPos();
        if (pHead != NULL)
        {
            m_pScheduledActions->AddBefore(pAction, pHead);
        }
#else
        if (m_pScheduledActions->GetHeadPos() != NULL)
        {
            m_pScheduledActions->AddBefore(pAction,
                                           m_pScheduledActions->GetHeadPos());
        }
#endif
        else
        {
            m_pScheduledActions->AddTail(pAction);
        }
    }
}
// PC 0x00529210 GOG 0x00529290 Xbox 0x0022C400
void CSWSCombatRound::AddUnequipAction(OBJECT_ID oidItem,
                                       OBJECT_ID oidTargetRepository, int nEquipFlags)
{
    CSWSItem* pItem =
        g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL || m_pBaseCreature->CanUnEquipWeapon(pItem) != 0)
    {
        DecrementRoundLength(1500, TRUE);

        CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
        pAction->m_nActionType = CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM;
        pAction->m_nActionTimer = 0;
        pAction->m_nAnimationTime = 1500;
        pAction->m_oidTarget = oidItem;
        pAction->m_oidTargetRepository = oidTargetRepository;
        pAction->m_nEquipFlags = nEquipFlags;

#ifdef _XBOX
        CExoLinkedListNode* pHead = m_pScheduledActions->GetHeadPos();
        if (pHead != NULL)
        {
            m_pScheduledActions->AddBefore(pAction, pHead);
        }
#else
        if (m_pScheduledActions->GetHeadPos() != NULL)
        {
            m_pScheduledActions->AddBefore(pAction,
                                           m_pScheduledActions->GetHeadPos());
        }
#endif
        else
        {
            m_pScheduledActions->AddTail(pAction);
        }
    }
}

// Dead code: not in the PC executable
void CSWSCombatRound::AddCombatStepAction(unsigned long nTime, OBJECT_ID oidTarget)
{
    CSWSCombatRoundAction* pAction = new CSWSCombatRoundAction;
    pAction->m_nActionType = CSWSCombatRoundAction::ACTION_COMBAT_STEP;
    pAction->m_oidTarget = oidTarget;
    pAction->m_nActionTimer = nTime;
    pAction->m_nAnimationTime = 500;
    AddAction(pAction, ACTION_POSITION_BY_TIME);
    DecrementRoundLength(500);
}
// PC 0x005292D0 GOG 0x00529350 Xbox 0x0022C4C0
int CSWSCombatRound::GetWeaponAttackType()
{
    BOOL bCreatureWeapons = HasCreatureWeapons();
    BOOL bOffHand = GetOffHandAttack();
    BOOL bExtraAttack;

    if (m_nAdditAttacks != 0 || GetFunctionalBonusEffectAttacks() != 0)
    {
        bExtraAttack = (m_nCurrentAttack + 1) > m_nOnHandAttacks;
    }
    else
    {
        bExtraAttack = FALSE;
    }

    if (!bCreatureWeapons)
    {
        if (!bOffHand && !bExtraAttack)
        {
            return m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL
                       ? WEAPON_ATTACK_RIGHTHAND
                       : WEAPON_ATTACK_UNARMED;
        }
        else if (bOffHand)
        {
            return WEAPON_ATTACK_LEFTHAND;
        }
        else
        {
            return m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL
                       ? WEAPON_ATTACK_EXTRA_RIGHTHAND
                       : WEAPON_ATTACK_EXTRA_UNARMED;
        }
    }

    return m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON1) != NULL ? WEAPON_ATTACK_CREATURE1 : WEAPON_ATTACK_AUTOMATIC;
}
// PC 0x00529380 GOG 0x00529400 Xbox 0x0022C570
void CSWSCombatRound::UpdateAttackTargetForAllActions(OBJECT_ID oidTarget)
{
    if (m_pScheduledActions != NULL)
    {
        CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
        while (pPos != NULL)
        {
            CSWSCombatRoundAction* pAction =
                m_pScheduledActions->GetAtPos(pPos);
            if (pAction->m_nActionType == CSWSCombatRoundAction::ACTION_ATTACK && pAction->m_bRetargettable == TRUE)
            {
                pAction->m_oidTarget = oidTarget;
            }
            m_pScheduledActions->GetNext(pPos);
        }
    }
}
// PC 0x005293F0 GOG 0x00529470 Xbox 0x0022C5E0
BOOL CSWSCombatRound::SaveCombatRound(CResGFF* pRes, CResStruct* pStruct)
{
    CResList resList;
    CResStruct resStruct;

    pRes->WriteFieldBYTE(pStruct, m_bRoundStarted, "RoundStarted");
    pRes->WriteFieldBYTE(pStruct, m_bSpellCastRound, "SpellCastRound");
    pRes->WriteFieldBYTE(pStruct, m_bDeflectArrow, "DeflectArrow");
    pRes->WriteFieldBYTE(pStruct, m_bWeaponSucks, "WeaponSucks");
    pRes->WriteFieldDWORD(pStruct, m_oidDodgeTarget, "DodgeTarget");
    pRes->WriteFieldDWORD(pStruct, m_oidNewAttackTarget, "NewAttackTarget");
    pRes->WriteFieldINT(pStruct, m_bEngaged, "Engaged");
    pRes->WriteFieldINT(pStruct, m_bMaster, "Master");
    pRes->WriteFieldDWORD(pStruct, m_oidMaster, "MasterID");
    pRes->WriteFieldBYTE(pStruct, m_bRoundPaused, "RoundPaused");
    pRes->WriteFieldDWORD(pStruct, m_oidRoundPausedBy, "RoundPausedBy");
    pRes->WriteFieldBYTE(pStruct, m_bInfinitePause, "InfinitePause");
    pRes->WriteFieldINT(pStruct, m_nPauseTimer, "PauseTimer");
    pRes->WriteFieldINT(pStruct, m_nTimer, "Timer");
    pRes->WriteFieldINT(pStruct, m_nRoundLength, "RoundLength");
    pRes->WriteFieldINT(pStruct, m_nOverlapAmount, "OverlapAmount");
    pRes->WriteFieldINT(pStruct, m_nBleedTimer, "BleedTimer");
    pRes->WriteFieldBYTE(pStruct, m_nCurrentAttack, "CurrentAttack");
    pRes->WriteFieldWORD(pStruct, m_nAttackId, "AttackID");
    pRes->WriteFieldBYTE(pStruct, m_nAttackGroup, "AttackGroup");
    pRes->WriteFieldINT(pStruct, m_nParryIndex, "ParryIndex");
    pRes->WriteFieldINT(pStruct, m_nNumAOOs, "NumAOOs");
    pRes->WriteFieldINT(pStruct, m_nNumCleaves, "NumCleaves");
    pRes->WriteFieldINT(pStruct, m_nOnHandAttacks, "OnHandAttacks");
    pRes->WriteFieldINT(pStruct, m_nOffHandAttacks, "OffHandAttacks");
    pRes->WriteFieldINT(pStruct, m_nAdditAttacks, "AdditAttacks");
    pRes->WriteFieldINT(pStruct, m_nEffectAttacks, "EffectAttacks");
    pRes->WriteFieldBYTE(pStruct, m_nParryActions, "ParryActions");
    pRes->WriteFieldINT(pStruct, m_nOffHandTaken, "OffHandTaken");
    pRes->WriteFieldINT(pStruct, m_nExtraTaken, "ExtraTaken");

    pRes->AddList(&resList, pStruct, "AttackList");
    CSWSCombatAttackData* pAttack = m_Attacks;
    for (int i = 5; i != 0; i--)
    {
        pRes->AddListElement(&resStruct, &resList, 0xAAEE);
        pAttack->SaveData(pRes, &resStruct);
        pAttack++;
    }

    pRes->AddList(&resList, pStruct, "SpecAttackList");
    for (int i = 0; i < m_lstSpecialAttacks.num; i++)
    {
        pRes->AddListElement(&resStruct, &resList, 0xDAEE);
        pRes->WriteFieldWORD(&resStruct, m_lstSpecialAttacks[i],
                             "SpecialAttack");
    }

    pRes->AddList(&resList, pStruct, "SpecAttackIdList");
    for (int j = 0; j < m_lstSpecialAttackIds.num; j++)
    {
        pRes->AddListElement(&resStruct, &resList, 0xDAAE);
        pRes->WriteFieldWORD(&resStruct, m_lstSpecialAttackIds[j],
                             "SpecialAttackId");
    }

    pRes->AddList(&resList, pStruct, "SchedActionList");
    CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
    for (CExoLinkedListNode* pNode = pPos; pPos != NULL; pNode = pPos)
    {
        CSWSCombatRoundAction* pAction = m_pScheduledActions->GetAtPos(pNode);
        if (pAction != NULL)
        {
            pRes->AddListElement(&resStruct, &resList, 0xDAEA);
            pAction->SaveData(pRes, &resStruct);
        }
        m_pScheduledActions->GetNext(pPos);
    }

    return TRUE;
}
// PC 0x005274D0 GOG 0x00527530 Xbox 0x0022A6B0
BOOL CSWSCombatAttackData::SaveData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList resList;
    CResStruct resStruct;

    pRes->WriteFieldBYTE(pStruct, m_nAttackGroup, "AttackGroup");
    pRes->WriteFieldWORD(pStruct, m_nAnimationLength, "AnimationLength");
    pRes->WriteFieldDWORD(pStruct, m_nMissedBy, "MissedBy");
    pRes->WriteFieldBYTE(pStruct, m_nAttackResult, "AttackResult");
    pRes->WriteFieldDWORD(pStruct, m_oidReactObject, "ReactObject");
    pRes->WriteFieldWORD(pStruct, m_nReactionDelay, "ReaxnDelay");
    pRes->WriteFieldWORD(pStruct, m_nReactionAnimation, "ReaxnAnimation");
    pRes->WriteFieldWORD(pStruct, m_nReactionAnimationLength,
                         "ReaxnAnimLength");
    pRes->WriteFieldBYTE(pStruct, m_nConcealment, "Concealment");
    pRes->WriteFieldWORD(pStruct, m_nAttackType, "AttackType");
    pRes->WriteFieldBYTE(pStruct, m_nAttackMode, "AttackMode");
    pRes->WriteFieldINT(pStruct, m_bRangedAttack, "RangedAttack");
    pRes->WriteFieldINT(pStruct, m_bSneakAttack, "SneakAttack");
    pRes->WriteFieldBYTE(pStruct, m_nWeaponAttackType, "WeaponAttackType");
    pRes->WriteFieldFLOAT(pStruct, m_vRangedTarget.m_fX, "RangedTargetX");
    pRes->WriteFieldFLOAT(pStruct, m_vRangedTarget.m_fY, "RangedTargetY");
    pRes->WriteFieldFLOAT(pStruct, m_vRangedTarget.m_fZ, "RangedTargetZ");

    pRes->AddList(&resList, pStruct, "DamageList");
    for (int i = 0; i < 15; i++)
    {
        pRes->AddListElement(&resStruct, &resList, 0xDAEE);
        pRes->WriteFieldSHORT(&resStruct, m_nDamage[i], "DamageValue");
    }

    pRes->WriteFieldBYTE(pStruct, m_bKillingBlow, "KillingBlow");
    pRes->WriteFieldBYTE(pStruct, m_bCoupDeGrace, "CoupDeGrace");
    pRes->WriteFieldBYTE(pStruct, m_bCriticalThreat, "CriticalThreat");
    pRes->WriteFieldBYTE(pStruct, m_bAttackDeflected, "AttackDeflected");
    pRes->WriteFieldDWORD(pStruct, m_oidAmmoItem, "AmmoItem");
    pRes->WriteFieldCExoString(pStruct, m_sAttackDebugText, "AttackDebugText");
    pRes->WriteFieldCExoString(pStruct, m_sDamageDebugText, "DamageDebugText");
    return TRUE;
}
// PC 0x00527710 GOG 0x00527770 Xbox 0x0022A8F0
BOOL CSWSCombatAttackData::LoadData(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct resStruct;
    CResList resList;

    m_nAttackGroup = pRes->ReadFieldBYTE(pStruct, "AttackGroup", bSuccess);
    m_nAnimationLength =
        pRes->ReadFieldWORD(pStruct, "AnimationLength", bSuccess);
    m_nMissedBy = pRes->ReadFieldDWORD(pStruct, "MissedBy", bSuccess);
    m_nAttackResult = pRes->ReadFieldBYTE(pStruct, "AttackResult", bSuccess);
    m_oidReactObject =
        pRes->ReadFieldDWORD(pStruct, "ReactObject", bSuccess);
    m_nReactionDelay = pRes->ReadFieldWORD(pStruct, "ReaxnDelay", bSuccess);
    m_nReactionAnimation =
        pRes->ReadFieldWORD(pStruct, "ReaxnAnimation", bSuccess);
    m_nReactionAnimationLength =
        pRes->ReadFieldWORD(pStruct, "ReaxnAnimLength", bSuccess);
    m_nConcealment = pRes->ReadFieldBYTE(pStruct, "Concealment", bSuccess);
    m_nAttackType = pRes->ReadFieldWORD(pStruct, "AttackType", bSuccess);
    m_nAttackMode = pRes->ReadFieldBYTE(pStruct, "AttackMode", bSuccess);
    m_bRangedAttack = pRes->ReadFieldINT(pStruct, "RangedAttack", bSuccess);
    m_bSneakAttack = pRes->ReadFieldINT(pStruct, "SneakAttack", bSuccess);
    m_nWeaponAttackType =
        pRes->ReadFieldBYTE(pStruct, "WeaponAttackType", bSuccess);
    m_vRangedTarget.m_fX =
        pRes->ReadFieldFLOAT(pStruct, "RangedTargetX", bSuccess);
    m_vRangedTarget.m_fY =
        pRes->ReadFieldFLOAT(pStruct, "RangedTargetY", bSuccess);
    m_vRangedTarget.m_fZ =
        pRes->ReadFieldFLOAT(pStruct, "RangedTargetZ", bSuccess);

    if (pRes->GetList(&resList, pStruct, "DamageList") == TRUE)
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&resList); i++)
        {
            if (pRes->GetListElement(&resStruct, &resList, i) == TRUE)
            {
                m_nDamage[i] = pRes->ReadFieldSHORT(&resStruct, "DamageValue",
                                                    bSuccess);
            }
        }
    }

    m_bKillingBlow = pRes->ReadFieldBYTE(pStruct, "KillingBlow", bSuccess);
    m_bCoupDeGrace = pRes->ReadFieldBYTE(pStruct, "CoupDeGrace", bSuccess);
    m_bCriticalThreat =
        pRes->ReadFieldBYTE(pStruct, "CriticalThreat", bSuccess);
    m_bAttackDeflected =
        pRes->ReadFieldBYTE(pStruct, "AttackDeflected", bSuccess);
    m_oidAmmoItem = pRes->ReadFieldDWORD(pStruct, "AmmoItem", bSuccess);

    {
        CExoString sAttackDefault("");
        m_sAttackDebugText = pRes->ReadFieldCExoString(
            pStruct, "AttackDebugText", bSuccess, sAttackDefault);
    }

    {
        CExoString sDamageDefault("");
        m_sDamageDebugText = pRes->ReadFieldCExoString(
            pStruct, "DamageDebugText", bSuccess, sDamageDefault);
    }
    return TRUE;
}
// PC 0x00527AA0 GOG 0x00527B00 Xbox 0x0022AC30
void CSWSCombatAttackData::ResolveSubAttackToAttack(
    const CSWSCombatSubAttack& subAttack)
{
    m_nAttackResult = subAttack.m_nAttackResult;
    m_nAttackType = subAttack.m_nAttackType;
    m_nWeaponAttackType = subAttack.m_nWeaponAttackType;
    m_vRangedTarget = subAttack.m_vRangedTarget;
    m_nReactionDelay = subAttack.m_nReactionDelay;
    m_bAttacked = subAttack.m_bAttacked;

    for (int i = 0; i < 15; i++)
    {
        m_nDamage[i] = subAttack.m_nDamage[i];
    }

    m_AttackBreakdown = subAttack.m_AttackBreakdown;
    m_ThreatBreakdown = subAttack.m_ThreatBreakdown;
    m_Flags = subAttack.m_Flags;
    m_DamageBreakdown = subAttack.m_DamageBreakdown;
    m_EffectBreakdown = subAttack.m_EffectBreakdown;
}
// PC 0x00527B70 GOG 0x00527BD0 Xbox 0x0022AD30
void CSWSCombatRound::SetSpellCastRound(int nSpellId, BOOL bFake)
{
    m_bFakeSpell = bFake;
    m_bSpellCastRound = TRUE;
    m_pBaseCreature->m_nAttackAction = 4;
    m_pBaseCreature->m_nCombatSpellId = nSpellId;
}
// PC 0x00527BB0 GOG 0x00527C10 Xbox 0x0022AD70
void CSWSCombatRound::SetRoundPaused(BOOL bPaused, OBJECT_ID oidPauser)
{
    m_bRoundPaused = bPaused;
    m_oidRoundPausedBy = oidPauser;

    if (m_bInfinitePause && !bPaused)
    {
        m_bInfinitePause = FALSE;
    }
}
// PC 0x00527BE0 GOG 0x00527C40 Xbox 0x0022ADA0
void CSWSCombatRound::SetPauseTimer(int nTime, BOOL bInfinite)
{
    m_bInfinitePause = bInfinite;

    if (bInfinite)
    {
        m_nPauseTimer = nTime;
    }
    else
    {
        if (nTime == 0)
        {
            m_nPauseTimer = 0;
        }

        if (m_nPauseTimer > 0)
        {
            m_nPauseTimer += nTime;
        }
        else
        {
            m_nPauseTimer = nTime;
        }
    }
}
// PC 0x00527C30 GOG 0x00527C90 Xbox 0x0022ADF0
BOOL CSWSCombatRound::CheckActionLengthAtTime(OBJECT_ID oidAction,
                                              int nLength, int nTime)
{
    if (m_bRoundPaused == TRUE && m_oidRoundPausedBy != oidAction &&
        nTime + m_nTimer < m_nTimer + m_nPauseTimer)
    {
        return FALSE;
    }

    if (m_bRoundStarted != TRUE)
    {
        return TRUE;
    }

    return (m_nRoundLength - m_nOverlapAmount - m_nTimer - nTime + 1000) >=
           nLength;
}
// PC 0x00527CB0 GOG 0x00527D10 Xbox 0x0022AE70
void CSWSCombatRound::SetOffHandAttack(BOOL bOffHand)
{
    m_bOffHandAttack = bOffHand;
}
// PC 0x00527CC0 GOG 0x00527D20 Xbox 0x0022AE80
BOOL CSWSCombatRound::GetOffHandAttack()
{
    return m_bOffHandAttack;
}

// Dead code: not in the PC executable
BOOL CSWSCombatRound::GetExtraAttack()
{
    if (m_nAdditAttacks != 0 || GetFunctionalBonusEffectAttacks() != 0)
    {
        return (m_nCurrentAttack + 1) > m_nOnHandAttacks;
    }
    return FALSE;
}
// PC 0x00527CD0 GOG 0x00527D30 Xbox 0x0022AE90
BOOL CSWSCombatRound::CalculateOffHandAttacks()
{
    BOOL bOffHand = FALSE;

    CSWSItem* pItem =
        m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL)
    {
        CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
        if (pBaseItem->m_nWeaponSize - m_pBaseCreature->m_nCreatureSize <= 0)
        {
            CSWSItem* pOffItem =
                m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
            if (pOffItem != NULL &&
                g_pRules->m_pBaseItemArray->GetBaseItem(pOffItem->GetBaseItemType())->m_nWeaponType != 0 &&
                g_pRules->m_pBaseItemArray->GetBaseItem(pOffItem->GetBaseItemType())->m_nWeaponWield != 0)
            {
                bOffHand = TRUE;
            }
        }
        else
        {
            if (pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
            {
                bOffHand = TRUE;
            }
        }
    }

    m_nOffHandAttacks = bOffHand;
    return bOffHand;
}
// PC 0x00527D90 GOG 0x00527DF0 Xbox 0x0022AF50
unsigned char CSWSCombatRound::GetCurrentAction()
{
    return m_nCurrentActionType;
}
// PC 0x00527DA0 GOG 0x00527E00 Xbox 0x0022AF60
void CSWSCombatRound::SetCurrentAction(unsigned char nAction)
{
    m_nCurrentActionType = nAction;
}
// PC 0x00529810 GOG 0x00529890 Xbox 0x0022CA00
void CSWSCombatRound::DEBUGDumpCombatRoundToScreen(int nDebugLevel,
                                                   const CExoString& sMessage)
{
    sMessage.CStr();

    CExoLinkedListNode* pPos = m_pScheduledActions->GetHeadPos();
    if (pPos != NULL)
    {
        for (CSWSCombatRoundAction* pAction =
                 m_pScheduledActions->GetAtPos(pPos);
             pAction != NULL; pAction = m_pScheduledActions->GetNext(pPos))
        {
        }
    }
}
// PC 0x00527DB0 GOG 0x00527E10 Xbox 0x0022AF70
CSWSCombatAttackData* CSWSCombatRound::GetAttack(int nAttack)
{
    if (nAttack < 0)
    {
        EXOXBOXASSERT(0);
        nAttack = 0;
    }

    EXOXBOXASSERT(nAttack <= 5);
    return &m_Attacks[nAttack];
}

// Dead code: not in the PC executable
void CSWSCombatRound::SetCurrentAttack(unsigned char nCurrentAttack)
{
    m_nCurrentAttack = nCurrentAttack;
}
// PC 0x00527DD0 GOG 0x00527E30 Xbox 0x0022AFB0
BOOL CSWSCombatRound::ResolveChoreographedState(OBJECT_ID oidTarget)
{
    BOOL bResult = FALSE;
    CSWItem* pItem =
        m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL)
    {
        char nWieldType = pItem->GetBaseItem()->m_nWeaponWield;
        if (pItem->GetBaseItem()->m_nRangedWeapon <= 0 && nWieldType != 1 &&
            nWieldType != 8)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CGameObject* pObject = pServer->GetGameObject(oidTarget);
            if (pObject != NULL && pObject->AsSWSCreature() != NULL)
            {
                CSWSCreature* pTarget = pObject->AsSWSCreature();
                CSWInventory* pInventory = pTarget->m_pInventory;
                pItem = pInventory->GetItemInSlot(
                    INVENTORY_SLOT_RIGHTHAND);
                if (pItem != NULL)
                {
                    nWieldType = pItem->GetBaseItem()->m_nWeaponWield;
                    if (pItem->GetBaseItem()->m_nRangedWeapon <= 0 &&
                        nWieldType != 1 && nWieldType != 8)
                    {
                        bResult = TRUE;
                    }
                }
            }
        }
    }
    else if (m_pBaseCreature->m_pStats->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CGameObject* pObject = pServer->GetGameObject(oidTarget);
        if (pObject != NULL && pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pTarget = pObject->AsSWSCreature();
            if (pTarget->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
            {
                bResult = FALSE;
            }
            else if (pTarget->m_pStats->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
            {
                bResult = TRUE;
            }
        }
    }
    return bResult;
}
// PC 0x00527F20 GOG 0x00527F80 Xbox 0x0022B100
BOOL CSWSCombatRound::ResolveEngagedState(OBJECT_ID oidTarget)
{
    BOOL bResult = FALSE;

    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (!pCreature->m_pcCombatRound->m_bRoundStarted &&
            pCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
        {
            bResult = TRUE;
        }

        OBJECT_ID oidBaseCreature = m_pBaseCreature->GetId();
        if (pCreature->m_oidAttemptedAttackTarget == oidBaseCreature ||
            pCreature->m_oidAttemptedSpellTarget == oidBaseCreature)
        {
            bResult = TRUE;
        }

        if (pCreature->m_pcCombatRound->m_bRoundStarted &&
            pCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
        {
            bResult = TRUE;
        }

        CSWCCreature* pCharacter =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        if (pCharacter != NULL &&
            oidTarget == pCharacter->GetServerCreature()->GetId())
        {
            if (pCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
            {
                if (pCreature->m_oidAttemptedSpellTarget ==
                    pCreature->m_oidAttemptedAttackTarget)
                {
                    bResult = FALSE;
                }
            }

            if (pCreature->m_oidAttemptedAttackTarget != OBJECT_INVALID &&
                pCreature->m_oidAttemptedAttackTarget != m_pBaseCreature->GetId())
            {
                bResult = FALSE;
            }
            else if (pCreature->m_oidAttemptedSpellTarget != OBJECT_INVALID &&
                     pCreature->m_oidAttemptedSpellTarget != m_pBaseCreature->GetId())
            {
                bResult = FALSE;
            }
            else if (pCreature->m_oidAttemptedMoveToTarget != OBJECT_INVALID &&
                     pCreature->m_oidAttemptedMoveToTarget != m_pBaseCreature->GetId())
            {
                bResult = FALSE;
            }
        }

        if (pCreature->IsDebilitated())
        {
            return FALSE;
        }
    }

    return bResult;
}
// PC 0x00528050 GOG 0x005280B0 Xbox 0x0022B230
BOOL CSWSCombatRound::ResolveMasterState(OBJECT_ID oidTarget, BOOL& bMaster)
{
    BOOL bResult = FALSE;

    if (bMaster)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CGameObject* pObject = pServer->GetGameObject(oidTarget);
        if (pObject != NULL && pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID)
            {
                bResult = TRUE;
            }

            if (pCreature->m_oidAttemptedAttackTarget ==
                    m_pBaseCreature->GetId() &&
                !pCreature->m_pcCombatRound->m_bMaster)
            {
                bResult = TRUE;
            }

            if (m_pBaseCreature->m_bInParty)
            {
                bResult = TRUE;
            }
            else
            {
                CSWCCreature* pCharacter =
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
                if (pCharacter != NULL)
                {
                    pCharacter->GetServerCreature();
                }
            }
        }
    }

    return bResult;
}

// Dead code: not in the PC executable
unsigned short CSWSCombatRound::GetSpecialAttack(int nAttack)
{
    int nCount = 0;
    for (int nIndex = m_nCurrentAttack; nIndex < (unsigned char)GetTotalAttacks(); nIndex++)
    {
        if (nCount == nAttack)
        {
            return GetAttack(nIndex)->m_nAttackType;
        }
        nCount++;
    }

    for (int nSpecial = 0; nSpecial < m_lstSpecialAttacks.num; nSpecial++)
    {
        if (nCount == nAttack)
        {
            return m_lstSpecialAttacks[nSpecial];
        }
        nCount++;
    }
    return 0;
}
// PC 0x00528110 GOG 0x00528170 Xbox 0x0022B2F0
BOOL CSWSCombatRound::HasCreatureWeapons()
{
    return m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) == NULL &&
           m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND) == NULL &&
           (m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON1) != NULL ||
            m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON2) != NULL ||
            m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON3) != NULL);
}

// Dead code: not in the PC executable
BOOL CSWSCombatRound::GetCombatStepRequired(OBJECT_ID oidTarget)
{
    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject == NULL || pObject->AsSWSObject() == NULL ||
        pObject->AsSWSObject()->GetDead() ||
        pObject->AsSWSObject()->GetIsPCDying() ||
        !(m_pBaseCreature->m_nAIState & CSWSCreature::AI_STATE_CAN_MOVE))
    {
        return FALSE;
    }

    CSWSObject* pTarget = pObject->AsSWSObject();
    CSWSItem* pItem = m_pBaseCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nRangedWeapon != 0)
    {
        return FALSE;
    }

    float fRange = m_pBaseCreature->DesiredAttackRange(oidTarget);
    Vector vDifference = m_pBaseCreature->m_vPosition - pTarget->m_vPosition;
    float fDistanceSquared = vDifference * vDifference;
    if ((fRange - 0.25f) * (fRange - 0.25f) > fDistanceSquared ||
        fDistanceSquared > (fRange + 0.25f) * (fRange + 0.25f))
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x005281A0 GOG 0x00528200 Xbox 0x0022B380
unsigned char CSWSCombatRound::GetTotalAttacks()
{
    return m_nOnHandAttacks + m_nOffHandAttacks;
}

// Dead code: not in the PC executable
unsigned short CSWSCombatRound::GetSpecialAttackID(int nAttack)
{
    int nCount = 0;
    if (nAttack < (unsigned char)GetTotalAttacks())
    {
        for (int nIndex = m_nCurrentAttack; nIndex < (unsigned char)GetTotalAttacks(); nIndex++)
        {
            if (GetAttack(nIndex)->m_nAttackType != 0)
            {
                if (nCount == nAttack)
                {
                    return GetAttack(nIndex)->m_nSpecialAttackId;
                }
                nCount++;
            }
        }
    }

    for (int nSpecial = 0; nSpecial < m_lstSpecialAttackIds.num; nSpecial++)
    {
        if (nCount == nAttack)
        {
            return m_lstSpecialAttackIds[nSpecial];
        }
        nCount++;
    }
    return CSWFeat::FEAT_INVALID;
}
// PC 0x005281B0 GOG 0x00528210 Xbox 0x0022B390
void CSWSCombatRound::SetBonusEffectAttacks(int nAttacks)
{
    m_nEffectAttacks = nAttacks;
}
// PC 0x005281C0 GOG 0x00528220 Xbox 0x0022B3A0
int CSWSCombatRound::GetActualBonusEffectAttacks()
{
    return m_nEffectAttacks;
}
// PC 0x005281D0 GOG 0x00528230 Xbox 0x0022B3B0
void CSWSCombatSubAttackAttack::Clear()
{
    m_nAttackTotal = 0;
    m_nAttackRoll = 0;
    m_nAttackModifier = 0;
    m_nStrengthModifier = 0;
    m_nDexterityModifier = 0;
    m_nWeaponEnhancementBonus = 0;
    m_nSpecialAttackBonus = 0;
    m_nBaseAttackBonus = 0;
    m_nOffHand = 0;
    m_nTwoWeaponPenalty = 0;
    m_nWeaponSizeBonus = 0;
    m_nTwoWeaponFeatBonus = 0;
    m_nTwoWeaponFeat = 0;
    m_nDuelingBonus = 0;
    m_nDuelingFeat = 0;
    m_nGoodAimBonus = 0;
    m_nOffensiveTrainingBonus = 0;
    m_nWeaponFocusBonus = 0;
    m_nEffectAttackBonus = 0;
    m_bAutomaticHit = FALSE;
    m_bAutomaticMiss = FALSE;
    m_nDualStrikeBonus = 0;
    m_nTargetingFeat = 0;
    m_nTargetingBonus = 0;
    m_nCrushOppositionSpell = 0;
    m_nCrushOppositionPenalty = 0;
    m_nInspireFollowersSpell = 0;
    m_nInspireFollowersBonus = 0;
    m_nLeaderCharismaBonus = 0;
    m_nForm = 0;
    m_nFormBonus = 0;
}
// PC 0x00528230 GOG 0x00528290 Xbox 0x0022B410
void CSWSCombatSubAttackThreat::Clear()
{
    m_nThreatRange = 0;
    m_bThreat = FALSE;
    m_nCriticalRoll = 0;
    m_bCriticalConfirmed = FALSE;
    m_nCriticalThreatBonus = 0;
    m_nCriticalMultiplier = 0;
}

// Dead code: not in the PC executable
void CSWSCombatSubAttackDefense::Clear()
{
    m_nArmorClass = 0;
    m_nArmorModifier = 0;
    m_nDexterityModifier = 0;
    m_nBaseDexterityModifier = 0;
    m_nClassArmorModifier = 0;
    m_nNaturalArmorModifier = 0;
    m_nDodgeDeflectionModifier = 0;
    m_nFeatArmorModifier = 0;
    m_nDebilitatedModifier = 0;
}

// Dead code: not in the PC executable
void CSWSCombatSubAttackDamage::Clear()
{
    m_nBaseDamage = 0;
    m_nDamageBonus = 0;
    m_nSpecialAttackDamage = 0;
    m_nSneakAttackDamage = 0;
    m_nStrengthDamage = 0;
    m_nWeaponSpecializationDamage = 0;
    m_nToughnessReduction = 0;
    m_nEnduranceReduction = 0;
    m_nResistedDamageType = 0;
    m_nToughnessDamage = 0;
    m_nEnduranceDamage = 0;
    m_nEffectDamageBonus = 0;
    m_nDamageTypeFlags = 0x102;
    m_nEffectDamage = 0;
    for (int i = 0; i < 15; i++)
    {
        m_nResistedDamage[i] = -1;
    }
}

// Dead code: not in the PC executable
void CSWSCombatSubAttackEffect::Clear()
{
    m_oidEffectSource = OBJECT_INVALID;
    m_nSavingThrowType = 0;
    m_nState = 0;
    m_nSaveVersusType = 0;
    m_nSavingThrowRoll = 0;
    m_nSavingThrowEffectBonus = 0;
    m_nSavingThrowBonus = 0;
    m_nSavingThrowTotal = 0;
    m_nSavingThrowDC = 0;
    m_nSavingThrowResult = 0xFF;
    m_bStateImmune = FALSE;
    m_bEffectApplied = FALSE;
}

// Dead code: not in the PC executable
void CSWSCombatSubAttackDeflect::Clear()
{
    m_nDeflectRoll = 0;
    m_nAttackTotal = 0;
    m_nJediDefenseFeat = 0;
    m_nJediDefenseBonus = 0;
    m_nEffectBonus = 0;
    m_nDeflectResult = 0;
    m_nBaseAttackBonus = 0;
    m_nArmorCheckPenalty = 0;
    m_nDeflectTotal = 0;
    m_nDeflectionSpellBonus = 0;
    m_nDeflectionSpell = 0;
    m_nFormDeflectionBonus = 0;
    m_nForm = 0;
    m_nDeflectionClassFeat = 0;
    m_nClassBonus = 0;
    m_nPenaltyFeat = 0;
    m_nPenalty = 0;
}

// Dead code: not in the PC executable
void CSWSCombatAttackData::Copy(CSWSCombatAttackData* pAttackData)
{
    m_nAttackGroup = pAttackData->m_nAttackGroup;
    m_nAnimationLength = pAttackData->m_nAnimationLength;
    m_nMissedBy = pAttackData->m_nMissedBy;
    for (int i = 0; i < DAMAGE_COUNT; i++)
    {
        m_nDamage[i] = pAttackData->m_nDamage[i];
    }
    m_nAttackResult = pAttackData->m_nAttackResult;
    m_nUnknown60 = pAttackData->m_nUnknown60;
    m_oidReactObject = pAttackData->m_oidReactObject;
    m_nReactionDelay = pAttackData->m_nReactionDelay;
    m_nReactionAnimation = pAttackData->m_nReactionAnimation;
    m_nReactionAnimationLength = pAttackData->m_nReactionAnimationLength;
    m_nConcealment = pAttackData->m_nConcealment;
    m_nAttackType = pAttackData->m_nAttackType;
    m_nAttackMode = pAttackData->m_nAttackMode;
    m_nSpecialAttackId = pAttackData->m_nSpecialAttackId;
    m_vRangedTarget = pAttackData->m_vRangedTarget;
    m_nWeaponAttackType = pAttackData->m_nWeaponAttackType;
    m_bSneakAttack = pAttackData->m_bSneakAttack;
    m_bRangedAttack = pAttackData->m_bRangedAttack;
    m_bKillingBlow = pAttackData->m_bKillingBlow;
    m_bCoupDeGrace = pAttackData->m_bCoupDeGrace;
    m_bCriticalThreat = pAttackData->m_bCriticalThreat;
    m_nUnknown54 = pAttackData->m_nUnknown54;
    m_bAttackDeflected = pAttackData->m_bAttackDeflected;
    m_oidAmmoItem = pAttackData->m_oidAmmoItem;
    m_bUseAttackResult = pAttackData->m_bUseAttackResult;
    m_nForcedAttackResult = pAttackData->m_nForcedAttackResult;
}

#ifndef _XBOX
template <> void CExoArrayList<CSWSCombatSubAttack>::DelIndex(int nIndex)  // PC 0x00528250 GOG 0x005282D0
{
    num--;
    for (; nIndex < num; nIndex++)
    {
        element[nIndex] = element[nIndex + 1];
    }
}
#endif
