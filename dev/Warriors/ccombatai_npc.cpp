///////////////////////////////////////////////////////////////////////////////
//  ccombatai_npc.cpp
//
//  The combat decisions of the creatures that are not the player.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "exoresman.h"
#include "ccombatai_npc.h"
#include "cstatuslist.h"
#include "cgameobject_ai.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreatureappearance.h"
#include "crules.h"
#include "ccombat.h"
#include "ccombatanimation.h"
#include "CCreature.h"
#include "cgameoptions.h"
#include "ccutscenemoves.h"
#include "cgameobject.h"
#include "cstyledescriptor.h"
#include "carea.h"
#include "ccombataiqueue.h"
#include "cplayercreature.h"
#include "ccollisionmesh.h"
#include "ccrusteffect.h"
#include "ccombatdamage.h"
#include "cgroundpile.h"
#include "../Aurora/aurcamera.h"

// How far a creature goes for a power up
#define POWERUP_RANGE           20.0f

// The intelligence levels of rank.2da (the flags of STATUS_ATTACK_OPENING)
#define COMBATAI_INTELLIGENCE_LOW       3
#define COMBATAI_INTELLIGENCE_MEDIUM    2
#define COMBATAI_INTELLIGENCE_HIGH      1

// The bands GetDamageRange sorts an amount of damage into
#define COMBATAI_DAMAGE_RANGE_LOW       0
#define COMBATAI_DAMAGE_RANGE_MEDIUM    1
#define COMBATAI_DAMAGE_RANGE_HIGH      2
#define COMBATAI_DAMAGE_RANGE_COMBO     3
#define COMBATAI_DAMAGE_RANGES          4

// The states of the combat AI
#define COMBATAI_STATE_ATTACK           0
#define COMBATAI_STATE_BLOCK            1
#define COMBATAI_STATE_HEAL             2
#define COMBATAI_STATE_MOVE             3
#define COMBATAI_STATE_SWITCHSTYLE      4
#define COMBATAI_STATE_IDLE             5
// Columns of rank.2da
#define RANK_COLUMN_BOSS                1
#define RANK_COLUMN_FOCUSMODE           2
#define RANK_COLUMN_EVASION             3
#define RANK_COLUMN_BOSSEFFECTS         4
#define RANK_COLUMN_INTELLIGENCE        5
#define RANK_COLUMN_SLAMCHANCE          6
#define RANK_COLUMN_USEADVANCEDEVASION  7
#define RANK_COLUMN_AAABLOCKCHANCE      8

// The columns of attackpatterns.2da: the label, then the moves
#define ATTACKPATTERNS_NUM_COLUMNS      11
// combataiprob.2da: what a thousand rows are about
#define PROBABILITY_MODIFIER_STATUS     0
#define PROBABILITY_MODIFIER_TARGETSTATUS 1
#define PROBABILITY_MODIFIER_AGGRESSIVENESS 2
#define PROBABILITY_MODIFIER_HEALTH     3
#define PROBABILITY_MODIFIER_RANGE      4
#define PROBABILITY_MODIFIER_TARGETSTYLE 5
// The columns of diffmodify.2da
#define DIFFMODIFY_COLUMN_AIDISTANCEPADDING 11
#define DIFFMODIFY_COLUMN_AGGRESSIVENESS 9
#define DIFFMODIFY_COLUMN_IDLETIME      10
#define COMBATAI_MAX_AGGRESSIVENESS     9

// The columns of spells.2da
#define SPELLS_COLUMN_RANGE             4

// The button combination of a move that evades
#define COMBATAI_INPUT_EVADE            0x101

// The animations of a style are numbered below this
#define COMBAT_MAX_ANIMATION            0xFFFF

// The moves of the combat AI queue
// How far a creature flees
#define COMBATAI_FLEE_RANGE             3.0f

#define COMBATAI_MIN_PROBABILITY        0.05f
#define COMBATAI_AGGRESSIVENESS_SCALE   (1.0f / 9.0f)

#define COMBATAI_MOVE_TO_POSITION       -1
#define COMBATAI_MOVE_CLOSER            0
#define COMBATAI_MOVE_AWAY              1
#define COMBATAI_MOVE_ROTATE_LEFT       2
#define COMBATAI_MOVE_ROTATE_RIGHT      3
#define COMBATAI_CAMERA_DISTANCE        3.0f
const float READY_ANIMATION_DEFAULT_BLEND = -1.0f;
#define COMBATAI_NUM_AVOID_STATES       6
#define COMBATAI_NUM_STATES             6
#define COMBATAI_NUM_DAMAGE_RANGES      4
#define COMBATAI_QUEUE_LENGTH           10
#define COMBATAI_QUEUE_ALLOCATE         5

// The types of the elements of the combat AI queue
#define COMBATAI_ELEMENT_MOVE           0
#define COMBATAI_ELEMENT_BLOCK          1
#define COMBATAI_ELEMENT_IDLE           2
#define COMBATAI_ELEMENT_HEAL           3
#define COMBATAI_ELEMENT_ATTACK         5

// The animation types on the advanced animation queue
#define COMBAT_ANIM_TYPE_ATTACK         0
#define COMBAT_ANIM_TYPE_BLOCK          2
#define COMBAT_ANIM_TYPE_KNOCKBACK      10
#define COMBAT_ANIM_TYPE_EVADE          11
#define COMBAT_ANIM_TYPE_IDLE           12
#define COMBAT_ANIM_TYPE_BLOCK_HIT      13

// The directions of an evasion
#define COMBATAI_EVADE_FORWARD          -1
#define COMBATAI_EVADE_BACK             -2
#define COMBATAI_EVADE_LEFT             -3
#define COMBATAI_EVADE_RIGHT            -4

// The evasion animations
#define ANIMATION_EVADE_FORWARD         87
#define ANIMATION_EVADE_BACK            89
#define ANIMATION_EVADE_RIGHT           90
#define ANIMATION_EVADE_LEFT            91
#define ANIMATION_EVADE_FORWARD_LONG    183
#define ANIMATION_TAUNT                 102
#define ANIMATION_BLOCK                 74
#define ANIMATION_IDLE_READY            111
#define ANIMATION_IDLE_WOUNDED          116

// The AI move types of animation moves (aimovetype of the *as.2da tables)
#define AIMOVETYPE_ATTACK_QUICK         11
#define AIMOVETYPE_ATTACK_POWER         12
#define AIMOVETYPE_ATTACK_AREA          13
#define AIMOVETYPE_CHI                  17

// The favored moves the AI looks up
#define COMBATAI_MAX_FAVORED_MOVES      10

// The type of a style group (stylesuperlist.2da) that costs chi
#define STYLE_TYPE_MAGIC                2

// The status of a creature thrown back by a hit
#define STATUS_KNOCKED_BACK             24

// The statuses of a creature that changes its style and of one the camera moves to
#define STATUS_STYLE_SWITCHING          34
#define STATUS_CAMERA_TRANSITION        63

// The damage types of GetLastDamageAmountByType (DAMAGE_TYPE_ in nwscript)
#define DAMAGE_TYPE_HEALTH              0
#define DAMAGE_TYPE_CHI                 1

// The status of a creature that runs from its enemies
#define STATUS_AFRAID                   2

// The status of a creature that idles wounded
#define STATUS_WOUNDED                  50

// The most styles the combat AI chooses between
#define COMBATAI_MAX_STYLE_CHOICES      10

// rand() scaled to [0, 1]
#define RAND_SCALE                      (1.0f / RAND_MAX)

// Set while a script holds every creature in its style
BOOL bLockStyle;

// PC 0x00439620
CCombatAIQueue::CCombatAIQueue()
{
    m_lElements.Allocate(COMBATAI_QUEUE_ALLOCATE);
    m_bClearEvasion = FALSE;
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

// PC 0x0043D7B0
CCombatAI::CCombatAI()
{
    srand((unsigned int)time(NULL));
    m_pCreature = NULL;
    m_pTarget = NULL;
    m_bInitial = FALSE;
    m_lHealAnimations.Add(127);
    m_lIdleAnimations.Add(111);
    m_nDamageRangeLow = 0;
    m_nDamageRangeHigh = 0;
    m_pCombatQueue = new CCombatAIQueue();
    m_bRotating = FALSE;
    m_bMoving = FALSE;
    m_anFavoredInputs[0] = -1;
    m_anFavoredInputs[1] = 1;
    m_anFavoredInputs[2] = 0x100;
    m_anFavoredInputs[3] = COMBATAI_INPUT_EVADE;
    m_bScriptedMove = FALSE;
    m_bMovingToPosition = FALSE;
    m_nMoveDirection = 0;
    m_nRotateDirection = 0;
    m_nMoveTime = 0;
    m_nRecoveryTime = 0;
    m_nAggressiveness = 5;
    m_fMinAttackRange = 0.0f;
    m_fMaxAttackRange = 0.0f;
    m_nForcedState = 0;
    m_bStatusChanged = FALSE;
    m_fTargetDistance = 0.0f;
    m_bCheckChi = FALSE;
    m_nChiThreshold = 0;
    m_fReactionDelay = (rand() % 60 + 60.0f) * 0.01f;
    m_bAvoidObstacle = 0;
    m_nCombatSpeed = MOVESPEED_DEFAULT;
    m_nBlockTime = 0;
    m_bFastBlockDisabled = FALSE;
    m_bFastAttackDisabled = FALSE;
    m_bCheckLineOfSight = FALSE;
    m_bBoss = FALSE;
    m_bFocusMode = FALSE;
    m_nEvasion = 0;
    m_bBossEffects = FALSE;
    m_nAdvancedEvasionChance = 0;
    m_nTurnFrames = 0;
    m_nIntelligence = COMBATAI_INTELLIGENCE_LOW;
    m_nSlamChance = 100;
    m_nAAABlockChance = 100;
    CleanAvoidStates();
}

// PC 0x0043C570
CCombatAI::~CCombatAI()
{
    if (m_pCombatQueue != NULL)
    {
        delete m_pCombatQueue;
        m_pCombatQueue = NULL;
    }
}

// PC 0x00439670
void CCombatAI::Init()
{
    m_pTarget = NULL;
    m_bInitial = FALSE;
    m_nDamageRangeLow = 0;
    m_nDamageRangeHigh = 0;
    m_bRotating = FALSE;
    m_bMoving = FALSE;
    m_bScriptedMove = FALSE;
    m_bMovingToPosition = FALSE;
    m_nMoveDirection = 0;
    m_nRotateDirection = 0;
    m_nMoveTime = 0;
    m_nRecoveryTime = 0;
    m_nAggressiveness = 5;
    m_fMinAttackRange = 0.0f;
    m_fMaxAttackRange = 0.0f;
    m_bStatusChanged = FALSE;
    m_fTargetDistance = 0.0f;
    m_bAvoidObstacle = 0;
    m_nAttackPatternCount = 0;
    m_nAttackPatternIndex = 0;
    m_bCheckChi = FALSE;
    m_nChiThreshold = 0;
    m_bFastBlockDisabled = FALSE;
    m_bFastAttackDisabled = FALSE;
    m_bCheckLineOfSight = FALSE;
    m_fReactionDelay = ((float)(rand() % 60) + 60.0f) * 0.01f;
    m_nCombatSpeed = MOVESPEED_DEFAULT;
    if (m_pCombatQueue != NULL)
    {
        m_pCombatQueue->RemoveAll();
    }
}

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

// PC 0x00439750
void CCombatAI::Reset()
{
    if (!m_pCreature->m_bCombatAITargetted)
    {
        CCreature* pCreature = m_pCreature;
        if (pCreature != NULL && !pCreature->GetIsStunnedOrKnockedDown())
        {
            CleanMovementVariables();
        }
        Init();
    }
}

// PC 0x00436A60
BOOL CCombatAI::SetCreatureVariables(CObjectId oidCreature, CObjectId oidTarget, BOOL bInitial)
{
    CGameObject* pCreatureObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pCreatureObject != NULL && pCreatureObject->AsCCreature() != NULL)
    {
        m_pCreature = pCreatureObject->AsCCreature();
        CGameObject* pTargetObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pTargetObject != NULL && pTargetObject->AsCCreature() != NULL)
        {
            m_pTarget = pTargetObject->AsCCreature();
            m_bInitial = bInitial;

            Vector vDistance = m_pCreature->m_cPositional.m_vPosition - m_pTarget->m_cPositional.m_vPosition;
            m_fTargetDistance = fastmag(vDistance) - m_pCreature->GetPersonalSpace() - m_pTarget->GetPersonalSpace();
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00436B50
void CCombatAI::UpdateCreatureRankVariables()
{
    if (m_pCreature != NULL)
    {
        C2DA* pRank = g_pRules->Get2DArrays()->Get2DA(TWODA_RANK);
        int nRank = m_pCreature->GetRank();
        pRank->GetINTEntry(nRank, RANK_COLUMN_BOSS, &m_bBoss);
        pRank->GetINTEntry(nRank, RANK_COLUMN_FOCUSMODE, &m_bFocusMode);
        pRank->GetINTEntry(nRank, RANK_COLUMN_EVASION, &m_nEvasion);
        pRank->GetINTEntry(nRank, RANK_COLUMN_BOSSEFFECTS, &m_bBossEffects);
        pRank->GetINTEntry(nRank, RANK_COLUMN_INTELLIGENCE, &m_nIntelligence);
        pRank->GetINTEntry(nRank, RANK_COLUMN_SLAMCHANCE, &m_nSlamChance);
        pRank->GetINTEntry(nRank, RANK_COLUMN_USEADVANCEDEVASION, &m_nAdvancedEvasionChance);
        pRank->GetINTEntry(nRank, RANK_COLUMN_AAABLOCKCHANCE, &m_nAAABlockChance);
    }
}

// PC 0x004397A0
BOOL CCombatAI::SetAttackPattern(int nPattern)
{
    int nMove = 0;
    BOOL bResult = TRUE;
    C2DA* pAttackPatterns = g_pRules->Get2DArrays()->GetAttackPatternsTable();
    m_lAttackPattern.num = 0;
    if (nPattern > 0 && nPattern < pAttackPatterns->GetNumRows())
    {
        m_nAttackPattern = nPattern;
        for (int nColumn = 1; nColumn < ATTACKPATTERNS_NUM_COLUMNS; nColumn++)
        {
            if (pAttackPatterns->GetINTEntry(m_nAttackPattern, nColumn, &nMove))
            {
                if (nMove <= 0)
                {
                    break;
                }
                m_lAttackPattern.Add(nMove);
            }
        }
    }
    else
    {
        m_nAttackPattern = 0;
        bResult = FALSE;
    }
    m_nAttackPatternCount = 0;
    m_nAttackPatternIndex = 0;
    return bResult;
}

// PC 0x00436C30
void CCombatAI::NormalizeProbabilities(int nCount, float* pfProbabilities)
{
    float fTotal = 0.0f;
    int nIndex;
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        fTotal += pfProbabilities[nIndex];
    }

    if (fTotal < 0.999f || fTotal > 1.001f)
    {
        if (fTotal <= 0.0001f)
        {
            for (nIndex = 0; nIndex < nCount; nIndex++)
            {
                pfProbabilities[nIndex] = 1.0f / nCount;
            }
        }
        else
        {

            for (nIndex = 0; nIndex < nCount; nIndex++)
            {
                pfProbabilities[nIndex] *= (1.0f / fTotal);
            }
        }
    }
}

// PC 0x00436D40
void CCombatAI::NormalizeModifiers(int nCount, float* pfModifiers)
{
    float fPositive = 0.0f;
    float fNegative = 0.0f;
    int nIndex;
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (pfModifiers[nIndex] > 0.0f)
        {
            fPositive += pfModifiers[nIndex];
        }
        else if (pfModifiers[nIndex] < 0.0f)
        {
            fNegative += pfModifiers[nIndex];
        }
    }

    if (fPositive == 0.0f || fNegative == 0.0f)
    {
        for (nIndex = 0; nIndex < nCount; nIndex++)
        {
            pfModifiers[nIndex] = 0.0f;
        }
        return;
    }

    if (fPositive == -fNegative)
    {
        return;
    }

    float fPositiveMax = 100.0f;
    float fNegativeMax = -100.0f;
    if (fNegative < -100.0f && fPositive > 100.0f)
    {
        fPositiveMax = 100.0f;
        fNegativeMax = -100.0f;
    }
    else
    {
        if (fNegative >= -100.0f && (fPositive > 100.0f || -fNegative > fPositive))
        {
            fPositiveMax = -fNegative;
            fNegativeMax = fNegative;
        }
        if ((fNegative < -100.0f && fPositive <= 100.0f) ||
            (fNegative >= -100.0f && fPositive <= 100.0f && -fNegative < fPositive))
        {
            fPositiveMax = fPositive;
            fNegativeMax = -fPositive;
        }
    }

    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (pfModifiers[nIndex] < 0.0f)
        {
            pfModifiers[nIndex] = pfModifiers[nIndex] / fNegative * fNegativeMax;
        }
    }
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (pfModifiers[nIndex] > 0.0f)
        {
            pfModifiers[nIndex] = pfModifiers[nIndex] / fPositive * fPositiveMax;
        }
    }
}

// PC 0x00439880
void CCombatAI::SetInitialProbabilities()
{
    C2DA* pTable = g_pRules->Get2DArrays()->GetCombatAITemplate();
    int nRow = 0;
    BOOL bFound = FALSE;
    if (m_pCreature->GetUseDefaultStyleAI())
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        if (pStyleTree)
        {
            nRow = pStyleTree->m_pStyleGroups[m_pCreature->GetCurrentStyle()].m_nDefaultCombatAI;
        }
        if (nRow != 0)
        {
            pTable->GetFLOATEntry(nRow, "ProbAttack", &m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK]);
            pTable->GetFLOATEntry(nRow, "ProbBlock", &m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK]);
            pTable->GetFLOATEntry(nRow, "ProbHeal", &m_afBaseProbabilities[COMBAT_PROBABILITY_HEAL]);
            pTable->GetFLOATEntry(nRow, "ProbMove", &m_afBaseProbabilities[COMBAT_PROBABILITY_MOVE]);
            pTable->GetFLOATEntry(nRow, "ProbSwitchStyle", &m_afBaseProbabilities[COMBAT_PROBABILITY_SWITCH]);
            pTable->GetFLOATEntry(nRow, "ProbIdle", &m_afBaseProbabilities[COMBAT_PROBABILITY_IDLE]);
            pTable->GetINTEntry(nRow, "Aggressiveness", &m_nAggressiveness);
            if (m_nAggressiveness < 0)
            {
                m_nAggressiveness = 0;
            }
            else if (m_nAggressiveness > COMBATAI_MAX_AGGRESSIVENESS)
            {
                m_nAggressiveness = COMBATAI_MAX_AGGRESSIVENESS;
            }
            pTable->GetINTEntry(nRow, "RecoveryTime", &m_nRecoveryTime);
            bFound = TRUE;
        }
    }
    else
    {
        if (m_pCreature->GetCombatTemplate() != 0)
        {
            nRow = m_pCreature->GetCombatTemplate();
            pTable->GetFLOATEntry(nRow, "ProbAttack", &m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK]);
            pTable->GetFLOATEntry(nRow, "ProbBlock", &m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK]);
            pTable->GetFLOATEntry(nRow, "ProbHeal", &m_afBaseProbabilities[COMBAT_PROBABILITY_HEAL]);
            pTable->GetFLOATEntry(nRow, "ProbMove", &m_afBaseProbabilities[COMBAT_PROBABILITY_MOVE]);
            pTable->GetFLOATEntry(nRow, "ProbSwitchStyle", &m_afBaseProbabilities[COMBAT_PROBABILITY_SWITCH]);
            pTable->GetFLOATEntry(nRow, "ProbIdle", &m_afBaseProbabilities[COMBAT_PROBABILITY_IDLE]);
            pTable->GetINTEntry(nRow, "Aggressiveness", &m_nAggressiveness);
            if (m_nAggressiveness < 0)
            {
                m_nAggressiveness = 0;
            }
            else if (m_nAggressiveness > COMBATAI_MAX_AGGRESSIVENESS)
            {
                m_nAggressiveness = COMBATAI_MAX_AGGRESSIVENESS;
            }
            pTable->GetINTEntry(nRow, "RecoveryTime", &m_nRecoveryTime);
            bFound = TRUE;
        }
    }
    if (!bFound)
    {
        m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_ATTACK];
        m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_BLOCK];
        m_afBaseProbabilities[COMBAT_PROBABILITY_HEAL] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_HEAL];
        m_afBaseProbabilities[COMBAT_PROBABILITY_MOVE] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_MOVE];
        m_afBaseProbabilities[COMBAT_PROBABILITY_SWITCH] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_SWITCH];
        m_afBaseProbabilities[COMBAT_PROBABILITY_IDLE] = m_pCreature->m_pCombatProbabilities[COMBAT_PROBABILITY_IDLE];
        m_nAggressiveness = m_pCreature->m_nAggressiveness;
        m_nRecoveryTime = m_pCreature->GetRecoveryTime();
    }
    NormalizeProbabilities(COMBATAI_NUM_STATES, m_afBaseProbabilities);
    GetCombatQueue()->RemoveAll();

    int nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
    int nModifier = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_DIFFMODIFY)->GetINTEntry(nDifficulty, DIFFMODIFY_COLUMN_AGGRESSIVENESS, &nModifier);
    m_nAggressiveness += nModifier;
    m_nAggressiveness = min(m_nAggressiveness, COMBATAI_MAX_AGGRESSIVENESS);
    m_nAggressiveness = max(m_nAggressiveness, 0);
}

// PC 0x0043DDE0
void CCombatAI::TakeCombatDecision()
{
    if (m_pCreature == NULL || m_pTarget == NULL)
    {
        return;
    }
    if (m_nForcedState == 0)
    {
        BOOL bPatternDone = FALSE;
        int nDuration = 0;
        if (m_nAttackPattern > 0 && m_bInitial == TRUE && m_lAttackPattern.num > 0)
        {
            if (m_nAttackPatternCount < m_lAttackPattern[m_nAttackPatternIndex])
            {
                m_nAttackPatternCount++;
            }
            else
            {
                m_nAttackPatternCount = 0;
                nDuration = m_lAttackPattern[m_nAttackPatternIndex + 1];
                m_nAttackPatternIndex += 2;
                if (m_nAttackPatternIndex >= m_lAttackPattern.num)
                {
                    m_nAttackPatternIndex = 0;
                }
                bPatternDone = TRUE;
            }
        }
        else
        {
            m_nAttackPatternCount = 0;
            m_nAttackPatternIndex = 0;
        }
        if (bPatternDone)
        {
            if (m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK] == 1.0f)
            {
                DoBlock(TRUE);
            }
            else
            {
                InsertPatternIdle(nDuration);
            }
        }
        else
        {
            switch (SelectState())
            {
            case COMBATAI_STATE_IDLE:
                DoIdle();
                break;
            case COMBATAI_STATE_ATTACK:
                DoAttack(-1);
                break;
            case COMBATAI_STATE_BLOCK:
                DoBlock(TRUE);
                break;
            case COMBATAI_STATE_HEAL:
                if (m_bInitial == TRUE)
                {
                    DoHeal();
                }
                break;
            case COMBATAI_STATE_MOVE:
                DoMove();
                break;
            case COMBATAI_STATE_SWITCHSTYLE:
                DoSwitchStyle();
                break;
            }
        }
    }
    else
    {
        switch (m_nForcedState)
        {
        case 1:
        case 2:
        case 3:
            DoAttack(-1);
            break;
        case 4:
            DoBlock(TRUE);
            break;
        case 5:
            DoMove();
            break;
        case 6:
            DoIdle();
            break;
        }
    }
}

// PC 0x0043DA20
int CCombatAI::SelectState()
{
    float afCDF[COMBATAI_NUM_STATES];
    GetStateProbabilities(m_afStateProbabilities);
    CalculateCDF(m_afStateProbabilities, afCDF, COMBATAI_NUM_STATES);
    return SelectIndexUsingCDF(afCDF, COMBATAI_NUM_STATES);
}

// PC 0x0043C680
void CCombatAI::GetStateProbabilities(float* pfProbabilities)
{
    int nState;
    for (nState = 0; nState < COMBATAI_NUM_STATES; nState++)
    {
        pfProbabilities[nState] = m_afBaseProbabilities[nState];
    }
    UpdateProbabilities(pfProbabilities);

    if (m_pCreature->GetNumValidStyles() < 2 && pfProbabilities[COMBAT_PROBABILITY_SWITCH] > 0.0)
    {
        if (pfProbabilities[COMBAT_PROBABILITY_ATTACK] <= 0.0f)
        {
            pfProbabilities[COMBAT_PROBABILITY_MOVE] += pfProbabilities[COMBAT_PROBABILITY_SWITCH];
        }
        else
        {
            pfProbabilities[COMBAT_PROBABILITY_ATTACK] += pfProbabilities[COMBAT_PROBABILITY_SWITCH];
        }
        pfProbabilities[COMBAT_PROBABILITY_SWITCH] = 0.0f;
    }

    if (!m_bBoss)
    {
        if (pfProbabilities[COMBAT_PROBABILITY_ATTACK] <= 0.0f)
        {
            pfProbabilities[COMBAT_PROBABILITY_MOVE] += pfProbabilities[COMBAT_PROBABILITY_HEAL];
        }
        else
        {
            pfProbabilities[COMBAT_PROBABILITY_ATTACK] += pfProbabilities[COMBAT_PROBABILITY_HEAL];
        }
        pfProbabilities[COMBAT_PROBABILITY_HEAL] = 0.0f;
    }

    if (!m_bInitial && !m_pCreature->GetIsSelectedHenchman() && !m_bBoss &&
        (m_pTarget->AsCPlayerCreature() == NULL || m_pTarget->AsCPlayerCreature()->GetTargetLock() == TRUE))
    {
        pfProbabilities[COMBAT_PROBABILITY_MOVE] += pfProbabilities[COMBAT_PROBABILITY_HEAL] + pfProbabilities[COMBAT_PROBABILITY_SWITCH];
        pfProbabilities[COMBAT_PROBABILITY_HEAL] = 0.0f;
        pfProbabilities[COMBAT_PROBABILITY_SWITCH] = 0.0f;
        float fIdle = pfProbabilities[COMBAT_PROBABILITY_ATTACK] * 0.6f;
        pfProbabilities[COMBAT_PROBABILITY_IDLE] += fIdle;
        pfProbabilities[COMBAT_PROBABILITY_ATTACK] -= fIdle;
    }

    int nAvoided = 0;
    for (nState = 0; nState < COMBATAI_NUM_AVOID_STATES; nState++)
    {
        if (m_abAvoidCombatState[nState] == TRUE)
        {
            nAvoided++;
        }
    }
    if (nAvoided > 0)
    {
        for (nState = 0; nState < COMBATAI_NUM_AVOID_STATES; nState++)
        {
            if (m_abAvoidCombatState[nState] == TRUE && pfProbabilities[nState] > 0.0f)
            {
                float fShare = pfProbabilities[nState] / (COMBATAI_NUM_AVOID_STATES - nAvoided);
                pfProbabilities[nState] = 0.0f;
                for (int nOther = 0; nOther < COMBATAI_NUM_AVOID_STATES; nOther++)
                {
                    if (m_abAvoidCombatState[nOther] == FALSE)
                    {
                        pfProbabilities[nOther] += fShare;
                    }
                }
            }
        }
    }
}

// PC 0x00439D90
void CCombatAI::UpdateProbabilities(float* pfProbabilities)
{
    float afModifiers[COMBATAI_NUM_STATES] = { 0.0f };
    CProbabilityModifiers* pModifiers = &g_pAppBase->GetCombat()->m_cProbabilityModifiers;
    float fHealth = (float)(int)m_pCreature->m_fHealth / (float)(unsigned int)m_pCreature->GetHealthBase();
    int nTargetStyle = m_pTarget->GetCurrentStyle();
    for (int nState = 0; nState <= PROBABILITY_MODIFIER_STATES - 1; nState++)
    {
        int nRows = (pModifiers->m_lModifiers[nState].num + 1) / 7;
        for (int nRow = 0; nRow < nRows; nRow++)
        {
            BOOL bApplies = FALSE;
            switch (nState)
            {
                case PROBABILITY_MODIFIER_STATUS:
                    if (m_pCreature->GetStatus((unsigned short)nRow) == TRUE)
                    {
                        bApplies = TRUE;
                    }
                    break;
                case PROBABILITY_MODIFIER_TARGETSTATUS:
                    if (m_pTarget->GetStatus((unsigned short)nRow) == TRUE)
                    {
                        bApplies = TRUE;
                    }
                    break;
                case PROBABILITY_MODIFIER_AGGRESSIVENESS:
                    if (m_nAggressiveness == nRow)
                    {
                        bApplies = TRUE;
                    }
                    break;
                case PROBABILITY_MODIFIER_HEALTH:
                {
                    float fUpper = (nRow + 1) * 20.0f;
                    fUpper *= 0.01f;
                    if (fUpper - 0.2f < fHealth && fHealth <= fUpper)
                    {
                        bApplies = TRUE;
                    }
                    break;
                }
                case PROBABILITY_MODIFIER_RANGE:
                    if (nRow == 0)
                    {
                        if (m_fTargetDistance <= 0.5f)
                        {
                            bApplies = TRUE;
                        }
                    }
                    else if (nRow == 1)
                    {
                        if (m_fTargetDistance <= 1.0f && m_fTargetDistance > 0.5f)
                        {
                            bApplies = TRUE;
                        }
                    }
                    else if (nRow == 2)
                    {
                        if (m_fTargetDistance <= 2.0f && m_fTargetDistance > 1.0f)
                        {
                            bApplies = TRUE;
                        }
                    }
                    else if (nRow == 3)
                    {
                        if (m_fTargetDistance <= 3.0f && m_fTargetDistance > 2.0f)
                        {
                            bApplies = TRUE;
                        }
                    }
                    break;
                case 5:
                    if (nTargetStyle == (unsigned short)nRow)
                    {
                        bApplies = TRUE;
                    }
                    break;
            }
            if (bApplies)
            {
                int nPriority = pModifiers->GetModifierPriority(nState, nRow);
                for (int nTarget = 0; nTarget < COMBATAI_NUM_STATES; nTarget++)
                {
                    int nProbability = pModifiers->GetModifierProbability(nState, nTarget, nRow);
                    if (nPriority)
                    {
                        afModifiers[nTarget] += (float)nProbability;
                    }
                    else
                    {
                        afModifiers[nTarget] = (float)nProbability;
                    }
                }
                if (nPriority == 0)
                {
                    if (m_bStatusChanged)
                    {
                        m_bMovingToPosition = FALSE;
                        m_nMoveDirection = 0;
                        m_nRotateDirection = 0;
                        m_nMoveTime = 0;
                        m_pCombatQueue->RemoveAll();
                    }
                    break;
                }
            }
        }
    }
    NormalizeModifiers(COMBATAI_NUM_STATES, afModifiers);
    float fTaken = 0.0f;
    if (afModifiers[COMBAT_PROBABILITY_ATTACK] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_ATTACK] * (afModifiers[COMBAT_PROBABILITY_ATTACK] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_ATTACK], fTake);
        pfProbabilities[COMBAT_PROBABILITY_ATTACK] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_BLOCK] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_BLOCK] * (afModifiers[COMBAT_PROBABILITY_BLOCK] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_BLOCK], fTake);
        pfProbabilities[COMBAT_PROBABILITY_BLOCK] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_HEAL] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_HEAL] * (afModifiers[COMBAT_PROBABILITY_HEAL] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_HEAL], fTake);
        pfProbabilities[COMBAT_PROBABILITY_HEAL] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_MOVE] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_MOVE] * (afModifiers[COMBAT_PROBABILITY_MOVE] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_MOVE], fTake);
        pfProbabilities[COMBAT_PROBABILITY_MOVE] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_SWITCH] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_SWITCH] * (afModifiers[COMBAT_PROBABILITY_SWITCH] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_SWITCH], fTake);
        pfProbabilities[COMBAT_PROBABILITY_SWITCH] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_IDLE] < 0.0f)
    {
        float fTake = pfProbabilities[COMBAT_PROBABILITY_IDLE] * (afModifiers[COMBAT_PROBABILITY_IDLE] * -0.01f);
        fTake = min(pfProbabilities[COMBAT_PROBABILITY_IDLE], fTake);
        pfProbabilities[COMBAT_PROBABILITY_IDLE] -= fTake;
        fTaken += fTake;
    }
    if (afModifiers[COMBAT_PROBABILITY_ATTACK] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_ATTACK] += fTaken * (afModifiers[COMBAT_PROBABILITY_ATTACK] * 0.01f);
    }
    if (afModifiers[COMBAT_PROBABILITY_BLOCK] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_BLOCK] += fTaken * (afModifiers[COMBAT_PROBABILITY_BLOCK] * 0.01f);
    }
    if (afModifiers[COMBAT_PROBABILITY_HEAL] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_HEAL] += fTaken * (afModifiers[COMBAT_PROBABILITY_HEAL] * 0.01f);
    }
    if (afModifiers[COMBAT_PROBABILITY_MOVE] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_MOVE] += fTaken * (afModifiers[COMBAT_PROBABILITY_MOVE] * 0.01f);
    }
    if (afModifiers[COMBAT_PROBABILITY_SWITCH] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_SWITCH] += fTaken * (afModifiers[COMBAT_PROBABILITY_SWITCH] * 0.01f);
    }
    if (afModifiers[COMBAT_PROBABILITY_IDLE] > 0.0f)
    {
        pfProbabilities[COMBAT_PROBABILITY_IDLE] += fTaken * (afModifiers[COMBAT_PROBABILITY_IDLE] * 0.01f);
    }
    NormalizeProbabilities(COMBATAI_NUM_STATES, pfProbabilities);
}

void CCombatAI::CleanReflexMovementVariables()
{
    m_bMovingToPosition = FALSE;
    m_nMoveDirection = 0;
    m_nRotateDirection = 0;
    m_nMoveTime = 0;
}

// PC 0x00437110
int CCombatAI::DoFavoredMoveLookup(unsigned long nFavored)
{
    if (nFavored <= 0 || nFavored > COMBATAI_MAX_FAVORED_MOVES)
    {
        return -1;
    }
    int nMoves = 0;
    int nResult = -1;
    unsigned int nStyle = m_pCreature->GetCurrentStyle();
    int nInput = m_anFavoredInputs[nFavored];
    CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
    BOOL bBoss = m_bBoss;
    int anMoves[COMBATAI_MAX_FAVORED_MOVES];
    for (int nMove = 0; nMove < pStyleTree->GetStyleStorage(nStyle)->m_nNumMoves; nMove++)
    {
        int nAnimation = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation;
        if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
        {
            nAnimation += pStyleTree->m_pSharedAnimStorage->m_nNumMoves;
        }
        int nType = g_pAppBase->GetCombat()->GetMoveAIMoveType(nAnimation, nStyle);
        if (nType == AIMOVETYPE_ATTACK_QUICK || nType == AIMOVETYPE_ATTACK_POWER ||
            nType == AIMOVETYPE_ATTACK_AREA || nType == AIMOVETYPE_CHI || m_nForcedState)
        {
            if (pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nInput == nInput)
            {
                if (m_bCheckChi)
                {
                    if (nType != AIMOVETYPE_CHI)
                    {
                        if (m_pCreature->GetChi() >= m_nChiThreshold)
                        {
                            anMoves[nMoves++] = nMove;
                        }
                    }
                    else if (m_pCreature->GetChi() < m_nChiThreshold)
                    {
                        anMoves[nMoves++] = nMove;
                    }
                }
                else
                {
                    anMoves[nMoves++] = nMove;
                }
            }
        }
    }
    if (nMoves > 0)
    {
        int nIndex;
        if (bBoss)
        {
            nIndex = nMoves - 1;
        }
        else
        {
            nIndex = rand() % nMoves;
        }
        nResult = anMoves[nIndex];
    }
    return nResult;
}

// PC 0x0043A2A0
BOOL CCombatAI::DoAttack(int nMove)
{
    if (m_pCreature == NULL || m_pTarget == NULL)
    {
        return FALSE;
    }
    CExoArrayList<int>& lPossibleMoves = m_lPossibleMoves;
    lPossibleMoves.RemoveAll(FALSE);
    int nSelected = -1;
    int nFavoredMove;
    int nTry = 0;
    int nRange = 0;
    int nStyle = m_pCreature->GetCurrentStyle();
    if (m_nForcedState == 1)
    {
        nFavoredMove = DoFavoredMoveLookup(1);
    }
    else if (m_nForcedState == 2)
    {
        nFavoredMove = DoFavoredMoveLookup(2);
    }
    else if (m_nForcedState == 3)
    {
        nFavoredMove = DoFavoredMoveLookup(3);
    }
    else if (nMove > 0 && m_pCreature->m_nFavoredMove == 0)
    {
        nFavoredMove = DoFavoredMoveLookup(nMove);
    }
    else
    {
        nFavoredMove = DoFavoredMoveLookup(m_pCreature->m_nFavoredMove);
    }
    do
    {
        if (m_nForcedState)
        {
            lPossibleMoves.Add(nFavoredMove);
        }
        else if (nMove > 0)
        {
            lPossibleMoves.Add(nFavoredMove);
        }
        else if (nFavoredMove != -1)
        {
            lPossibleMoves.Add(nFavoredMove);
        }
        else
        {
            int nRanges = 0;
            int nIndex;
            for (nIndex = 0; nIndex < COMBATAI_NUM_DAMAGE_RANGES; nIndex++)
            {
                if (m_lAttackingMoves[nIndex].num > 0)
                {
                    nRanges++;
                }
            }
            float afProbabilities[COMBATAI_NUM_DAMAGE_RANGES];
            float afCDF[COMBATAI_NUM_DAMAGE_RANGES];
            for (nIndex = 0; nIndex < COMBATAI_NUM_DAMAGE_RANGES; nIndex++)
            {
                if (m_lAttackingMoves[nIndex].num > 0)
                {
                    afProbabilities[nIndex] = 1.0f / nRanges;
                }
                else
                {
                    afProbabilities[nIndex] = 0.0f;
                }
                afCDF[nIndex] = 0.0f;
            }
            CalculateCDF(afProbabilities, afCDF, COMBATAI_NUM_DAMAGE_RANGES);
            int nMoves = 0;
            int nRangeTries = COMBATAI_NUM_DAMAGE_RANGES;
            do
            {
                nRange = SelectIndexUsingCDF(afCDF, COMBATAI_NUM_DAMAGE_RANGES);
                if (nRange >= 0 && nRange <= COMBATAI_NUM_DAMAGE_RANGES)
                {
                    nMoves = m_lAttackingMoves[nRange].num;
                    nRangeTries--;
                }
                else
                {
                    nMoves = 0;
                }
            } while (nMoves == 0 && nRangeTries > 0);
            int nDistanceTries = 4;
            float fTolerance = 1.0f;
            BOOL bOutOfRange;
            do
            {
                bOutOfRange = FALSE;
                for (int nCandidate = 0; nCandidate < nMoves; nCandidate++)
                {
                    nSelected = m_lAttackingMoves[nRange][nCandidate];
                    CStyleTreeStorage* pStyleTree = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree();
                    BOOL bValidMove = 0 <= nSelected && nSelected < pStyleTree->GetStyleStorage(nStyle)->GetNumMoves();
                    if (!bValidMove)
                    {
                        return FALSE;
                    }
                    int nInput = pStyleTree->GetStyleStorage(nStyle)->GetMove(nSelected)->m_nInput;
                    BOOL bAllowed = FALSE;
                    if (CanExecuteMove(nSelected))
                    {
                        bAllowed = TRUE;
                    }
                    if (bAllowed && nInput == COMBATAI_INPUT_EVADE)
                    {
                        if (m_nIntelligence != 1 || m_pCreature->GetIsSelectedHenchman())
                        {
                            bAllowed = FALSE;
                        }
                        else if (!ThrowCoin(m_nAggressiveness * COMBATAI_AGGRESSIVENESS_SCALE))
                        {
                            CObjectId* pInRange = NULL;
                            int nInRange = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(m_pCreature->m_cPositional.m_vPosition, OBJECT_TYPE_CREATURE, 2.0f, &pInRange, TRUE);
                            if (nInRange > 1)
                            {
                                for (int nNear = 0; nNear < nInRange; nNear++)
                                {
                                    CCreature* pNear = g_pAppBase->GetCampaign()->GetCreature(CObjectId(pInRange[nNear]));
                                    int nValidity = pNear->GetTargetingSystem()->GetCombatTargetValidity(m_pCreature, TRUE);
                                    if (pNear && pNear != m_pCreature && (nValidity == TARGET_VALIDITY_FRIENDLY || nValidity == TARGET_VALIDITY_NEUTRAL))
                                    {
                                        bAllowed = FALSE;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (bAllowed && m_bCheckChi && m_pCreature->GetChi() >= m_nChiThreshold)
                    {
                        CStyleStorage* pStyle = pStyleTree->GetStyleStorage(nStyle);
                        int nAnimation = pStyle->GetMove(nSelected)->m_nAnimation;
                        if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
                        {
                            nAnimation += pStyleTree->m_pSharedAnimStorage->m_nNumMoves;
                        }
                        if (g_pAppBase->GetCombat()->GetMoveAIMoveType(nAnimation, nStyle) == AIMOVETYPE_CHI)
                        {
                            bAllowed = FALSE;
                        }
                    }
                    if (bAllowed)
                    {
                        CStyleStorage* pStyle = pStyleTree->GetStyleStorage(nStyle);
                        int nAnimation = pStyle->GetMove(nSelected)->m_nAnimation;
                        if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
                        {
                            nAnimation += pStyleTree->m_pSharedAnimStorage->m_nNumMoves;
                        }
                        float fMaxRange = GetMoveMaxRange(nAnimation, nStyle);
                        float fMinRange = GetMoveMinRange(nAnimation, nStyle);
                        if (m_fTargetDistance < fMinRange - fTolerance || m_fTargetDistance > fMaxRange + fTolerance)
                        {
                            bAllowed = FALSE;
                            bOutOfRange = TRUE;
                        }
                    }
                    if (bAllowed || nDistanceTries == 1)
                    {
                        lPossibleMoves.Add(nSelected);
                    }
                }
                nDistanceTries--;
                if (lPossibleMoves.num > 0 || !bOutOfRange)
                {
                    break;
                }
                fTolerance += 2.0f;
            } while (nDistanceTries > 0);
        }

        nSelected = -1;
        if (lPossibleMoves.num)
        {
            nSelected = lPossibleMoves[g_pExoBase->GetExoRand()->Rand() % m_lPossibleMoves.num];
            if (nSelected >= 0)
            {
                int nRepeat;
                if (nFavoredMove == -1)
                {
                    nRepeat = m_nAggressiveness / (5 * nRange + 5) + 1;
                }
                else
                {
                    nRepeat = 1;
                }
                m_pCombatQueue->AddElement(nSelected, COMBATAI_ELEMENT_ATTACK, (float)nRepeat, Vector(0.0f, 0.0f, 0.0f));
            }
        }
        nTry++;
    } while (nSelected < 0 && nTry < 5);
    return TRUE;
}

void CCombatAIQueue::AddToQueue(int nMove, int nType, float fDistance, Vector vPosition)
{
    CCombatAIElement cElement;
    cElement.m_nMove = nMove;
    cElement.m_nType = nType;
    cElement.m_fDistance = fDistance;
    cElement.m_vPosition = vPosition;
    m_lElements.Add(cElement);
}

// PC 0x0043C870
int CCombatAI::DoBlock(BOOL bMoveAway)
{
    if (!m_pCreature->GetStatus(STATUS_BLOCKING) &&
        m_pCombatQueue->GetType(m_pCombatQueue->m_lElements.num - 1) != COMBATAI_ELEMENT_BLOCK)
    {
        BOOL bSkipBlock;
        if (m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK] == 1.0f || !m_pCreature->m_pAppearance->m_bEvadeAI)
        {
            bSkipBlock = FALSE;
        }
        else
        {
            bSkipBlock = ThrowCoin(0.2f);
        }
        if (m_nEvasion && (IAmBeingDamaged() || m_fTargetDistance < 1.0f) && ThrowCoin(0.4f))
        {
            DoEvasion(0);
            return 0;
        }
        if (!bSkipBlock)
        {
            if (!m_nForcedState && bMoveAway && ThrowCoin(0.3f) && m_fTargetDistance < 3.0f && m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK] <= 0.98f)
            {
                MoveAway(1.0f);
            }
            int nHealthBase = m_pCreature->GetHealthBase();
            int nChiBase = m_pCreature->GetChiBase();
            if (nHealthBase == 0)
            {
                nHealthBase = 1;
            }
            if (nChiBase == 0)
            {
                nChiBase = 1;
            }
            float fHealthDamage = abs(m_pCreature->GetLastDamageAmountByType(DAMAGE_TYPE_HEALTH)) / (float)nHealthBase * 100.0f;
            float fChiDamage = abs(m_pCreature->GetLastDamageAmountByType(DAMAGE_TYPE_CHI)) / (float)nChiBase * 100.0f;
            int nAggressiveness = m_nAggressiveness;
            int nDuration = (int)((fChiDamage + 1.0f) * (fHealthDamage + 1.0f) / (nAggressiveness + 1) + 1.0f) * (rand() % 45 + 45);
            if (nDuration <= 0)
            {
                nDuration = 45;
            }
            else if (nDuration > 150)
            {
                nDuration = 150;
            }
            if (nDuration >= 45)
            {
                if (!m_bInitial)
                {
                    nDuration = 25;
                }
                m_pCombatQueue->AddElement(ANIMATION_BLOCK, COMBATAI_ELEMENT_BLOCK, (float)nDuration, Vector(0.0f, 0.0f, 0.0f));
            }
        }
    }
    return 0;
}

// PC 0x0043AC10
void CCombatAI::DoEvasion(int nDirection)
{
    if (m_pCreature != NULL)
    {
        if (nDirection == 0)
        {
            if (m_fTargetDistance < 2.0f && rand() * RAND_SCALE <= 0.4f && m_nEvasion == 2)
            {
                nDirection = ThrowCoin(0.9f) ? COMBATAI_EVADE_BACK : COMBATAI_EVADE_FORWARD;
            }
            else
            {
                nDirection = (rand() * RAND_SCALE <= 0.5f) ? COMBATAI_EVADE_LEFT : COMBATAI_EVADE_RIGHT;
            }
        }
        m_pCombatQueue->AddElement(nDirection, 1, 0.0f, Vector(0.0f, 0.0f, 0.0f));
    }
}

// PC 0x004373D0
void CCombatAI::QueueEvasion(int nDirection)
{
    if (m_pCreature != NULL)
    {
        CCombatAnimationElement cElement;
        cElement.m_bInputBased = FALSE;
        cElement.m_nType = COMBAT_ANIM_TYPE_EVADE;
        m_pCreature->SetStatus(STATUS_EVASION, FALSE, (unsigned int)-1, 2.0f);
        switch (nDirection)
        {
            case COMBATAI_EVADE_BACK:
                m_pCreature->SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
                cElement.m_nAnimation = ANIMATION_EVADE_BACK;
                break;
            case COMBATAI_EVADE_FORWARD:
                m_pCreature->SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
                if (m_fTargetDistance < 4.5f)
                {
                    cElement.m_nAnimation = ANIMATION_EVADE_FORWARD;
                }
                else
                {
                    cElement.m_nAnimation = ANIMATION_EVADE_FORWARD_LONG;
                }
                break;
            case COMBATAI_EVADE_LEFT:
                m_pCreature->SetStatus(STATUS_EVASION, TRUE, 0, 2.0f);
                cElement.m_nAnimation = ANIMATION_EVADE_LEFT;
                break;
            case COMBATAI_EVADE_RIGHT:
                m_pCreature->SetStatus(STATUS_EVASION, TRUE, 0, 2.0f);
                cElement.m_nAnimation = ANIMATION_EVADE_RIGHT;
                break;
        }
        m_pCreature->m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
    }
}

// PC 0x00437510
void CCombatAI::CalculateCDF(float* pfProbabilities, float* pfCDF, int nCount)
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

    if (fRandom <= pfCDF[0])
    {
        return 0;
    }
    for (int nIndex = 1; nIndex < nCount; nIndex++)
    {
        if (fRandom > pfCDF[nIndex - 1] && fRandom <= pfCDF[nIndex])
        {
            return nIndex;
        }
    }
    return 0;
}

// PC 0x00437620
BOOL CCombatAI::ThrowCoin(float fChance)
{
    if (rand() * RAND_SCALE <= fChance)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x0043AD00
int CCombatAI::DoHeal()
{
    if (m_pCreature->GetHealth() < (int)((float)m_pCreature->GetHealthBase() - m_pCreature->GetHealthBase() * 0.2f))
    {
        int nAmount = rand() % 15 + 5;
        if (nAmount > m_pCreature->GetChi())
        {
            nAmount = m_pCreature->GetChi();
        }
        m_pCombatQueue->AddElement(m_lHealAnimations[0], COMBATAI_ELEMENT_HEAL, (float)nAmount, Vector(0.0f, 0.0f, 0.0f));
    }
    return 0;
}

// PC 0x0043CB00
int CCombatAI::DoMove()
{
    float fDistance;
    if (!m_pCreature->GetStatus(STATUS_REFLEXIVE_MOVE) && !m_pCreature->GetStatus(STATUS_AFRAID))
    {
        if (m_bInitial == TRUE)
        {
            if (m_fTargetDistance > m_fMinAttackRange && ThrowCoin(0.7f))
            {
                fDistance = (m_fTargetDistance - m_fMinAttackRange) * (rand() * RAND_SCALE);
                MoveCloser(fDistance);
                return 0;
            }
            fDistance = (float)(rand() % 5) + 1.0f;
            if (ThrowCoin(0.7f))
            {
                Rotate(fDistance, TRUE);
                return 0;
            }
            Rotate(fDistance, FALSE);
            return 0;
        }
        if (rand() * RAND_SCALE <= 0.6f)
        {
            fDistance = (float)(rand() % 3) + 1.0f;
            if (ThrowCoin(0.7f))
            {
                Rotate(fDistance, TRUE);
                return 0;
            }
            Rotate(fDistance, FALSE);
        }
        else if (ThrowCoin(0.3f))
        {
            fDistance = m_pCreature->GetPersonalSpace() + 0.5f;
            MoveAway(fDistance);
        }
        else if (ThrowCoin(0.1f))
        {
            fDistance = m_pCreature->GetPersonalSpace() + 0.5f;
            MoveCloser(fDistance);
        }
    }
    else if (!m_nMoveDirection)
    {
        FleeFromClosestCreature();
        if (!m_nMoveDirection && !m_pCreature->GetIsNeutral())
        {
            fDistance = (float)(rand() % 5) + 1.0f;
            if (rand() * RAND_SCALE <= 0.05f)
            {
                Rotate(fDistance, TRUE);
            }
            else if (ThrowCoin(0.05f))
            {
                Rotate(fDistance, FALSE);
            }
            else if (ThrowCoin(0.05f))
            {
                MoveAway(fDistance);
            }
        }
    }
    return 0;
}

// PC 0x0043AE50
int CCombatAI::DoSwitchStyle()
{
    if (m_bInitial && m_pCreature != NULL && m_pTarget != NULL &&
        !m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED) &&
        !m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) &&
        !m_pCreature->GetStatus(STATUS_KNOCKED_BACK) &&
        !bLockStyle)
    {
        int nChoices = 0;
        int anStyles[COMBATAI_MAX_STYLE_CHOICES];
        int nNumStyles = m_pCreature->GetNumValidStyles();
        if (nNumStyles >= 2 && !m_pCreature->m_bTemporaryStyle)
        {
            int nTargetStyle = m_pTarget->GetCurrentStyle();
            int nBestResistance = -100;
            for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
            {
                if (m_pCreature->GetStyleList()[nStyle]->IsValid())
                {
                    int nStyleId = m_pCreature->GetStyleList()[nStyle]->m_nStyle;
                    int nStyleLevel = m_pCreature->GetStyleList()[nStyle]->m_nLevel;
                    int nResistance = m_pCreature->GetStyleList()[nStyle]->GetResistances(nTargetStyle, m_pTarget->GetId());
                    if (nResistance >= nBestResistance &&
                        nStyleId != m_pCreature->GetCurrentStyle() &&
                        m_pCreature->CanAffordStyleSwitch(nStyleId, FALSE) &&
                        nChoices < COMBATAI_MAX_STYLE_CHOICES)
                    {
                        CStyleGroup* pGroup;
                        if (m_pCreature->GetChi() > 0 ||
                            (pGroup = g_pAppBase->GetCombat()->GetStyleGroup(nStyleId)) == NULL ||
                            pGroup->m_nType != STYLE_TYPE_MAGIC)
                        {
                            anStyles[nChoices] = nStyleId;
                            nChoices++;
                            nBestResistance = nResistance;
                        }
                    }
                }
            }
            if (nChoices > 0)
            {
                int nNewStyle = anStyles[rand() % nChoices];
                if (m_bFocusMode)
                {
                    if (g_pAppBase->GetFocusCreature() == m_pCreature->m_oidSelf)
                    {
                        if (ThrowCoin(0.3f))
                        {
                            g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
                        }
                    }
                    else if (ThrowCoin(0.3f))
                    {
                        g_pAppBase->ActivateFocusMode(m_pCreature->m_oidSelf);
                    }
                }
                m_pCombatQueue->RemoveAll();
                m_pCreature->StartStyleSwitch(nNewStyle, FALSE, TRUE);
            }
        }
    }
    return 0;
}

// PC 0x0043B0A0
int CCombatAI::InsertPatternIdle(int nDuration)
{
    int nMove = m_lIdleAnimations[0];
    m_pCombatQueue->AddElement(nMove, COMBATAI_ELEMENT_IDLE, (float)nDuration, Vector(0.0f, 0.0f, 0.0f));
    return 0;
}

void CCombatAI::CalculateCenter(Vector& vFirst, Vector& vSecond, Vector& vCenter)
{
    if (vFirst.m_fX > vSecond.m_fX)
    {
        vCenter.m_fX = vSecond.m_fX + (vFirst.m_fX - vSecond.m_fX) * 0.5f;
    }
    else
    {
        vCenter.m_fX = vFirst.m_fX + (vSecond.m_fX - vFirst.m_fX) * 0.5f;
    }
    if (vFirst.m_fY > vSecond.m_fY)
    {
        vCenter.m_fY = vSecond.m_fY + (vFirst.m_fY - vSecond.m_fY) * 0.5f;
    }
    else
    {
        vCenter.m_fY = vFirst.m_fY + (vSecond.m_fY - vFirst.m_fY) * 0.5f;
    }
    if (vFirst.m_fZ > vSecond.m_fZ)
    {
        vCenter.m_fZ = vSecond.m_fZ + (vFirst.m_fZ - vSecond.m_fZ) * 0.5f;
    }
    else
    {
        vCenter.m_fZ = vFirst.m_fZ + (vSecond.m_fZ - vFirst.m_fZ) * 0.5f;
    }
}

BOOL CCombatAI::FindInitialPosition(Vector& vFirst, Vector& vSecond, Vector& vPosition)
{
    return FALSE;
}

BOOL CCombatAI::VerifyNPCPosition(Vector& vPosition)
{
    return FALSE;
}

// PC 0x0043B130
void CCombatAI::MoveToPosition(Vector vPosition, int nMove)
{
    if (nMove == -1)
    {
        m_pCombatQueue->AddElement(-1, 0, 0.0f, vPosition);
    }
    else
    {
        m_pCombatQueue->AddElement(nMove, 0, 0.0f, vPosition);
    }
}

// PC 0x0043CD50
int CCombatAI::DoIdle()
{
    if (!m_bInitial || !(m_fTargetDistance < 1.0f))
    {
        int nAnimation;
        if (m_pCreature->GetStatus(STATUS_WOUNDED))
        {
            nAnimation = ANIMATION_IDLE_WOUNDED;
        }
        else if (m_pCreature->GetStatus(STATUS_HELPLESS) || rand() * RAND_SCALE <= 0.5f)
        {
            nAnimation = m_lIdleAnimations[0];
        }
        else
        {
            int nCount = m_lIdleAnimations.num;
            nAnimation = m_lIdleAnimations[rand() % nCount];
        }
        int nDuration;
        if (!m_bInitial || m_nForcedState == 6)
        {
            nDuration = rand() % 60 + 20;
        }
        else
        {
            nDuration = rand() % 30 + 5;
        }
        m_pCombatQueue->AddElement(nAnimation, COMBATAI_ELEMENT_IDLE, (float)nDuration, Vector(0.0f, 0.0f, 0.0f));
        if (!m_bInitial && m_fMaxAttackRange - 1.0f > m_fTargetDistance)
        {
            MoveAway(m_fMaxAttackRange - m_fTargetDistance);
        }
    }
    return 0;
}

// PC 0x0043B190
void CCombatAI::MoveAway(float fDistance)
{
    if (m_pCreature->m_pAppearance != NULL && !(m_pCreature->m_pAppearance->m_fDriveAnimWalk * g_pAppBase->GetFrameTime() > fDistance))
    {
        m_pCombatQueue->AddElement(COMBATAI_MOVE_AWAY, 0, fDistance, Vector(0.0f, 0.0f, 0.0f));
    }
}

// PC 0x0043B220
void CCombatAI::MoveCloser(float fDistance)
{
    if (m_pCreature->m_pAppearance != NULL && !(m_pCreature->m_pAppearance->m_fDriveAnimWalk * g_pAppBase->GetFrameTime() > fDistance))
    {
        BOOL bCanEvade = m_pCreature->m_nCutsceneMove == -1 && !m_pCreature->m_bCombatAITargetted && m_nAdvancedEvasionChance > 0.0f &&
                         fDistance > 5.0f && !m_pCreature->GetStatus(STATUS_EVASION);
        if (bCanEvade)
        {
            int nChance = m_nAdvancedEvasionChance;
            if (ThrowCoin(nChance * 0.01f))
            {
                DoEvasion(COMBATAI_EVADE_FORWARD);
                return;
            }
        }
        m_pCombatQueue->AddElement(COMBATAI_MOVE_CLOSER, 0, fDistance, Vector(0.0f, 0.0f, 0.0f));
    }
}

// PC 0x0043B320
void CCombatAI::Rotate(float fDistance, BOOL bLeft)
{
    if (m_pCreature->m_pAppearance != NULL && !(m_pCreature->m_pAppearance->m_fDriveAnimWalk * g_pAppBase->GetFrameTime() > fDistance))
    {
        if (bLeft)
        {
            m_pCombatQueue->AddElement(COMBATAI_MOVE_ROTATE_LEFT, 0, fDistance, Vector(0.0f, 0.0f, 0.0f));
        }
        else
        {
            m_pCombatQueue->AddElement(COMBATAI_MOVE_ROTATE_RIGHT, 0, fDistance, Vector(0.0f, 0.0f, 0.0f));
        }
    }
}

// PC 0x0043B3D0
void CCombatAI::FleeFromClosestCreature()
{
    CCreature* pClosest = GetClosestCreature(COMBATAI_FLEE_RANGE);
    if (pClosest)
    {
        float fClosestDistance = fastmag(pClosest->m_cPositional.m_vPosition - m_pCreature->m_cPositional.m_vPosition);
        float fDistance = ((rand() * RAND_SCALE) * fClosestDistance) + COMBATAI_FLEE_RANGE + m_pCreature->GetPersonalSpace();
        if (GetIsMoving(TRUE))
        {
            CleanMovementVariables();
        }
        Vector vDirection = m_pCreature->m_cPositional.m_vOrientation;
        Vector vPosition(0.0f, 0.0f, 0.0f);
        vDirection.m_fZ = 0.0f;
        vDirection.Normalize();
        switch (FindTargetOrientation(pClosest->m_cPositional.m_vPosition, vDirection, TRUE))
        {
        case COMBAT_DIRECTION_FORWARD:
        case COMBAT_DIRECTION_FORWARD_LEFT:
        case COMBAT_DIRECTION_FORWARD_RIGHT:
            vPosition = m_pCreature->m_cPositional.m_vPosition - vDirection * fDistance;
            break;
        case COMBAT_DIRECTION_BACK:
        case COMBAT_DIRECTION_BACK_LEFT:
        case COMBAT_DIRECTION_BACK_RIGHT:
            vPosition = m_pCreature->m_cPositional.m_vPosition + vDirection * fDistance;
            break;
        case COMBAT_DIRECTION_LEFT:
            vPosition = m_pCreature->m_cPositional.m_vPosition + Vector(vDirection.m_fY, -vDirection.m_fX, 0.0f) * fDistance;
            break;
        case COMBAT_DIRECTION_RIGHT:
            vPosition = m_pCreature->m_cPositional.m_vPosition + Vector(-vDirection.m_fY, vDirection.m_fX, 0.0f) * fDistance;
            break;
        }
        Vector vOrientation = vPosition - m_pCreature->m_cPositional.m_vPosition;
        vOrientation.m_fZ = 0.0f;
        vOrientation.Normalize();
        if (!m_pCreature->GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
        {
            m_pCreature->SetOrientation(vOrientation, FALSE, FALSE, 360.0f);
        }
        m_bScriptedMove = TRUE;
        m_pCombatQueue->AddElement(-1, COMBATAI_ELEMENT_MOVE, 0.0f, vPosition);
        m_nMoveDirection = 1;
    }
}

// PC 0x0043B760
BOOL CCombatAI::MoveAwayFromClosestCreature()
{
    float fRange = 1.0f;
    BOOL bMoving = FALSE;
    BOOL bAfraid = FALSE;
    BOOL bResult = FALSE;
    if (GetIsMoving(TRUE) && m_nMoveState == COMBATAI_MOVE_CLOSER)
    {
        fRange = 2.0f;
        bMoving = TRUE;
    }
    else if (m_pCreature->GetStatus(STATUS_REFLEXIVE_MOVE) || m_pCreature->GetStatus(STATUS_AFRAID))
    {
        fRange = 4.0f;
        bAfraid = TRUE;
    }
    CCreature* pClosest = GetClosestCreature(fRange);
    if (pClosest)
    {
        float fDistance = fastmag(pClosest->m_cPositional.m_vPosition - m_pCreature->m_cPositional.m_vPosition);
        if (!bMoving && !bAfraid)
        {
            fDistance = (rand() * RAND_SCALE) * fDistance + 0.5f;
        }
        else
        {
            fDistance = (rand() * RAND_SCALE) * fDistance + 1.0f;
        }
        int nOrientation = FindTargetOrientation(pClosest->m_cPositional.m_vPosition, m_pCreature->m_cPositional.m_vOrientation, TRUE);
        if (GetIsMoving(TRUE))
        {
            CleanMovementVariables();
        }
        if (rand() * RAND_SCALE <= 0.1f && !bMoving)
        {
            MoveAway(1.0f);
        }
        switch (nOrientation)
        {
        case COMBAT_DIRECTION_FORWARD:
        case COMBAT_DIRECTION_FORWARD_LEFT:
        case COMBAT_DIRECTION_FORWARD_RIGHT:
            MoveAway(m_pCreature->GetPersonalSpace() + fDistance);
            break;
        case COMBAT_DIRECTION_BACK:
        case COMBAT_DIRECTION_BACK_LEFT:
        case COMBAT_DIRECTION_BACK_RIGHT:
            MoveCloser(m_pCreature->GetPersonalSpace() + fDistance);
            break;
        case COMBAT_DIRECTION_LEFT:
            Rotate(m_pCreature->GetPersonalSpace() + fDistance, FALSE);
            break;
        case COMBAT_DIRECTION_RIGHT:
            Rotate(m_pCreature->GetPersonalSpace() + fDistance, TRUE);
            break;
        }
        if (m_pCreature->GetStatus(STATUS_REFLEXIVE_MOVE))
        {
            m_pCreature->ReorientToCombatTarget(pClosest, TRUE, FALSE);
        }
        m_nMoveDirection = 1;
        bResult = TRUE;
    }
    return bResult;
}

BOOL CCombatAI::VerifyInCameraCone()
{
    Vector vDirection(0.0f, 0.0f, 0.0f);
    if (m_afStateProbabilities[COMBAT_PROBABILITY_MOVE] == 0.0f)
    {
        return FALSE;
    }
    int nLast = m_pCombatQueue->m_lElements.num - 1;
    if (nLast >= 0 && m_pCombatQueue->GetType(nLast) == COMBATAI_ELEMENT_MOVE &&
        (m_pCombatQueue->GetMove(nLast) == COMBATAI_MOVE_ROTATE_RIGHT || m_pCombatQueue->GetMove(nLast) == COMBATAI_MOVE_ROTATE_LEFT))
    {
        return FALSE;
    }
    vDirection = m_pCreature->m_cPositional.m_vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
    vDirection.m_fZ = 0.0f;
    float fDistance = fastmag(vDirection);
    if (fDistance < COMBATAI_CAMERA_DISTANCE)
    {
        Vector vCamera = g_pAppBase->GetCampaign()->GetCamera()->GetOrientation().xdir();
        vCamera.FastNormalize();
        vDirection.FastNormalize();
        if (vCamera * vDirection > 0.866f || m_pCreature->GetPersonalSpace() > fDistance)
        {
            Vector vCameraPosition = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
            Vector vOrientation = m_pCreature->m_cPositional.m_vOrientation;
            vOrientation.m_fZ = 0.0f;
            vOrientation.FastNormalize();
            Vector vToCamera = vCameraPosition - m_pCreature->m_cPositional.m_vPosition;
            vToCamera.m_fZ = 0.0f;
            vToCamera.FastNormalize();
            float fCross = vOrientation.m_fX * vToCamera.m_fY - vToCamera.m_fX * vOrientation.m_fY;
            float fPersonalSpace = m_pCreature->GetPersonalSpace();
            float fMoveDistance = m_pCreature->GetPersonalSpace() + 1.0f;
            if (fPersonalSpace > 1.0f)
            {
                MoveAway(fMoveDistance);
            }
            else if (fCross < 0.0f)
            {
                Rotate(fMoveDistance, TRUE);
            }
            else
            {
                Rotate(fMoveDistance, FALSE);
            }
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x0043EB20
void CCombatAI::HandleReflexiveTargetCombat()
{
    if (!m_pCreature || !m_pTarget || !m_pCreature->m_pCombatAnimation || !m_pTarget->m_pCombatAnimation)
    {
        return;
    }
    if (m_nForcedState)
    {
        m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
        return;
    }
    if (ReactToTargetCombo())
    {
        return;
    }
    m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
    if (DoQuickAttackToBreakSlam())
    {
        if (m_pCreature->GetStatus(STATUS_BLOCKING))
        {
            StopBlocking();
        }
        DoAttack(1);
    }
    else if (UseSlamAttack())
    {
        DoAttack(2);
    }
    else if (CheckAdvancedEvasionRules())
    {
    }
    else if (!m_pCreature->GetStatus(STATUS_BLOCKING) && m_pCreature->m_nCombatModeState <= 1)
    {
        if (WithinTargetRange())
        {
            CleanMovementVariables();
        }
        else if (CheckLineOfSight())
        {
            m_bCheckLineOfSight = FALSE;
            CleanMovementVariables();
            m_pCreature->GetCGameObject_AI()->ClearAllActions();
        }
        else if (GetIsMoving(TRUE) && m_nMoveState == COMBATAI_MOVE_CLOSER && m_fTargetDistance < 0.5f)
        {
            CleanMovementVariables();
        }
        else if (20.0f - m_pCreature->GetPersonalSpace() < m_fTargetDistance && !GetIsMoving(TRUE) && !m_pCreature->GetStatus(STATUS_EVASION) && ThrowCoin(m_afStateProbabilities[COMBAT_PROBABILITY_MOVE]))
        {
            MoveCloser(m_fTargetDistance - 20.0f);
        }
        else if (m_bCheckChi && m_pCreature->GetNumValidStyles() > 1 && (float)m_pCreature->GetChi() <= 0.0f)
        {
            if (!m_pCreature->m_pCombatAnimation->IsTypeOnQueue(COMBAT_ANIMATION_TYPE_STYLE_SWITCH))
            {
                DoSwitchStyle();
            }
        }
        else if (m_nTurnFrames >= 40)
        {
            m_pCreature->SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned int)-1, 2.0f);
            int nChance = m_nAdvancedEvasionChance;
            m_nTurnFrames = 0;
            if (ThrowCoin(nChance * 0.01f))
            {
                if (ThrowCoin(0.5f))
                {
                    DoEvasion(COMBATAI_EVADE_LEFT);
                }
                else
                {
                    DoEvasion(COMBATAI_EVADE_RIGHT);
                }
            }
            else if (ThrowCoin(0.5f))
            {
                Rotate(1.0f, TRUE);
            }
            else
            {
                Rotate(1.0f, FALSE);
            }
        }
        else if (ShouldMoveToPowerUp())
        {
            m_bMovingToPosition = TRUE;
            m_bScriptedMove = TRUE;
        }
    }
    else if (m_afStateProbabilities[COMBAT_PROBABILITY_BLOCK] == 1.0f)
    {
        m_pCreature->m_nCombatModeState = 0xFFFF;
    }
    else if (m_pTarget->m_pCombatAI->m_fMinAttackRange + 3.0f < m_fTargetDistance || m_pTarget->GetStatus(STATUS_BLOCKING) == TRUE ||
             m_pTarget->GetStatus(STATUS_HELPLESS) || m_pCreature->m_nCombatModeState > 150)
    {
        StopBlocking();
    }
    else if (m_pCreature->m_pAppearance->m_bEvadeAI && (m_pTarget->GetStatus(STATUS_EVASION) || m_pTarget->GetStatus(STATUS_STYLE_SWITCHING)))
    {
        StopBlocking();
        if (ThrowCoin(0.5f))
        {
            DoEvasion(COMBATAI_EVADE_LEFT);
        }
        else
        {
            DoEvasion(COMBATAI_EVADE_RIGHT);
        }
    }
    else if (m_pCreature->m_pAppearance->m_bEvadeAI && m_pCreature->m_nCombatModeState > 45 && ThrowCoin(0.05f))
    {
        StopBlocking();
        if (ThrowCoin(0.5f))
        {
            DoEvasion(COMBATAI_EVADE_LEFT);
        }
        else
        {
            DoEvasion(COMBATAI_EVADE_RIGHT);
        }
    }
    else
    {
        return;
    }
    m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
}

// PC 0x0043E7E0
BOOL CCombatAI::ReactToTargetCombo()
{
    BOOL bResult = FALSE;
    if (m_afBaseProbabilities[COMBAT_PROBABILITY_BLOCK] > COMBATAI_MIN_PROBABILITY && m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK] > COMBATAI_MIN_PROBABILITY &&
        (m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_LOW) || m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_MEDIUM) || m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_HIGH)) &&
        !m_pCreature->GetIsStunnedOrKnockedDown())
    {
        if (m_bFastAttackDisabled && m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_LOW) && !m_pCreature->GetStatus(STATUS_BLOCKING) && !m_pCreature->GetStatus(STATUS_EVASION))
        {
            m_pCreature->m_nCombatModeTimer = 0;
            CleanMovementVariables();
            DoBlock(FALSE);
            m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
            if (m_pCreature->m_pAppearance->m_bEvadeAI)
            {
                bResult = TRUE;
            }
        }
        else if ((m_pCreature->m_pCombatAnimation->GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK) != -1 || m_pCreature->m_pCombatAnimation->GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK_HIT) != -1) && DoFastAttack())
        {
            m_pCreature->SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned long)-1, 2.0f);
            StopBlocking();
            m_pCombatQueue->RemoveAll();
            DoAttack(1);
            m_bFastBlockDisabled = TRUE;
            m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
            if (m_pCreature->m_pAppearance->m_bEvadeAI)
            {
                bResult = TRUE;
            }
        }
        else if (IAmBeingDamaged() && !m_bFastAttackDisabled && !m_bFastBlockDisabled && DoFastBlock())
        {
            int nChance = m_nAAABlockChance;
            if (ThrowCoin(nChance * 0.01f))
            {
                m_pCreature->m_nCombatModeTimer = 0;
                CleanMovementVariables();
                m_pCreature->SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned long)-1, 2.0f);
                m_pCombatQueue->RemoveAll();
                DoBlock(FALSE);
                m_bFastAttackDisabled = TRUE;
            }
            else
            {
                m_pCreature->SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned long)-1, 2.0f);
                StopBlocking();
                m_pCombatQueue->RemoveAll();
                DoAttack(1);
                m_bFastBlockDisabled = TRUE;
            }
            m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
            if (m_pCreature->m_pAppearance->m_bEvadeAI)
            {
                bResult = TRUE;
            }
        }
        else if (m_pCreature->m_pAppearance->m_bEvadeAI && IAmBeingDamaged() && !m_pCreature->GetStatus(STATUS_BLOCKING) && !m_pCreature->GetStatus(STATUS_EVASION))
        {
            if (ThrowCoin(0.5f))
            {
                m_pCreature->m_nCombatModeTimer = 0;
                CleanMovementVariables();
                m_pCombatQueue->RemoveAll();
                DoBlock(FALSE);
                m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
            }
            else
            {
                m_pCreature->m_nCombatModeTimer = 0;
                CleanMovementVariables();
                m_pCombatQueue->RemoveAll();
                if (ThrowCoin(0.5f))
                {
                    DoEvasion(COMBATAI_EVADE_LEFT);
                }
                else
                {
                    DoEvasion(COMBATAI_EVADE_RIGHT);
                }
                m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
            }
            bResult = TRUE;
        }
        if (!m_pCreature->m_pAppearance->m_bEvadeAI)
        {
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00437650
float CCombatAI::GetSlamBreakChance()
{
    switch (m_nIntelligence)
    {
        case COMBATAI_INTELLIGENCE_HIGH:
            return 0.9f;
        case COMBATAI_INTELLIGENCE_MEDIUM:
            return 0.5f;
    }
    return 0.0f;
}

// PC 0x00437680
BOOL CCombatAI::DoQuickAttackToBreakSlam()
{
    BOOL bResult = FALSE;
    if (m_nCombatAIState != COMBATAI_STATE_ATTACK && m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK] > 0.0f)
    {
        int nAnimation = m_pTarget->m_pCombatAnimation->GetCurrentAnimationIndex();
        int nStyle = m_pTarget->GetCurrentStyle();
        if (nAnimation != -1 && g_pAppBase->GetCombat()->GetMoveUnblockable(nAnimation, nStyle))
        {
            float fChance = GetSlamBreakChance();
            if (ThrowCoin(fChance))
            {
                bResult = TRUE;
            }
        }
    }
    return bResult;
}

// PC 0x0043CEC0
BOOL CCombatAI::CheckAdvancedEvasionRules()
{
    BOOL bResult = FALSE;
    if (m_nAdvancedEvasionChance > 0 && m_afStateProbabilities[COMBAT_PROBABILITY_BLOCK] > 0.0f && m_pTarget != NULL)
    {
        if (!m_pCreature->GetStatus(STATUS_EVASION) &&
            m_pTarget->GetStatus(STATUS_BLOCKING) &&
            !GetIsMoving(TRUE) &&
            !m_pCreature->m_pCombatAnimation->IsAnimationPlaying())
        {
            int nChance = m_nAdvancedEvasionChance;
            if (ThrowCoin(nChance * 0.01f))
            {
                if (ThrowCoin(0.5f))
                {
                    DoEvasion(COMBATAI_EVADE_LEFT);
                }
                else
                {
                    DoEvasion(COMBATAI_EVADE_RIGHT);
                }
                bResult = TRUE;
            }
        }
        else if (m_pCreature->m_pCombatAnimation->GetCurrentAnimationType() == COMBAT_ANIM_TYPE_KNOCKBACK &&
                 m_pCreature->m_pKnockbackInfo->m_bMoving)
        {
            int nChance = m_nAdvancedEvasionChance;
            if (ThrowCoin(nChance * 0.01f))
            {
                m_pCombatQueue->RemoveAll();
                m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, (unsigned int)-1, 2.0f);
                m_pCreature->m_pCombatAnimation->Reset(FALSE, FALSE);
                if (ThrowCoin(0.5f))
                {
                    DoEvasion(COMBATAI_EVADE_LEFT);
                }
                else
                {
                    DoEvasion(COMBATAI_EVADE_RIGHT);
                }
                bResult = TRUE;
            }
            else
            {
                m_pCreature->m_pKnockbackInfo->m_bMoving = FALSE;
            }
        }
        else if (m_pTarget->m_pCombatAnimation->IsAnimationPlaying() &&
                 m_pTarget->m_pCombatAnimation->GetCurrentAnimationType() == COMBAT_ANIM_TYPE_ATTACK)
        {
            int nMove = m_pTarget->m_pCombatAnimation->GetCurrentMoveIndex();
            CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
            if (nMove >= 0 &&
                nMove < pStyleTree->GetStyleStorage(m_pTarget->GetCurrentStyle())->m_nNumMoves &&
                pStyleTree->GetStyleStorage(m_pTarget->GetCurrentStyle())->GetMove(nMove)->m_nInput == COMBATAI_INPUT_EVADE)
            {
                int nChance = m_nAdvancedEvasionChance;
                float fChance = nChance * 0.01f;
                if (ThrowCoin(fChance))
                {
                    if (m_fTargetDistance < 5.0f)
                    {
                        if (!m_pCreature->GetStatus(STATUS_EVASION) && ThrowCoin(fChance))
                        {
                            m_pCombatQueue->RemoveAll();
                            DoEvasion(COMBATAI_EVADE_BACK);
                        }
                    }
                    else if (m_fTargetDistance < 7.0f)
                    {
                        m_pCombatQueue->RemoveAll();
                        MoveAway(3.0f);
                    }
                    else if (m_nCombatAIState != COMBATAI_STATE_IDLE)
                    {
                        m_pCombatQueue->RemoveAll();
                        DoIdle();
                    }
                    bResult = TRUE;
                }
            }
        }
    }
    return bResult;
}

// PC 0x0043BA20
BOOL CCombatAI::ShouldMoveToPowerUp()
{
    BOOL bMoved = FALSE;
    if (m_pCreature->m_bPowerUpWanted == TRUE && !m_bMovingToPosition && m_afBaseProbabilities[COMBAT_PROBABILITY_MOVE] > 0.0f)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        Vector vDistance(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < pArea->m_lGroundPiles.num; i++)
        {
            if (pArea->m_lGroundPiles[i]->m_bActive == TRUE && pArea->m_lGroundPiles[i]->m_bUseableByNPC)
            {
                Vector vPosition = pArea->m_lGroundPiles[i]->m_cPositional.GetPosition();
                vDistance = vPosition - m_pCreature->m_cPositional.m_vPosition;
                if (fastmag(vDistance) < POWERUP_RANGE)
                {
                    if (GetIsMoving(TRUE))
                    {
                        CleanMovementVariables();
                    }
                    MoveToPosition(vPosition, FindTargetOrientation(vPosition, m_pCreature->m_cPositional.m_vOrientation, FALSE));
                    bMoved = TRUE;
                    break;
                }
            }
        }
    }
    return bMoved;
}

// PC 0x0043BC00
BOOL CCombatAI::WithinTargetRange()
{
    BOOL bResult = FALSE;
    if (!m_bCheckLineOfSight)
    {
        if (GetIsMoving(TRUE) && m_nMoveState == COMBATAI_MOVE_CLOSER)
        {
            if (m_pCombatQueue->m_lElements.GetSize() > 0 &&
                m_pCombatQueue->GetType(m_pCombatQueue->m_lElements.GetSize() - 1) == COMBATAI_ELEMENT_ATTACK)
            {
                CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
                unsigned int nStyle = m_pCreature->GetCurrentStyle();
                int nMove = m_pCombatQueue->GetMove(m_pCombatQueue->m_lElements.GetSize() - 1);
                if (nMove >= 0 && nMove < pStyleTree->GetStyleStorage(nStyle)->m_nNumMoves)
                {
                    CMoveStorage* pMove = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove);
                    int nAnimation = pMove->m_nAnimation;
                    if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
                    {
                        nAnimation += pStyleTree->m_pSharedAnimStorage->m_nNumMoves;
                    }
                    if (GetMoveMaxRange(nAnimation, nStyle) >= m_fTargetDistance)
                    {
                        bResult = TRUE;
                    }
                }
            }
        }
    }
    return bResult;
}

// PC 0x00438650
BOOL CCombatAI::CheckLineOfSight()
{
    BOOL bResult = FALSE;
    if (m_bCheckLineOfSight &&
        m_pCreature != NULL && m_pCreature->m_pAppearance != NULL &&
        m_pTarget != NULL && m_pTarget->m_pAppearance != NULL)
    {
        float fHeight = m_pCreature->m_pAppearance->GetHeight();
        Vector vStart = m_pCreature->m_cPositional.m_vPosition;
        vStart.m_fZ += fHeight;
        Vector vEnd = m_pTarget->m_cPositional.m_vPosition;
        vEnd.m_fZ += m_pTarget->m_pAppearance->GetHeight();
        CWalkHitInfo cHitInfo;
        cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
        cHitInfo.m_bIgnoreHeight = FALSE;
        float fWidth = m_pCreature->GetPersonalSpace();
        if (g_pAppBase->GetCampaign()->GetActiveArea()->TestDirectLine(vStart, vEnd, fWidth, fHeight, &cHitInfo, m_pCreature->m_oidSelf, FALSE) == TRUE)
        {
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00437710
BOOL CCombatAI::UseSlamAttack()
{
    BOOL bResult = FALSE;
    if (m_pTarget->GetStatus(STATUS_BLOCKING) && m_afBaseProbabilities[COMBAT_PROBABILITY_ATTACK] > 0.0f && m_nCombatAIState != COMBATAI_STATE_ATTACK)
    {
        int nSlamChance = m_nSlamChance;
        if (ThrowCoin(nSlamChance * 0.01f))
        {
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00437770
int CCombatAI::FindTargetOrientation(Vector vTarget, Vector vPosition, BOOL bSideOnly)
{
    vPosition.m_fZ = 0.0f;
    vPosition.FastNormalize();
    Vector vDirection = vTarget - m_pCreature->m_cPositional.m_vPosition;
    vDirection.m_fZ = 0.0f;
    vDirection.FastNormalize();
    float fDot = vPosition * vDirection;
    if (fDot > 0.7 && !bSideOnly)
    {
        return COMBAT_DIRECTION_FORWARD;
    }
    if (fDot < -0.7 && !bSideOnly)
    {
        return COMBAT_DIRECTION_BACK;
    }
    return (vDirection.m_fY * vPosition.m_fX - vDirection.m_fX * vPosition.m_fY < 0.0f) ? COMBAT_DIRECTION_RIGHT : COMBAT_DIRECTION_LEFT;
}

// PC 0x0043EFA0
void CCombatAI::HandleReflexiveBGCombat()
{
    if (m_pCreature && m_pTarget && m_pCreature->m_pCombatAnimation && m_pTarget->m_pCombatAnimation)
    {
        if (m_pCreature->GetIsSelectedHenchman())
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer->GetMainCombatTarget() == m_pTarget->GetId() && pPlayer->GetNumberOfHostilesInCombatArea() == 1)
            {
                HandleReflexiveTargetCombat();
                return;
            }
        }
        else if (m_bBoss)
        {
            HandleReflexiveTargetCombat();
            return;
        }
        m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
        if (m_nForcedState == 0 && m_nMoveDirection == 0 && m_nRotateDirection == 0 && m_nMoveTime == 0)
        {
            if (m_pCreature->GetStatus(STATUS_BLOCKING))
            {
                if (m_pTarget->m_pCombatAI->m_fMinAttackRange + 1.0f < m_fTargetDistance || m_pTarget->GetStatus(STATUS_HELPLESS) || m_pTarget->GetStatus(STATUS_BLOCKING))
                {
                    m_pCreature->m_nCombatModeState = 1;
                    if (m_pTarget->m_pCombatAI->m_fMinAttackRange + 1.0f < m_fTargetDistance)
                    {
                        DoMove();
                        m_nMoveTime = 1;
                    }
                }
                else
                {
                    return;
                }
            }
            else if (GetIdle() && m_fMaxAttackRange + 1.0f < m_fTargetDistance)
            {
                m_pCreature->m_nCombatModeTimer = 1;
                if (m_fMaxAttackRange + 1.0f < m_fTargetDistance)
                {
                    MoveCloser(m_fTargetDistance - (m_fMaxAttackRange + 1.0f));
                    m_nMoveTime = 1;
                }
            }
            else if (m_nMoveDirection == 0 && MoveAwayFromClosestCreature())
            {
                m_nMoveDirection = 1;
            }
            else if (m_fMaxAttackRange + 1.0f < m_fTargetDistance && m_nMoveTime == 0 && ThrowCoin(m_afStateProbabilities[COMBAT_PROBABILITY_MOVE]))
            {
                MoveCloser(m_fTargetDistance - (m_fMaxAttackRange + 1.0f));
                m_nMoveTime = 1;
                if (m_fTargetDistance > m_fMaxAttackRange)
                {
                    float fAttackChance = m_nAggressiveness * COMBATAI_AGGRESSIVENESS_SCALE;
                    if (!ThrowCoin(fAttackChance))
                    {
                        m_pCombatQueue->RemoveAllOfType(COMBATAI_ELEMENT_ATTACK);
                    }
                }
            }
            else if (m_fMaxAttackRange - 0.5f > m_fTargetDistance)
            {
                float fAttackChance = m_nAggressiveness * COMBATAI_AGGRESSIVENESS_SCALE;
                if (m_fMinAttackRange + 0.5f > m_fTargetDistance && m_pCombatQueue->GetType(m_pCombatQueue->m_lElements.GetSize() - 1) != COMBATAI_ELEMENT_ATTACK &&
                    m_afStateProbabilities[COMBAT_PROBABILITY_ATTACK] > 0.0f && ThrowCoin(fAttackChance))
                {
                    DoAttack(-1);
                }
                else if (m_nRotateDirection == 0 && ThrowCoin(m_afStateProbabilities[COMBAT_PROBABILITY_MOVE]))
                {
                    MoveAway(m_fMaxAttackRange - m_fTargetDistance);
                    m_nRotateDirection = 1;
                }
            }
            m_pCombatQueue->SendNextElementToCombatAnimationSystem(m_pCreature);
        }
    }
}

// PC 0x0043D180
void CCombatAI::HandleReflexiveNonTargetCombat()
{
    if (m_pCreature != NULL && m_pCreature->m_pCombatAnimation != NULL)
    {
        if (m_pCreature->GetStatus(STATUS_REFLEXIVE_MOVE))
        {
            if (!GetIsMoving(TRUE))
            {
                DoMove();
                if (m_pCombatQueue->m_lElements.num > 0)
                {
                    if (m_pCombatQueue->CalculateDesiredPosition(m_pCreature))
                    {
                        m_bRotating = TRUE;
                    }
                    m_pCombatQueue->RemoveAll();
                }
                else
                {
                    m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
                }
            }
        }
        else if (!m_pCreature->GetIsNeutral() && ThrowCoin(0.01f))
        {
            DoMove();
        }
    }
}

// PC 0x00437840
BOOL CCombatAI::DoFastAttack()
{
    BOOL bResult = FALSE;
    int nIntelligence = m_nIntelligence;
    if (!m_bFastAttackDisabled)
    {
        if (nIntelligence == COMBATAI_INTELLIGENCE_HIGH && m_pTarget->GetStatus(STATUS_ATTACK_OPENING, nIntelligence))
        {
            bResult = TRUE;
        }
        else if ((nIntelligence == COMBATAI_INTELLIGENCE_HIGH || nIntelligence == COMBATAI_INTELLIGENCE_MEDIUM) &&
            m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_MEDIUM))
        {
            bResult = TRUE;
        }
        else if (m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_LOW))
        {
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x004378A0
BOOL CCombatAI::DoFastBlock()
{
    BOOL bResult = FALSE;
    int nIntelligence = m_nIntelligence;
    if (!m_bFastBlockDisabled)
    {
        if (nIntelligence == COMBATAI_INTELLIGENCE_HIGH && m_pTarget->GetStatus(STATUS_ATTACK_OPENING, nIntelligence))
        {
            bResult = TRUE;
        }
        else if ((nIntelligence == COMBATAI_INTELLIGENCE_HIGH || nIntelligence == COMBATAI_INTELLIGENCE_MEDIUM) &&
            m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_MEDIUM))
        {
            bResult = TRUE;
        }
        else if (m_pTarget->GetStatus(STATUS_ATTACK_OPENING, COMBATAI_INTELLIGENCE_LOW))
        {
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00437900
void CCombatAI::StopBlocking()
{
    m_pCreature->m_nCombatModeState = 0;
    if (m_pCreature->m_pCombatAnimation->GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK) != -1 ||
        m_pCreature->m_pCombatAnimation->GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK_HIT) != -1)
    {
        m_pCreature->m_pCombatAnimation->Reset(FALSE, FALSE);
    }
    m_pCreature->EndBlockEffects(TRUE);
}

// PC 0x00438780
CCreature* CCombatAI::GetClosestCreature(float fDistance)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    unsigned long nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    Vector vPosition = m_pCreature->m_cPositional.m_vPosition;
    unsigned long nIterator;
    CCreature* pCreature;
    for (pCreature = (CCreature*)pCampaign->GetFirst(nArea, OBJECT_TYPE_CREATURE, nIterator);
         pCreature != NULL;
         pCreature = (CCreature*)pCampaign->GetNext(nArea, OBJECT_TYPE_CREATURE, nIterator))
    {
        if (pCreature != m_pCreature &&
            m_pCreature->SameCombatArea(pCreature) &&
            pCreature->GetCGameObject_AI()->GetFaction() != STANDARD_FACTION_NEUTRAL)
        {
            if (fastmag(vPosition - pCreature->m_cPositional.m_vPosition) <= fDistance)
            {
                return pCreature;
            }
        }
    }
    pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (fastmag(vPosition - pCreature->m_cPositional.m_vPosition) <= fDistance)
    {
        return pCreature;
    }
    return NULL;
}

// PC 0x004388D0
BOOL CCombatAI::GetIdle()
{
    if (IAmBeingDamaged() == TRUE)
    {
        m_pCreature->m_nCombatModeTimer = 0;
        m_nCombatAIState = COMBATAI_STATE_ATTACK;
    }

    if (m_pCreature->m_nCombatModeTimer > 0 && m_nCombatAIState == COMBATAI_STATE_IDLE)
    {
        return TRUE;
    }
    return FALSE;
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

// PC 0x00438930
BOOL CCombatAI::WaitForScriptedMoveReorientation()
{
    BOOL bWait = FALSE;
    if (m_pCreature->m_bCombatAITargetted)
    {
        if (!m_pCreature->GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
        {
            if (IAmBeingDamaged())
            {
                CleanMovementVariables();
            }
            else if (!m_bRotating)
            {
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->StartCreatureMovement(m_pCreature);
            }
            else if (m_nMoveState == COMBATAI_MOVE_ROTATE_LEFT || m_nMoveState == COMBATAI_MOVE_ROTATE_RIGHT)
            {
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->CalculateNewPosition(m_pCreature, m_nMoveState, m_vMovePosition);
            }
        }
        else
        {
            bWait = TRUE;
        }
    }
    return bWait;
}

// PC 0x0043D220
BOOL CCombatAI::UpdateCombatPosition(float fDeltaTime)
{
    float fScale = 1.333f;
    if (m_pCreature == NULL)
    {
        return FALSE;
    }
    if (WaitForScriptedMoveReorientation() || m_pCreature->GetStatus(STATUS_HELPLESS) == TRUE)
    {
        return TRUE;
    }
    BOOL bMoveAction = FALSE;
    int nAction = m_pCreature->GetCGameObject_AI()->GetCurrentActionId();
    if (nAction == ACTION_PUSHBACKTOPOINT || nAction == ACTION_MOVETOPOINT)
    {
        if (!m_bRotating)
        {
            return FALSE;
        }
        bMoveAction = TRUE;
    }
    else if (nAction != 0)
    {
        return FALSE;
    }
    BOOL bMoved = FALSE;
    if (m_bRotating && fDeltaTime != 0.0f && !m_pCreature->m_pCombatAnimation->IsAnimationPlaying() && !bMoveAction)
    {
        if (IAmBeingDamaged() || m_nMoveState == COMBATAI_MOVE_TO_POSITION || (m_pTarget && m_pTarget->GetIsStunnedOrKnockedDown()))
        {
            CleanMovementVariables();
            return FALSE;
        }
        float fTimeFactor = m_pCreature->m_fTimeFactor;
        float fSpeed = GetCombatSpeed();
        if (m_pCreature->m_bCombatAITargetted || m_pCreature->GetStatus(STATUS_NO_COMBAT_WALK))
        {
            fScale = 1.0f;
        }
        else if (!m_bInitial)
        {
            fScale = 1.5f;
        }
        float fMinStep = (1.0f / fScale) * fSpeed * fDeltaTime;
        float fMaxStep = fSpeed * fScale * fDeltaTime;
        if (m_nMoveState == COMBATAI_MOVE_CLOSER && m_fTargetDistance <= fMinStep && !m_pCreature->m_bCombatAITargetted)
        {
            CleanMovementVariables();
            return FALSE;
        }
        if (m_vMovePosition.m_fX != 0.0f && m_vMovePosition.m_fY != 0.0f)
        {
            if (!m_pCreature->m_bCombatAITargetted && !CheckOrientation())
            {
                CleanMovementVariables();
                return FALSE;
            }
            Vector vPosition = m_pCreature->m_cPositional.m_vPosition;
            float fFraction = 0.05f;
            m_vMovePosition.m_fZ = 0.0f;
            vPosition.m_fZ = 0.0f;
            Vector vMove = m_vMovePosition - vPosition;
            float fDistance = fastmag(vMove);
            if (!m_pCreature->m_bCombatAITargetted)
            {
                if (fDistance > m_fTargetDistance && m_nMoveState == COMBATAI_MOVE_CLOSER)
                {
                    fDistance = m_fTargetDistance;
                }
                else if (fDistance + m_fTargetDistance > 21.0f && m_nMoveState != COMBATAI_MOVE_CLOSER)
                {
                    CleanMovementVariables();
                    return FALSE;
                }
            }
            if (fDistance < fMinStep)
            {
                CleanMovementVariables();
                return FALSE;
            }
            float fStep = fDistance * fFraction;
            while (fStep < fMinStep && fFraction < 1.0f)
            {
                fFraction += 0.05f;
                fStep = fDistance * fFraction;
            }
            if (fStep > fMaxStep)
            {
                fStep = fMaxStep;
            }
            float fMoved = 0.0f;
            BOOL bFinished = TRUE;
            if (fStep >= fMinStep)
            {
                bFinished = FALSE;
                Vector vNewPosition(0.0f, 0.0f, 0.0f);
                vMove.FastNormalize();
                Vector vStep = vMove * fStep * fTimeFactor;
                vPosition.m_fZ = m_pCreature->m_cPositional.m_vPosition.m_fZ;
                vNewPosition = vPosition + vStep;
                vNewPosition.m_fZ = m_pCreature->m_cPositional.m_vPosition.m_fZ;
                if (m_pCreature->SetPrecalculatedPosition(vNewPosition, NULL) == TRUE)
                {
                    bMoved = TRUE;
                    float fWanted = fastmag(vPosition - vNewPosition);
                    Vector vReached = m_pCreature->m_cPositional.m_vPosition;
                    fMoved = fastmag(Vector(vPosition.m_fX - vReached.m_fX, vPosition.m_fY - vReached.m_fY, 0.0f));
                    if (fMoved < fWanted - 0.01f)
                    {
                        AvoidObstacle();
                        bMoved = FALSE;
                    }
                }
                else
                {
                    AvoidObstacle();
                    bMoved = FALSE;
                }
            }
            if (bFinished)
            {
                CleanMovementVariables();
            }
            else if (bMoved)
            {
                fMoved = fMoved / fDeltaTime;
                if (m_pTarget && !m_bScriptedMove)
                {
                    m_pCreature->ReorientToCombatTarget(m_pTarget, TRUE, FALSE);
                }
                m_pCreature->SetAnimationSpeed(fMoved, 0.0f);
                m_pCreature->m_bMovedByAction = FALSE;
                m_pCreature->PlayAnimationBySpeed(m_nMoveState, FALSE);
                m_bMoving = TRUE;
            }
        }
        return bMoved;
    }
    BOOL bReady = FALSE;
    int nPriority = g_pRules->m_cAnimations.GetPriorityType(m_pCreature->m_cAnimationController.GetCurrentAnimation(), NULL);
    if (!m_pCreature->m_pCombatAnimation->IsAnimationPlaying() &&
        (nPriority == ANIMATION_PRIORITY_MOVEMENT_WALK || nPriority == ANIMATION_PRIORITY_COMBATMOVE_WALK || nPriority == ANIMATION_PRIORITY_MOVEMENT_SNEAK || nPriority == ANIMATION_PRIORITY_MOVEMENT_JOG || nPriority == ANIMATION_PRIORITY_MOVEMENT_RUN || nPriority == ANIMATION_PRIORITY_COMBATMOVE_SNEAK || nPriority == ANIMATION_PRIORITY_COMBATMOVE_JOG || nPriority == ANIMATION_PRIORITY_COMBATMOVE_RUN))
    {
        if (!bMoveAction)
        {
            m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
        }
        bReady = TRUE;
    }
    if (bMoveAction && !bReady && !m_bMoving)
    {
        m_bMoving = TRUE;
    }
    return FALSE;
}

// PC 0x00437990
float CCombatAI::GetCombatSpeed()
{
    if (m_nCombatSpeed != MOVESPEED_DEFAULT)
    {
        switch (m_nCombatSpeed)
        {
        case MOVESPEED_SNEAK:
            return m_pCreature->m_pAppearance->m_fDriveAnimSneak;
        case MOVESPEED_WALK:
            return m_pCreature->m_pAppearance->m_fDriveAnimWalk;
        case MOVESPEED_JOG:
            return m_pCreature->m_pAppearance->m_fDriveAnimJog;
        default:
            return m_pCreature->m_pAppearance->m_fDriveAnimRun;
        }
    }
    const Vector& vPosition = m_pCreature->m_cPositional.m_vPosition;
    Vector vDelta(m_vMovePosition.m_fX - vPosition.m_fX, m_vMovePosition.m_fY - vPosition.m_fY, 0.0f);
    float fDistance = fastmag(vDelta);
    if ((!(fDistance > 5.0f) && !m_pCreature->GetStatus(STATUS_NO_COMBAT_WALK)) ||
        !(fDistance > 0.5f) ||
        m_nMoveState != 0 ||
        !m_bInitial ||
        m_pCreature->m_pAppearance->m_nSkeletonType ||
        !(m_pCreature->GetPersonalSpace() < 1.0f))
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree;
        float fSpeed = pStyleTree->GetStyleGroup(m_pCreature->GetCurrentStyle())->m_fCombatWalkSpeed;
        m_pCreature->SetStatus(STATUS_NO_COMBAT_WALK, FALSE, (unsigned int)-1, 2.0f);
        return fSpeed;
    }
    float fSpeed = m_pCreature->m_pAppearance->m_fDriveAnimRun;
    m_pCreature->SetStatus(STATUS_NO_COMBAT_WALK, TRUE, (unsigned int)-1, 2.0f);
    return fSpeed;
}

// PC 0x0043BD30
void CCombatAI::AvoidObstacle()
{
    if (m_pTarget && !m_pCreature->m_bCombatAITargetted)
    {
        float fMoveDistance = fastmag(m_pCreature->m_cPositional.m_vPosition - m_vMovePosition);
        float fTargetDistance = fastmag(m_pCreature->m_cPositional.m_vPosition - m_pTarget->m_cPositional.m_vPosition);
        if (fMoveDistance <= 4.0f || fTargetDistance <= 6.0f)
        {
            m_bAvoidObstacle = FALSE;
        }
        if (m_bAvoidObstacle)
        {
            CCombatAIElement cElement;
            if (m_pCreature->IsPointInActiveCombatAreas(m_vMovePosition) && m_pCreature->SafePoint(m_vMovePosition, TRUE, (unsigned long)-1))
            {
                cElement.m_nMove = -1;
                cElement.m_nType = COMBATAI_ELEMENT_MOVE;
                cElement.m_fDistance = 0.0f;
                cElement.m_vPosition = m_vMovePosition;
                m_pCombatQueue->m_lElements.Add(cElement);
            }
            else
            {
                cElement.m_nMove = -1;
                cElement.m_nType = COMBATAI_ELEMENT_MOVE;
                cElement.m_fDistance = 0.0f;
                cElement.m_vPosition = m_pTarget->m_cPositional.m_vPosition;
                m_pCombatQueue->m_lElements.Add(cElement);
            }
            m_bAvoidObstacle = FALSE;
            CleanMovementVariables();
            return;
        }
        else
        {
            if (m_nMoveState == COMBATAI_MOVE_CLOSER)
            {
                m_bAvoidObstacle = TRUE;
            }
            int nMove;
            do
            {
                if (rand() * RAND_SCALE <= 0.95f)
                {
                    nMove = rand() % 3 + 1;
                }
                else
                {
                    nMove = COMBATAI_MOVE_CLOSER;
                }

            } while (nMove == m_nMoveState);
            float fDistance = (float)(rand() % 3);
            if (nMove == COMBATAI_MOVE_CLOSER)
            {
                MoveCloser(m_pCreature->GetPersonalSpace() + fDistance);
                CleanMovementVariables();
                return;
            }
            if (nMove == COMBATAI_MOVE_AWAY)
            {
                fDistance = (float)(rand() % 3);
                MoveAway(m_pCreature->GetPersonalSpace() + fDistance);
                CleanMovementVariables();
                return;
            }
            if (nMove == COMBATAI_MOVE_ROTATE_LEFT)
            {
                Rotate(m_pCreature->GetPersonalSpace() + fDistance, TRUE);
            }
            else if (nMove == COMBATAI_MOVE_ROTATE_RIGHT)
            {
                Rotate(m_pCreature->GetPersonalSpace() + fDistance, FALSE);
            }
        }
        CleanMovementVariables();
    }
    else
    {
        CleanMovementVariables();
        m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
    }
}

// PC 0x00437B10
BOOL CCombatAI::CheckOrientation()
{
    BOOL bResult = TRUE;
    Vector vOrientation = m_pCreature->m_cPositional.m_vOrientation;
    vOrientation.FastNormalize();
    m_vDesiredOrientation.FastNormalize();
    float fDot = vOrientation * m_vDesiredOrientation;
    if (fDot < 0.5f || fDot > 1.001f)
    {
        bResult = FALSE;
    }
    return bResult;
}

// PC 0x00437B90
void CCombatAI::AddTauntingAnimation()
{
    if (m_pTarget != NULL &&
        g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 &&
        m_bInitial &&
        m_fTargetDistance > 5.0f &&
        10.0f > m_pTarget->m_pCombatAI->m_fMinAttackRange &&
        ThrowCoin(0.3f))
    {
        Vector vDirection = m_pTarget->m_cPositional.m_vPosition - m_pCreature->m_cPositional.m_vPosition;
        vDirection.m_fZ = 0.0f;
        vDirection.Normalize();
        if (vDirection * m_pCreature->m_cPositional.m_vOrientation >= 0.866f)
        {
            CCombatAnimationElement cElement;
            cElement.m_nAnimation = ANIMATION_TAUNT;
            cElement.m_nStyle = m_pCreature->GetCurrentStyle();
            cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
            cElement.m_bCombo = TRUE;
            cElement.m_nType = 0;
            m_pCreature->m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
        }
    }
}

// PC 0x0043DA60
void CCombatAI::FindAttackingMoves()
{
    int nStyle = m_pCreature->GetCurrentStyle();
    m_lAttackingMoves.num = 0;
    m_lAttackingMoves.SetSize(COMBATAI_DAMAGE_RANGES);
    if (nStyle >= 0)
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        int nNumMoves = pStyleTree->GetStyleStorage(nStyle)->m_nNumMoves;
        CStyleAdvanceInfo* pAdvanceInfo = &m_pCreature->GetCurrentStyleDescriptor()->m_cAdvanceInfo;
        unsigned int nMovesLearned = pAdvanceInfo->m_nMovesLearned;
        for (int nMove = 0; nMove < nNumMoves; nMove++)
        {
            if (pStyleTree->GetStyleStorage(nStyle)->GetMoveExists(nMove))
            {
                int nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetMoveAnimation(nMove, nStyle);
                CCombatStyles* pCombatStyles = g_pAppBase->GetCombat()->m_pCombatStyles;
                if (pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->m_bUseDefault)
                {
                    nAnimation += pCombatStyles->m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves;
                }
                int nDamage = pCombatStyles->GetMoveHealthDamage(nAnimation, nStyle);
                int nAIMoveType = g_pAppBase->GetCombat()->GetMoveAIMoveType(nAnimation, nStyle);
                int nChiQuantaCost = pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiQuantaCost;
                unsigned long nPrereqChoices = pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetMove(nMove)->m_nPrereqChoices;
                if ((nAIMoveType == AIMOVETYPE_ATTACK_QUICK || nAIMoveType == AIMOVETYPE_ATTACK_POWER || nAIMoveType == AIMOVETYPE_ATTACK_AREA || nAIMoveType == AIMOVETYPE_CHI) &&
                    (nPrereqChoices & nMovesLearned) == nPrereqChoices && nChiQuantaCost <= 0 && !m_pCreature->AsCPlayerCreature())
                {
                    int nEffectId = g_pAppBase->GetCombat()->GetMoveEffectId(nAnimation, nStyle);
                    if (nEffectId < 0)
                    {
                        int nDamageRange = GetDamageRange(nDamage);
                        m_lAttackingMoves[nDamageRange].Add(nMove);
                    }
                    else
                    {
                        m_lAttackingMoves[COMBATAI_DAMAGE_RANGE_COMBO].Add(nMove);
                    }
                }
            }
        }
    }
}

// PC 0x00438A00
void CCombatAI::SetDamageRanges()
{
    int nMinDamage = 100000;
    int nMaxDamage = -100000;
    float fTotalRange = 0.0f;
    int nRanges = 0;
    int nStyle = m_pCreature->GetCurrentStyle();
    if (nStyle < 0)
    {
        m_nChiThreshold = 0;
        m_nDamageRangeLow = 0;
        m_nDamageRangeHigh = 0;
        m_fMinAttackRange = 0.0f;
        m_fMaxAttackRange = 0.0f;
        return;
    }
    CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
    int nNumMoves = pStyleTree->GetStyleStorage(nStyle)->m_nNumMoves;
    CStyleAdvanceInfo* pAdvanceInfo = &m_pCreature->GetCurrentStyleDescriptor()->m_cAdvanceInfo;
    unsigned int nMovesLearned = pAdvanceInfo->m_nMovesLearned;
    m_bCheckChi = FALSE;
    m_nChiThreshold = 0x7FFFFFFF;
    for (int nMove = 0; nMove < nNumMoves; nMove++)
    {
        if (pStyleTree->GetStyleStorage(nStyle)->GetMoveExists(nMove))
        {
            int nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetMoveAnimation(nMove, nStyle);
            if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
            {
                nAnimation += pStyleTree->GetSharedAnimStorage()->m_nNumMoves;
            }
            int nDamage = g_pAppBase->GetCombat()->GetMoveHealthDamage(nAnimation, nStyle);
            int nEffectId = g_pAppBase->GetCombat()->GetMoveEffectId(nAnimation, nStyle);
            int nType = g_pAppBase->GetCombat()->GetMoveAIMoveType(nAnimation, nStyle);
            int nChiQuantaCost = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiQuantaCost;
            unsigned int nPrereqChoices = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nPrereqChoices;
            if (nType != AIMOVETYPE_ATTACK_QUICK && nType != AIMOVETYPE_ATTACK_POWER &&
                nType != AIMOVETYPE_ATTACK_AREA && nType != AIMOVETYPE_CHI)
            {
                continue;
            }
            if ((nMovesLearned & nPrereqChoices) == nPrereqChoices &&
                nChiQuantaCost <= 0)
            {
                if (nEffectId == -1)
                {
                    if (nDamage < nMinDamage)
                    {
                        nMinDamage = nDamage;
                    }
                    if (nDamage > nMaxDamage)
                    {
                        nMaxDamage = nDamage;
                    }
                }
                if (nType == AIMOVETYPE_CHI)
                {
                    m_bCheckChi = TRUE;
                }
                int nChiCost = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiCost;
                if (nChiCost > 0 && nChiCost < m_nChiThreshold)
                {
                    m_nChiThreshold = nChiCost;
                }
                if (nType != AIMOVETYPE_CHI)
                {
                    int nIntelligence = m_nIntelligence;
                    if (pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nInput != COMBATAI_INPUT_EVADE ||
                        nIntelligence == COMBATAI_INTELLIGENCE_HIGH)
                    {
                        float fRange = GetMoveMaxRange(nAnimation, nStyle);
                        fTotalRange += fRange;
                        nRanges++;
                    }
                }
            }
        }
    }
    if (m_nChiThreshold == 0x7FFFFFFF)
    {
        m_nChiThreshold = 0;
    }
    if (nMinDamage == 100000 && nMaxDamage == -100000)
    {
        nMinDamage = 0;
        nMaxDamage = 0;
    }
    float fBand = (abs(nMaxDamage) - abs(nMinDamage)) / 3.0f;
    m_nDamageRangeLow = (int)fBand + nMinDamage;
    m_nDamageRangeHigh = (int)fBand + m_nDamageRangeLow + 1;
    nRanges = max(nRanges, 1);

    m_fMinAttackRange = fTotalRange / nRanges;
    m_fMaxAttackRange = m_fMinAttackRange + 1.0f;
}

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

// PC 0x0043BFD0
void CCombatAI::OpponentChanged()
{
    CCreature* pCreature = m_pCreature;
    if (pCreature != NULL && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN))
    {
        m_pCombatQueue->RemoveAll();
        if (GetIsMoving(TRUE) && !m_pCreature->m_bCombatAITargetted)
        {
            CleanMovementVariables();
        }

        if (m_pCreature->GetStatus(STATUS_BLOCKING))
        {
            m_pCreature->m_nCombatModeState = 1;
            if (!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
            {
                m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
            }
        }

        if (GetIdle())
        {
            m_pCreature->m_nCombatModeTimer = 1;
            if (!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
            {
                m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
            }
        }
        else if (m_pCreature->GetStatus(STATUS_HEALING))
        {
            m_pCreature->m_nCombatModeTarget = 0;
            m_pCreature->SetStatus(STATUS_HEALING, FALSE, (unsigned int)-1, 2.0f);
        }
    }
}

// PC 0x00438EB0
BOOL CCombatAI::GetIsMoving(BOOL bIncludeRotate)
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

// PC 0x00437D00
void CCombatAI::CleanMovementVariables()
{
    int nAction = m_pCreature->GetCGameObject_AI()->GetCurrentActionId();
    if (nAction != 0 && nAction != ACTION_PUSHBACKTOPOINT && (m_bMoving || m_bRotating) &&
        g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
    {
        m_pCreature->GetCGameObject_AI()->ClearAllActions();
    }

    m_bScriptedMove = FALSE;
    m_bMoving = FALSE;
    m_bRotating = FALSE;
    m_vMovePosition.m_fX = 0.0f;
    m_vMovePosition.m_fY = 0.0f;
    m_bMovingToPosition = FALSE;
    m_nMoveDirection = 0;
    m_nRotateDirection = 0;
    m_nMoveTime = 0;
    if (m_nCombatSpeed >= 0 || m_pCreature->GetStatus(STATUS_NO_COMBAT_WALK))
    {
        m_pCreature->SetStatus(STATUS_NO_COMBAT_WALK, FALSE, (unsigned int)-1, 2.0f);
    }
    m_nCombatSpeed = MOVESPEED_DEFAULT;

    if (m_pCreature->m_bCombatAITargetted)
    {
        m_pCreature->m_bCombatAITargetted = FALSE;
        m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
    }
}

// PC 0x00437DE0
BOOL CCombatAI::CanExecuteMove(int nMove)
{
    BOOL bResult = TRUE;
    unsigned int nStyle = m_pCreature->GetCurrentStyle();
    CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
    if (pStyleTree == NULL)
    {
        return FALSE;
    }
    if (nStyle >= (unsigned int)pStyleTree->m_nNumStyleGroups)
    {
        return FALSE;
    }
    CStyleStorage* pStyleStorage = pStyleTree->m_pStyleGroups[nStyle].m_pStyleStorage;
    if (pStyleStorage == NULL || nMove < 0 || nMove >= pStyleStorage->m_nNumMoves)
    {
        return FALSE;
    }
    int nHealthCost = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nHealthCost;
    int nChiCost = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nChiCost;
    int nDrunkCost = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nDrunkCost;
    if (nHealthCost > 0 && m_pCreature->GetHealth() < nHealthCost)
    {
        bResult = FALSE;
    }
    else if (nChiCost > 0 && m_pCreature->GetChi() < nChiCost)
    {
        CCrustEffect::Create(CRUST_EFFECT_NO_CHI, m_pCreature->m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
        bResult = FALSE;
    }
    else if (nDrunkCost > 0 && m_pCreature->GetDrunk() < nDrunkCost)
    {
        bResult = FALSE;
    }
    return bResult;
}

// PC 0x00437F20
void CCombatAI::ResetCombatAnimation()
{
    if (!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
        m_pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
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
BOOL CCombatAI::SetAvoidState(int nState, BOOL bAvoid)
{
    if (nState >= 0 && nState < COMBATAI_NUM_AVOID_STATES)
    {
        m_abAvoidCombatState[nState] = bAvoid;
        return TRUE;
    }
    return FALSE;
}

BOOL CCombatAI::GetAvoidState(int nState)
{
    if (nState >= 0 && nState < 6)
    {
        return m_abAvoidCombatState[nState];
    }
    return FALSE;
}

// PC 0x00437FA0
BOOL CCombatAI::GetAvoidCombatState(int nState)
{
    if (nState >= 0 && nState < COMBATAI_NUM_AVOID_STATES)
    {
        return m_abAvoidCombatState[nState];
    }
    return FALSE;
}

// PC 0x00438F10
void CCombatAI::VerifyFocusMode()
{
    if (m_pCreature != NULL)
    {
        int nType = m_pCombatQueue->GetType(m_pCombatQueue->m_lElements.num - 1);
        if (g_pAppBase->GetFocusCreature() == m_pCreature->m_oidSelf)
        {
            if (nType != COMBATAI_ELEMENT_ATTACK || rand() * RAND_SCALE <= 0.1f)
            {
                g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
            }
        }
        else if (m_pCreature->m_cFocus.m_fStatCur > 0.0)
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (g_pAppBase->GetFocusCreature() == pPlayer->m_oidSelf && ThrowCoin(0.3f))
            {
                g_pAppBase->ActivateFocusMode(m_pCreature->m_oidSelf);
            }
        }
    }
}

void CCombatAIQueue::RemoveElement(int nIndex)
{
    m_lElements.DelIndex(nIndex);
}

// PC 0x00439030
void CCombatAIQueue::AddElement(int nMove, int nType, float fDistance, Vector vPosition)
{
    CCombatAIElement cElement;
    cElement.m_nMove = nMove;
    cElement.m_nType = nType;
    cElement.m_fDistance = fDistance;
    cElement.m_vPosition = vPosition;
    m_lElements.Add(cElement);
}

// PC 0x00439080
void CCombatAIQueue::RemoveAll()
{
    m_lElements.RemoveAll(FALSE);
}

// PC 0x00437FC0
float CCombatAI::GetMoveMinRange(int nAnimation, int nStyle)
{
    if (nAnimation >= 0 && nAnimation < COMBAT_MAX_ANIMATION)
    {
        float fRange = g_pAppBase->GetCombat()->GetMoveMinRange(nAnimation, nStyle);
        int nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
        float fPadding = 0.0f;
        g_pRules->Get2DArrays()->Get2DA(TWODA_DIFFMODIFY)->GetFLOATEntry(nDifficulty, DIFFMODIFY_COLUMN_AIDISTANCEPADDING, &fPadding);
        return fRange + fPadding;
    }
    return 0.0f;
}

// PC 0x00438040
float CCombatAI::GetMoveMaxRange(int nAnimation, int nStyle)
{
    float fRange = 0.0f;
    if (nAnimation < 0)
    {
        return m_fMinAttackRange;
    }
    int nSpell = g_pAppBase->GetCombat()->GetMoveSpellId(nAnimation, nStyle);
    float fRangeMod;
    if (nSpell > 0)
    {
        fRangeMod = m_pCreature->GetCurrentStyleDescriptor()->m_fRangeMod;
        g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetFLOATEntry(nSpell, SPELLS_COLUMN_RANGE, &fRange);
    }
    if (nSpell > 0 && fRange > 0.0f)
    {
        fRange = fRangeMod * fRange;
    }
    else
    {
        fRange = g_pAppBase->GetCombat()->GetMoveMaxRange(nAnimation, nStyle);
    }
    int nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
    float fPadding = 0.0f;
    g_pRules->Get2DArrays()->Get2DA(TWODA_DIFFMODIFY)->GetFLOATEntry(nDifficulty, DIFFMODIFY_COLUMN_AIDISTANCEPADDING, &fPadding);
    return fPadding + fRange;
}

// PC 0x00439090
void CCombatAIQueue::RemoveAllOfType(int nType)
{
    int nIndex = 0;
    while (nIndex < m_lElements.num)
    {
        CCombatAIElement* pElement = &m_lElements[nIndex];
        if (pElement->m_nType == nType)
        {
            m_lElements.DelIndex(nIndex);
        }
        else
        {
            nIndex++;
        }
    }
}

// PC 0x0043E280
void CCombatAIQueue::SendNextElementToCombatAnimationSystem(CCreature* pCreature)
{
    float fModifier;
    CCombatAI* pCombatAI = pCreature->m_pCombatAI;
    CCombatAnimation* pCombatAnimation = pCreature->m_pCombatAnimation;
    int nStyle = pCreature->GetCurrentStyle();
    if (!CanQueueMove(pCreature))
    {
        return;
    }
    if (m_lElements.GetSize() - 1 < 0)
    {
        return;
    }
    if (pCreature->GetStatus(STATUS_CAMERA_TRANSITION))
    {
        pCreature->m_pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
        return;
    }
    if (m_bClearEvasion)
    {
        pCreature->m_pCombatAI->DoEvasion(COMBATAI_EVADE_FORWARD);
        m_bClearEvasion = FALSE;
    }
    if (pCombatAI->m_bFocusMode)
    {
        pCombatAI->VerifyFocusMode();
    }
    VerifyNextMovePosition(pCreature);
    if (pCombatAI->m_nCombatAIState == COMBATAI_STATE_MOVE && m_lElements.GetSize() - 1 >= 0 && m_lElements[m_lElements.GetSize() - 1].m_nType != COMBATAI_ELEMENT_MOVE)
    {
        pCombatAI->ResetCombatAnimation();
    }
    pCombatAI->m_bRotating = FALSE;
    if (m_lElements.GetSize() - 1 < 0)
    {
        return;
    }
    switch (m_lElements[m_lElements.GetSize() - 1].m_nType)
    {
        case COMBATAI_ELEMENT_MOVE:
            if (CalculateDesiredPosition(pCreature))
            {
                pCombatAI->m_bRotating = TRUE;
                pCombatAI->m_nCombatAIState = COMBATAI_STATE_MOVE;
            }
            break;
        case COMBATAI_ELEMENT_BLOCK:
        {
            int nMove = m_lElements[m_lElements.GetSize() - 1].m_nMove;
            if (nMove == COMBATAI_EVADE_FORWARD || nMove == COMBATAI_EVADE_BACK || nMove == COMBATAI_EVADE_LEFT || nMove == COMBATAI_EVADE_RIGHT)
            {
                pCombatAI->QueueEvasion(m_lElements[m_lElements.GetSize() - 1].m_nMove);
            }
            else
            {
                CCombatAnimationElement cElement;
                int nElement = m_lElements.GetSize() - 1;
                int nAnimation = m_lElements[nElement].m_nMove;
                if (nAnimation == ANIMATION_BLOCK)
                {
                    pCreature->m_nBlockAnimation = ANIMATION_BLOCK;
                }
                cElement.m_nAnimation = nAnimation;
                cElement.m_nStyle = nStyle;
                cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
                cElement.m_nType = COMBAT_ANIM_TYPE_BLOCK;
                pCombatAI->m_nBlockTime = (int)m_lElements[nElement].m_fDistance;
                if (!pCombatAnimation->QueueCombatAnimation(cElement, FALSE))
                {
                    pCombatAI->m_nBlockTime = 0;
                }
            }
            pCombatAI->m_nCombatAIState = COMBATAI_STATE_BLOCK;
            break;
        }
        case COMBATAI_ELEMENT_IDLE:
        {
            CCombatAnimationElement cElement;
            int nAnimation = m_lElements[m_lElements.GetSize() - 1].m_nMove;
            float fTime = m_lElements[m_lElements.GetSize() - 1].m_fDistance;
            int nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
            fModifier = 0.0f;
            g_pRules->Get2DArrays()->Get2DA(TWODA_DIFFMODIFY)->GetFLOATEntry(nDifficulty, DIFFMODIFY_COLUMN_IDLETIME, &fModifier);
            fTime = max(fModifier * fTime, 0.0f);
            pCreature->m_nCombatModeTimer = (int)fTime;
            if (nAnimation == ANIMATION_IDLE_READY)
            {
                pCombatAnimation->PlayReadyAnimation(READY_ANIMATION_DEFAULT_BLEND);
            }
            else
            {
                cElement.m_nAnimation = nAnimation;
                cElement.m_nStyle = nStyle;
                cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
                cElement.m_nType = COMBAT_ANIM_TYPE_IDLE;
                pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
            }
            pCombatAI->m_nCombatAIState = COMBATAI_STATE_IDLE;
            break;
        }
        case COMBATAI_ELEMENT_HEAL:
            if (pCombatAI->m_bInitial)
            {
                int nHealthBase = pCreature->GetHealthBase();
                int nHealth = pCreature->GetHealth();
                int nHeal = (int)m_lElements[m_lElements.GetSize() - 1].m_fDistance;
                if (nHealth < nHealthBase)
                {
                    if (nHeal > nHealthBase - nHealth)
                    {
                        nHeal = nHealthBase - nHealth;
                    }
                    float fCost = (float)nHeal * pCreature->GetCurrentStyleDescriptor()->m_fChiHealCost;
                    if (nHeal > 1 && pCreature->GetChi() > fCost)
                    {
                        pCreature->SetStatus(STATUS_HEALING, TRUE, (unsigned int)-1, 2.0f);
                        float fHealSpeed = pCreature->GetCurrentStyleDescriptor()->m_fHealSpeed;
                        float fHealRate = pCreature->GetHealthBase() * (fHealSpeed * 0.01f);
                        pCreature->m_nCombatModeTarget = (int)(1.0f / fHealRate / g_pAppBase->m_fFrameTime * (float)nHeal);
                        pCombatAI->m_nCombatAIState = COMBATAI_STATE_HEAL;
                    }
                }
            }
            break;
        case COMBATAI_ELEMENT_ATTACK:
            int nMove = m_lElements[m_lElements.GetSize() - 1].m_nMove;
            if (pCombatAI->CanExecuteMove(nMove))
            {
                g_pAppBase->m_pCombat->m_pCombatStyles->ExecuteMoveByLineNumber(m_lElements[m_lElements.GetSize() - 1].m_nMove, pCreature);
                m_bMoveExecuted = TRUE;
                m_bMovedAway = FALSE;
                pCombatAI->m_bCheckLineOfSight = FALSE;
                nMove = m_lElements[m_lElements.GetSize() - 1].m_nMove;
                m_bClearEvasion = CheckClearEvasion(pCreature, nMove);
            }
            pCombatAI->m_nCombatAIState = COMBATAI_STATE_ATTACK;
            break;
    }
    if (m_lElements[m_lElements.GetSize() - 1].m_nType == COMBATAI_ELEMENT_ATTACK)
    {
        float fRepeat = m_lElements[m_lElements.GetSize() - 1].m_fDistance - 1.0f;
        if (fRepeat >= 1.0f)
        {
            m_lElements[m_lElements.GetSize() - 1].m_fDistance = fRepeat;
        }
        else
        {
            m_lElements.DelIndex(m_lElements.GetSize() - 1);
        }
    }
    else
    {
        m_lElements.DelIndex(m_lElements.GetSize() - 1);
    }
    if (m_lElements.GetSize() > COMBATAI_QUEUE_LENGTH)
    {
        CleanCombatQueue();
    }
}

// PC 0x0043C0D0
BOOL CCombatAIQueue::VerifyNextMovePosition(CCreature* pCreature)
{
    CCombatAI* pCombatAI = pCreature->m_pCombatAI;
    if (m_lElements.GetSize() == 0)
    {
        return FALSE;
    }
    if (m_lElements.GetSize() == 0 || m_lElements[m_lElements.GetSize() - 1].m_nType != COMBATAI_ELEMENT_ATTACK)
    {
        return FALSE;
    }
    if (pCombatAI->GetIsMoving(TRUE) || (m_bMovedAway == TRUE && !m_bMoveExecuted))
    {
        return FALSE;
    }
    CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
    int nStyle = pCreature->GetCurrentStyle();
    int nMove = m_lElements[m_lElements.GetSize() - 1].m_nMove;
    pCombatAI->m_bCheckLineOfSight = FALSE;
    if (nMove >= 0 && nMove < pStyleTree->GetStyleStorage(nStyle)->GetNumMoves())
    {
        int nAnimation = pStyleTree->GetStyleStorage(nStyle)->GetMove(nMove)->m_nAnimation;
        if (pStyleTree->GetStyleStorage(nStyle)->m_bUseDefault)
        {
            nAnimation += pStyleTree->GetSharedAnimStorage()->m_nNumMoves;
        }
        if (nAnimation >= 0 && nAnimation < COMBAT_MAX_ANIMATION)
        {
            float fMaxRange = pCombatAI->GetMoveMaxRange(nAnimation, nStyle);
            float fMinRange = pCombatAI->GetMoveMinRange(nAnimation, nStyle);
            float fDistance = pCombatAI->m_fTargetDistance;
            if (fDistance > fMaxRange)
            {
                float fCloser = 0.0f;
                if (pCombatAI->ThrowCoin(0.5f))
                {
                    float fRandom = rand() * RAND_SCALE;
                    if (fRandom > 0.0f)
                    {
                        fCloser = fRandom * 4.0f;
                    }
                }
                pCombatAI->MoveCloser(fDistance - fMaxRange + fCloser);
                return TRUE;
            }
            if (fMinRange - 0.5f > fDistance)
            {
                pCombatAI->MoveAway(fMinRange - fDistance);
                m_bMovedAway = TRUE;
                m_bMoveExecuted = FALSE;
                return TRUE;
            }
            if (fMaxRange > 10.0f && pCreature->m_pAppearance && pCombatAI->m_pTarget && pCombatAI->m_pTarget->m_pAppearance)
            {
                float fHeight = pCreature->m_pAppearance->GetHeight();
                Vector vStart = pCreature->m_cPositional.m_vPosition;
                vStart.m_fZ += fHeight;
                Vector vEnd = pCombatAI->m_pTarget->m_cPositional.m_vPosition;
                vEnd.m_fZ += pCombatAI->m_pTarget->m_pAppearance->GetHeight();
                CWalkHitInfo cHitInfo;
                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
                cHitInfo.m_bIgnoreHeight = FALSE;
                float fWidth = pCreature->GetPersonalSpace();
                if (g_pAppBase->GetCampaign()->GetActiveArea()->TestDirectLine(vStart, vEnd, fWidth, fHeight, &cHitInfo, pCreature->m_oidSelf, FALSE) != TRUE &&
                    cHitInfo.m_oidBlocker != pCombatAI->m_pTarget->m_oidSelf.m_nId)
                {
                    pCombatAI->MoveCloser(fDistance - fMinRange);
                    pCombatAI->m_bCheckLineOfSight = TRUE;
                }
            }
            if (!pCombatAI->m_bCheckLineOfSight && !pCombatAI->m_nMoveDirection)
            {
                CCreature* pClosest = pCombatAI->GetClosestCreature(1.5f);
                if (pClosest)
                {
                    int nValidity = pCreature->m_cTargetingSystem.GetCombatTargetValidity(pClosest, TRUE);
                    if (nValidity == TARGET_VALIDITY_FRIENDLY || nValidity == TARGET_VALIDITY_NEUTRAL)
                    {
                        if (!pCombatAI->m_bInitial && pCombatAI->ThrowCoin(0.5f))
                        {
                            m_lElements.DelIndex(m_lElements.GetSize() - 1);
                            return FALSE;
                        }
                        float fDistanceAway = fastmag(pClosest->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition);
                        float fAway = fDistanceAway * (rand() * RAND_SCALE) + 0.5f;
                        switch (pCombatAI->FindTargetOrientation(pClosest->m_cPositional.m_vPosition, pCreature->m_cPositional.m_vOrientation, TRUE))
                        {
                            case COMBAT_DIRECTION_LEFT:
                                pCombatAI->Rotate(pCreature->GetPersonalSpace() + fAway, FALSE);
                                break;
                            case COMBAT_DIRECTION_RIGHT:
                                pCombatAI->Rotate(pCreature->GetPersonalSpace() + fAway, TRUE);
                                break;
                        }
                        pCombatAI->m_nMoveDirection = 1;
                    }
                }
            }
            return FALSE;
        }
    }
    m_lElements.RemoveAll(FALSE);
    pCombatAI->MoveCloser(1.0f);
    return FALSE;
}

// PC 0x004390F0
void CCombatAIQueue::CleanCombatQueue()
{
    while (m_lElements.num > COMBATAI_QUEUE_LENGTH)
    {
        m_lElements.DelIndex(0);
    }
}

// PC 0x0043DF70
BOOL CCombatAIQueue::CanQueueMove(CCreature* pCreature)
{
    BOOL bResult = TRUE;
    CCombatAnimation* pCombatAnimation = pCreature->GetCombatAnimation();
    CCombatAI* pCombatAI = pCreature->m_pCombatAI;
    if (pCreature->m_nCombatRound > 0 || pCombatAI->GetIsMoving(TRUE) || pCreature->GetStatus(STATUS_BLOCKING) || pCombatAI->GetIdle() ||
        pCreature->GetStatus(STATUS_HELPLESS) || pCreature->GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        bResult = FALSE;
    }
    int nAction = pCreature->GetCGameObject_AI()->GetCurrentActionId();
    if (bResult && nAction != 0)
    {
        bResult = FALSE;
    }
    if (m_lElements.GetSize() < 1 || pCombatAI->m_bStatusChanged)
    {
        if (!pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED))
        {
            pCombatAI->TakeCombatDecision();
            pCombatAI->m_bStatusChanged = FALSE;
        }
        while (m_lElements.GetSize() > COMBATAI_QUEUE_LENGTH)
        {
            m_lElements.DelIndex(0);
        }
    }
    if (m_lElements.GetSize() <= 0)
    {
        bResult = FALSE;
    }
    if (bResult)
    {
        switch (m_lElements[m_lElements.GetSize() - 1].m_nType)
        {
        case COMBATAI_ELEMENT_MOVE:
            if (pCombatAnimation->IsAnimationPlaying())
            {
                bResult = FALSE;
                if (pCombatAI->IAmBeingDamaged())
                {
                    m_lElements.DelIndex(m_lElements.GetSize() - 1);
                }
            }
            break;
        case COMBATAI_ELEMENT_BLOCK:
        {
            int nMove = m_lElements[m_lElements.GetSize() - 1].m_nMove;
            if ((nMove == COMBATAI_EVADE_FORWARD || nMove == COMBATAI_EVADE_BACK || nMove == COMBATAI_EVADE_LEFT || nMove == COMBATAI_EVADE_RIGHT) &&
                pCombatAnimation->IsAnimationPlaying())
            {
                if (pCreature->GetStatus(STATUS_DAMAGE_REACTION))
                {
                    pCombatAnimation->Reset(FALSE, FALSE);
                }
                else
                {
                    bResult = FALSE;
                }
            }
            else if (pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) || pCreature->GetStatus(STATUS_KNOCKED_BACK))
            {
                bResult = FALSE;
                m_lElements.DelIndex(m_lElements.GetSize() - 1);
            }
            else if (pCombatAnimation->IsDelayed())
            {
                pCombatAnimation->CountDownDelay(TRUE);
            }
            break;
        }
        case COMBATAI_ELEMENT_IDLE:
            if (pCombatAnimation->IsAnimationPlaying())
            {
                bResult = FALSE;
                if (pCombatAI->IAmBeingDamaged())
                {
                    m_lElements.DelIndex(m_lElements.GetSize() - 1);
                }
            }
            break;
        case COMBATAI_ELEMENT_HEAL:
            if (pCreature->GetStatus(STATUS_HEALING))
            {
                bResult = FALSE;
                m_lElements.DelIndex(m_lElements.GetSize() - 1);
            }
            break;
        case COMBATAI_ELEMENT_ATTACK:
            if (pCombatAnimation->IsAnimationPlaying() || !ValidOrientation(pCreature))
            {
                bResult = FALSE;
            }
            break;
        }
    }
    return bResult;
}

// PC 0x00438130
BOOL CCombatAIQueue::CheckClearEvasion(CCreature* pCreature, int nMove)
{
    BOOL bResult = FALSE;
    if (pCreature->m_pCombatAI->m_fTargetDistance > 5.0f)
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        if (pStyleTree != NULL &&
            pStyleTree->GetStyleStorage(pCreature->GetCurrentStyle()) != NULL &&
            nMove >= 0 &&
            nMove < pStyleTree->GetStyleStorage(pCreature->GetCurrentStyle())->m_nNumMoves &&
            pStyleTree->GetStyleStorage(pCreature->GetCurrentStyle())->GetMove(nMove)->m_nInput == COMBATAI_INPUT_EVADE)
        {
            int nChance = pCreature->m_pCombatAI->m_nAdvancedEvasionChance;
            if (pCreature->m_pCombatAI->ThrowCoin(nChance * 0.01f))
            {
                bResult = TRUE;
            }
        }
    }
    return bResult;
}

// PC 0x00438210
BOOL CCombatAIQueue::ValidOrientation(CCreature* pCreature)
{
    CObjectId oidTarget = pCreature->GetMainCombatTarget();
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pTarget != NULL && pTarget->AsCPlayerCreature() == NULL)
    {
        Vector vOrientation = pCreature->m_cPositional.m_vOrientation;
        Vector vDirection = pTarget->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition;
        vOrientation.FastNormalize();
        vDirection.FastNormalize();
        if (vOrientation * vDirection < 0.86f)
        {
            pCreature->ReorientToCombatTarget(pTarget, TRUE, FALSE);
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x00439110
BOOL CCombatAIQueue::CalculateDesiredPosition(CCreature* pCreature)
{
    if (m_lElements.num - 1 < 0 || m_lElements[m_lElements.num - 1].m_nType != COMBATAI_ELEMENT_MOVE)
    {
        return FALSE;
    }
    float fDistance = m_lElements[m_lElements.num - 1].m_fDistance;
    int nMove = m_lElements[m_lElements.num - 1].m_nMove;
    Vector vSide(0.0f, 0.0f, 0.0f);
    Vector vPosition;
    Vector vDirection = pCreature->m_cPositional.m_vOrientation;
    vDirection.FastNormalize();
    CCombatAI* pCombatAI = pCreature->m_pCombatAI;
    if (nMove != COMBATAI_MOVE_TO_POSITION && pCreature->m_pAppearance->m_fDriveAnimWalk * g_pAppBase->GetFrameTime() > fDistance)
    {
        return FALSE;
    }
    switch (nMove)
    {
        case COMBATAI_MOVE_CLOSER:
            vPosition = pCreature->m_cPositional.m_vPosition + vDirection * fDistance;
            break;
        case COMBATAI_MOVE_AWAY:
            vPosition = pCreature->m_cPositional.m_vPosition - vDirection * fDistance;
            if (!pCreature->IsPointInActiveCombatAreas(vPosition))
            {
                vSide.m_fX = -vDirection.m_fY;
                vSide.m_fY = vDirection.m_fX;
                vPosition = pCreature->m_cPositional.m_vPosition + vSide * fDistance;
            }
            break;
        case COMBATAI_MOVE_ROTATE_LEFT:
            vSide.m_fX = -vDirection.m_fY;
            vSide.m_fY = vDirection.m_fX;
            vPosition = pCreature->m_cPositional.m_vPosition + vSide * fDistance;
            break;
        case COMBATAI_MOVE_ROTATE_RIGHT:
            vSide.m_fX = vDirection.m_fY;
            vSide.m_fY = -vDirection.m_fX;
            vPosition = pCreature->m_cPositional.m_vPosition + vSide * fDistance;
            break;
        case COMBATAI_MOVE_TO_POSITION:
            if (pCreature->GetArea()->GetGrid())
            {
                Vector vTarget = m_lElements[m_lElements.GetSize() - 1].m_vPosition;
                CObjectId oidTarget;
                if (pCreature->GetMainCombatTarget() != CObjectId::INVALID_OID)
                {
                    oidTarget = pCreature->GetMainCombatTarget();
                }
                else
                {
                    oidTarget = pCreature->GetBackgroundCombatTarget();
                }
                float fRange = 10.0f;
                if (pCreature->GetIsNeutral())
                {
                    fRange = 0.0f;
                }
                vTarget.m_fZ = pCreature->m_cPositional.m_vPosition.m_fZ;
                unsigned char nCell = pCreature->GetArea()->GetGrid()->GetCellCost(pCreature->GetArea()->GetGrid()->GetCellAtPoint(vTarget.m_fX, vTarget.m_fY, FALSE));
                if (nCell != PATH_COST_BLOCKED && nCell != PATH_COST_INVALID)
                {
                    if (pCreature->GetStatus(STATUS_REFLEXIVE_MOVE))
                    {
                        pCreature->AddMoveToPointAction(ACTION_GROUP_NEW, vTarget, CObjectId::INVALID_OID.m_nId, TRUE, 0.0f, fRange, -1, 50);
                    }
                    else
                    {
                        pCreature->AddMoveToPointAction(ACTION_GROUP_NEW, vTarget, oidTarget.m_nId, TRUE, 10.0f, fRange, -1, 50);
                    }
                }
            }
            break;
        default:
            return FALSE;
    }
    Vector vElement = m_lElements[m_lElements.GetSize() - 1].m_vPosition;
    if (vElement.m_fX != 0.0f && vElement.m_fY != 0.0f)
    {
        vPosition = vElement;
    }
    pCombatAI->m_vMovePosition = vPosition;
    pCombatAI->m_nMoveState = nMove;
    pCombatAI->SetDesiredOrientation(vDirection);
    return TRUE;
}

// PC 0x00439580
void CCombatAI::SetNeutralStatus(unsigned short nStatus, BOOL bSet, unsigned long nFlag)
{
    BOOL bFlag = FALSE;
    if (nFlag != (unsigned int)-1)
    {
        bFlag = TRUE;
    }

    if (bSet)
    {
        if (!GetNeutralStatus(nStatus) || (bFlag && !m_cNeutralStatusList.HasStatus(nStatus, nFlag)))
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

// PC 0x004382F0
BOOL CCombatAI::GetNeutralStatus(unsigned short nStatus)
{
    return m_cNeutralStatusList.HasStatus(nStatus);
}

BOOL CCombatAI::GetNeutralStatus(unsigned short nStatus, unsigned long nFlags)
{
    return m_cNeutralStatusList.HasStatus(nStatus, nFlags);
}

// PC 0x00438300
unsigned long CCombatAI::GetNeutralStatusFlag(unsigned short nStatus)
{
    return m_cNeutralStatusList.GetStatus(nStatus)->m_nFlag;
}

void CCombatAI::RemoveAllNeutralStatus()
{
    m_cNeutralStatusList.ClearAllStatuses(FALSE);
}

// PC 0x00438320
void CCombatAI::ClearNeutralStatus()
{
    m_cNeutralStatusList.ClearAllStatuses(FALSE);
}
