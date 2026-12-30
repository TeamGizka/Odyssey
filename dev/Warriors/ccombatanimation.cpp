///////////////////////////////////////////////////////////////////////////////
//  ccombatanimation.cpp
//
//  The combat animations of a creature: the queue of its moves, the switch of
//  its style and the animations of damage, death and getting up.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>

#include "../Math3D/math3d.h"
#include "ccombatanimation.h"
#include "ccombatanimqueue.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "ccombat.h"
#include "ccombatcd.h"
#include "ccombatdamage.h"
#include "ccombatai_npc.h"
#include "ccombatinput.h"
#include "ccutscenemoves.h"
#include "canimbase.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "ccombatstyles.h"
#include "ccreatureappearance.h"
#include "ccrusteffect.h"
#include "cplayercreature.h"
#include "crules.h"
#include "../Aurora/aurbehavior.h"
#include "../Aurora/aurcamera.h"
#include "cbehaviourcamera.h"
#include "cbehaviorcombatcamera.h"
#include "cgameeffect.h"
#include "Lti/RenderSystem.h"
#include "../CommonInclude/exoresman.h"

// The moves of a style that are not attacks (CCombatAnimationElement::m_nAnimation)
#define COMBAT_ANIM_REMOVED             4
#define COMBAT_ANIM_BLOCK_STYLE_SWITCH  2
#define COMBAT_ANIM_NONE                0xC8
#define COMBAT_ANIMATION_VICTORY        110

// The kinds of a queued animation
#define COMBAT_ANIM_TYPE_EVASION        4
#define COMBAT_ANIM_TYPE_KNOCKDOWN      5
#define COMBAT_ANIM_TYPE_DEATH          7
#define COMBAT_ANIM_TYPE_GETUP          10
#define COMBAT_ANIM_TYPE_ATTACK         0
#define COMBAT_ANIM_TYPE_KNOCKBACK      6
#define COMBAT_ANIM_TYPE_DYING          8
#define COMBAT_ANIM_TYPE_CUTSCENE       12
#define COMBAT_ANIM_TYPE_LANDING        16
#define COMBAT_ANIM_TYPE_EVADE          17
#define COMBAT_ANIM_TYPE_NONE           15

// The meta animations
#define META_ANIMATION_RESET            0
#define META_ANIMATION_RESET_IF_ALIVE   1
#define META_ANIMATION_SWITCH_STYLE     2
#define META_ANIMATION_BLOCK            3
#define META_ANIMATION_IGNORE           4

// The input of a move (CMoveStorage::m_nInput) and what kind of move it is
#define MOVE_INPUT_ATTACK               1
#define MOVE_INPUT_EVASION              0x100
#define MOVE_INPUT_BLOCK                0x101
#define MOVE_TYPE_NONE                  0
#define MOVE_TYPE_FIRST                 1
#define MOVE_TYPE_SECOND                2
#define MOVE_TYPE_THIRD                 3
#define MOVE_TYPE_EVASION               4
#define MOVE_TYPE_BLOCK                 5

// The animations of getting up and dying
#define GETUP_ANIMATION                 48
#define GETUP_ANIMATION_INSTANT         59
#define DEATH_ANIMATION_FRONT           63
#define DEATH_ANIMATION_DEFAULT         65
#define DEATH_ANIMATION_BACK            184

#define STATUS_KNOCKED_BACK             24
#define STATUS_BLOCK_EFFECTS            44
#define STATUS_DEAD_FRONT               85
#define STATUS_DEAD_BACK                86

#define STATUS_HELD                     2
#define STATUS_WOUNDED                  50
#define STATUS_FACE_PLAYER              53
#define STATUS_QUEUED_ANIMATION         62
#define STATUS_FOCUS_READY              77
#define STATUS_PARALYZED_READY          78
#define STATUS_VICTORY_READY            79

// The ways a creature stands ready, rows of the table of ready animations
#define READY_ANIMATION_DEFAULT         0
#define READY_ANIMATION_DRUNK           1
#define READY_ANIMATION_HELD            2
#define READY_ANIMATION_WOUNDED         3
#define READY_ANIMATION_FACE_PLAYER     4
#define READY_ANIMATION_PARALYZED       5
#define READY_ANIMATION_FOCUS           7
#define READY_ANIMATION_VICTORY         8

// The one large creature that can be drunk
#define APPEARANCE_LARGE_DRUNK          55

#define COMBAT_ANIM_TYPE_NEUTRAL        11

// The models of a creature
// The animation of a style switch, and how long an animation has to play before its end counts
#define COMBAT_ANIM_TYPE_STYLE_SWITCH   9
#define MIN_ANIMATION_TIME              0.05f
#define MAX_ANIMATION_NAME              64
#define STATUS_SLAM_RECOVERY            28
#define ANIMATION_RECOVER               32
#define ANIMATION_VICTORY               260
#define ANIMATION_RECOVER_START         382

#define MODEL_ALL_PARTS                 255
#define MODEL_WEAPON                    254

// What the player holds down to block
#define BLOCK_BUTTONS                   0x1111
#define BLOCK_BUTTON                    0x10
#define BLOCK_ANIMATION                 74


#define READY_ANIMATION_BLEND_TIME      0.04f
const float DEFAULT_ANIMATION_SPEED = 1.0f;

// The status of a creature whose transformation shows its own body
#define STATUS_CHARGE_NEUTRAL           48

// The skeletons that do not follow the human rule of a transformation
#define APPEARANCE_TRANSFORM_SOURCE     48
#define APPEARANCE_TRANSFORM_TARGET     60

extern const int dumpState;                     // whether the animations played are written to the log
extern const int combatinputstyle;              // which QUEUE_RULE_ flags hold for the moves the player asks for
extern const int combatinputstylemaxmoves;      // of the moves the player asks for

// The rules of the moves the player asks for (combatinputstyle)
#define QUEUE_RULE_LIMIT                0x02    // no more than combatinputstylemaxmoves
#define QUEUE_RULE_REPLACE_LAST         0x04    // a new move takes the place of the last one
#define QUEUE_RULE_KEEP_FIRST           0x10    // a different move leaves only the first one
#define QUEUE_RULE_NO_REPEAT            0x20    // the same move is not queued twice
#define QUEUE_RULE_TRANSITIONS          0x40    // transitions stand between the moves

// The states of a resource image file (CExoResMan::GetResourceImageFileState)
//
//
//

// What a move costs before its row is read
#define MOVE_COST_NONE                  9999

// The crusts of a move that cannot be blocked
#define CRUST_NO_LIMIT                  -1

// How long the crust of a style stays
#define CRUST_DURATION_PERMANENT        -2

// The focus every move costs when it is more than 0, for tests
int g_nOverrideFocusCost = 0;

// Set while the player leaves combat, no creature goes back to its ready animation then
extern bool g_EndingCombat;

// PC 0x00441870
CCombatAnimation::CCombatAnimation(CCreature* pCreature)
{
    m_nNeutralAnimation = -1;
    m_nNewStyle = 0;
    m_nNewStyleLevel = 0;
    m_bCameraBehaviorChanged = 0;
    m_lStuntModelStyles.RemoveAll(FALSE);
    m_pCreature = pCreature;
    m_bKeepStuntModel = 0;
    Reset(FALSE, TRUE);
}

// PC 0x00440FD0
void CCombatAnimation::Reset(BOOL bResetQueue, BOOL bResetMeta)
{
    if (bResetMeta || !m_pCreature->GetIsStunnedOrKnockedDown() || bResetQueue)
    {
        m_cAdvAnimQueue.Reset();
        g_pAppBase->GetCombat()->StopCollisionCheck(m_pCreature->GetId());
        SoftReset();
    }
}

// PC 0x004430F0
void CCombatAnimation::ResetExcludingMeta(BOOL bAdvance, BOOL bKeepFollowUps)
{
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_TRANSITION, bAdvance, bKeepFollowUps, TRUE);
        SoftReset();
        if (bAdvance && GetCurrentAnimationIndex() != -1)
        {
            PlayNextAnimationInQueue(FALSE, 0.0f);
        }
    }
}

// PC 0x00443150
void CCombatAnimation::ResetAndRemoveAllOfType(int nType)
{
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        BOOL bHeadRemoved = RemoveAllOfType(nType, TRUE);
        SoftReset();
        if (bHeadRemoved && GetCurrentAnimationIndex() != -1)
        {
            PlayNextAnimationInQueue(FALSE, 0.0f);
        }
    }
}

// PC 0x00440B10
void CCombatAnimation::SoftReset()
{
    m_nDelayTime = 0;
    m_nDelay = 0;
    m_bSwitchingStyle = 0;
    m_nDelayLeft = 0;
    m_nDelayTimeLeft = 0;
    m_bMovementAllowed = FALSE;
    m_bPlayNextAnimation = 0;
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
    if (m_pCreature->AsCPlayerCreature())
    {
        g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = MOVE_ANY;
    }
    m_pCreature->ToggleWeaponStreak(FALSE);
    m_cPlayingAnimation.m_nAnimation = -1;
    m_cPlayingAnimation.m_nStyle = 0;
    m_fAnimationTime = 0.0f;
    FinishCurrentCrustEffects();
    m_pCreature->RemoveSlamVisualEffect();
}

// PC 0x004431B0
void CCombatAnimation::Update()
{
    float fLength;
    float fTime;
    if (m_bPlayNextAnimation)
    {
        m_bPlayNextAnimation = 0;
        PlayNextAnimationInQueue(FALSE, 0.0f);
    }
    if (m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED) && CheckStyleLoadStatus() && !m_pCreature->GetStatus(STATUS_TRANSFORM_START))
    {
        FinishStyleSwitchAnimations(m_nNewStyle, m_nNewStyleLevel);
    }
    if (IsDelayed())
    {
        CountDownDelay(FALSE);
    }
    if (IsAnimationPlaying())
    {
        if (m_fAnimationTime >= MIN_ANIMATION_TIME)
        {
            if (m_cAdvAnimQueue.GetHeadAnimation() != -1 && m_cAdvAnimQueue.GetHeadType() != COMBAT_ANIM_TYPE_TRANSITION)
            {


                void* pAnimation;
                char szAnimation[256];
                char* szMove = (char*)g_pAppBase->GetCombat()->GetMoveName(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
                if (m_cAdvAnimQueue.GetHeadTransition())
                {
                    CExoString sTransition;
                    sTransition.Format("%s%s", szMove, "tran");
                    if (!m_pCreature->GetAnimBase() || (pAnimation = m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimation(sTransition.CStr(), &fTime, &fLength)) == NULL)
                    {
                        sprintf(szAnimation, "done%s", sTransition.CStr());
                        NotifyAnimationDone(szAnimation, FALSE);
                    }
                }
                else if (!m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimation(szMove, &fTime, &fLength))
                {
                    sprintf(szAnimation, "done%s", szMove);
                    NotifyAnimationDone(szAnimation, FALSE);
                }
                else
                {
                    if ((pAnimation = m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimation("blkl1", &fTime, &fLength)) == NULL)
                    {
                        pAnimation = m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimation("blkr1", &fTime, &fLength);
                    }
                    if (pAnimation != NULL)
                    {
                        if (!m_pCreature->GetStatus(STATUS_BLOCKING) || (m_pCreature->AsCPlayerCreature() && g_pAppBase->GetCombat()->m_pCombatInput->m_nButtons != BLOCK_BUTTON))
                        {
                            m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
                            if (m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON))
                            {
                                m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON)->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
                            }
                            m_pCreature->EndBlockEffects(TRUE);
                            RemoveAllOfType(COMBAT_ANIM_TYPE_BLOCK, TRUE);
                            m_bPlayNextAnimation = 1;
                        }
                    }
                }
            }
            else if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_TRANSITION)
            {
                if (m_cAdvAnimQueue.GetHeadAnimation() == META_ANIMATION_BLOCK && !m_pCreature->GetAnimBase()->IsAnimationPlaying(m_cAdvAnimQueue.GetHeadMove()))
                {
                    m_cAdvAnimQueue.AdvanceQueue();
                    if (!m_cAdvAnimQueue.NumberOfAnimsPlaying())
                    {
                        HandleLastAnimationOnQueue(m_cAdvAnimQueue.GetHeadAnimation(), FALSE, FALSE);
                    }
                    else
                    {
                        PlayNextAnimationInQueue(FALSE, 0.0f);
                    }
                }
                else if (m_cAdvAnimQueue.GetHeadAnimation() == META_ANIMATION_SWITCH_STYLE && !m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED))
                {
                    m_pCreature->SetStatus(STATUS_STUNT_MODEL_LOADED, TRUE, -1, 2.0f);
                }
            }
            else
            {
                m_cAdvAnimQueue.Reset();
                m_fAnimationTime = 0.0f;
            }
        }
        else
        {
            m_fAnimationTime += g_pAppBase->GetFrameTime();
        }
    }
    else if (!m_pCreature->m_nCombatState && m_pCreature->m_bCombatCallbacks && !m_pCreature->GetStatus(STATUS_KNOCKED_DOWN))
    {
        // The combat is over: back to the pause animation, and the combat callbacks and stunt models go
        if (!m_pCreature->GetIsStunnedOrKnockedDown())
        {
            if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) || m_pCreature->GetStatus(STATUS_KNOCKED_BACK))
            {
                m_pCreature->SetAnimation(ANIMATION_RECOVER_START, 1.0f, 0, 0.0f, NULL);
                m_pCreature->SetAnimation(ANIMATION_RECOVER, 1.0f, PLAYANIMATION_QUEUE, 0.0f, NULL);
            }
            else if (m_pCreature->m_cAnimationController.m_nCurrentAnimation != ANIMATION_VICTORY)
            {
                m_pCreature->SetPauseAnimation(TRUE);
            }
        }
        m_bKeepStuntModel = 1;
        Reset(FALSE, FALSE);
        CAnimBase* pAnimBase = m_pCreature->GetAnimBase();
        if (pAnimBase)
        {
            Gob* pModel = pAnimBase->GetModel(MODEL_ALL_PARTS);
            if (pModel && m_pCreature->m_bCombatCallbacks)
            {
                pModel->DeregisterStringCallback(m_pCreature->m_pCombatAnimationCallBack);
                m_pCreature->m_bCombatCallbacks = FALSE;
            }
            RemoveStuntModel(m_pCreature->GetCurrentStyle());
        }
        if (m_pCreature->GetIsHenchman())
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            int nHenchman = pPlayer->GetHenchmanIndex(m_pCreature);
            if (pPlayer->GetHenchmanLevelDataPending(nHenchman))
            {
                pPlayer->LoadHenchmanLevelData(nHenchman, m_pCreature, TRUE);
                pPlayer->SetHenchmanLevelDataPending(nHenchman, FALSE);
            }
        }
    }
}

// PC 0x00440530
void CCombatAnimation::FinishCurrentCrustEffects()
{
    if (m_cAdvAnimQueue.GetHeadAnimation() != -1)
    {
        int nEffect = g_pAppBase->GetCombat()->GetMoveVisualEffectId(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
        if (nEffect > 0)
        {
            m_pCreature->RemoveSlamVisualEffect();
            if (CCrustEffect::IsEffectActive(m_pCreature->GetId(), nEffect, TRUE))
            {
                CCrustEffect::Finish(m_pCreature->GetId(), nEffect, FALSE);
            }
        }
    }
}

// PC 0x004419A0
void CCombatAnimation::FinishKnockdownAnimation()
{
    if (m_pCreature->GetStatus(STATUS_KNOCKED_DOWN))
    {
        m_pCreature->DoDeath();
        return;
    }
    if (m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED))
    {
        FinishStyleSwitchAnimations(m_nNewStyle, m_nNewStyleLevel);
    }
    if (!m_pCreature->GetStatus(STATUS_HELPLESS, STATUS_HEALING))
    {
        if (m_pCreature->m_pKnockbackInfo->m_nLandAnimation != -1)
        {
            PlayGetUpAnimation(FALSE, m_pCreature->m_pKnockbackInfo->m_nLandAnimation);
        }
        else if (m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nType == COMBAT_ANIM_TYPE_KNOCKDOWN || m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nType == COMBAT_ANIM_TYPE_DEATH)
        {
            PlayGetUpAnimation(TRUE, -1);
        }
        else
        {
            PlayGetUpAnimation(FALSE, -1);
        }
    }
}

// PC 0x00440BA0
void CCombatAnimation::HandleLastAnimationOnQueue(int nAnimation, BOOL bTransition, BOOL bBlend)
{
    int nType = m_cAdvAnimQueue.GetHeadType();
    int nPlayingStyle = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nStyle;
    unsigned char nStyleLevel = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nStyleLevel;
    BOOL bRemoved = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_bTransition;
    int nHeadAnimation = m_cAdvAnimQueue.GetHeadAnimation();
    int nMove = m_cAdvAnimQueue.GetHeadMove();
    CCreature* pCreature = m_pCreature;
    if (pCreature->GetStatus(STATUS_STUNNED) || pCreature->GetStatus(STATUS_KNOCKED_DOWN))
    {
        PlayDeadAnimation();
        return;
    }
    m_cAdvAnimQueue.RemoveHead();
    m_cAdvAnimQueue.RemoveElement(COMBAT_ANIM_QUEUE_SIZE);
    if (m_pCreature->AsCPlayerCreature())
    {
        g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = COMBAT_ANIM_NONE;
    }
    if (bRemoved || nType == COMBAT_ANIM_TYPE_NEUTRAL || nType == COMBAT_ANIM_TYPE_BLOCK || nType == COMBAT_ANIM_TYPE_TRANSITION)
    {
        m_pCreature->SetStatus(STATUS_ATTACK_OPENING, FALSE, 0xFFFFFFFF, 2.0f);
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_pCreature->GetMainCombatTarget());
        if (pTarget)
        {
            CCombatAI* pCombatAI = pTarget->m_pCombatAI;
            if (pCombatAI)
            {
                pCombatAI->m_bFastBlockDisabled = FALSE;
                pTarget->m_pCombatAI->m_bFastAttackDisabled = FALSE;
            }
        }
        unsigned int nButtons = 0;
        if (m_pCreature->AsCPlayerCreature())
        {
            nButtons = g_pAppBase->GetCombat()->m_pCombatInput->m_nButtons & BLOCK_BUTTONS;
        }
        if (nButtons == BLOCK_BUTTON)
        {
            m_pCreature->m_nBlockAnimation = BLOCK_ANIMATION;
            g_pAppBase->GetCombat()->GetCombatStyles()->ActivateBlocking(BLOCK_ANIMATION, m_pCreature);
            return;
        }
        if (m_pCreature->m_nCutsceneMove != -1)
        {
            CCutsceneStyleMove* pMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(m_pCreature->m_nCutsceneMove);
            if (pMove && pMove->m_nLastAnimation == nAnimation)
            {
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(m_pCreature->m_nCutsceneMove, FALSE, TRUE);
            }
        }
        if (bTransition && bBlend)
        {
            PlayReadyAnimation(READY_ANIMATION_BLEND_TIME);
        }
        else
        {
            PlayReadyAnimation(-1.0f);
        }
    }
    else
    {
        AddFakeTransitionAnimationsToQueue(nAnimation, nPlayingStyle, nStyleLevel);
        PlayNextAnimationInQueue(FALSE, 0.0f);
        if (nMove >= 0)
        {
            int nMoveType = GetMoveType(nMove, nHeadAnimation, nPlayingStyle);
            m_pCreature->SetStatus(STATUS_ATTACK_OPENING, TRUE, nMoveType, 2.0f);
        }
    }
}

// PC 0x00441A30
void CCombatAnimation::NotifyAnimationDone(char* szAnimation, BOOL bTransition)
{
    int nType = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nType;
    int nAnimation = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_nAnimation;
    if (nType != COMBAT_ANIM_TYPE_TRANSITION)
    {
        if (nAnimation == -1)
        {
            return;
        }
        const char* szMove = g_pAppBase->GetCombat()->GetMoveName(nAnimation, m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].GetStyle());
        CExoString sTransition;
        BOOL bReset = FALSE;
        BOOL bAttack = m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].GetType() == COMBAT_ANIM_TYPE_ATTACK;
        if (m_cAdvAnimQueue.GetCurrentTransition())
        {
            sTransition.Format("%s%s", szMove, "tran");
            szMove = sTransition.CStr();
        }
        // The name of the animation follows the word done
        if (szMove && strlen(szAnimation) >= 4 && strcmp(szAnimation + 4, szMove) == 0)
        {
            g_pAppBase->GetCombat()->StopCollisionCheck(m_pCreature->m_oidSelf);
            int nNextType = m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType;
            if (m_bCameraBehaviorChanged)
            {
                m_pCreature->AsCPlayerCreature()->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_DEFAULT);
                m_bCameraBehaviorChanged = 0;
            }
            switch (nType)
            {
            case COMBAT_ANIM_TYPE_DAMAGE:
                if (nNextType != COMBAT_ANIM_TYPE_DAMAGE)
                {
                    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, -1, 2.0f);
                    if (m_pCreature->GetStatus(STATUS_STUNT_MODEL_LOADED) && !m_pCreature->GetStatus(STATUS_NO_TRANSFORMATION))
                    {
                        FinishStyleSwitchAnimations(m_nNewStyle, m_nNewStyleLevel);
                    }
                    m_pCreature->m_nCombatRound = m_pCreature->GetCombatAI()->GetRecoveryTime();
                }
                break;
            case COMBAT_ANIM_TYPE_KNOCKDOWN:
            case COMBAT_ANIM_TYPE_KNOCKBACK:
                if (nNextType != COMBAT_ANIM_TYPE_KNOCKBACK && nNextType != COMBAT_ANIM_TYPE_KNOCKDOWN)
                {
                    m_pCreature->m_pKnockbackInfo->SetMoving(FALSE);
                    FinishKnockdownAnimation();
                }
                break;
            case COMBAT_ANIM_TYPE_DEATH:
            case COMBAT_ANIM_TYPE_DYING:
                if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType != COMBAT_ANIM_TYPE_DYING &&
                    m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType != COMBAT_ANIM_TYPE_DEATH)
                {
                    FinishKnockdownAnimation();
                }
                break;
            case COMBAT_ANIM_TYPE_BLOCK:
                m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, -1, 2.0f);
                m_pCreature->EndBlockEffects(TRUE);
                break;
            case COMBAT_ANIM_TYPE_EVASION:
                if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType != COMBAT_ANIM_TYPE_EVASION && m_pCreature->GetStatus(STATUS_KNOCKED_DOWN))
                {
                    m_pCreature->DoDeath();
                }
                break;
            case COMBAT_ANIM_TYPE_STYLE_SWITCH:
                m_bSwitchingStyle = 0;
                break;
            case COMBAT_ANIM_TYPE_GETUP:
                if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType != COMBAT_ANIM_TYPE_GETUP)
                {
                    m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, -1, 2.0f);
                    if (!m_pCreature->AsCPlayerCreature())
                    {
                        m_pCreature->GetCombatAI()->AddTauntingAnimation();
                    }
                }
                break;
            case COMBAT_ANIM_TYPE_NEUTRAL:
                if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nAnimation != COMBAT_ANIM_TYPE_NEUTRAL)
                {
                    m_pCreature->SetStatus(STATUS_EVASION, FALSE, -1, 2.0f);
                    bReset = TRUE;
                    m_pCreature->SetStatus(STATUS_FORWARD_RUN, FALSE, -1, 2.0f);
                    m_pCreature->ReorientToCombatTarget(NULL, TRUE, TRUE);
                }
                break;
            case COMBAT_ANIM_TYPE_ATTACK:
                if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nAnimation == -1)
                {
                    m_bMovementAllowed = FALSE;
                }
                m_pCreature->SetStatus(STATUS_CHARGE_NEUTRAL, FALSE, -1, 2.0f);
                break;
            case COMBAT_ANIM_TYPE_PAUSE:
                if (m_pCreature->AsCPlayerCreature())
                {
                    m_pCreature->AsCPlayerCreature()->m_pCamTransitionManager->CleanTransitionInput();
                    m_pCreature->AsCPlayerCreature()->GetCamTransitionManager()->m_bInvulnerable = FALSE;
                    if (m_pCreature->m_nCombatState)
                    {
                        m_pCreature->EquipWeapons(TRUE);
                    }
                }
                break;
            }
            if (strncmp(&szAnimation[strlen(szAnimation) - 4], "tran", 4) != 0)
            {
                m_nDelayTimeLeft = 1;
                if (!m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_bCombo)
                {
                    if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nType != COMBAT_ANIM_TYPE_TRANSITION)
                    {
                        if (IsTypeOnQueue(COMBAT_ANIM_TYPE_NEUTRAL))
                        {
                            m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_NEUTRAL, FALSE, FALSE, TRUE);
                        }
                        else if (IsTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK))
                        {
                            m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_BLOCK, FALSE, FALSE, TRUE);
                        }
                        else
                        {
                            m_cAdvAnimQueue.RemoveAllNonComboNonBlockExceptHead();
                        }
                        if (m_pCreature->AsCPlayerCreature())
                        {
                            g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = COMBAT_ANIM_NONE;
                        }
                    }
                    if (m_cAdvAnimQueue.m_aQueue[m_cAdvAnimQueue.GetNextIndex()].m_nAnimation == -1 && m_nDelayTimeLeft > 0)
                    {
                        m_nDelayTime = 1;
                    }
                }
            }
            if (!m_cAdvAnimQueue.GetHeadFollowUp())
            {
                m_pCreature->SetStatus(STATUS_FORWARD_RUN, FALSE, -1, 2.0f);
                m_pCreature->ReorientToCombatTarget(NULL, TRUE, FALSE);
            }
            if (m_cAdvAnimQueue.NumberOfAnimsPlaying() <= 1)
            {
                char szName[MAX_ANIMATION_NAME];
                unsigned int nLength = strlen(szAnimation) - 4;
                if (nLength >= MAX_ANIMATION_NAME - 1)
                {
                    nLength = MAX_ANIMATION_NAME - 1;
                }
                strncpy(szName, szAnimation + 4, nLength);
                szName[nLength] = '\0';
                BOOL bBlend = (m_pCreature->GetAnimBase() && m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS) && m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimationInfo(szName, NULL, NULL)) ||
                              (m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON) && m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON)->GetAnimationInfo(szName, NULL, NULL));
                HandleLastAnimationOnQueue(nAnimation, bTransition, bBlend);
            }
            else
            {
                m_cAdvAnimQueue.AdvanceQueue();
                if (bReset)
                {
                    ResetExcludingMeta(FALSE, FALSE);
                }
                if (!m_cAdvAnimQueue.NumberOfAnimsPlaying())
                {
                    HandleLastAnimationOnQueue(nAnimation, bTransition, FALSE);
                }
                else if (!m_cAdvAnimQueue.m_aQueue[COMBAT_ANIM_QUEUE_SIZE].m_bCombo && bAttack)
                {
                    PlayNextAnimationInQueue(TRUE, 0.25f);
                }
                else
                {
                    PlayNextAnimationInQueue(FALSE, 0.0f);
                }
            }
        }
    }
    else
    {
        switch (m_cAdvAnimQueue.GetHeadAnimation())
        {
        case META_ANIMATION_BLOCK:
            if (strlen(szAnimation) <= 4 || (strncmp(szAnimation + 4, "cturnr", 6) != 0 && strncmp(szAnimation + 4, "cturnl", 6) != 0))
            {
                break;
            }
        case META_ANIMATION_IGNORE:
            if (m_cAdvAnimQueue.NumberOfAnimsPlaying() <= 1)
            {
                HandleLastAnimationOnQueue(nAnimation, bTransition, FALSE);
            }
            else
            {
                m_cAdvAnimQueue.AdvanceQueue();
                PlayNextAnimationInQueue(FALSE, 0.0f);
            }
            break;
        }
    }
}

// PC 0x004424D0
void CCombatAnimation::PlayNextAnimationInQueue(BOOL bTransition, float fBlend)
{
    if (dumpState)
    {
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Surly programmer in PlayNextAnimationInQueue says:\n");
    }
    if (!m_cAdvAnimQueue.NumberOfAnimsPlaying() || !m_pCreature->IsActive())
    {
        return;
    }
    if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_TRANSITION)
    {
        PlayMetaAnimation();
        return;
    }
    if (m_cAdvAnimQueue.GetHeadAnimation() != -1)
    {
        int nChiCost = MOVE_COST_NONE;
        int nHealthCost = MOVE_COST_NONE;
        int nDrunkCost = MOVE_COST_NONE;
        int nFocusCost = MOVE_COST_NONE;
        CStyleTreeStorage* pStyleTree = g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree();
        CExoString sSwingSound;
        m_fAnimationTime = 0.0f;
        int nMove = m_cAdvAnimQueue.GetHeadMove();
        int nUsedMove = nMove;
        if (nMove != -1 && !m_cAdvAnimQueue.GetHeadTransition() && !m_cAdvAnimQueue.GetHeadFollowUp())
        {
            while ((m_pCreature->GetHealth() < nHealthCost || m_pCreature->GetChi() <= 0 || m_pCreature->GetDrunk() < nDrunkCost) && nMove != -1)
            {
                nHealthCost = pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nMove)->m_nHealthCost;
                nChiCost = pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nMove)->m_nChiCost;
                nFocusCost = g_nOverrideFocusCost > 0 ? g_nOverrideFocusCost : pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nMove)->m_nFocusCost;
                nDrunkCost = pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nMove)->m_nDrunkCost;
                nUsedMove = nMove;
                nMove = pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nMove)->m_nBackupMove;
            }
            if (nHealthCost > 0)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYHEALTH, 0);
                pEffect->SetInteger(0, -nHealthCost);
                pEffect->SetFloat(0, m_pCreature->GetCurrentStyleDescriptor()->m_fHealthMod);
                m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            }
            if (nChiCost > 0)
            {
                if (nChiCost > m_pCreature->GetChi())
                {
                    nChiCost = m_pCreature->GetChi();
                }
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYCHI, 0);
                pEffect->SetInteger(0, -nChiCost);
                pEffect->SetFloat(0, m_pCreature->GetCurrentStyleDescriptor()->m_fChiMod);
                m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            }
            if (nFocusCost > 0)
            {
                if (m_pCreature->AsCPlayerCreature() && !m_pCreature->AsCPlayerCreature()->m_bPolymorphed && !m_pCreature->GetStatus(STATUS_NO_WEAPON_DRAIN))
                {
                    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYFOCUS, 0);
                    pEffect->SetInteger(0, -nFocusCost);
                    pEffect->SetFloat(0, m_pCreature->GetCurrentStyleDescriptor()->m_fFocusMod);
                    m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
                }
            }
            if (nDrunkCost > 0)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYDRUNK, 0);
                pEffect->SetInteger(0, -nDrunkCost);
                m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            }
            if (nUsedMove != m_cAdvAnimQueue.GetHeadMove())
            {
                int nBlockAnimation = -1;
                BOOL bBlocking = FALSE;
                m_cAdvAnimQueue.SetHeadAnimation(pStyleTree->GetStyleStorage(m_pCreature->GetCurrentStyle())->GetMove(nUsedMove)->GetAnimation() + pStyleTree->GetSharedAnimStorage()->GetNumMoves());
                m_cAdvAnimQueue.SetHeadMove(nUsedMove);
                int nBlock = m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
                if (nBlock != -1)
                {
                    bBlocking = TRUE;
                    nBlockAnimation = m_cAdvAnimQueue.m_aQueue[nBlock].m_nAnimation;
                }
                m_cAdvAnimQueue.RemoveAllExceptHead(FALSE);
                AddFollowUpAnimationsToQueue(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle(), m_cAdvAnimQueue.GetHeadStyleLevel(), m_cAdvAnimQueue.GetHeadType(), FALSE, m_cAdvAnimQueue.GetHeadMove());
                if (bBlocking)
                {
                    CCombatAnimationElement cElement;
                    cElement.m_nAnimation = nBlockAnimation;
                    cElement.m_nType = COMBAT_ANIM_TYPE_BLOCK;
                    m_cAdvAnimQueue.AddToQueue(cElement);
                }
            }
        }

        if (!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) && !m_cAdvAnimQueue.GetHeadTransition())
        {
            g_pAppBase->GetCombat()->StopCollisionCheck(m_pCreature->m_oidSelf);
            g_pAppBase->GetCombat()->CollisionCheckAllInRange(m_pCreature->GetId(), m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadMove(), m_cAdvAnimQueue.GetHeadStyle(), m_cAdvAnimQueue.GetHeadStyleLevel());
        }

        const char* szName = g_pAppBase->GetCombat()->GetMoveName(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
        sSwingSound = g_pAppBase->GetCombat()->GetMoveSwingSound(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
        float fSpeed = DEFAULT_ANIMATION_SPEED;
        if (g_pAppBase->GetCombat()->GetMovePlayFullSpeed(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle()))
        {
            float fFactor = m_pCreature->m_fTimeFactor;
            float fInverse = fFactor != 0.0f ? 1.0f / fFactor : 1.0f;
            fSpeed = fInverse;
        }
        float fTimeFactor = m_pCreature->m_fTimeFactor;
        if (fTimeFactor <= 0.000001 && m_pCreature->GetIsStunnedOrKnockedDown() && (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_EVASION || m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_KNOCKBACK))
        {
            if (g_pAppBase->GetFocusCreature() != CObjectId::INVALID_ID)
            {
                CCreature* pFocus = g_pAppBase->GetCampaign()->GetCreature(g_pAppBase->GetFocusCreature());
                float fFocusFactor = 1.0f;
                if (pFocus)
                {
                    fFocusFactor = pFocus->m_cFocus.m_fTimeFactor;
                }
                fSpeed = (fTimeFactor != 0.0f ? 1.0f / fTimeFactor : 1.0f) * fFocusFactor;
            }
            else
            {
                float fInverse = fTimeFactor != 0.0f ? 1.0f / fTimeFactor : 1.0f;
                fSpeed = fInverse;
            }
        }
        if (!g_pAppBase->GetCombat()->GetMoveGrabFail(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle()))
        {
            fSpeed *= m_pCreature->GetCurrentStyleDescriptor()->m_fSpeedMod;
        }
        float fBlendTime = -1.0f;
        if (m_cAdvAnimQueue.GetHeadBlendTime() > 0.0f)
        {
            fBlendTime = m_cAdvAnimQueue.GetHeadBlendTime();
        }
        if (bTransition)
        {
            fBlendTime = fBlend;
        }

        CExoString sName;
        BOOL bNamed = FALSE;
        BOOL bPlayed;
        if (m_cAdvAnimQueue.GetHeadTransition())
        {
            sName.Format("%s%s", szName, "tran");
            bNamed = TRUE;
            m_pCreature->ToggleWeaponStreak(FALSE);
            bPlayed = PlayAnimationSafe(sName.CStr(), m_cAdvAnimQueue.GetHeadSpeed() * fSpeed, m_cAdvAnimQueue.GetHeadHold(), 0.0f, fBlendTime);
        }
        else
        {
            if (m_pCreature->AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1) && g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA)
            {
                CCameraCombat* pCamera = m_pCreature->AsCPlayerCreature()->m_pCamTransitionManager->m_pCombatCamera;
                int nBehavior = g_pAppBase->GetCombat()->GetMoveCameraBehavior(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
                int nCurrentBehavior = pCamera->m_pMoveCamera->m_nBehavior;
                if (nBehavior && nBehavior != nCurrentBehavior)
                {
                    pCamera->SetCombatCameraBehavior(nBehavior, FALSE);
                    m_bCameraBehaviorChanged = 1;
                }
            }
            m_pCreature->ToggleWeaponStreak(g_pAppBase->GetCombat()->GetMoveWeaponStreak(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle()));
            bPlayed = PlayAnimationSafe((char*)szName, m_cAdvAnimQueue.GetHeadSpeed() * fSpeed, m_cAdvAnimQueue.GetHeadHold(), 0.0f, fBlendTime);
            if (m_pCreature->GetStatus(STATUS_CHI_MODE) && m_cAdvAnimQueue.GetHeadType() == 0)
            {
                m_pCreature->SetStatus(STATUS_CHARGE_NEUTRAL, TRUE, 0xFFFFFFFF, 2.0f);
            }
        }
        if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_BLOCK)
        {
            m_pCreature->SetStatus(STATUS_BLOCKING, TRUE, 0xFFFFFFFF, 2.0f);
            if (!m_pCreature->AsCPlayerCreature())
            {
                unsigned int nCombatModeState = m_pCreature->GetCombatAI()->m_nBlockTime;
                m_pCreature->m_nCombatModeState = nCombatModeState;
            }
        }
        if (!bPlayed)
        {
            char szDone[256];
            if (bNamed)
            {
                sprintf(szDone, "done%s", sName.CStr());
            }
            else
            {
                sprintf(szDone, "done%s", szName);
            }
            NotifyAnimationDone(szDone, FALSE);
        }
        else if (!m_cAdvAnimQueue.GetHeadTransition())
        {
            int nCrustEffect = g_pAppBase->GetCombat()->GetMoveVisualEffectId(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
            if (nCrustEffect == -1)
            {
                nCrustEffect = m_pCreature->GetCurrentStyleDescriptor()->m_nVisualEffect;
            }
            if ((m_cAdvAnimQueue.GetHeadType() != COMBAT_ANIM_TYPE_BLOCK || !m_pCreature->GetStatus(STATUS_NO_SLAM_EFFECT)) && nCrustEffect > 0)
            {
                CCrustEffect::Create(nCrustEffect, m_pCreature->m_oidSelf, (EffectLodability)1, CRUST_NO_LIMIT, TRUE, FALSE, TRUE);
            }
            BOOL bUnblockable = CCrustEffect::IsEffectActive(m_pCreature->m_oidSelf, CRUST_EFFECT_GENERIC_UNBLOCKABLE, TRUE) || CCrustEffect::IsEffectActive(m_pCreature->m_oidSelf, CRUST_EFFECT_UNBLOCKABLE_STATUS, TRUE);
            if (g_pAppBase->GetCombat()->GetMoveUnblockable(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle()) || m_pCreature->GetStatus(STATUS_UNBLOCKABLE))
            {
                if (!bUnblockable)
                {
                    CCrustEffect::Create(CRUST_EFFECT_GENERIC_UNBLOCKABLE, m_pCreature->m_oidSelf, (EffectLodability)0, CRUST_NO_LIMIT, TRUE, FALSE, TRUE);
                }
            }
            else if (bUnblockable)
            {
                CCrustEffect::Finish(m_pCreature->m_oidSelf, CRUST_EFFECT_GENERIC_UNBLOCKABLE, FALSE);
            }
        }
    }
    else
    {
        m_cAdvAnimQueue.AdvanceQueue();
    }
}

// PC 0x0043F860
BOOL CCombatAnimation::RemoveMetaAnimation(int nAnimation)
{
    BOOL bRemoved = FALSE;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == nAnimation)
        {
            m_cAdvAnimQueue.m_aQueue[i].m_nAnimation = COMBAT_ANIM_REMOVED;
            bRemoved = TRUE;
        }
    }
    return bRemoved;
}

// PC 0x0043F930
BOOL CCombatAnimation::RemoveLastInputBasedMoveAndFollowUp()
{
    BOOL bRemoved = FALSE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying())
    {
        bRemoved = m_cAdvAnimQueue.RemoveLastInputBasedMoveAndFollowUpButNotHead();
    }
    return bRemoved;
}

// PC 0x00442200
void CCombatAnimation::PlayMetaAnimation()
{
    if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_TRANSITION)
    {
        switch (m_cAdvAnimQueue.GetHeadAnimation())
        {
        case META_ANIMATION_IGNORE:
            NotifyAnimationDone("ignore", FALSE);
            break;
        case META_ANIMATION_RESET:
            m_cAdvAnimQueue.Reset();
            break;
        case META_ANIMATION_RESET_IF_ALIVE:
            Reset(FALSE, FALSE);
            break;
        case META_ANIMATION_SWITCH_STYLE:
            StartStyleSwitchAnimations(m_cAdvAnimQueue.GetHeadStyle(), m_cAdvAnimQueue.GetHeadStyleLevel(), m_cAdvAnimQueue.GetHeadMove(), FALSE);
            break;
        case META_ANIMATION_BLOCK:
            m_pCreature->m_cAnimationController.SetAnimation(m_cAdvAnimQueue.GetHeadMove(), m_cAdvAnimQueue.GetHeadSpeed(), FALSE, 0.0f, NULL);
            m_pCreature->EndBlockEffects(TRUE);
            m_pCreature->SetStatus(STATUS_BLOCK_EFFECTS, TRUE, 0xFFFFFFFF, 2.0f);
            break;
        }
    }
}

// PC 0x00442370
BOOL CCombatAnimation::RemoveAllOfType(int nType, BOOL bNoAdvance)
{
    BOOL bHeadRemoved = FALSE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying())
    {
        if (m_cAdvAnimQueue.GetHeadType() == nType)
        {
            bHeadRemoved = TRUE;
        }
        m_cAdvAnimQueue.RemoveAllOfTypeButHead(nType);
        if (bHeadRemoved)
        {
            if (!bNoAdvance)
            {
                char szDone[256];
                const char* szName = g_pAppBase->GetCombat()->GetMoveName(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
                CExoString sName;
                if (m_cAdvAnimQueue.GetHeadTransition())
                {
                    sName.Format("%s%s", szName, "tran");
                    szName = sName.CStr();
                }
                sprintf(szDone, "done%s", szName);
                NotifyAnimationDone(szDone, FALSE);
            }
            else
            {
                m_cAdvAnimQueue.AdvanceQueue();
            }
        }
    }
    return bHeadRemoved;
}

// PC 0x00443D80
BOOL CCombatAnimation::QueueCombatAnimation(CCombatAnimationElement& cElement, BOOL bInstant)
{
    if (m_pCreature->m_nCombatState)
    {
        if (cElement.m_nType == COMBAT_ANIM_TYPE_TRANSITION)
        {
            return QueueMetaAnimation(cElement);
        }
        if (!bInstant && m_pCreature->m_nCutsceneMove != -1)
        {
            g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(m_pCreature->m_nCutsceneMove, TRUE, FALSE);
        }
        int nFlags = cElement.m_bHold;
        BOOL bShared = FALSE;
        if (cElement.m_nType == COMBAT_ANIM_TYPE_KNOCKBACK && !m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
        {
            m_pCreature->m_pKnockbackInfo->SetMoving(TRUE);
        }
        if (!CheckEligibleForQueuing(cElement.GetType(), cElement.GetCombo()))
        {
            return FALSE;
        }
        if (cElement.m_bInputBased && (combatinputstyle & QUEUE_RULE_NO_REPEAT) && m_cAdvAnimQueue.GetInputOfLastInputBasedMove() == cElement.GetInput() && !cElement.m_bCombo && cElement.m_nType != COMBAT_ANIM_TYPE_BLOCK && cElement.m_nType != COMBAT_ANIM_TYPE_NEUTRAL)
        {
            if (m_pCreature->AsCPlayerCreature())
            {
                g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = COMBAT_ANIM_NONE;
            }
            return FALSE;
        }
        if (cElement.m_bInputBased && m_cAdvAnimQueue.NumberOfInputBasedMovesOnQueue() >= 2 && (combatinputstyle & QUEUE_RULE_KEEP_FIRST) && m_cAdvAnimQueue.GetInputOfLastInputBasedMove() != cElement.GetInput() && !cElement.m_bCombo)
        {
            m_cAdvAnimQueue.RemoveAllButFirstInputBasedMoveAndFollowUp();
        }
        else if ((combatinputstyle & QUEUE_RULE_LIMIT) && m_cAdvAnimQueue.NumberOfInputBasedMovesOnQueue() >= combatinputstylemaxmoves && cElement.m_bInputBased)
        {
            if (!(combatinputstyle & QUEUE_RULE_REPLACE_LAST))
            {
                return FALSE;
            }
            RemoveLastInputBasedMoveAndFollowUp();
        }
        if (cElement.m_bInputBased && !cElement.m_bCombo && (combatinputstyle & QUEUE_RULE_TRANSITIONS) && m_cAdvAnimQueue.NumberOfInputBasedMovesOnQueue() > 0)
        {
            m_cAdvAnimQueue.AddTransitionAnimationsToEndOfQueue(cElement.m_nStyle, cElement.m_nStyleLevel);
        }
        if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 && !m_cAdvAnimQueue.GetHeadTransition())
        {
            BOOL bValid = TRUE;
            BOOL bDone = FALSE;
            while (!bDone)
            {
                if (!bValid)
                {
                    Reset(FALSE, FALSE);
                    return FALSE;
                }
                const char* szName = NULL;
                if (m_cAdvAnimQueue.GetHeadAnimation() != -1)
                {
                    szName = g_pAppBase->GetCombat()->GetMoveName(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle());
                }
                if (szName != NULL)
                {
                    strncmp(szName + strlen(szName) - 4, "tran", 4);
                    bDone = TRUE;
                }
                else if (m_cAdvAnimQueue.GetHeadAnimation() == -1)
                {
                    bValid = m_cAdvAnimQueue.ResynchAnimQueue();
                }
            }
        }
        if (cElement.m_nType == COMBAT_ANIM_TYPE_BLOCK || cElement.m_nType == 3)
        {
            nFlags = 0;
        }
        cElement.m_bHold = nFlags | PLAYANIMATION_LOOP;
        if (!m_cAdvAnimQueue.NumberOfAnimsPlaying())
        {
            m_cAdvAnimQueue.AddToQueue(cElement);
            if (cElement.m_nAnimation > g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves && g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.GetStyleStorage(cElement.m_nStyle)->m_bUseDefault)
            {
                bShared = TRUE;
            }
            AddFollowUpAnimationsToQueue(cElement.m_nAnimation, cElement.m_nStyle, cElement.m_nStyleLevel, cElement.m_nType, bShared, cElement.m_nMove);
            PlayNextAnimationInQueue(FALSE, 0.0f);
            return TRUE;
        }
        if (m_nDelay && m_nDelayTime)
        {
            return FALSE;
        }
        m_cAdvAnimQueue.AddToQueue(cElement);
        if (cElement.m_bCombo)
        {
            m_nDelayTime = 0;
            m_nDelay = 0;
        }
        if (cElement.m_nAnimation > g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves && g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.GetStyleStorage(cElement.m_nStyle)->m_bUseDefault)
        {
            bShared = TRUE;
        }
        AddFollowUpAnimationsToQueue(cElement.m_nAnimation, cElement.m_nStyle, cElement.m_nStyleLevel, cElement.m_nType, bShared, cElement.m_nMove);
        return TRUE;
    }
    return FALSE;
}

// PC 0x004437B0
BOOL CCombatAnimation::QueueMetaAnimation(CCombatAnimationElement& cElement)
{
    int i;
    BOOL bFound = FALSE;
    switch (cElement.m_nAnimation)
    {
    case META_ANIMATION_SWITCH_STYLE:
        {
            int nBlockAnimation = -1;
            int nBlock = m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
            if (nBlock != -1)
            {
                nBlockAnimation = m_cAdvAnimQueue.m_aQueue[nBlock].m_nAnimation;
                ResetExcludingMeta(TRUE, FALSE);
            }
            if (m_pCreature->AsCPlayerCreature() && m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_NEUTRAL) != -1)
            {
                BOOL bHelpless = m_pCreature->GetStatus(STATUS_HELPLESS);
                BOOL bEvasion = m_pCreature->GetStatus(STATUS_EVASION);
                int nStyle = cElement.m_nStyle;
                int nTransformation = 0;
                g_pRules->Get2DArrays()->GetStyleSuperListTable()->GetINTEntry(nStyle, "Transformation", &nTransformation);
                if (nTransformation != -1 && bEvasion && bHelpless)
                {
                    RenderSystem::Log("****\n*\nQueueMetaAnimation STYLESWITCH RESET during Evade/Paralyzed so we can Transform SWITCH NOW\n*\n****\n");
                    ResetExcludingMeta(TRUE, FALSE);
                }
            }
            if (g_pAppBase->GetGamePaused() && !IsAnimationPlaying())
            {
                m_bPlayNextAnimation = 1;
            }
            for (i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
            {
                if (m_cAdvAnimQueue.m_aQueue[i].m_nType == COMBAT_ANIM_TYPE_TRANSITION && m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == META_ANIMATION_SWITCH_STYLE)
                {
                    m_cAdvAnimQueue.m_aQueue[i].m_nStyle = cElement.m_nStyle;
                    m_cAdvAnimQueue.m_aQueue[i].m_nStyleLevel = cElement.m_nStyleLevel;
                    m_cAdvAnimQueue.m_aQueue[i].m_nMove = cElement.m_nMove;
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound)
            {
                m_cAdvAnimQueue.AddToQueue(cElement);
            }
            if (nBlockAnimation != -1)
            {
                g_pAppBase->GetCombat()->GetCombatStyles()->ActivateBlocking(nBlockAnimation, m_pCreature);
                if (!m_bPlayNextAnimation && !g_pAppBase->GetGamePaused())
                {
                    PlayNextAnimationInQueue(FALSE, 0.0f);
                }
            }
        }
        break;
    case META_ANIMATION_BLOCK:
        for (i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
        {
            if (m_cAdvAnimQueue.m_aQueue[i].m_nType == COMBAT_ANIM_TYPE_TRANSITION && m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == META_ANIMATION_BLOCK)
            {
                m_cAdvAnimQueue.m_aQueue[i].m_nMove = cElement.m_nMove;
                bFound = TRUE;
                break;
            }
        }
        if (bFound)
        {
            break;
        }
    case META_ANIMATION_RESET:
    case META_ANIMATION_RESET_IF_ALIVE:
        m_cAdvAnimQueue.AddToQueue(cElement);
        break;
    default:
        return FALSE;
    }
    if (!m_bPlayNextAnimation && !g_pAppBase->GetGamePaused() && m_cAdvAnimQueue.NumberOfAnimsPlaying() == 1)
    {
        PlayNextAnimationInQueue(FALSE, 0.0f);
    }
    return TRUE;
}

// PC 0x00443A10
BOOL CCombatAnimation::CheckEligibleForQueuing(int nType, BOOL bCombo)
{
    if (nType == COMBAT_ANIM_TYPE_TRANSITION)
    {
        return TRUE;
    }
    if (m_pCreature->GetStatus(STATUS_HELPLESS) && nType != COMBAT_ANIM_TYPE_EVASION)
    {
        return FALSE;
    }
    if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_CUTSCENE)
    {
        if (m_pCreature != g_pAppBase->GetCampaign()->GetPlayerCreature() && nType != COMBAT_ANIM_TYPE_EVASION)
        {
            return FALSE;
        }
        ResetExcludingMeta(TRUE, FALSE);
        m_bMovementAllowed = TRUE;
    }
    if (nType == COMBAT_ANIM_TYPE_CUTSCENE && !m_pCreature->GetIsStunnedOrKnockedDown())
    {
        ResetExcludingMeta(TRUE, FALSE);
        return TRUE;
    }
    if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) && nType != COMBAT_ANIM_TYPE_DAMAGE && !IsAnimationPlaying())
    {
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
    }
    if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && nType != COMBAT_ANIM_TYPE_KNOCKBACK && nType != COMBAT_ANIM_TYPE_KNOCKDOWN && nType != COMBAT_ANIM_TYPE_DYING && nType != COMBAT_ANIM_TYPE_DEATH && nType != COMBAT_ANIM_TYPE_LANDING && !IsAnimationPlaying())
    {
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
    }
    if (m_pCreature->GetStatus(STATUS_EVASION) && nType != COMBAT_ANIM_TYPE_NEUTRAL && !IsAnimationPlaying())
    {
        m_pCreature->SetStatus(STATUS_EVASION, FALSE, 0xFFFFFFFF, 2.0f);
    }
    if (m_pCreature->GetStatus(STATUS_KNOCKED_BACK) && nType != COMBAT_ANIM_TYPE_GETUP)
    {
        if (IsAnimationPlaying())
        {
            return FALSE;
        }
        m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, 0xFFFFFFFF, 2.0f);
    }
    if (m_nDelayLeft > 0 && nType == COMBAT_ANIM_TYPE_ATTACK && (!bCombo || !m_nDelayTimeLeft))
    {
        return FALSE;
    }
    if (m_pCreature->GetIsStunnedOrKnockedDown() && (nType == COMBAT_ANIM_TYPE_EVASION || nType == COMBAT_ANIM_TYPE_KNOCKBACK || nType == COMBAT_ANIM_TYPE_KNOCKDOWN || nType == COMBAT_ANIM_TYPE_DEATH || nType == COMBAT_ANIM_TYPE_DYING))
    {
        m_bMovementAllowed = FALSE;
        return TRUE;
    }
    if (m_pCreature->GetIsStunnedOrKnockedDown())
    {
        return FALSE;
    }
    if (nType == COMBAT_ANIM_TYPE_NEUTRAL)
    {
        if (m_pCreature->GetStatus(STATUS_EVADING) && m_cAdvAnimQueue.GetHeadType() != nType)
        {
            Reset(FALSE, FALSE);
            return TRUE;
        }
        if (IsAnimationPlaying())
        {
            RemoveMetaAnimation(META_ANIMATION_BLOCK);
            if (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_EVADE || m_cAdvAnimQueue.GetHeadTransition())
            {
                ResetExcludingMeta(TRUE, FALSE);
                return TRUE;
            }
            ResetExcludingMeta(FALSE, TRUE);
            return TRUE;
        }
    }
    else if ((nType == COMBAT_ANIM_TYPE_KNOCKBACK || nType == COMBAT_ANIM_TYPE_KNOCKDOWN || nType == COMBAT_ANIM_TYPE_LANDING) && m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
    }
    else if (m_pCreature->GetStatus(STATUS_EVASION))
    {
        return FALSE;
    }
    else if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) && (nType == COMBAT_ANIM_TYPE_DAMAGE || nType == COMBAT_ANIM_TYPE_BLOCK || nType == COMBAT_ANIM_TYPE_EVASION || nType == COMBAT_ANIM_TYPE_DYING || nType == COMBAT_ANIM_TYPE_DEATH))
    {
    }
    else if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && (nType == COMBAT_ANIM_TYPE_DYING || nType == COMBAT_ANIM_TYPE_DEATH))
    {
    }
    else if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) || m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
        return FALSE;
    }
    m_bMovementAllowed = FALSE;
    return TRUE;
}

BOOL CCombatAnimation::IsStyleEligibleForQueuing(unsigned long nStyle)
{
    BOOL bSwitching = FALSE;
    int nStyleCost = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "StyleCost", &nStyleCost);
    if (nStyleCost > 0 && !m_pCreature->CanAffordStyleSwitch(nStyle, TRUE))
    {
        return FALSE;
    }
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_cAdvAnimQueue.m_aQueue[i].m_nType == COMBAT_ANIM_TYPE_TRANSITION && m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == META_ANIMATION_SWITCH_STYLE)
        {
            bSwitching = TRUE;
            if (m_cAdvAnimQueue.m_aQueue[i].m_nStyle == nStyle)
            {
                return FALSE;
            }
        }
    }
    if (!bSwitching && m_pCreature->GetCurrentStyle() == nStyle)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x0043F950
void CCombatAnimation::CancelPendingStyleSwitches()
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_cAdvAnimQueue.m_aQueue[i].m_nType == COMBAT_ANIM_TYPE_TRANSITION && m_cAdvAnimQueue.m_aQueue[i].m_nAnimation == META_ANIMATION_SWITCH_STYLE)
        {
            m_cAdvAnimQueue.RemoveElement(i);
            m_cAdvAnimQueue.ResynchAnimQueue();
            break;
        }
    }
}

// PC 0x004405C0
BOOL CCombatAnimation::IsMovementAllowed()
{
    if (m_pCreature->m_nCombatState)
    {
        if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_EVASION) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_EVASION, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_pCreature->GetStatus(STATUS_KNOCKED_BACK) && !IsAnimationPlaying())
        {
            m_pCreature->SetStatus(STATUS_KNOCKED_BACK, FALSE, 0xFFFFFFFF, 2.0f);
        }
        if (m_bMovementAllowed || !IsAnimationPlaying())
        {
            return TRUE;
        }
    }
    else
    {
        if (!m_pCreature->AsCPlayerCreature() || m_pCreature->m_cAnimationController.m_nCurrentAnimation < 0 || g_pRules->m_cAnimations.GetMoveSpeedFactor(m_pCreature->m_cAnimationController.m_nCurrentAnimation, NULL) != 0.0f)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x0043F990
void CCombatAnimation::CountDownDelay(BOOL bCancel)
{
    if (m_nDelayTime || m_nDelay)
    {
        if (bCancel)
        {
            m_nDelayLeft = 0;
            m_nDelayTimeLeft = 0;
        }
        if (m_nDelayLeft > 0 && m_nDelay)
        {
            m_nDelayLeft--;
        }
        if (m_nDelayTimeLeft > 0 && m_nDelayTime)
        {
            m_nDelayTimeLeft--;
        }
        if (m_nDelayLeft <= 0 && m_nDelay)
        {
            m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_TRANSITION, FALSE, FALSE, TRUE);
            m_nDelay = 0;
            if (m_pCreature->AsCPlayerCreature())
            {
                g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = MOVE_ANY;
            }
        }
        if (m_nDelayTimeLeft <= 0 && m_nDelayTime)
        {
            if (m_cAdvAnimQueue.NumberOfAnimsPlaying() <= 1)
            {
                if (m_pCreature->AsCPlayerCreature())
                {
                    g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = MOVE_ANY;
                }
            }
            m_nDelayTime = 0;
        }
    }
}

// PC 0x0043FA50
BOOL CCombatAnimation::IsAnimationPlaying()
{
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || ((m_nDelay || m_nDelayTime) && m_nDelayLeft))
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00440730
void CCombatAnimation::PlayReadyAnimation(float fBlend)
{
    if (m_pCreature->AsCPlayerCreature())
    {
        if (g_EndingCombat)
        {
            return;
        }
        if (!m_pCreature->GetStatus(STATUS_BLOCKING))
        {
            unsigned int nButtons = g_pAppBase->GetCombat()->m_pCombatInput->m_nButtons;
            if ((nButtons & BLOCK_BUTTONS) == BLOCK_BUTTON)
            {
                m_pCreature->SetBlockAnimation(BLOCK_ANIMATION);
                CCombat* pCombat = g_pAppBase->GetCombat();
                CCreature* pCreature = m_pCreature;
                pCombat->m_pCombatStyles->ActivateBlocking(BLOCK_ANIMATION, pCreature);
            }
        }
        else if (!(g_pAppBase->GetCombat()->m_pCombatInput->m_nButtons & BLOCK_BUTTON))
        {
            CCreature* pCreature = m_pCreature;
            g_pAppBase->GetCombat()->GetCombatStyles()->DeactivateBlocking(0, pCreature, FALSE);
        }
    }
    if (!m_pCreature->GetIsStunnedOrKnockedDown() && (!m_pCreature->GetStatus(STATUS_HELPLESS) || m_pCreature->GetStatus(STATUS_PARALYZED_READY) || m_pCreature->GetStatus(STATUS_NO_TRANSFORMATION)) && !m_pCreature->GetStatus(STATUS_BLOCKING) && !m_pCreature->GetStatus(STATUS_EVASION) && (m_cAdvAnimQueue.GetHeadType() == COMBAT_ANIM_TYPE_TRANSITION || (!m_pCreature->m_bCombatAITargetted && m_cAdvAnimQueue.NumberOfAnimsPlaying() <= 0)))
    {
        float fSpeed = 1.0f;
        m_pCreature->ToggleWeaponStreak(FALSE);
        float fCreatureSpeed = 1.0f;
        if (!m_pCreature->AsCPlayerCreature())
        {
            fCreatureSpeed = m_pCreature->GetCombatAI()->m_fReactionDelay;
        }
        if (m_nNeutralAnimation != -1)
        {
            if (m_pCreature->GetCurrentAnimation() != m_nNeutralAnimation)
            {
                m_pCreature->SetAnimation(m_nNeutralAnimation, 1.0f, 0, 0.0f, NULL);
            }
        }
        else
        {
            CExoString sAnimation = "";
            float fBlendTime;
            GetReadyAnimInfo(sAnimation, &fSpeed, &fBlendTime);
            fSpeed = fCreatureSpeed * fSpeed;
            if (fBlend != -1.0)
            {
                fBlendTime = fBlend;
            }
            if (sAnimation != "")
            {
                PlayAnimationSafe(sAnimation.CStr(), fSpeed, PLAYANIMATION_LOOP, 0.0f, fBlendTime);
            }
        }
    }
}

// PC 0x00444150
void CCombatAnimation::PlayDeathAnimation(int nAnimation)
{
    CCombatAnimationElement cElement;
    Reset(TRUE, FALSE);
    m_pCreature->SetStatus(STATUS_STUNT_MODEL_LOADED, FALSE, 0xFFFFFFFF, 2.0f);
    if (nAnimation > 0)
    {
        cElement.m_nAnimation = nAnimation;
    }
    else
    {
        cElement.m_nAnimation = DEATH_ANIMATION_DEFAULT;
        if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !m_pCreature->IsLarge())
        {
            cElement.m_fSpeed = 1.5f;
        }
    }
    if (cElement.m_nAnimation == DEATH_ANIMATION_FRONT)
    {
        m_pCreature->SetStatus(STATUS_DEAD_FRONT, TRUE, 0xFFFFFFFF, 2.0f);
    }
    else if (cElement.m_nAnimation == DEATH_ANIMATION_BACK)
    {
        m_pCreature->SetStatus(STATUS_DEAD_BACK, TRUE, 0xFFFFFFFF, 2.0f);
    }
    cElement.m_nStyle = m_pCreature->GetCurrentStyle();
    cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
    cElement.m_nType = COMBAT_ANIM_TYPE_EVASION;
    QueueCombatAnimation(cElement, FALSE);
}

char* PlayDeathAnimation(char* sArguments)
{
    g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatAnimation()->PlayDeathAnimation(0);
    return "Sussess! Muhahaha Sussess! Now with nothing BUT S's SsSSsSS!";
}

// PC 0x004409A0
void CCombatAnimation::PlayDeadAnimation()
{
    m_cAdvAnimQueue.RemoveHead();
    m_cAdvAnimQueue.RemoveElement(COMBAT_ANIM_QUEUE_SIZE);
    m_pCreature->ToggleWeaponStreak(FALSE);
    if (m_pCreature->GetStatus(STATUS_DEAD_FRONT))
    {
        PlayAnimationSafe("deadfnt2", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
        m_pCreature->SetStatus(STATUS_DEAD_FRONT, FALSE, 0xFFFFFFFF, 2.0f);
    }
    else if (m_pCreature->GetStatus(STATUS_DEAD_BACK))
    {
        PlayAnimationSafe("deadfnt3", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
        m_pCreature->SetStatus(STATUS_DEAD_BACK, FALSE, 0xFFFFFFFF, 2.0f);
    }
    else
    {
        PlayAnimationSafe("deadbck2", 1.0f, PLAYANIMATION_LOOP, 0.0f, -1.0f);
    }
}

// PC 0x004442C0
void CCombatAnimation::PlayDamageAnimation(int nAnimation, int nType, BOOL bInstant, BOOL bLoop)
{
    BOOL bBlocking = FALSE;
    int nBlockAnimation = -1;
    if (m_pCreature->m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_NO_READY) || !m_pCreature->m_pAppearance->m_bPlayDamageAnimations || m_pCreature->GetStatus(STATUS_NO_REACTION_ANIMATIONS))
    {
        return;
    }
    if (m_cAdvAnimQueue.GetHeadAnimation() != -1 && g_pAppBase->GetCombat()->GetMoveGrabSuccess(m_cAdvAnimQueue.GetHeadAnimation(), m_cAdvAnimQueue.GetHeadStyle()))
    {
        return;
    }
    int nBlock = m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
    if (nBlock != -1)
    {
        if (bInstant <= 0)
        {
            nBlockAnimation = m_cAdvAnimQueue.m_aQueue[nBlock].m_nAnimation;
            bBlocking = TRUE;
            m_pCreature->ResolveBlockHitVisualEffect();
        }
    }
    else
    {
        m_pCreature->RemoveSlamVisualEffect();
    }
    if ((!m_pCreature->GetStatus(STATUS_DAMAGE_REACTION_LARGE) || m_pCreature->m_pKnockbackInfo->m_nRow == KNOCKBACK_KEEP_REACTION) && !m_pCreature->GetStatus(STATUS_KNOCKED_BACK) && !m_pCreature->GetStatus(STATUS_HELPLESS))
    {
        if (!bBlocking || nType == COMBAT_ANIM_TYPE_BLOCK_HOLD)
        {
            CCombatAnimationElement cElement;
            if (!m_pCreature->GetStatus(STATUS_EVASION))
            {
                ResetExcludingMeta(TRUE, FALSE);
            }
            if (m_pCreature->AsCPlayerCreature())
            {
                g_pAppBase->GetCombat()->GetCombatStyles()->m_cMove.m_nPreviousMove = COMBAT_ANIM_NONE;
            }
            m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, TRUE, 0xFFFFFFFF, 2.0f);
            cElement.m_nAnimation = nAnimation;
            cElement.m_nStyle = m_pCreature->GetCurrentStyle();
            cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
            cElement.m_bCombo = TRUE;
            cElement.m_nType = nType;
            QueueCombatAnimation(cElement, FALSE);
            if (bBlocking && nType == COMBAT_ANIM_TYPE_BLOCK_HOLD)
            {
                g_pAppBase->GetCombat()->GetCombatStyles()->ActivateBlocking(nBlockAnimation, m_pCreature);
                bLoop = TRUE;
            }
        }
        else
        {
            g_pAppBase->GetCombat()->GetCombatStyles()->ActivateBlocking(nBlockAnimation, m_pCreature);
        }
    }
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, bLoop == FALSE, 0xFFFFFFFF, 2.0f);
}

// PC 0x004444D0
void CCombatAnimation::PlayBlockingAnimation(CCombatAnimationElement& cElement)
{
    if (m_pCreature->GetStatus(STATUS_KNOCKED_BACK))
    {
        m_cAdvAnimQueue.RemoveAllNotOfType(COMBAT_ANIM_TYPE_GETUP, FALSE, FALSE, TRUE);
    }
    else
    {
        m_pCreature->ReorientToCombatTarget(NULL, TRUE, TRUE);
        m_cAdvAnimQueue.RemoveAllExceptHeadAndFollowUps(FALSE, FALSE);
    }
    QueueCombatAnimation(cElement, FALSE);
}

void CCombatAnimation::PlayVictoryAnimation()
{
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        CCombatAnimationElement cElement;
        Reset(FALSE, FALSE);
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
        m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
        cElement.m_nAnimation = COMBAT_ANIMATION_VICTORY;
        cElement.m_nStyle = m_pCreature->GetCurrentStyle();
        cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
        cElement.m_bCombo = TRUE;
        QueueCombatAnimation(cElement, FALSE);
    }
}

void CCombatAnimation::PlayCombatMovement()
{
    int nAnimation = m_cPlayingAnimation.m_nAnimation;
    if (IsMovementAllowed() && nAnimation != -1)
    {
        m_pCreature->ToggleWeaponStreak(FALSE);
        PlayAnimationSafe((char*)g_pAppBase->GetCombat()->GetCombatStyles()->GetMoveName(m_cPlayingAnimation.m_nAnimation, m_cPlayingAnimation.m_nStyle), m_cPlayingAnimation.m_fSpeed, PLAYANIMATION_HOLD, 0.0f, -1.0f);
    }
}

void CCombatAnimation::EndCombatMovement()
{
    int nAnimation = m_cPlayingAnimation.m_nAnimation;
    PlayReadyAnimation(-1.0f);
    if (nAnimation != -1)
    {
        m_cPlayingAnimation.m_nAnimation = -1;
        m_cPlayingAnimation.m_nStyle = 0;
    }
}

void CCombatAnimation::StopBlockingAnimation(int nAnimation)
{
    if (!m_cAdvAnimQueue.NumberOfAnimsPlaying())
    {
        PlayReadyAnimation(-1.0f);
    }
}

// PC 0x0043FA80
void CCombatAnimation::PlayGetUpAnimation(BOOL bInstant, int nAnimation)
{
    CCombatAnimationElement cElement;
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION, FALSE, 0xFFFFFFFF, 2.0f);
    m_pCreature->SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, 0xFFFFFFFF, 2.0f);
    m_pCreature->SetStatus(STATUS_KNOCKED_BACK, TRUE, 0xFFFFFFFF, 2.0f);
    int nBlock = m_cAdvAnimQueue.GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
    if (nBlock != -1)
    {
        ResetExcludingMeta(TRUE, FALSE);
    }
    else
    {
        ResetExcludingMeta(FALSE, FALSE);
    }
    if (nAnimation > 0)
    {
        cElement.m_nAnimation = nAnimation;
    }
    else if (bInstant)
    {
        cElement.m_nAnimation = rand() % 2 ? GETUP_ANIMATION_INSTANT + 1 : GETUP_ANIMATION_INSTANT;
    }
    else if (!m_pCreature->m_pAppearance->m_nSkeletonType && !(m_pCreature->GetPersonalSpace() >= 1.0f))
    {
        cElement.m_nAnimation = rand() % 2 ? GETUP_ANIMATION + 1 : GETUP_ANIMATION;
    }
    else
    {
        cElement.m_nAnimation = GETUP_ANIMATION;
    }
    cElement.m_nStyle = m_pCreature->GetCurrentStyle();
    cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
    cElement.m_bCombo = TRUE;
    cElement.m_nType = COMBAT_ANIM_TYPE_GETUP;
    cElement.m_fBlendTime = 0.4f;
    QueueCombatAnimation(cElement, FALSE);
    if (nBlock != -1)
    {
        g_pAppBase->GetCombat()->GetCombatStyles()->ActivateBlocking(nBlock, m_pCreature);
    }
}

// PC 0x00444530
BOOL CCombatAnimation::StartStyleSwitchAnimations(unsigned long nStyle, unsigned char nStyleLevel, int nStyleIndex, BOOL bInstant)
{
    if (m_pCreature->AsCPlayerCreature())
    {
        AurPostString("StartStyleSwitchAnimations", 10, 6, 3.0f);
    }
    if (m_pCreature->GetIsStunnedOrKnockedDown())
    {
        return FALSE;
    }
    if (m_pCreature->AsCPlayerCreature())
    {
        int nStyleCost = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "StyleCost", &nStyleCost);
        if (nStyleCost > 0 && !m_pCreature->CanAffordStyleSwitch(nStyle, TRUE))
        {
            return FALSE;
        }
    }
    if (m_lStuntModelStyles.num > 0)
    {
        for (int i = 0; i < m_lStuntModelStyles.num; i++)
        {
            RemoveStuntModel(m_lStuntModelStyles[i]);
        }
    }
    int nCurrentStyle = m_nPreviousStyle = m_pCreature->GetCurrentStyle();
    m_lStuntModelStyles.AddUnique(nCurrentStyle);
    m_nNewStyle = nStyle;
    m_nNewStyleLevel = nStyleLevel;
    m_pCreature->SetStatus(STATUS_SLAM_RECOVERY, FALSE, -1, 2.0f);
    m_pCreature->SetStatus(STATUS_STUNT_MODEL_LOADED, TRUE, -1, 2.0f);
    m_pCreature->SetStyleRIMLoaded(FALSE);
    CExoString sRim(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cModelRims.GetResRefStr());
    CExoString sPath("HD0:\\Data\\");
    if (sRim != "")
    {
        sPath = sPath + sRim;
        g_pExoResMan->AddResourceImageFile(sPath, TRUE, TRUE, TRUE);
    }
    CExoString sStuntModel(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cStuntModel.GetResRefStr());
    if (sStuntModel != "")
    {
        sRim = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cVFXRims.GetResRefStr();
        if (sRim != "")
        {
            sPath = "HD0:\\Data\\";
            sPath = sPath + sRim;
            g_pExoResMan->AddResourceImageFile(sPath, TRUE, TRUE, TRUE);
        }
    }
    Reset(FALSE, FALSE);
    CCombatAnimationElement cElement;
    m_pCreature->SetBlockAnimation(BLOCK_ANIMATION);
    cElement.m_nAnimation = BLOCK_ANIMATION;
    cElement.m_nStyle = m_pCreature->GetCurrentStyle();
    cElement.m_nStyleLevel = m_pCreature->GetCurrentStyleLevel();
    cElement.m_nType = COMBAT_ANIM_TYPE_STYLE_SWITCH;
    QueueCombatAnimation(cElement, FALSE);
    m_bSwitchingStyle = 1;
    m_pCreature->UnEquipWeapons();
    int nEffect = g_pAppBase->GetCombat()->GetStyleGroup(m_pCreature->GetCurrentStyle())->m_nReadyVFX;
    if (nEffect > 0)
    {
        CCrustEffect::Finish(m_pCreature->GetId(), nEffect, FALSE);
    }
    nEffect = g_pAppBase->GetCombat()->GetStyleGroup(m_pCreature->GetCurrentStyle())->m_nMoveVFX;
    if (nEffect > 0)
    {
        CCrustEffect::Finish(m_pCreature->GetId(), nEffect, FALSE);
    }
    nEffect = g_pAppBase->GetCombat()->GetStyleGroup(m_pCreature->GetCurrentStyle())->m_nStyleVFXCrust;
    if (nEffect > 0)
    {
        CCrustEffect::Finish(m_pCreature->GetId(), nEffect, FALSE);
    }
    m_pCreature->StyleSwitchProgression(nStyleIndex, nStyle, bInstant);
    m_pCreature->SetCurrentStyleIndex(nStyleIndex);
    return TRUE;
}

// PC 0x00441050
void CCombatAnimation::FinishStyleSwitchAnimations(unsigned long nStyle, unsigned char nStyleLevel)
{
    CExoString sStuntModel(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cStuntModel.GetResRefStr());
    CExoString sRim(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cModelRims.GetResRefStr());
    CExoString sPath("HD0:\\Data\\");
    Gob* pModel = m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS);

    if (!m_bKeepStuntModel)
    {
        RemoveStuntModel(m_nPreviousStyle);
    }
    else
    {
        m_bKeepStuntModel = 0;
    }
    if (sRim != "" && !m_pCreature->m_bStyleRIMLoaded)
    {
        sPath = sPath + sRim;
        g_pExoResMan->AddResourceImageFile(sPath, FALSE, TRUE, TRUE);
        m_pCreature->SetStyleRIMLoaded(TRUE);
    }
    if (sStuntModel != "")
    {
        sRim = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cVFXRims.GetResRefStr();
        if (sRim != "")
        {
            sPath = "HD0:\\Data\\";
            sPath = sPath + sRim;
            g_pExoResMan->AddResourceImageFile(sPath, FALSE, TRUE, TRUE);
            if (!pModel->IsAddInAnimationLoaded(sStuntModel.CStr()))
            {
                g_pAppBase->m_pCombat->AddStuntModel(nStyle);
                pModel->LoadAddInAnimations(sStuntModel.CStr(), 9);
            }
            Gob* pWeapon = m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON);
            if (pWeapon && !pWeapon->IsAddInAnimationLoaded(sStuntModel.CStr()))
            {
                g_pAppBase->GetCombat()->AddStuntModel(nStyle);
                pWeapon->LoadAddInAnimations(sStuntModel.CStr(), 9);
            }
        }
    }
    CGameEffect* pEffect = NULL;
    if (m_pCreature->AsCPlayerCreature())
    {
        int nStyleCost = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "StyleCost", &nStyleCost);
        if (nStyleCost > 0)
        {
            pEffect = g_pAppBase->m_pCampaign->Create2DAEffect(EFFECT_2DA_STYLECOST, nStyleCost);
            pEffect->SetCreator(m_pCreature->m_oidSelf);
            pEffect->m_fDelay = 4.0f;
            pEffect->m_bScripted = TRUE;
            m_pCreature->ApplyEffect(pEffect, FALSE, FALSE);
        }
        if (m_pCreature->AsCPlayerCreature()->m_pCamTransitionManager->GetCombatCamera()->m_pMoveCamera->m_nBehavior == COMBAT_CAMERA_BEHAVIOR_TRANSFORMATION)
        {
            CCameraCombat* pCamera = m_pCreature->AsCPlayerCreature()->GetCamTransitionManager()->m_pCombatCamera;
            pCamera->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_DEFAULT, FALSE);
        }
    }

    int nPreviousStyle = -1;
    int nPreviousAppearance = -1;
    int nPreviousLevel = -1;
    unsigned __int64 nEffectId = 0;
    CTemporaryStyle* pCurrent = m_pCreature->m_cTransformations.GetCurrentTransformation();
    if (pCurrent)
    {
        pCurrent->GetInfo(nPreviousStyle, nEffectId, nPreviousAppearance, nPreviousLevel);
    }
    m_pCreature->m_cTransformations.ClearAllTransformations(FALSE);
    if (pEffect)
    {
        if (!m_pCreature->ResolveTransformation(nStyle, TRUE))
        {
            CTemporaryStyle* pStyle = new CTemporaryStyle;
            pStyle->m_nStyle = nPreviousStyle == -1 ? m_pCreature->m_nPreviousStyle : nPreviousStyle;
            pStyle->m_nNewStyle = nStyle;
            pStyle->SetEffectId(pEffect->m_nID);
            m_pCreature->m_cTransformations.AddTransformation(pStyle, TRUE);
        }
        else
        {
            CTransformation* pTransformation = new CTransformation;
            int nOldStyle;
            if (nPreviousStyle != -1)
            {
                nOldStyle = nPreviousStyle;
            }
            else
            {
                nOldStyle = m_pCreature->m_nPreviousStyle;
            }
            int nFromStyle = nPreviousStyle;
            if (nFromStyle == -1)
            {
                nFromStyle = m_pCreature->m_nPreviousStyle;
            }
            pTransformation->m_nStyle = nFromStyle;
            pTransformation->m_nNewStyle = nStyle;
            int nAppearance = m_pCreature->GetAppearanceType();
            int nFromAppearance = nPreviousAppearance;
            if (nFromAppearance == -1)
            {
                nFromAppearance = m_pCreature->m_nPreviousAppearance;
            }
            nPreviousAppearance = nFromAppearance;
            if (m_pCreature->AsCPlayerCreature())
            {
                int nCreatureAppearance = m_pCreature->m_nPreviousAppearance;
                RenderSystem::Log("FinishStyleSwitchAnimations: Setting Previous Appearance to: %i (or %i) (C->Apprnce:%i %i) PS:%i s:%i\n",
                    nPreviousAppearance, nCreatureAppearance, m_pCreature->GetAppearanceType(), nCreatureAppearance, nOldStyle, nStyle);
                int nTransformation = -1;
                int nOldTransformation = -1;
                g_pRules->Get2DArrays()->GetStyleSuperListTable()->GetINTEntry(nStyle, "Transformation", &nTransformation);
                g_pRules->Get2DArrays()->GetStyleSuperListTable()->GetINTEntry(nOldStyle, "Transformation", &nOldTransformation);
                if (nTransformation != -1)
                {
                    CExoString sSkeleton;
                    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(nAppearance, "Skeleton", &sSkeleton);
                    int nSwap = nPreviousAppearance;
                    if (stricmp(sSkeleton.CStr(), "human") == 0 && nAppearance != APPEARANCE_TRANSFORM_SOURCE && nAppearance != APPEARANCE_TRANSFORM_TARGET)
                    {
                        nPreviousAppearance = nAppearance;
                        nAppearance = nSwap;
                        RenderSystem::Log("****\n*\nFinishStyleSwitchAnimations: ERROR Swapping appearances to ensure can transform back.(%i,%i) \n*\n****\n", nPreviousAppearance, nAppearance);
                    }
                    else if (nPreviousAppearance == nAppearance)
                    {
                        nPreviousAppearance = m_pCreature->AsCPlayerCreature()->m_nAppearance;
                        RenderSystem::Log("****\n*\nFinishStyleSwitchAnimations: ERROR Fixing previous appearence to creature original appearence.(%i,%i) \n*\n****\n", nPreviousAppearance, nAppearance);
                    }
                }
            }
            pTransformation->m_nPreviousAppearance = nPreviousAppearance;
            pTransformation->m_nNewAppearance = nAppearance;
            pTransformation->m_nTransformation = m_pCreature->GetStatusFlag(STATUS_TRANSFORMATION);
            pTransformation->SetEffectId(pEffect->m_nID);
            m_pCreature->m_cTransformations.AddTransformation(pTransformation, TRUE);
            m_pCreature->SetStatus(STATUS_TRANSFORMATION, FALSE, 0xFFFFFFFF, 2.0f);
        }
    }
    if (!m_pCreature->GetStatus(STATUS_FACE_PLAYER))
    {
        m_pCreature->EquipWeapons(TRUE);
    }
    m_pCreature->FinishStyleSwitch(nStyle);
    m_pCreature->SetStatus(STATUS_STUNT_MODEL_LOADED, FALSE, 0xFFFFFFFF, 2.0f);
    if (!m_pCreature->GetIsStunnedOrKnockedDown())
    {
        Reset(FALSE, FALSE);
    }
    if (m_pCreature->m_nCombatState)
    {
        PlayReadyAnimation(-1.0f);
    }
    int nCrustEffect = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.GetStyleGroup(m_pCreature->GetCurrentStyle())->m_nStyleVFXCrust;
    if (nCrustEffect > 0)
    {
        CCrustEffect::Create(nCrustEffect, m_pCreature->m_oidSelf, (EffectLodability)0, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
}

// PC 0x0043FC10
BOOL CCombatAnimation::CheckStyleLoadStatus()
{
    CExoString sStuntModel(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[m_nNewStyle].m_cStuntModel.GetResRefStr());
    BOOL bModelRim = FALSE;
    int nModelState;
    CExoString sRim(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[m_nNewStyle].m_cModelRims.GetResRefStr());
    CExoString sPath("HD0:\\Data\\");
    if (sRim != "")
    {
        sPath = sPath + sRim;
        nModelState = g_pExoResMan->GetResourceImageFileState(sPath);
        bModelRim = TRUE;
    }
    else
    {
        nModelState = RESOURCE_IMAGE_FILE_LOADED;
    }
    if (sStuntModel != "")
    {
        sRim = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[m_nNewStyle].m_cVFXRims.GetResRefStr();
        if (sRim != "")
        {
            int nEffectState;
            {
                CExoString sEffectPath("HD0:\\Data\\");
                sEffectPath = sEffectPath + sRim;
                nEffectState = g_pExoResMan->GetResourceImageFileState(sEffectPath);
            }
            if ((nEffectState == RESOURCE_IMAGE_FILE_READY || nEffectState == RESOURCE_IMAGE_FILE_LOADED) && nModelState != RESOURCE_IMAGE_FILE_LOADING)
            {
                return TRUE;
            }
        }
        return FALSE;
    }
    if (bModelRim)
    {
        if (nModelState == RESOURCE_IMAGE_FILE_LOADING)
        {
            return FALSE;
        }
        return TRUE;
    }
    return TRUE;
}

// PC 0x00440A50
int CCombatAnimation::GetCurrentAnimationIndex()
{
    int nAnimation = -1;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nAnimation = m_cAdvAnimQueue.GetHeadAnimation();
    }
    return nAnimation;
}

// PC 0x00440A90
int CCombatAnimation::GetCurrentMoveIndex()
{
    int nMove = -1;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nMove = m_cAdvAnimQueue.GetHeadMove();
    }
    return nMove;
}

// PC 0x00440AD0
int CCombatAnimation::GetCurrentAnimationType()
{
    int nType = COMBAT_ANIM_TYPE_NONE;
    if (m_cAdvAnimQueue.NumberOfAnimsPlaying() > 0 || (m_nDelay && m_nDelayLeft))
    {
        nType = m_cAdvAnimQueue.GetHeadType();
    }
    return nType;
}

void CCombatAnimation::GetReadyAnimName(int nRow, CExoString& sAnimation)
{
    g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetCExoStringEntry(nRow, READYANIMATIONS_COLUMN_NAME, &sAnimation);
}

void CCombatAnimation::GetReadyAnimSpeed(int nRow, float* pfSpeed)
{
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, READYANIMATIONS_COLUMN_ANIMSPEED, pfSpeed))
    {
        *pfSpeed = 1.0f;
    }
}

void CCombatAnimation::GetReadyTransTime(int nRow, float* pfBlendTime)
{
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetFLOATEntry(nRow, READYANIMATIONS_COLUMN_TRANSTIME, pfBlendTime))
    {
        *pfBlendTime = -1.0f;
    }
}

void CCombatAnimation::GetBackupAnim(int nRow, int* pnTransition)
{
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_READYANIMATIONS)->GetINTEntry(nRow, READYANIMATIONS_COLUMN_BACKUPANIM, pnTransition))
    {
        *pnTransition = -1;
    }
}

void CCombatAnimQueue::Reset()
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE + 1; i++)
    {
        RemoveElement(i);
    }
    m_nEndOfQueue = 0;
    m_nCurrentPlaceInQueue = 0;
}

void CCombatAnimQueue::RemoveElement(int nIndex)
{
    m_aQueue[nIndex].m_nAnimation = -1;
    m_aQueue[nIndex].m_nMove = -1;
    m_aQueue[nIndex].m_nStyle = 0;
    m_aQueue[nIndex].m_nStyleLevel = 0;
    m_aQueue[nIndex].m_fSpeed = 1.0f;
    m_aQueue[nIndex].m_nRefractTime = 0;
    m_aQueue[nIndex].m_nTimeBuffer = 0;
    m_aQueue[nIndex].m_bHold = TRUE;
    m_aQueue[nIndex].m_nType = 0;
    m_aQueue[nIndex].m_bInputBased = FALSE;
    m_aQueue[nIndex].m_bTransition = FALSE;
    m_aQueue[nIndex].m_nInput = 0;
    m_aQueue[nIndex].m_bCombo = FALSE;
}

void CCombatAnimQueue::AdvanceQueue()
{
    RemoveElement(m_nCurrentPlaceInQueue);
    m_nCurrentPlaceInQueue = GetValidComboValue(++m_nCurrentPlaceInQueue);
    m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nCurrentPlaceInQueue];
}

int CCombatAnimQueue::GetValidComboValue(int nCombo)
{
    if (nCombo < 0)
    {
        return COMBAT_ANIM_QUEUE_SIZE - 1;
    }
    if (nCombo >= COMBAT_ANIM_QUEUE_SIZE)
    {
        return 0;
    }
    return nCombo;
}

void CCombatAnimQueue::AddToQueue(const CCombatAnimationElement& cElement)
{
    if (NumberOfAnimsPlaying() != 0)
    {
        m_nEndOfQueue = GetValidComboValue(++m_nEndOfQueue);
        if (cElement.m_nAnimation == BLOCK_ANIMATION)
        {
            for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
            {
                if (m_aQueue[i].m_nAnimation == BLOCK_ANIMATION)
                {
                    return;
                }
            }
        }
    }

    if (m_aQueue[m_nEndOfQueue].m_nAnimation == -1)
    {
        m_aQueue[m_nEndOfQueue] = cElement;
        if (cElement.m_nType != COMBAT_ANIM_TYPE_TRANSITION)
        {
            if (cElement.m_fSpeed != 1.0f && cElement.m_fSpeed > 0.0f)
            {
                m_aQueue[m_nEndOfQueue].m_fSpeed = cElement.m_fSpeed;
            }
            else
            {
                m_aQueue[m_nEndOfQueue].m_fSpeed = g_pAppBase->GetCombat()->GetMoveAnimSpeed(cElement.m_nAnimation, cElement.m_nStyle);
            }
            m_aQueue[m_nEndOfQueue].m_nRefractTime = g_pAppBase->GetCombat()->GetMoveRefractTime(cElement.m_nAnimation, cElement.m_nStyle);
            m_aQueue[m_nEndOfQueue].m_nTimeBuffer = g_pAppBase->GetCombat()->GetMoveTimeBuffer(cElement.m_nAnimation, cElement.m_nStyle);
        }
        if (NumberOfAnimsPlaying() == 1)
        {
            m_nCurrentPlaceInQueue = m_nEndOfQueue;
            m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nCurrentPlaceInQueue];
        }
    }
    else
    {
        m_nEndOfQueue = GetValidComboValue(--m_nEndOfQueue);
    }
}

int CCombatAnimQueue::NumberOfAnimsPlaying()
{
    int nPlaying = 0;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[i].m_nAnimation != -1)
        {
            nPlaying++;
        }
    }
    return nPlaying;
}

int CCombatAnimQueue::NumberOfInputBasedMovesOnQueue()
{
    int nMoves = 0;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[i].m_nAnimation != -1 && m_aQueue[i].m_bInputBased)
        {
            nMoves++;
        }
    }
    return nMoves;
}

void CCombatAnimQueue::DumpState()
{
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("\n\n((((((((((((((((((((((((((((((((((((((((((((((((((\n");
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Surly programmer in CCombatAnimQueue says:\n");
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE + 1; i++)
    {
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Element %d -- AnimIndex: %d, StyleNum: %d\n", i, m_aQueue[i].m_nAnimation, m_aQueue[i].m_nStyle);
    }
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("\nm_nEndOfQueue: %d\nm_nCurrentPlaceInQueue: %d\n", m_nEndOfQueue, m_nCurrentPlaceInQueue);
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("))))))))))))))))))))))))))))))))))))))))))))))))))\n\n");
}

void CCombatAnimQueue::RemoveAllExceptHead(BOOL bTransitions)
{
    if (bTransitions)
    {
        m_aQueue[0] = m_aQueue[m_nCurrentPlaceInQueue];
        for (int i = 1; i < COMBAT_ANIM_QUEUE_SIZE; i++)
        {
            RemoveElement(i);
        }
    }
    else
    {
        CCombatAnimationElement aKept[COMBAT_ANIM_QUEUE_SIZE];
        int nKept = 0;
        aKept[nKept++] = m_aQueue[m_nCurrentPlaceInQueue];
        for (int nIndex = GetValidComboValue(m_nCurrentPlaceInQueue + 1); nIndex != m_nCurrentPlaceInQueue; nIndex = GetValidComboValue(nIndex + 1))
        {
            if (m_aQueue[nIndex].m_nType == COMBAT_ANIM_TYPE_TRANSITION)
            {
                aKept[nKept++] = m_aQueue[nIndex];
            }
        }
        for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
        {
            m_aQueue[i] = aKept[i];
        }
    }
    m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[0];
    m_nCurrentPlaceInQueue = 0;
    RecalculateEndOfQueue();
}

void CCombatAnimQueue::RecalculateEndOfQueue()
{
    if (m_aQueue[m_nCurrentPlaceInQueue].m_nAnimation == -1)
    {
        Reset();
        return;
    }

    int nIndex = GetValidComboValue(m_nCurrentPlaceInQueue + 1);
    while (m_aQueue[nIndex].m_nAnimation != -1)
    {
        nIndex = GetValidComboValue(nIndex + 1);
        if (nIndex == m_nCurrentPlaceInQueue)
        {
            break;
        }
    }
    m_nEndOfQueue = nIndex - 1;
    if (m_nEndOfQueue < 0)
    {
        m_nEndOfQueue = COMBAT_ANIM_QUEUE_SIZE - 1;
    }
}

void CCombatAnimQueue::RemoveAllExceptHeadAndFollowUps(BOOL bTransitions, BOOL bCombo)
{
    int nKeep = 1;
    int nIndex = GetValidComboValue(m_nCurrentPlaceInQueue + 1);
    while (m_aQueue[nIndex].m_nAnimation != -1)
    {
        if ((bCombo && m_aQueue[nIndex].m_bCombo) || (!bCombo && m_aQueue[nIndex].m_bFollowUp) ||
            (!bTransitions && m_aQueue[nIndex].m_nType == COMBAT_ANIM_TYPE_TRANSITION))
        {
            nKeep++;
        }
        nIndex++;
    }
    if (nKeep == COMBAT_ANIM_QUEUE_SIZE)
    {
        return;
    }
    if (nKeep == 1)
    {
        RemoveAllExceptHead(TRUE);
        return;
    }

    CCombatAnimationElement aKept[COMBAT_ANIM_QUEUE_SIZE];
    int nKept = 0;
    nIndex = m_nCurrentPlaceInQueue;
    for (int nTries = 0; nKept < nKeep && nTries < COMBAT_ANIM_QUEUE_SIZE; nTries++)
    {
        nIndex = GetValidComboValue(nIndex);
        if ((bCombo && m_aQueue[nIndex].m_bCombo) || (!bCombo && m_aQueue[nIndex].m_bFollowUp) ||
            (!bTransitions && m_aQueue[nIndex].m_nType == COMBAT_ANIM_TYPE_TRANSITION))
        {
            aKept[nKept++] = m_aQueue[nIndex];
        }
        nIndex++;
    }
    Reset();
    for (int i = 0; i < nKeep; i++)
    {
        m_aQueue[i] = aKept[i];
    }
    m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[0];
    m_nCurrentPlaceInQueue = 0;
    RecalculateEndOfQueue();
}

void CCombatAnimQueue::RemoveAllOfTypeButHead(int nType)
{
    for (int i = 1; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].m_nType == nType)
        {
            RemoveElement((m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE);
            for (int j = i + 1; j < COMBAT_ANIM_QUEUE_SIZE; j++)
            {
                m_aQueue[(m_nCurrentPlaceInQueue + j - 1) % COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[(m_nCurrentPlaceInQueue + j) % COMBAT_ANIM_QUEUE_SIZE];
            }
        }
    }
    RecalculateEndOfQueue();
}

void CCombatAnimQueue::RemoveAllNotOfType(int nType, BOOL bAdvance, BOOL bKeepFollowUps)
{
    CCombatAnimationElement aKept[COMBAT_ANIM_QUEUE_SIZE];
    int nKept = 0;
    int i = 0;
    int nIndex = m_nCurrentPlaceInQueue;
    if (!bAdvance)
    {
        aKept[nKept++] = m_aQueue[m_nCurrentPlaceInQueue];
        nIndex = GetValidComboValue(m_nCurrentPlaceInQueue + 1);
        if (bKeepFollowUps)
        {
            for (; i < COMBAT_ANIM_QUEUE_SIZE; i++)
            {
                nIndex = GetValidComboValue(nIndex);
                if (!m_aQueue[nIndex].m_bFollowUp)
                {
                    break;
                }
                aKept[nKept++] = m_aQueue[nIndex];
                if (nKept >= COMBAT_ANIM_QUEUE_SIZE)
                {
                    break;
                }
                nIndex++;
            }
        }
    }
    for (; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (nIndex >= COMBAT_ANIM_QUEUE_SIZE)
        {
            nIndex = bAdvance ? 0 : 1;
        }
        if (i > 1 && (nIndex == m_nCurrentPlaceInQueue || nIndex == m_nCurrentPlaceInQueue + 1))
        {
            break;
        }
        if (m_aQueue[nIndex].m_nType == nType)
        {
            aKept[nKept++] = m_aQueue[nIndex];
            if (nKept >= COMBAT_ANIM_QUEUE_SIZE)
            {
                break;
            }
        }
        nIndex++;
    }

    Reset();
    if (nKept > 0)
    {
        for (int j = 0; j < nKept; j++)
        {
            m_aQueue[j] = aKept[j];
        }
        m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[0];
        m_nCurrentPlaceInQueue = 0;
        RecalculateEndOfQueue();
    }
}

void CCombatAnimQueue::RemoveAllNonComboNonBlockExceptHead()
{
    CCombatAnimationElement cBlock;
    int nBlock = GetTypeOnQueue(COMBAT_ANIM_TYPE_BLOCK);
    if (nBlock != -1)
    {
        cBlock = m_aQueue[nBlock];
        RemoveAllExceptHeadAndFollowUps(FALSE, TRUE);
        AddToQueue(cBlock);
    }
    else
    {
        RemoveAllExceptHeadAndFollowUps(FALSE, TRUE);
    }
}

int CCombatAnimQueue::GetTypeOnQueue(int nType)
{
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].GetType() == nType)
        {
            return (m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE;
        }
    }
    return -1;
}

BOOL CCombatAnimQueue::RemoveLastInputBasedMoveAndFollowUpButNotHead()
{
    for (int i = COMBAT_ANIM_QUEUE_SIZE - 1; i >= 0; i--)
    {
        if (m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].m_bInputBased)
        {
            if ((m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE == m_nCurrentPlaceInQueue)
            {
                RecalculateEndOfQueue();
                return TRUE;
            }
            for (; i < COMBAT_ANIM_QUEUE_SIZE; i++)
            {
                RemoveElement((m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE);
            }
            break;
        }
    }
    RecalculateEndOfQueue();
    return FALSE;
}

int CCombatAnimQueue::GetInputOfLastInputBasedMove()
{
    for (int i = COMBAT_ANIM_QUEUE_SIZE - 1; i >= 0; i--)
    {
        if (m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].m_bInputBased)
        {
            return m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].GetInput();
        }
    }
    return 0;
}

void CCombatAnimQueue::RemoveAllButFirstInputBasedMoveAndFollowUp()
{
    int nMoves = 0;
    for (int i = 0; i < COMBAT_ANIM_QUEUE_SIZE; i++)
    {
        if (m_aQueue[(m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE].m_bInputBased)
        {
            if (nMoves > 0)
            {
                for (; i < COMBAT_ANIM_QUEUE_SIZE; i++)
                {
                    RemoveElement((m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE);
                }
                break;
            }
            nMoves++;
        }
    }
    RecalculateEndOfQueue();
}

void CCombatAnimQueue::AddTransitionAnimationsToEndOfQueue(unsigned long nStyle, unsigned char nStyleLevel)
{
    for (int i = COMBAT_ANIM_QUEUE_SIZE - 1; i >= 0; i--)
    {
        int nIndex = (m_nCurrentPlaceInQueue + i) % COMBAT_ANIM_QUEUE_SIZE;
        if (m_aQueue[nIndex].m_nAnimation != -1)
        {
            if (!m_aQueue[nIndex].m_bTransition)
            {
                CCombatAnimationElement cElement = m_aQueue[nIndex];
                cElement.m_bHold = TRUE;
                cElement.m_nType = 0;
                cElement.m_bInputBased = FALSE;
                cElement.m_nInput = 0;
                cElement.m_bCombo = FALSE;
                cElement.m_bTransition = TRUE;
                AddToQueue(cElement);
            }
            return;
        }
    }
}

BOOL CCombatAnimQueue::ResynchAnimQueue()
{
    int nIndex = m_nCurrentPlaceInQueue;
    if (m_aQueue[nIndex].m_nAnimation == -1)
    {
        nIndex = m_nCurrentPlaceInQueue + 1 >= COMBAT_ANIM_QUEUE_SIZE ? 0 : m_nCurrentPlaceInQueue + 1;
        if (m_aQueue[nIndex].m_nAnimation == -1)
        {
            return FALSE;
        }
    }
    m_nCurrentPlaceInQueue = nIndex;
    RecalculateEndOfQueue();
    m_aQueue[COMBAT_ANIM_QUEUE_SIZE] = m_aQueue[m_nCurrentPlaceInQueue];
    return TRUE;
}

char* ClearAnimQueue(char* sArguments)
{
    g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatAnimation()->Reset(FALSE, FALSE);
    return "Success";
}

// PC 0x0043FEC0
BOOL CCombatAnimation::PlayAnimationSafe(char* szAnimation, float fSpeed, int nFlags, float fBlend, float fDelay)
{
    char szBuffer[64];
    if (m_pCreature->GetAnimBase())
    {
        if (szAnimation && strlen(szAnimation) && strncmp(szAnimation + strlen(szAnimation) - 4, "tran", 4) && strncmp(szAnimation, "ready", 5))
        {
            m_nDelayTimeLeft = 0;
            m_nDelayTime = 0;
            m_nDelay = 0;
            m_nDelayLeft = 0;
        }
        if (fDelay != -1.0f && m_cAdvAnimQueue.NumberOfAnimsPlaying() > 1)
        {
            nFlags |= PLAYANIMATION_QUEUE;
        }
        CAnimationController* pController = &m_pCreature->m_cAnimationController;
        pController->m_nCurrentAnimation = 0;
        if (!szAnimation || !m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimation(szAnimation, NULL, NULL))
        {
            BOOL bPlaying = m_pCreature->m_cAnimationController.PlayAnimationControlled(szAnimation, fSpeed, nFlags, fBlend, fDelay);
            if (m_pCreature->GetStatus(STATUS_QUEUED_ANIMATION) && !bPlaying)
            {
                AurPostString("Console queued animation failed to play. It probably doesn't exist.", 0, 5, 2.0f);
                m_pCreature->SetStatus(STATUS_QUEUED_ANIMATION, FALSE, 0xFFFFFFFF, 2.0f);
            }
            return bPlaying;
        }
    }
    return FALSE;
}

// PC 0x00440060
void CCombatAnimation::AddFollowUpAnimationsToQueue(int nAnimation, unsigned long nStyle, unsigned char nStyleLevel, int nType, BOOL bShared, int nMove)
{
    if (nType != COMBAT_ANIM_TYPE_TRANSITION)
    {
        int nNext = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
        if (nNext != -1)
        {
            CCombatAnimationElement cElement;
            if (nAnimation == DEATH_ANIMATION_DEFAULT && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
            {
                cElement.m_fSpeed = 1.5f;
            }
            cElement.m_nStyleLevel = nStyleLevel;
            cElement.m_nStyle = nStyle;
            cElement.m_bCombo = TRUE;
            cElement.m_nType = nType;
            cElement.m_bFollowUp = TRUE;
            cElement.m_nMove = nMove;
            do
            {
                if (bShared)
                {
                    nNext += g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pSharedAnimStorage->m_nNumMoves;
                }
                cElement.m_nAnimation = nNext;
                m_cAdvAnimQueue.AddToQueue(cElement);
                nNext = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nNext, nStyle);
            } while (nNext != -1);
        }
    }
}

// PC 0x00440150
void CCombatAnimation::AddFakeTransitionAnimationsToQueue(int nAnimation, unsigned long nStyle, unsigned char nStyleLevel)
{
    CCombatAnimationElement cElement;
    cElement.m_nAnimation = nAnimation;
    cElement.m_nStyle = nStyle;
    cElement.m_nStyleLevel = nStyleLevel;
    cElement.m_bTransition = TRUE;
    m_cAdvAnimQueue.AddToQueue(cElement);
}

// PC 0x004401C0
void CCombatAnimation::GetReadyAnimInfo(CExoString& sAnimation, float* pfSpeed, float* pfBlendTime)
{
    int nNextRow;
    CCombat* pCombat = g_pAppBase->GetCombat();
    if (m_pCreature->GetStatus(STATUS_DRUNK) && (!m_pCreature->IsLarge() || m_pCreature->GetAppearanceType() == APPEARANCE_LARGE_DRUNK))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_DRUNK, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_HELD))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_HELD, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_WOUNDED))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_WOUNDED, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_FACE_PLAYER))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_FACE_PLAYER, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_PARALYZED_READY))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_PARALYZED, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_FOCUS_READY))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_FOCUS, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else if (m_pCreature->GetStatus(STATUS_VICTORY_READY))
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_VICTORY, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    else
    {
        pCombat->GetReadyAnimInfo(READY_ANIMATION_DEFAULT, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
    // A model without the animation takes the next one of the table
    BOOL bFound = FALSE;
    while (!bFound)
    {
        if (m_pCreature->GetAnimBase()->GetModel(MODEL_ALL_PARTS)->GetAnimationInfo(sAnimation.CStr(), NULL, NULL))
        {
            return;
        }
        if (m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON) && m_pCreature->GetAnimBase()->GetModel(MODEL_WEAPON)->GetAnimationInfo(sAnimation.CStr(), NULL, NULL))
        {
            return;
        }
        if (nNextRow == -1)
        {
            return;
        }
        pCombat->GetReadyAnimInfo(nNextRow, sAnimation, pfSpeed, pfBlendTime, &nNextRow);
    }
}

// PC 0x00440E00
void CCombatAnimation::RemoveStuntModel(int nStyle)
{
    CExoString sStuntModel;
    CAnimBase* pAnimBase = m_pCreature->GetAnimBase();
    if (!(pAnimBase && nStyle >= 0))
    {
        return;
    }
    sStuntModel = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cStuntModel.GetResRefStr();
    Gob* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    CCombat* pCombat = g_pAppBase->GetCombat();
    if (pModel)
    {
        if (pModel->IsAddInAnimationLoaded(sStuntModel.CStr()))
        {
            pModel->RemoveAddInAnimations(sStuntModel.CStr());
            pCombat->m_pCombatStyles->RemoveStuntModel(nStyle);
        }
        if (!m_pCreature->m_nCombatState)
        {
            pModel->SetForceAnimate(false);
        }
    }
    pModel = pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
    if (pModel)
    {
        if (pModel->IsAddInAnimationLoaded(sStuntModel.CStr()))
        {
            pModel->RemoveAddInAnimations(sStuntModel.CStr());
            pCombat->m_pCombatStyles->RemoveStuntModel(nStyle);
        }
        if (!m_pCreature->m_nCombatState)
        {
            pModel->SetForceAnimate(false);
        }
    }
    m_pCreature->RemoveStyleRIM(nStyle);
    if (m_lStuntModelStyles.Contains(nStyle))
    {
        m_lStuntModelStyles.Remove(nStyle);
    }
}

// PC 0x004403B0
int CCombatAnimation::GetMoveType(int nMove, int nAnimation, int nStyle)
{
    int nType = MOVE_TYPE_NONE;
    CStyleStorage* pStyleStorage = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetStyleStorage(nStyle);
    int nInput = pStyleStorage->GetMove(nMove)->m_nInput;
    if (nInput == MOVE_INPUT_ATTACK)
    {
        const char* szName = g_pAppBase->GetCombat()->GetMoveName(nAnimation, nStyle);
        if (strcmp(szName, "m2") == 0 || strcmp(szName, "m1") == 0)
        {
            nType = MOVE_TYPE_FIRST;
        }
        else if (strcmp(szName, "m2b") == 0 || strcmp(szName, "m1b") == 0)
        {
            nType = MOVE_TYPE_SECOND;
        }
        else if (strcmp(szName, "m2c") == 0 || strcmp(szName, "m1c") == 0)
        {
            nType = MOVE_TYPE_THIRD;
        }
    }
    else if (nInput == MOVE_INPUT_EVASION)
    {
        nType = MOVE_TYPE_EVASION;
    }
    else if (nInput == MOVE_INPUT_BLOCK)
    {
        nType = MOVE_TYPE_BLOCK;
    }
    return nType;
}
