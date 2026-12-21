///////////////////////////////////////////////////////////////////////////////
//  ccombat.cpp
//
//  The combat system of the game: input, styles, collision and the choice of
//  the player's target.
///////////////////////////////////////////////////////////////////////////////

#include "ccombat.h"
#include "crules.h"
#include "artplaceable.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombatanimation.h"
#include "ccombatcd.h"
#include "ccombatinput.h"
#include "ccombatstyles.h"
#include "ccutscenemoves.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ctrigger.h"

#define COMBAT_STATE_NONE               0
#define COMBAT_STATE_FIGHTING           1
#define COMBAT_STATE_IN_AREA            2

#define ARTPLACEABLE_STATE_DESTROYED    2

// The animations a style stands ready with
#define TWODA_READYANIMATIONS       138

// PC 0x004336C0
void CCombat::Update()
{
    if (g_pAppBase->IsPlayerInCombatState())
    {
        m_pCombatInput->Update();
    }
    m_pCombatCD->Update();
}

// PC 0x004336F0
void CCombat::ResetCombatSystem()
{
    m_pCombatInput->Reset();
    m_pCombatStyles->Reset();
}

// PC 0x00434010
void CCombat::DeactivatePlayerCombatAreas(int bStopFight)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int i = 0; i < pPlayer->m_pTriggerList->GetCombatAreaCount(TRUE); i++)
    {
        CTrigger* pTrigger = pPlayer->m_pTriggerList->GetCombatArea(i, FALSE);
        if (pTrigger && pTrigger->m_pCombatAreaInfo)
        {
            g_pAppBase->DeactivateCombatMode(pPlayer->m_pTriggerList->GetCombatArea(i, FALSE)->GetId());
            if (bStopFight && pTrigger->m_pCombatAreaInfo->m_bActive)
            {
                pTrigger->m_pCombatAreaInfo->SetActive(FALSE);
            }
        }
    }
}

// PC 0x004340C0
BOOL CCombat::CheckSelectNewTarget()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    if (pPlayer->m_bTargetLock)
    {
        if (pPlayer->GetMainCombatTarget() == CObjectId::INVALID_OID)
        {
            return TRUE;
        }
        if (!pCampaign->GetGameObject(pPlayer->GetMainCombatTarget()))
        {
            return TRUE;
        }
        if (pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNTARGETABLE))
        {
            return TRUE;
        }
        if (!pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable())
        {
            CCreature* pTarget = pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCCreature();
            if (pTarget->GetIsStunnedOrKnockedDown())
            {
                if (!pPlayer->GetIsStunnedOrKnockedDown())
                {
                    pPlayer->m_pCombatAnimation->ResetExcludingMeta(FALSE, FALSE);
                }
                return TRUE;
            }
            if (pTarget->GetStatus(STATUS_STUNNED) || pTarget->GetCGameObject_AI()->m_nFaction == STANDARD_FACTION_NEUTRAL)
            {
                return TRUE;
            }
        }
        if (pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable() &&
            pCampaign->GetGameObject(pPlayer->GetMainCombatTarget())->AsCArtPlaceable()->m_nState == ARTPLACEABLE_STATE_DESTROYED)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004351B0
unsigned short CCombat::GetCombatState()
{
    unsigned short nState = COMBAT_STATE_NONE;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pPlayer)
    {
        return nState;
    }
    if (pPlayer->m_nCombatState)
    {
        nState = COMBAT_STATE_FIGHTING;
    }
    else
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        if (pCampaign->GetActiveArea())
        {
            unsigned int nIterator;
            unsigned int nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
            for (CTrigger* pTrigger = (CTrigger*)pCampaign->GetFirst(nArea, OBJECT_TYPE_TRIGGER, nIterator); pTrigger; pTrigger = (CTrigger*)pCampaign->GetNext(nArea, OBJECT_TYPE_TRIGGER, nIterator))
            {
                if (pTrigger->m_pCombatAreaInfo)
                {
                    nState = COMBAT_STATE_IN_AREA;
                    break;
                }
            }
        }
    }
    return nState;
}

// PC 0x00435260
void CCombat::DisableCombatAI(int bDisable)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned int nIterator;
    unsigned int nArea = pCampaign->GetActiveArea()->GetId().GetIndex();
    for (CCreature* pCreature = (CCreature*)pCampaign->GetFirst(nArea, OBJECT_TYPE_CREATURE, nIterator); pCreature; pCreature = (CCreature*)pCampaign->GetNext(nArea, OBJECT_TYPE_CREATURE, nIterator))
    {
        pCreature->DisableCreatureCombatAI(bDisable);
    }
}

// PC 0x004352E0
int CProbabilityModifiers::GetModifierPriority(int nState, int nRow)
{
    int nPriority = 0;
    if (nState >= 0 && nState <= 5)
    {
        int nIndex = nRow * 7;
        if (nIndex < m_lModifiers[nState].num)
        {
            nPriority = m_lModifiers[nState][nIndex];
        }
    }
    return nPriority;
}

// PC 0x00435360
int CProbabilityModifiers::GetModifierProbability(int nState, int nTarget, int nRow)
{
    int nProbability = 0;
    if (nState >= 0 && nState <= 5)
    {
        int nIndex = nRow * 7 + nTarget + 1;
        if (nIndex < m_lModifiers[nState].num)
        {
            nProbability = m_lModifiers[nState][nIndex];
        }
    }
    return nProbability;
}

// PC 0x00435610
void CProbabilityModifiers::LoadProbabilityModifiers()
{
    CExoString sLabel;
    int nIndex = 0;
    int nState = 0;
    int nRow = -1;
    int nModifier;
    int nTargetModifier = 0;
    C2DA* p2DA = new C2DA();
    CExoString sTable("CombatAIProb");
    p2DA->SetResRef(CResRef(sTable), FALSE);
    p2DA->Load2DArray();
    m_lModifiers.SetSize(PROBABILITY_MODIFIER_STATES);
    for (; nState <= PROBABILITY_MODIFIER_STATES - 1; nState++)
    {
        while (TRUE)
        {
            sLabel = CExoString(nState * PROBABILITY_MODIFIER_STATE_ROWS + nIndex + PROBABILITY_MODIFIER_STATE_ROWS);
            nRow++;
            if (!p2DA->GetINTEntry(sLabel, 1, &nModifier))
            {
                break;
            }
            m_lModifiers[nState].Add(nModifier);
            for (int i = 0; i < PROBABILITY_MODIFIER_TARGETS; i++)
            {
                nTargetModifier = 0;
                if (p2DA->GetINTEntry(nRow, i + 2, &nTargetModifier))
                {
                    m_lModifiers[nState].Add(nTargetModifier);
                }
            }
            nIndex++;
        }
        nIndex = 0;
    }
    if (p2DA)
    {
        delete p2DA;
    }
}

// PC 0x004358C0
CCombat::CCombat()
{
    m_bSignalBlockBroken = FALSE;
    m_nReserved4 = 0;
    m_nReserved0 = 0;
    m_pCombatInput = new CCombatInput(this);
    m_pCombatStyles = new CCombatStyles(this);
    m_pCombatCD = new CCombatCD(this);
    m_pCutsceneMoveSystem = new CCutsceneMoveSystem();
    m_nReserved36 = 0;
    m_cProbabilityModifiers.LoadProbabilityModifiers();
}

// PC 0x004359E0
CCombat::~CCombat()
{
    if (m_pCutsceneMoveSystem)
    {
        delete m_pCutsceneMoveSystem;
        m_pCutsceneMoveSystem = NULL;
    }
    if (m_pCombatCD)
    {
        delete m_pCombatCD;
        m_pCombatCD = NULL;
    }
    if (m_pCombatStyles)
    {
        delete m_pCombatStyles;
        m_pCombatStyles = NULL;
    }
    if (m_pCombatInput)
    {
        delete m_pCombatInput;
        m_pCombatInput = NULL;
    }
}

// PC 0x0043F650
void CCombat::GetReadyAnimInfo(int nRow, CExoString& sAnimation, float* pfSpeed, float* pfBlendTime, int* pnTransition)
{
    g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetCExoStringEntry(nRow, 0, &sAnimation);
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, 1, pfSpeed))
    {
        *pfSpeed = 1.0f;
    }
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, 2, pfBlendTime))
    {
        *pfBlendTime = -1.0f;
    }
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetINTEntry(nRow, 3, pnTransition))
    {
        *pnTransition = -1;
    }
}

const int CCombat::LOG_ANIMATIONS = FALSE;
