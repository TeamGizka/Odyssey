///////////////////////////////////////////////////////////////////////////////
//  ccombatai_npc.cpp
//
//  The combat decisions of the creatures that are not the player.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <time.h>
#include "ccombatai.h"
#include "ccombataiqueue.h"
#include "CCreature.h"
#include "ccombatanimation.h"
#include "cstatuslist.h"
#include "cgameobject_ai.h"
#include "cappbase.h"
#include "ccampaign.h"

// The difficulty levels of the combat AI (the flags of STATUS_ATTACK_OPENING)
#define COMBATAI_DIFFICULTY_EASY        3
#define COMBATAI_DIFFICULTY_MEDIUM      2
#define COMBATAI_DIFFICULTY_HARD        1

// The bands GetDamageRange sorts an amount of damage into
#define COMBATAI_DAMAGE_RANGE_LOW       0
#define COMBATAI_DAMAGE_RANGE_MEDIUM    1
#define COMBATAI_DAMAGE_RANGE_HIGH      2

// The states of the combat AI
#define COMBATAI_STATE_NONE             0
#define COMBATAI_STATE_IDLE             5

#define COMBATAI_NUM_AVOID_STATES       6
#define COMBATAI_NUM_STATES             6
#define COMBATAI_QUEUE_LENGTH           10
#define COMBATAI_QUEUE_ALLOCATE         5

// The animation types on the advanced animation queue
#define COMBAT_ANIM_TYPE_BLOCK          2
#define COMBAT_ANIM_TYPE_BLOCK_HIT      13

// rand() scaled to [0, 1]
#define RAND_SCALE                      (1.0f / RAND_MAX)

// TODO 0x00436A60 CCombatAI::SetCreatureVariables(CObjectId,

// TODO 0x00436B50 CCombatAI::UpdateCreatureRankVariables()

// TODO 0x00436C30 CCombatAI::NormalizeProbabilities(int,

// TODO 0x00436D40 CCombatAI::NormalizeModifiers(int,

// TODO 0x00437110 CCombatAI::DoFavoredMoveLookup(unsigned

// TODO 0x004373D0 CCombatAI::QueueEvasion(int)

// PC 0x00437510
void CCombatAI::BuildCDF(float* pfProbabilities, float* pfCDF, int nCount)
{
    pfCDF[0] = pfProbabilities[0];
    for (int nIndex = 1; nIndex < nCount; nIndex++)
    {
        pfCDF[nIndex] = pfProbabilities[nIndex] + pfCDF[nIndex - 1];
    }
}

// PC 0x004375A0
int CCombatAI::SelectIndexUsingCDF(float* pfCDF, int nCount)
{
    float fRandom;
    do
    {
        fRandom = rand() * RAND_SCALE;
    }
    while (fRandom <= 0.0f);

    if (fRandom > pfCDF[0])
    {
        for (int nIndex = 1; nIndex < nCount; nIndex++)
        {
            if (fRandom > pfCDF[nIndex - 1] && fRandom <= pfCDF[nIndex])
            {
                return nIndex;
            }
        }
    }
    return 0;
}

// PC 0x00437620
BOOL CCombatAI::RandomChance(float fChance)
{
    if (rand() * RAND_SCALE <= fChance)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00437650
float CCombatAI::GetSlamBreakChance()
{
    switch (m_nDifficulty)
    {
        case COMBATAI_DIFFICULTY_HARD:
            return 0.9f;
        case COMBATAI_DIFFICULTY_MEDIUM:
            return 0.5f;
    }
    return 0.0f;
}

// TODO 0x00437680 CCombatAI::DoQuickAttackToBreakSlam()

// PC 0x00437710
BOOL CCombatAI::UseSlamAttack()
{
    if (m_pTarget->GetStatus(STATUS_BLOCKING) && m_fSlamPower > 0.0f && m_nCombatAIState != COMBATAI_STATE_NONE &&
        RandomChance(m_nSlamChance * 0.01f))
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x00437770 CCombatAI::FindTargetOrientation(Vector,

// PC 0x00437840
BOOL CCombatAI::DoFastAttack()
{
    BOOL bResult = FALSE;
    int nDifficulty = m_nDifficulty;
    if (m_bFastAttackDisabled)
    {
        return bResult;
    }

    if (nDifficulty == COMBATAI_DIFFICULTY_HARD && m_pTarget->GetStatus(STATUS_ATTACK_OPENING, nDifficulty))
    {
        return TRUE;
    }
    if ((nDifficulty == COMBATAI_DIFFICULTY_HARD || nDifficulty == COMBATAI_DIFFICULTY_MEDIUM) &&
        m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_DIFFICULTY_MEDIUM))
    {
        return TRUE;
    }
    if (m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_DIFFICULTY_EASY))
    {
        return TRUE;
    }
    return bResult;
}

// PC 0x004378A0
BOOL CCombatAI::DoFastBlock()
{
    BOOL bResult = FALSE;
    int nDifficulty = m_nDifficulty;
    if (m_bFastBlockDisabled)
    {
        return bResult;
    }

    if (nDifficulty == COMBATAI_DIFFICULTY_HARD && m_pTarget->GetStatus(STATUS_ATTACK_OPENING, nDifficulty))
    {
        return TRUE;
    }
    if ((nDifficulty == COMBATAI_DIFFICULTY_HARD || nDifficulty == COMBATAI_DIFFICULTY_MEDIUM) &&
        m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_DIFFICULTY_MEDIUM))
    {
        return TRUE;
    }
    if (m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_DIFFICULTY_EASY))
    {
        return TRUE;
    }
    return bResult;
}

// PC 0x00437900
void CCombatAI::StopBlocking()
{
    m_pCreature->m_nCombatModeState = 0;
    if (m_pCreature->m_pCombatAnimation->m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK) != -1 ||
        m_pCreature->m_pCombatAnimation->m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK_HIT) != -1)
    {
        m_pCreature->m_pCombatAnimation->Reset(FALSE, FALSE);
    }
    m_pCreature->EndBlockEffects(TRUE);
}

// PC 0x00437960
BOOL CCombatAI::IAmBeingDamaged()
{
    if (m_pCreature != NULL &&
        (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) == TRUE || m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) == TRUE))
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x00437990 CCombatAI::GetCombatSpeed()

// PC 0x00437B10
BOOL CCombatAI::CheckOrientation()
{
    Vector vOrientation = m_pCreature->m_cPositional.m_vOrientation;
    vOrientation.FastNormalize();
    m_vDesiredOrientation.FastNormalize();
    float fDot = vOrientation * m_vDesiredOrientation;
    if (fDot >= 0.5f && fDot <= 1.001f)
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x00437B90 CCombatAI::AddTauntingAnimation()

// PC 0x00437CC0
int CCombatAI::GetDamageRange(int nDamage)
{
    int nAmount = abs(nDamage);
    if (nAmount > 0 && nAmount < m_nDamageRangeLow)
    {
        return COMBATAI_DAMAGE_RANGE_LOW;
    }
    if (nAmount >= m_nDamageRangeLow && nAmount < m_nDamageRangeHigh)
    {
        return COMBATAI_DAMAGE_RANGE_MEDIUM;
    }
    return COMBATAI_DAMAGE_RANGE_HIGH;
}

// PC 0x00437D00
void CCombatAI::CleanMovementVariables()
{
    int nAction = m_pCreature->GetCGameObject_AI()->GetCurrentActionId();
    if (nAction != 0 && nAction != ACTION_PUSHBACKTOPOINT && (m_bMoving || m_bRotating) &&
        g_pAppBase->m_pCampaign->m_nHexGridSize <= 0)
    {
        m_pCreature->GetCGameObject_AI()->ClearAllActions();
    }

    m_bScriptedMove = FALSE;
    m_bMoving = FALSE;
    m_bRotating = FALSE;
    m_fMoveDistance = 0.0f;
    m_fRotateDistance = 0.0f;
    m_bMovingToPosition = FALSE;
    m_nMoveDirection = 0;
    m_nRotateDirection = 0;
    m_nMoveTime = 0;
    if (m_nCombatSpeed >= 0 || m_pCreature->GetStatus(STATUS_NO_COMBAT_WALK))
    {
        m_pCreature->SetStatus(STATUS_NO_COMBAT_WALK, FALSE, (unsigned int)-1, 2.0f);
    }
    m_nCombatSpeed = -1;

    if (m_pCreature->m_bCombatAITargetted)
    {
        m_pCreature->m_bCombatAITargetted = FALSE;
        m_pCreature->m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
}

// TODO 0x00437DE0 CCombatAI::CanExecuteMove(int)

// PC 0x00437F20
void CCombatAI::ResetCombatAnimation()
{
    if (!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
        m_pCreature->m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
}

// PC 0x00437F50
void CCombatAI::CleanAvoidStates()
{
    for (int nState = 0; nState < COMBATAI_NUM_AVOID_STATES; nState++)
    {
        m_abAvoidCombatState[nState] = FALSE;
    }
}

// PC 0x00437F70
int CCombatAI::SetAvoidState(int nState, int bAvoid)
{
    if (nState >= 0 && nState < COMBATAI_NUM_AVOID_STATES)
    {
        m_abAvoidCombatState[nState] = bAvoid;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00437FA0
int CCombatAI::GetAvoidCombatState(int nState)
{
    if (nState >= 0 && nState < COMBATAI_NUM_AVOID_STATES)
    {
        return m_abAvoidCombatState[nState];
    }
    return FALSE;
}

// TODO 0x00437FC0 CCombatAI::GetMoveMinRange(int,

// TODO 0x00438040 CCombatAI::GetMoveMaxRange(int,

// TODO 0x00438130 CCombatAIQueue::CheckClearEvasion(CCreature*,

// TODO 0x00438210 CCombatAIQueue::ValidOrientation(CCreature*)

// PC 0x004382F0
BOOL CCombatAI::GetNeutralStatus(unsigned short nStatus)
{
    return m_cNeutralStatusList.HasStatus(nStatus);
}

// PC 0x00438300
unsigned long CCombatAI::GetNeutralStatusFlag(unsigned short nStatus)
{
    return m_cNeutralStatusList.GetStatus(nStatus)->m_nFlag;
}

// PC 0x00438320
void CCombatAI::ClearNeutralStatus()
{
    m_cNeutralStatusList.ClearAllStatuses(FALSE);
}

// PC 0x004385B0
int CCombatAIQueue::GetMove(int nIndex)
{
    if (nIndex > -1 && nIndex < m_lElements.num)
    {
        return m_lElements[nIndex].m_nMove;
    }
    return -1;
}

// PC 0x00438600
int CCombatAIQueue::GetType(int nIndex)
{
    if (nIndex > -1 && nIndex < m_lElements.num)
    {
        return m_lElements[nIndex].m_nType;
    }
    return -1;
}

// TODO 0x00438650 CCombatAI::CheckLineOfSight()

// TODO 0x00438780 CCombatAI::GetClosestCreature(float)

// PC 0x004388D0
BOOL CCombatAI::GetIdle()
{
    if (IAmBeingDamaged() == TRUE)
    {
        m_pCreature->m_nCombatModeTimer = 0;
        m_nCombatAIState = COMBATAI_STATE_NONE;
    }

    if (m_pCreature->m_nCombatModeTimer > 0 && m_nCombatAIState == COMBATAI_STATE_IDLE)
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x00438930 CCombatAI::WaitForScriptedMoveReorientation()

// TODO 0x00438A00 CCombatAI::SetDamageRanges()

// PC 0x00438EB0
BOOL CCombatAI::GetIsMoving(int bIncludeRotate)
{
    if (bIncludeRotate && IAmBeingDamaged() && !m_pCreature->m_bCombatAITargetted)
    {
        CleanMovementVariables();
    }

    if (m_bMoving || m_bRotating)
    {
        return TRUE;
    }
    return FALSE;
}

// TODO 0x00438F10 CCombatAI::VerifyFocusMode()

// PC 0x00439030
void CCombatAIQueue::AddElement(int nMove, int nType, int nTarget, int nInput, int bSent, int nFlags)
{
    CCombatAIElement cElement;
    cElement.m_nMove = nMove;
    cElement.m_nType = nType;
    cElement.m_nTarget = nTarget;
    cElement.m_nInput = nInput;
    cElement.m_bSent = bSent;
    cElement.m_nFlags = nFlags;
    m_lElements.Add(cElement);
}

// PC 0x00439090
void CCombatAIQueue::RemoveAllOfType(int nType)
{
    int nIndex = 0;
    while (nIndex < m_lElements.num)
    {
        if (m_lElements[nIndex].m_nType == nType)
        {
            m_lElements.DelIndex(nIndex);
        }
        else
        {
            nIndex++;
        }
    }
}

// PC 0x004390F0
void CCombatAIQueue::CleanCombatQueue()
{
    while (m_lElements.num > COMBATAI_QUEUE_LENGTH)
    {
        m_lElements.DelIndex(0);
    }
}

// TODO 0x00439110 CCombatAIQueue::CalculateDesiredPosition(CCreature*)

// PC 0x00439580
void CCombatAI::SetNeutralStatus(unsigned short nStatus, int bSet, unsigned int nFlag)
{
    BOOL bFlag = FALSE;
    if (nFlag != (unsigned int)-1)
    {
        bFlag = TRUE;
    }

    if (bSet)
    {
        if (!m_cNeutralStatusList.HasStatus(nStatus) || (bFlag && !m_cNeutralStatusList.HasStatus(nStatus, nFlag)))
        {
            m_cNeutralStatusList.AddStatus(nStatus, (unsigned long)-1, nFlag, FALSE);
        }
    }
    else if (bFlag)
    {
        m_cNeutralStatusList.RemoveStatus(nStatus, nFlag, TRUE, FALSE);
    }
    else
    {
        m_cNeutralStatusList.RemoveStatus(nStatus, FALSE, TRUE);
    }
}

// PC 0x00439620
CCombatAIQueue::CCombatAIQueue()
{
    m_lElements.Allocate(COMBATAI_QUEUE_ALLOCATE);
    m_nReserved20 = 0;
}

// TODO 0x00439670 CCombatAI::Init()

// PC 0x00439750
void CCombatAI::Reset()
{
    CCreature* pCreature = m_pCreature;
    if (!pCreature->m_bCombatAITargetted)
    {
        if (pCreature != NULL && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN))
        {
            CleanMovementVariables();
        }
        Init();
    }
}

// TODO 0x004397A0 CCombatAI::SetAttackPattern(int)

// TODO 0x00439880 CCombatAI::SetInitialProbabilities()

// TODO 0x00439D90 CCombatAI::UpdateProbabilities(float*)

// TODO 0x0043A2A0 CCombatAI::DoAttack(int)

// TODO 0x0043AC10 CCombatAI::DoEvasion(int)

// TODO 0x0043AD00 CCombatAI::DoHeal()

// TODO 0x0043AE50 CCombatAI::DoSwitchStyle()

// TODO 0x0043B0A0 range

// TODO 0x0043B130 CCombatAI::MoveToPosition(Vector,

// TODO 0x0043B190 CCombatAI::MoveAway(float)

// TODO 0x0043B220 CCombatAI::MoveCloser(float)

// TODO 0x0043B320 CCombatAI::Rotate(float,

// TODO 0x0043B3D0 CCombatAI::FleeFromClosestCreature()

// TODO 0x0043B760 CCombatAI::MoveAwayFromClosestCreature()

// TODO 0x0043BA20 CCombatAI::ShouldMoveToPowerUp()

// TODO 0x0043BC00 CCombatAI::WithinTargetRange()

// TODO 0x0043BD30 CCombatAI::AvoidObstacle()

// TODO 0x0043BFD0 CCombatAI::OpponentChanged()

// TODO 0x0043C0D0 CCombatAIQueue::VerifyNextMovePosition(CCreature*)

// TODO 0x0043C570 CCombatAI::~CCombatAI()

// TODO 0x0043C680 CCombatAI::GetStateProbabilities(float*)

// TODO 0x0043C870 CCombatAI::DoBlock(int)

// TODO 0x0043CB00 CCombatAI::DoMove()

// TODO 0x0043CD50 CCombatAI::DoIdle()

// TODO 0x0043CEC0 CCombatAI::CheckAdvancedEvasionRules()

// TODO 0x0043D180 CCombatAI::HandleReflexiveNonTargetCombat()

// TODO 0x0043D220 CCombatAI::UpdateCombatPosition(float)

// TODO 0x0043D7B0 CCombatAI::CCombatAI()

// PC 0x0043DA20
int CCombatAI::SelectState()
{
    float afCDF[COMBATAI_NUM_STATES];
    GetStateProbabilities(m_afStateProbabilities);
    BuildCDF(m_afStateProbabilities, afCDF, COMBATAI_NUM_STATES);
    return SelectIndexUsingCDF(afCDF, COMBATAI_NUM_STATES);
}

// TODO 0x0043DA60 CCombatAI::FindAttackingMoves()

// PC 0x0043DD90
void CCombatAI::Initialize(CObjectId oidCreature)
{
    Init();
    SetCreatureVariables(oidCreature, 0, FALSE);
    UpdateCreatureRankVariables();
    SetInitialProbabilities();
    SetDamageRanges();
    FindAttackingMoves();
}

// TODO 0x0043DDE0 CCombatAI::TakeCombatDecision()

// TODO 0x0043DF70 CCombatAIQueue::CanQueueMove(CCreature*)

// TODO 0x0043E280 CCombatAIQueue::SendNextElementToCombatAnimationSystem(CCreature*)

// TODO 0x0043E7E0 CCombatAI::ReactToTargetCombo()

// TODO 0x0043EB20 CCombatAI::HandleReflexiveTargetCombat()

// TODO 0x0043EFA0 CCombatAI::HandleReflexiveBGCombat()
