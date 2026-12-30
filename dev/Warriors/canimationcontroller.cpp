///////////////////////////////////////////////////////////////////////////////
//  canimationcontroller.cpp
//
//  Picks the animation of a creature from how fast it moves and starts it.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <string.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimationcontroller.h"
#include "canimationsystem.h"
#include "canimbase.h"
#include "cappbase.h"
#include "CCreature.h"
#include "ccombat.h"
#include "ccombatanimation.h"
#include "ccombatstyles.h"
#include "ccreatureappearance.h"
#include "cplayercreature.h"
#include "crules.h"
#include "cstatuslist.h"

#define ANIMATION_WALKB                     16
#define ANIMATION_WALKL                     20
#define ANIMATION_WALKR                     24
#define ANIMATION_WALKFWDLCOM               221
#define ANIMATION_WALKFWDRCOM               222
#define ANIMATION_WALKBAKLCOM               223
#define ANIMATION_WALKBAKRCOM               224
#define ANIMATION_EVADE_FORWARD             244
#define ANIMATION_EVADE_BACKWARD            245
#define ANIMATION_EVADE_RIGHT               246
#define ANIMATION_EVADE_LEFT                247
#define ANIMATION_EXPLORE_EVADE             269
#define ANIMATION_EXPLORE_EVADE_FOCUS       271
const float ANIMATION_SPEED_TOLERANCE = 0.83333f;
#define ANIMATION_SPEED_EPSILON     0.00001f

extern float CCREATURE_SUPERRUN_MULTIPLIER;

float g_fCurSpeed;

// PC 0x004061F0
CAnimationController::CAnimationController()
{
    Init(NULL);
}

// PC 0x00405B20
void CAnimationController::Init(CCreature* pCreature)
{
    m_nCurrentAnimation = -1;
    m_pCreature = pCreature;
}

// PC 0x00405B30
int CAnimationController::PlayAnimationControlled(const CExoString& sAnimation, float fSpeed, BOOL bLoop, float fBlend, float fLength)
{
    int nResult = m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation(sAnimation.CStr(), fSpeed, bLoop, fBlend, fLength, NULL);
    if (nResult && m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->PlayAnimation(sAnimation.CStr(), fSpeed, bLoop, fBlend, fLength, NULL);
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

// PC 0x00405BE0
BOOL CAnimationController::SetAnimation(unsigned short nAnimation, float fSpeed, int nPlayFlags, float fBlend, CAnimation* pAnimation)
{
    if (!m_pCreature->GetAnimBase())
    {
        return FALSE;
    }
    if (g_pRules->m_cAnimations.GetPriorityType(m_nCurrentAnimation, NULL) != ANIMATION_PRIORITY_DAMAGE)
    {
        if (m_pCreature->GetStatus(STATUS_PARALYZED, 5))
        {
            if (nAnimation != ANIMATION_FAINT_PAUSE)
            {
                nAnimation = ANIMATION_FAINT_PAUSE;
            }
        }
        else if (m_pCreature->GetStatus(STATUS_PARALYZED))
        {
            nAnimation = ANIMATION_PAUSE;
        }
    }
    CAnimationSystem* pAnimationSystem = g_pAppBase->m_pAnimationSystem;
    EXOASSERT(pAnimationSystem);
    CAnimation cAnimation(nAnimation, m_pCreature->GetId(), ANIMATION_MODE_CONVERSATION);
    if (pAnimation)
    {
        cAnimation.m_fBlend = pAnimation->m_fBlend;
        cAnimation.m_nFlags = pAnimation->m_nFlags;
        cAnimation.m_nDefaultAnimation = pAnimation->m_nDefaultAnimation;
    }
    cAnimation.m_fSpeed = fSpeed;
    cAnimation.m_nPlayFlags = nPlayFlags;
    cAnimation.m_fStart = fBlend;
    int nResult = pAnimationSystem->PlayAnimation(cAnimation);
    if (nResult == ANIMATION_RESULT_PLAYED)
    {
        m_nCurrentAnimation = nAnimation;
    }
    else
    {
        if (nResult == ANIMATION_RESULT_FAILED)
        {
            m_nCurrentAnimation = -1;
        }
        if (nAnimation == ANIMATION_EVADE_FORWARD || nAnimation == ANIMATION_EVADE_BACKWARD || nAnimation == ANIMATION_EVADE_LEFT || nAnimation == ANIMATION_EVADE_RIGHT ||
            nAnimation == ANIMATION_EXPLORE_EVADE || nAnimation == ANIMATION_EXPLORE_EVADE_FOCUS)
        {
            if (m_pCreature->GetStatus(STATUS_EVASION))
            {
                m_pCreature->SetStatus(STATUS_EVASION, FALSE, -1, 2.0f);
            }
        }
    }
    return nResult == ANIMATION_RESULT_PLAYED;
}

BOOL CAnimationController::Update(unsigned long nElapsed)
{
    return FALSE;
}

void CAnimationController::Deactivate()
{
}

// PC 0x00405DA0
int CAnimationController::GetAnimationBySpeed(int nDirection, int nPlayFlags, float& fAnimationSpeed)
{
    int nAnimation;

    fAnimationSpeed = 0.0f;
    CCreatureAppearance* pAppearance = m_pCreature->GetAppearance();
    float fSpeed;
    if (!m_pCreature->m_bMovedByAction)
    {
        fSpeed = m_pCreature->m_fAnimationSpeed;
    }
    else
    {
        fSpeed = m_pCreature->m_fAnimationSpeedRate;
    }
    g_fCurSpeed = fSpeed;
    float fWalkSpeed = pAppearance->GetDriveAnimWalk();
    BOOL bCombatWalk = m_pCreature->GetUseCombatWalk();
    if (bCombatWalk)
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        fWalkSpeed = pStyleTree->GetStyleGroup(m_pCreature->GetCurrentStyle())->m_fCombatWalkSpeed;
    }
    if (fSpeed <= 0.0f)
    {
        nAnimation = ANIMATION_PAUSE;
        fAnimationSpeed = 0.0f;
    }
    else
    {
        switch (nDirection)
        {
        case COMBAT_DIRECTION_FORWARD:
            if (bCombatWalk &&
                (!m_pCreature->AsCPlayerCreature() ||
                 m_pCreature->AsCPlayerCreature()->GetCombatForwardRunOverrideFactor() == 0.0f ||
                 pAppearance->m_fDriveAnimJog * ANIMATION_SPEED_TOLERANCE > fSpeed))
            {
                nAnimation = ANIMATION_COMBAT_WALK;
                fAnimationSpeed = fWalkSpeed;
            }
            else if (pAppearance->GetDriveAnimRun() * ANIMATION_SPEED_TOLERANCE <= fSpeed)
            {
                if (CCREATURE_SUPERRUN_MULTIPLIER * pAppearance->GetDriveAnimRun() * ANIMATION_SPEED_TOLERANCE <= fSpeed)
                {
                    nAnimation = ANIMATION_SUPERRUN;
                    fAnimationSpeed = 2.0f * pAppearance->GetDriveAnimRun();
                }
                else
                {
                    nAnimation = ANIMATION_RUN;
                    fAnimationSpeed = pAppearance->GetDriveAnimRun();
                }
            }
            else if (pAppearance->m_fDriveAnimJog * ANIMATION_SPEED_TOLERANCE <= fSpeed)
            {
                nAnimation = ANIMATION_JOG;
                fAnimationSpeed = pAppearance->m_fDriveAnimJog;
            }
            else if (fSpeed > 0.0)
            {
                nAnimation = ANIMATION_WALK;
                fAnimationSpeed = fWalkSpeed;
            }
            else
            {
                nAnimation = ANIMATION_PAUSE;
                fAnimationSpeed = 0.0f;
            }
            break;
        case COMBAT_DIRECTION_FORWARD_LEFT:
            nAnimation = ANIMATION_WALKFWDLCOM;
            fAnimationSpeed = fWalkSpeed;
            break;
        case COMBAT_DIRECTION_FORWARD_RIGHT:
            nAnimation = ANIMATION_WALKFWDRCOM;
            fAnimationSpeed = fWalkSpeed;
            break;
        case COMBAT_DIRECTION_BACK:
            nAnimation = ANIMATION_WALKB;
            fAnimationSpeed = fWalkSpeed;
            break;
        case COMBAT_DIRECTION_BACK_LEFT:
            nAnimation = ANIMATION_WALKBAKLCOM;
            fAnimationSpeed = fWalkSpeed;
            break;
        case COMBAT_DIRECTION_BACK_RIGHT:
            nAnimation = ANIMATION_WALKBAKRCOM;
            fAnimationSpeed = fWalkSpeed;
            break;
        case COMBAT_DIRECTION_LEFT:
            nAnimation = ANIMATION_WALKL;
            fAnimationSpeed = fWalkSpeed;
            break;
        case 3:
            nAnimation = ANIMATION_WALKR;
            fAnimationSpeed = fWalkSpeed;
            break;
        default:
            nAnimation = ANIMATION_PAUSE;
            fAnimationSpeed = 0.0f;
            break;
        }
    }
    nAnimation = g_pRules->m_cAnimations.ConvertAnimVersion(nAnimation, m_pCreature);
    fAnimationSpeed *= pAppearance->m_fAnimationScale;
    return nAnimation;
}

// PC 0x00405FF0
BOOL CAnimationController::PlayAnimationBySpeed(int nDirection, int nPlayFlags)
{
    float fAnimationSpeed;
    float fTime = 0.0f;
    float fLength = 0.0f;
    float fBlend;
    BOOL bResult = FALSE;
    int nAnimation = GetAnimationBySpeed(nDirection, nPlayFlags, fAnimationSpeed);
    float fSpeed;
    if (!m_pCreature->m_bMovedByAction)
    {
        fSpeed = m_pCreature->m_fAnimationSpeed;
    }
    else
    {
        fSpeed = m_pCreature->m_fAnimationSpeedRate;
    }
    bool bSpeedChanged = false;
    if (fAnimationSpeed != 0.0f && fabs(m_pCreature->m_fAnimationSpeedScale - fSpeed / fAnimationSpeed) > ANIMATION_SPEED_EPSILON)
    {
        bSpeedChanged = true;
    }
    if (nAnimation != m_nCurrentAnimation || bSpeedChanged)
    {
        Gob* pModel = m_pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        if (m_nCurrentAnimation != ANIMATION_PAUSE)
        {
            char* sCurrentAnimation = m_pCreature->GetAnimBase()->GetAnimationName(GetCurrentAnimation());
            pModel->GetAnimation(sCurrentAnimation, &fTime, &fLength);
            fTime = max(fTime, 0.0f);
            fBlend = fTime / fLength;
        }
        else
        {
            fBlend = 0.0f;
        }
        char* sAnimation = g_pRules->m_cAnimations.GetAnimName(nAnimation, m_pCreature).CStr();
        pModel->GetAnimation(sAnimation, &fTime, &fLength);
        if (fAnimationSpeed == 0.0f)
        {
            m_pCreature->m_fAnimationSpeedScale = 1.0f;
        }
        else
        {
            m_pCreature->m_fAnimationSpeedScale = fSpeed / fAnimationSpeed;
        }
        if (m_pCreature->GetCombatState() && strncmp("ready", sAnimation, 5) == 0)
        {
            m_pCreature->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
        }
        else
        {
            float fScale = m_pCreature->m_fAnimationSpeedScale;
            fScale /= pModel->GetAnimationSpeed();
            bResult = m_pCreature->SetAnimation(nAnimation, fScale, nPlayFlags, fBlend * fLength, NULL);
        }
    }
    return bResult;
}
