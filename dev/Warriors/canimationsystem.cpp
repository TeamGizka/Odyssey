///////////////////////////////////////////////////////////////////////////////
//  canimationsystem.cpp
//
//  Plays the animations of the objects: what blocks what, the transitions
//  between two animations, the random twitches and what follows an animation.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include "exobase.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurlist.h"
#include "../Aurora/aurmodel.h"
#include "canimationsystem.h"
#include "canimationcontainer.h"
#include "canimbase.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "crules.h"

// The columns of animations.2da
#define ANIMATION_COLUMN_NAME               1
#define ANIMATION_COLUMN_PRIORITY           5
#define ANIMATION_COLUMN_PLAYFLAGS          7
#define ANIMATION_COLUMN_GROUPS             12
#define ANIMATION_COLUMN_TRANSITION_IN      13
#define ANIMATION_COLUMN_TRANSITION_FROM    14
#define ANIMATION_COLUMN_SYNC_GROUPS        15
#define ANIMATION_COLUMN_REPEAT_DELAY       19
#define ANIMATION_COLUMN_TRANSITION_OUT     21
#define ANIMATION_COLUMN_TRANSITION_TO      22

#define ANIMATION_NUM_MODES                 3
#define ANIMATION_MAX_STORED                14
#define ANIMATION_REPEAT_VARIATION          0.4f
#define ANIMATION_RETRY_DELAY               5.0f
#define ANIMATION_COMBAT_DELAY              10.0f

// A player who stands this long gets the longer twitches
#define ANIMATION_IDLE_TIME                 60.0f
#define TWITCH_GROUP_IDLE                   0x20000

#define TWITCH_OVERPLAYED_STEP              4
#define TWITCH_OVERPLAYED_DECAY             5

CExoArrayList<C2DA*> CAnimationSystem::m_2daArray;
CExoArrayList<CAnimationList*> CAnimationSystem::m_Animations;

int g_nNumAnims;
BOOL g_bAllowTwitchHistory = TRUE;

// Switch: the animation a model plays is matched to ours by its name
const int enableanimationnames = 1;

static CGameObject* GetAnimatedObject(CObjectId oidObject)
{
    return g_pAppBase->GetCampaign()->GetGameObject(oidObject);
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

// PC 0x00406560
CAnimation::CAnimation(unsigned long nAnimation, CObjectId oidObject, eAnimationMode nMode)
{
    g_nNumAnims++;
    m_fSpeed = 1.0f;
    m_nPlayFlags = 0;
    m_fBlend = -1.0f;
    m_fRepeatDelay = -1.0f;
    m_oidObject = oidObject;
    m_fStart = 0.0f;
    m_nFlags = 0;
    m_nType = 0;
    m_nBlockedBy = 0;
    m_nDefaultAnimation = ANIMATION_PAUSE;
    m_nAnimation = nAnimation;
    m_nMode = nMode;
    CAnimationSystem* pSystem = g_pAppBase->m_pAnimationSystem;
    EXOASSERT(pSystem);
    pSystem->LoadAnimation(*this);
}

// PC 0x00407140
CAnimation::~CAnimation()
{
    g_nNumAnims--;
    if (m_nFlags & ANIMATION_FLAG_ACTIVE)
    {
        RemoveFromActiveAnims();
    }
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

// PC 0x004065F0
void CAnimation::RemoveFromActiveAnims()
{
    CAnimationSystem* pSystem = g_pAppBase->m_pAnimationSystem;
    EXOASSERT(!pSystem->m_bUpdating);
    m_nFlags &= ~ANIMATION_FLAG_ACTIVE;
    pSystem->m_lActiveAnimations.Remove(this);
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

// Repeats the animation when its delay is over. TRUE: no longer active.
// PC 0x00408470
int CAnimation::Update(float fFrameTime)
{
    BOOL bResult = TRUE;
    if (m_fRepeatDelay >= 0.0f)
    {
        m_fRepeatDelay -= fFrameTime;
        if (m_fRepeatDelay < 0.0f)
        {
            CAnimationSystem* pSystem = g_pAppBase->m_pAnimationSystem;
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(GetObjectId());
            if (this == pSystem->GetCurrentAnimation(pObject))
            {
                if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0 || (pObject && pObject->AsCCreature() && pObject->AsCCreature()->GetCombatState()))
                {
                    m_fRepeatDelay += ANIMATION_COMBAT_DELAY;
                    return FALSE;
                }
                m_nPlayFlags &= ~ANIMATION_PLAY_OVERLAY;

                CAnimation cAnimation;
                cAnimation = *this;
                cAnimation.m_nPlayFlags = 0;
                cAnimation.m_fStart = 0.0f;
                cAnimation.m_fBlend = -1.0f;
                cAnimation.m_nFlags &= ANIMATION_FLAG_LENGTH_ONLY | ANIMATION_FLAG_LENGTH | ANIMATION_FLAG_NO_STORE;
                cAnimation.m_nFlags |= ANIMATION_FLAG_TWITCH | ANIMATION_FLAG_NO_DEFAULT | ANIMATION_FLAG_LOOPING | ANIMATION_FLAG_NO_ALTERNATE | ANIMATION_FLAG_NO_TRANSITION;
                if (!pSystem->PlayAnimation(cAnimation))
                {
                    m_fRepeatDelay = ANIMATION_RETRY_DELAY;
                    return FALSE;
                }
                m_nPlayFlags |= ANIMATION_PLAY_QUEUED;
                CAurObject* pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                pModel->PlayAnimation(pSystem->GetAnimationName(m_nAnimation, m_nMode).CStr(), 1.0f, ANIMATION_PLAY_REPLACE, 0.0f, -1.0f, NULL);
                m_nPlayFlags |= ANIMATION_PLAY_RESTART;
                m_fRepeatDelay = pSystem->Get2DAInt(*this, ANIMATION_COLUMN_REPEAT_DELAY);
                m_fRepeatDelay *= (rand() / 16383.0f - 1.0f) * ANIMATION_REPEAT_VARIATION + 1.0f;

                float fTime = 0.0f;
                float fLength = 1.0f;
                CExoString sName = pSystem->GetAnimationName(cAnimation.m_nAnimation, cAnimation.m_nMode);
                pModel->GetAnimation(sName.CStr(), &fTime, &fLength);
                m_fRepeatDelay += fLength;
                if (pSystem->PlayAnimation(*this))
                {
                    bResult = TRUE;
                }
                else
                {
                    m_fRepeatDelay = ANIMATION_RETRY_DELAY;
                    bResult = FALSE;
                }
            }
        }
        else
        {
            bResult = FALSE;
        }
    }
    return bResult;
}

// PC 0x00407160
CAnimationSystem::CAnimationSystem()
{
    m_bUpdating = FALSE;
    m_fLength = 0.0f;
    Create2daArray();

    int nType;
    int nBlockedBy;
    C2DA cPriorities("animpriority", FALSE);
    cPriorities.Load2DArray();
    for (int i = 0; i < cPriorities.GetNumRows(); i++)
    {
        cPriorities.GetINTEntry(i, "TypeID", &nType);
        cPriorities.GetINTEntry(i, "BlockedBy", &nBlockedBy);
        m_lTypes.Add(nType);
        m_lBlockedBy.Add(nBlockedBy);
    }
}

// PC 0x00406280
CExoString CAnimationSystem::GetAnimationName(unsigned long nAnimation, eAnimationMode nMode)
{
    CExoString sName;
    if (nMode == ANIMATION_MODE_CONVERSATION)
    {
        nMode = ANIMATION_MODE_NORMAL;
    }
    m_2daArray[nMode]->GetCExoStringEntry(nAnimation, ANIMATION_COLUMN_NAME, &sName);
    return sName;
}

// PC 0x00406640
void CAnimationSystem::Create2daArray()
{
    if (m_2daArray.num <= 0)
    {
        m_2daArray.SetSize(ANIMATION_NUM_MODES);
        m_2daArray[0] = new C2DA("animations", FALSE);
        m_2daArray[0]->Load2DArray();
        m_2daArray[1] = new C2DA("animations", FALSE);
        m_2daArray[1]->Load2DArray();
        m_2daArray[2] = new C2DA("animations", FALSE);
        m_2daArray[2]->Load2DArray();
    }
}

// PC 0x00407850
CAnimationSystem::~CAnimationSystem()
{
    while (m_2daArray.num > 0)
    {
        delete m_2daArray[0];
        m_2daArray.DelIndex(0);
    }
    m_2daArray.SetSize(0);

    for (int i = 0; i < m_Animations.num; i++)
    {
        int nAnimations = m_Animations[i]->m_lAnimations.num;
        for (int j = 0; j < nAnimations; j++)
        {
            delete m_Animations[i]->m_lAnimations[j];
            m_Animations[i]->m_lAnimations[j] = NULL;
        }
        delete m_Animations[i];
    }
    m_Animations.SetSize(0);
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

// PC 0x00407BA0
int CAnimationSystem::PlayAnimation(CAnimation& cAnimation)
{
    CAnimation* pStored = NULL;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(cAnimation.GetObjectId());
    if (!pObject || !pObject->GetAnimBase())
    {
        return ANIMATION_RESULT_FAILED;
    }
    CAurObject* pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    CAurObject* pHead = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    if (!pModel)
    {
        return ANIMATION_RESULT_FAILED;
    }

    CAnimation cNone;
    CAnimation* pCurrent = GetCurrentAnimation(pObject);
    if (!pCurrent)
    {
        pCurrent = &cNone;
    }
    unsigned long nCurrentMask = 0xFFFFFFFF;
    if (!(pCurrent->m_nFlags & ANIMATION_FLAG_CURRENT))
    {
        pCurrent->m_nFlags |= ANIMATION_FLAG_CURRENT;
        nCurrentMask = ~ANIMATION_FLAG_CURRENT;
    }

    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_FORCE) && !(cAnimation.m_nPlayFlags & ANIMATION_PLAY_QUEUED) && (pCurrent->m_nType & cAnimation.m_nBlockedBy))
    {
        pCurrent->m_nFlags &= nCurrentMask;
        return ANIMATION_RESULT_BLOCKED;
    }

    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_NO_ALTERNATE))
    {
        int nModFlags = pObject->GetAnimModFlags();
        if (nModFlags)
        {
            FindAlternateAnimation(cAnimation, nModFlags);
        }
    }
    if (cAnimation.m_nFlags & ANIMATION_FLAG_LOOPING)
    {
        int nGroupsBlocked = pObject->GetAnimGroupsBlocked();
        if (cAnimation.m_nAnimation == pCurrent->m_nAnimation)
        {
            if (pObject->AsCPlayerCreature())
            {
                unsigned __int64 nIdleStart = g_pAppBase->GetFadeEndTime();
                if ((g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nIdleStart) / 1000000.0f > ANIMATION_IDLE_TIME)
                {
                    nGroupsBlocked &= ~TWITCH_GROUP_IDLE;
                }
            }
            if (FindRandomTwitchAnimation(cAnimation, nGroupsBlocked))
            {
                cAnimation.m_nPlayFlags |= ANIMATION_PLAY_ONCE;
            }
            else
            {
                pCurrent->m_nFlags &= nCurrentMask;
                return ANIMATION_RESULT_FAILED;
            }
        }
    }

    CExoString sName = GetAnimationName(cAnimation.m_nAnimation, cAnimation.m_nMode);
    if (sName.GetLength() <= 0 || sName[0] == '*')
    {
        pCurrent->m_nFlags &= nCurrentMask;
        return ANIMATION_RESULT_FAILED;
    }

    unsigned long nStoredMask = 0xFFFFFFFF;
    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_NO_STORE))
    {
        EXOASSERT(cAnimation.m_nAnimation < ANIMATION_MAX);
        pStored = StoreAnimation(cAnimation);
        EXOASSERT(!pStored || pStored->m_nAnimation < ANIMATION_MAX);
        if (pStored && !(pStored->m_nFlags & ANIMATION_FLAG_STORED))
        {
            pStored->m_nFlags |= ANIMATION_FLAG_STORED;
            nStoredMask = ~ANIMATION_FLAG_STORED;
        }
    }

//
//
//
//
//
//
//
//
    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_NO_TRANSITION) && !(cAnimation.m_nPlayFlags & ANIMATION_PLAY_OVERLAY))
    {
        CAnimation cTransition;
        if (GetTransitionAnim(*pCurrent, cAnimation, &cTransition))
        {
            EXOWARNING(cAnimation.m_nAnimation != cTransition.m_nAnimation, "Animation Data Error!: Transition from anim to itself.");
            cTransition.m_nPlayFlags |= ANIMATION_PLAY_ONCE;
            cTransition.m_nFlags |= (cAnimation.m_nFlags & (ANIMATION_FLAG_LENGTH_ONLY | ANIMATION_FLAG_LENGTH | ANIMATION_FLAG_NO_STORE)) | ANIMATION_FLAG_NO_CLEANUP | ANIMATION_FLAG_TRANSITION | ANIMATION_FLAG_NO_DEFAULT;
            cTransition.m_oidObject = cAnimation.m_oidObject;
            if (PlayAnimation(cTransition) == ANIMATION_RESULT_PLAYED)
            {
                cAnimation.m_nPlayFlags |= ANIMATION_PLAY_QUEUED;
                if (!(cTransition.m_nPlayFlags & ANIMATION_PLAY_QUEUED))
                {
                    RemoveAllQueuedAnims(pModel);
                    RemoveAllQueuedAnims(pHead);
                }
            }
        }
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
    if (cAnimation.m_fBlend < 0.0f)
    {
        cAnimation.m_fBlend = g_pRules->m_cAnimations.GetTransTime(cAnimation.m_nAnimation, NULL);
    }
    BOOL bPlayDefault = FALSE;
    if (!g_pRules->m_cAnimations.GetLooping(cAnimation.m_nAnimation, NULL))
    {
        cAnimation.m_nPlayFlags |= ANIMATION_PLAY_ONCE;
        if (!(cAnimation.m_nFlags & ANIMATION_FLAG_NO_DEFAULT) && (!pObject->AsCCreature() || !pObject->AsCCreature()->GetCombatState()))
        {
            bPlayDefault = TRUE;
        }
    }

    BOOL bSync = TRUE;
    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_SYNC))
    {
        if (cAnimation.m_nFlags & ANIMATION_FLAG_NO_SYNC)
        {
            bSync = FALSE;
        }
        else
        {
            bSync = GetShouldSync(*pCurrent, cAnimation);
        }
    }
    if (bSync)
    {
        CExoString sCurrent = GetAnimationName(pCurrent->m_nAnimation, pCurrent->m_nMode);
        float fTime = 0.0f;
        float fLength = 1.0f;
        float fNewLength = 1.0f;
        pModel->GetAnimation(sCurrent.CStr(), &fTime, &fLength);
        float fPosition = fTime / fLength;
        if ((cAnimation.m_nPlayFlags & ANIMATION_PLAY_ONCE) && fPosition >= 1.0f)
        {
            pCurrent->m_nFlags &= nCurrentMask;
            if (pStored)
            {
                pStored->m_nFlags &= nStoredMask;
            }
            return ANIMATION_RESULT_BLOCKED;
        }
        pModel->GetAnimation(sName.CStr(), &fTime, &fNewLength);
        cAnimation.m_fStart = fPosition * fNewLength;
    }

    cAnimation.m_nPlayFlags |= Get2DAInt(cAnimation, ANIMATION_COLUMN_PLAYFLAGS);
    if (cAnimation.m_nFlags & ANIMATION_FLAG_LENGTH)
    {
        float fTime = 0.0f;
        float fLength = 1.0f;
        pModel->GetAnimation(sName.CStr(), &fTime, &fLength);
        m_fLength += fLength / cAnimation.m_fSpeed;
    }

    int nResult = ANIMATION_RESULT_FAILED;
    if (!(cAnimation.m_nFlags & ANIMATION_FLAG_LENGTH_ONLY))
    {
        int nHandle = 0;
        if (pModel->PlayAnimation(sName.CStr(), cAnimation.m_fSpeed, cAnimation.m_nPlayFlags, cAnimation.m_fStart, cAnimation.m_fBlend, &nHandle))
        {
            nResult = ANIMATION_RESULT_PLAYED;
            if (pHead && pHead != pModel)
            {
                pHead->PlayAnimation(sName.CStr(), cAnimation.m_fSpeed, cAnimation.m_nPlayFlags, cAnimation.m_fStart, cAnimation.m_fBlend, NULL);
            }
        }
        if (bPlayDefault && cAnimation.m_nAnimation != cAnimation.m_nDefaultAnimation)
        {
            CAnimation cDefault(cAnimation.m_nDefaultAnimation, cAnimation.m_oidObject, cAnimation.m_nMode);
            cDefault.m_nPlayFlags |= ANIMATION_PLAY_QUEUED;
            cDefault.m_nFlags |= ANIMATION_FLAG_NO_CLEANUP;
            pModel->PlayAnimation(GetAnimationName(cDefault.m_nAnimation, cDefault.m_nMode).CStr(), 1.0f, ANIMATION_PLAY_REPLACE, 0.0f, -1.0f, NULL);
            if (!(cAnimation.m_nPlayFlags & ANIMATION_PLAY_QUEUED))
            {
                RemoveAllQueuedAnims(pModel);
                if (pHead)
                {
                    RemoveAllQueuedAnims(pHead);
                }
            }
            PlayAnimation(cDefault);
        }
        if (pStored)
        {
            float fRepeatDelay = Get2DAInt(cAnimation, ANIMATION_COLUMN_REPEAT_DELAY);
            if (fRepeatDelay > 0.0f)
            {
                if (pStored->m_fRepeatDelay <= 0.0f)
                {
                    pStored->m_fRepeatDelay = fRepeatDelay * ((rand() / 16383.0f - 1.0f) * ANIMATION_REPEAT_VARIATION + 1.0f);
                }
                pStored->m_nFlags |= ANIMATION_FLAG_ACTIVE;
                EXOASSERT(pStored->m_nAnimation < ANIMATION_MAX);
                m_lActiveAnimations.Add(pStored);
            }
        }
    }

    pCurrent->m_nFlags &= nCurrentMask;
    if (pStored)
    {
        pStored->m_nFlags &= nStoredMask;
    }
    return nResult;
}

// Deletes the animations of an object its model no longer plays

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00407390
int CAnimationSystem::CleanAnimList(CGameObject* pObject, CExoArrayList<CAnimation*>& lAnimations)
{
    if (m_bUpdating)
    {
        CPostponedCleanupData cData;
        cData.m_pObject = pObject;
        cData.m_plAnimations = &lAnimations;
        m_lPostponedCleanup.Add(cData);
        return lAnimations.GetSize();
    }

    EXOASSERT(pObject && pObject->GetAnimBase());

    //
    //
    //
    //
    //

    CAurObject* pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    EXOASSERT(pModel);

    // Mark every animation of the list that PlayAnimation does not hold,
    // then take the mark off those the model plays and delete the rest
    int i;

    for (i = 0; i < lAnimations.GetSize(); i++)
    {
        while (lAnimations[i] == NULL)
        {
            EXOWARNING(FALSE, "Purging mystery NULL animation");
            lAnimations.DelIndex(i);
            if (i == lAnimations.GetSize())
            {
                return i;
            }
        }
        if (!(lAnimations[i]->m_nFlags & (ANIMATION_FLAG_STORED | ANIMATION_FLAG_CURRENT)))
        {
            lAnimations[i]->m_nFlags |= ANIMATION_FLAG_PURGE;
        }
    }

    // What the model still plays stays
    for (i = pModel->GetNumberAnimations() - 1; i >= 0; i--)
    {
        char* sName;
        float fTime;
        float fLength;
        int nFlags;
        float fWeight;
        if (pModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fWeight))
        {
            for (int j = lAnimations.GetSize() - 1; j >= 0; j--)
            {
                CAnimation* pAnimation = lAnimations[j];
                if (strcmp(sName, GetAnimationName(pAnimation->m_nAnimation, pAnimation->m_nMode).CStr()) == 0 && (pAnimation->m_nFlags & ANIMATION_FLAG_PURGE))
                {
                    pAnimation->m_nFlags &= ~ANIMATION_FLAG_PURGE;
                    break;
                }
            }
        }
    }

    for (i = lAnimations.GetSize() - 1; i >= 0; i--)
    {
        if (lAnimations[i]->m_nFlags & ANIMATION_FLAG_PURGE)
        {
            delete lAnimations[i];
            lAnimations.DelIndex(i);
        }
    }
    return lAnimations.GetSize();
}

// PC 0x00406200
void CAnimationSystem::RemoveAllQueuedAnims(CAurObject* pModel)
{
    if (pModel)
    {
        pModel->PlayAnimation(NULL, 1.0f, ANIMATION_PLAY_REPLACE, 0.0f, -1.0f, NULL);
    }
}

// PC 0x00406230
CAnimation::CAnimation()
{
    g_nNumAnims++;
    m_oidObject = CObjectId::INVALID_OID;
    m_nAnimation = 0;
    m_fSpeed = 1.0f;
    m_nPlayFlags = 0;
    m_fStart = 0.0f;
    m_fBlend = -1.0f;
    m_nMode = ANIMATION_MODE_CONVERSATION;
    m_nFlags = 0;
    m_nType = 0;
    m_nBlockedBy = 0;
    m_fRepeatDelay = -1.0f;
    m_nDefaultAnimation = ANIMATION_PAUSE;
}

// Dead code: not in the PC executable
void CAnimation::Initialize()
{
    m_oidObject = CObjectId::INVALID_OID;
    m_nAnimation = 0;
    m_fSpeed = 1.0f;
    m_nPlayFlags = 0;
    m_fStart = 0.0f;
    m_fBlend = -1.0f;
    m_nMode = ANIMATION_MODE_CONVERSATION;
    m_nFlags = 0;
    m_fRepeatDelay = -1.0f;
    m_nType = 0;
    m_nBlockedBy = 0;
    m_nDefaultAnimation = ANIMATION_PAUSE;
}

// Dead code: not in the PC executable
void CAnimationSystem::CleanOutObject(CObjectId oidObject)
{
    int nIndex = GetIndexOfID(oidObject);
    if (nIndex >= 0)
    {
        int nAnimations = m_Animations[nIndex]->m_lAnimations.num;
        for (int i = 0; i < nAnimations; i++)
        {
            delete m_Animations[nIndex]->m_lAnimations[i];
            m_Animations[nIndex]->m_lAnimations[i] = NULL;
        }
        delete m_Animations[nIndex];
        m_Animations.DelIndex(nIndex);
    }
}

// The list of an object, a new one when it has none
// PC 0x00406880
int CAnimationSystem::GetIndexOfID(CObjectId oidObject)
{
    int nIndex = BinarySearchForID(oidObject, 0, m_Animations.num - 1);
    if (nIndex >= m_Animations.num || m_Animations[nIndex]->m_oidObject != oidObject)
    {
        CAnimationList* pList = new CAnimationList;
        pList->m_oidObject = oidObject;
        m_Animations.Insert(pList, nIndex);
    }
    return nIndex;
}

// PC 0x00406340
int CAnimationSystem::BinarySearchForID(CObjectId oidObject, int nFirst, int nLast)
{
    nLast++;
    int nIndex = nFirst;
    while (nFirst < nLast)
    {
        nIndex = (nFirst + nLast) / 2;
        unsigned long nId = m_Animations[nIndex]->m_oidObject.GetId();
        if (oidObject.GetId() < nId)
        {
            nLast = nIndex;
        }
        else if (oidObject.GetId() > nId)
        {
            nIndex++;
            nFirst = nIndex;
        }
        else if (oidObject.GetId() == nId)
        {
            break;
        }
    }
    return nIndex;
}

// Dead code: not in the PC executable
int CAnimationSystem::InsertObjectID(CObjectId oidObject)
{
    int nNumObjects = m_Animations.num;
    int i;
    for (i = 0; i < nNumObjects; i++)
    {
        if ((int)oidObject.GetId() < (int)m_Animations[i]->m_oidObject.GetId())
        {
            break;
        }
    }
    CAnimationList* pList = new CAnimationList;
    pList->m_oidObject = oidObject;
    m_Animations.Insert(pList, i);
    return i;
}

// The animation of ours the model of an object plays now
// PC 0x00406960
CAnimation* CAnimationSystem::GetCurrentAnimation(CGameObject* pObject)
{
    if (!pObject || !pObject->GetAnimBase())
    {
        return NULL;
    }
    CAurObject* pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    if (!pModel)
    {
        return NULL;
    }
    int nIndex = GetIndexOfID(pObject->GetId());
    if (nIndex < 0)
    {
        return NULL;
    }
    CExoArrayList<CAnimation*>& lAnimations = m_Animations[nIndex]->m_lAnimations;

    char* sName;
    float fTime;
    float fLength;
    int nFlags;
    float fWeight;
    for (int i = pModel->GetNumberAnimations() - 1; i >= 0; i--)
    {
        if (pModel->GetAnimationState(i, &sName, &fTime, &fLength, &nFlags, &fWeight))
        {
            for (int j = lAnimations.GetSize() - 1; j >= 0; j--)
            {
                CAnimation* pAnimation = lAnimations[j];
                if (enableanimationnames && strcmp(sName, GetAnimationName(pAnimation->m_nAnimation, pAnimation->m_nMode).CStr()) == 0)
                {
                    return pAnimation;
                }
            }
        }
    }
    return NULL;
}

// PC 0x00407770
CAnimation* CAnimationSystem::StoreAnimation(CAnimation& cAnimation)
{
    int nIndex = GetIndexOfID(cAnimation.GetObjectId());
    if (nIndex < 0)
    {
        return NULL;
    }
    CExoArrayList<CAnimation*>& lAnimations = m_Animations[nIndex]->m_lAnimations;
    if (lAnimations.num >= ANIMATION_MAX_STORED && !(cAnimation.m_nFlags & ANIMATION_FLAG_NO_CLEANUP))
    {
        CleanAnimList(GetAnimatedObject(cAnimation.GetObjectId()), lAnimations);
    }
    CAnimation* pAnimation = new CAnimation;
    *pAnimation = cAnimation;
    lAnimations.Add(pAnimation);
    return pAnimation;
}

// What plays between two animations, if anything
// PC 0x00406B50
BOOL CAnimationSystem::GetTransitionAnim(CAnimation& cFrom, CAnimation& cTo, CAnimation* pTransition)
{
    int nTransition;
    int nGroups = Get2DAInt(cFrom, ANIMATION_COLUMN_GROUPS);
    int nTransitionGroups = Get2DAInt(cTo, ANIMATION_COLUMN_TRANSITION_FROM);
    if (nGroups & nTransitionGroups)
    {
        nTransition = Get2DAInt(cTo, ANIMATION_COLUMN_TRANSITION_IN);
        if (nTransition > 0)
        {
            pTransition->m_nAnimation = nTransition;
            pTransition->m_oidObject = cTo.m_oidObject;
            pTransition->m_nMode = cTo.m_nMode;
            LoadAnimation(*pTransition);
            return TRUE;
        }
    }
    nGroups = Get2DAInt(cTo, ANIMATION_COLUMN_GROUPS);
    nTransitionGroups = Get2DAInt(cFrom, ANIMATION_COLUMN_TRANSITION_TO);
    if (nGroups & nTransitionGroups)
    {
        nTransition = Get2DAInt(cFrom, ANIMATION_COLUMN_TRANSITION_OUT);
        if (nTransition > 0)
        {
            pTransition->m_nAnimation = nTransition;
            pTransition->m_oidObject = cFrom.m_oidObject;
            pTransition->m_nMode = cFrom.m_nMode;
            LoadAnimation(*pTransition);
            pTransition->m_nFlags |= ANIMATION_FLAG_NO_TRANSITION;
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00406C10
BOOL CAnimationSystem::GetShouldSync(CAnimation& cFrom, CAnimation& cTo)
{
    int nGroups = Get2DAInt(cFrom, ANIMATION_COLUMN_GROUPS);
    int nSyncGroups = Get2DAInt(cTo, ANIMATION_COLUMN_SYNC_GROUPS);
    return (nGroups & nSyncGroups) != 0;
}

// PC 0x004063C0
int CAnimationSystem::Get2DAInt(CAnimation& cAnimation, int nColumn)
{
    int nValue;
    int nMode = cAnimation.m_nMode;
    if (nMode == ANIMATION_MODE_CONVERSATION)
    {
        nMode = ANIMATION_MODE_NORMAL;
    }
    m_2daArray[nMode]->GetINTEntry(cAnimation.m_nAnimation, nColumn, &nValue);
    return nValue;
}

// PC 0x00406C40
BOOL CAnimationSystem::FindAlternateAnimation(CAnimation& cAnimation, int nModFlags)
{
    int nAnimation = cAnimation.m_nAnimation;
    for (int i = g_pRules->m_cAnimations.GetNextModification(nAnimation, NULL); i >= 0; i = g_pRules->m_cAnimations.GetNextModification(i, NULL))
    {
        int nFlags = g_pRules->m_cAnimations.GetModFlags(i, NULL);
        if (nFlags > nModFlags)
        {
            break;
        }
        if (!(nFlags & ~nModFlags))
        {
            nAnimation = i;
        }
    }
    if (cAnimation.m_nAnimation != nAnimation)
    {
        cAnimation.m_nAnimation = nAnimation;
        LoadAnimation(cAnimation);
        return TRUE;
    }
    return FALSE;
}

// Draws two twitches of a group the animation has and takes the one played less
// PC 0x00406CD0
BOOL CAnimationSystem::FindRandomTwitchAnimation(CAnimation& cAnimation, int nGroupsBlocked)
{
    BOOL bFound = FALSE;
    CExoArrayList<CTwitchGroupStruct>& lTwitchGroups = g_pRules->m_cAnimations.m_lTwitchGroups;
    List<int> lGroups;
    int nGroup = 0;
    int i;
    for (i = 0; i < lTwitchGroups.num; i++)
    {
        if (lTwitchGroups[i].m_nGroup & Get2DAInt(cAnimation, ANIMATION_COLUMN_GROUPS))
        {
            if (!(lTwitchGroups[i].m_nGroup & nGroupsBlocked))
            {
                lGroups.Add(i);
            }
        }
    }
    if (lGroups.GetSize() == 0)
    {
        return FALSE;
    }

    float fTotalWeight = 0.0f;
    for (i = 0; i < lGroups.GetSize(); i++)
    {
        nGroup = lGroups.m_pList[i];
        fTotalWeight += lTwitchGroups[nGroup].m_fTotalWeight;
    }

    float fFirst = rand() * fTotalWeight / 32767.0f;
    float fWeight = 0.0f;
    float fGroupWeight = 0.0f;
    for (i = 0; i < lGroups.GetSize(); i++)
    {
        nGroup = lGroups.m_pList[i];
        if (fWeight + lTwitchGroups[nGroup].m_fTotalWeight >= fFirst)
        {
            fGroupWeight = lTwitchGroups[nGroup].m_fTotalWeight;
            break;
        }
        fWeight += lTwitchGroups[nGroup].m_fTotalWeight;
    }

    float fSecond = rand() * fGroupWeight / 32767.0f + fWeight;
    if (fSecond < fFirst)
    {
        float fSwap = fSecond;
        fSecond = fFirst;
        fFirst = fSwap;
    }

    int nFirstAnim = -1;
    for (int nAnimation = lTwitchGroups[nGroup].m_nFirstAnim; nAnimation >= 0; nAnimation = g_pRules->m_cAnimations.GetNextTwitchAnim(nAnimation, NULL))
    {
        fWeight += g_pRules->m_cAnimations.GetTwitchWeight(nAnimation, NULL);
        if (fFirst <= fWeight && nFirstAnim < 0)
        {
            nFirstAnim = nAnimation;
        }
        if (fSecond <= fWeight)
        {
            bFound = TRUE;
            int nFirstOverplayed = g_pRules->m_cAnimations.GetTwitchOverplayed(nFirstAnim);
            int nSecondOverplayed = g_pRules->m_cAnimations.GetTwitchOverplayed(nAnimation);
            if (nFirstOverplayed > nSecondOverplayed && g_bAllowTwitchHistory)
            {
                cAnimation.m_nAnimation = nAnimation;
                nSecondOverplayed += TWITCH_OVERPLAYED_STEP;
                if (nFirstOverplayed != nSecondOverplayed)
                {
                    nFirstOverplayed -= TWITCH_OVERPLAYED_DECAY;
                }
            }
            else
            {
                cAnimation.m_nAnimation = nFirstAnim;
                nFirstOverplayed += TWITCH_OVERPLAYED_STEP;
                if (nFirstOverplayed != nSecondOverplayed)
                {
                    nSecondOverplayed -= TWITCH_OVERPLAYED_DECAY;
                }
            }
            nFirstOverplayed = max(nFirstOverplayed, 0);
            nSecondOverplayed = max(nSecondOverplayed, 0);
            if (!g_bAllowTwitchHistory)
            {
                nSecondOverplayed = 0;
                nFirstOverplayed = 0;
            }
            g_pRules->m_cAnimations.SetTwitchOverplayed(nFirstAnim, nFirstOverplayed);
            g_pRules->m_cAnimations.SetTwitchOverplayed(nAnimation, nSecondOverplayed);
            break;
        }
    }
    return bFound;
}

// PC 0x00406420
BOOL CAnimationSystem::LoadAnimation(CAnimation& cAnimation)
{
    cAnimation.m_nType = m_lTypes[Get2DAInt(cAnimation, ANIMATION_COLUMN_PRIORITY)];
    cAnimation.m_nBlockedBy = m_lBlockedBy[Get2DAInt(cAnimation, ANIMATION_COLUMN_PRIORITY)];
    return TRUE;
}

// PC 0x00408440
float CAnimationSystem::CalculateAnimationLength(CAnimation& cAnimation)
{
    m_fLength = 0.0f;
    cAnimation.m_nFlags |= ANIMATION_FLAG_LENGTH_ONLY | ANIMATION_FLAG_LENGTH | ANIMATION_FLAG_NO_STORE;
    PlayAnimation(cAnimation);
    return m_fLength;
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

// PC 0x00408790
void CAnimationSystem::Update(float fFrameTime)
{
    for (int i = 0; i < m_lActiveAnimations.num; i++)
    {
        EXOWARNING(m_lActiveAnimations[i]->m_nAnimation < ANIMATION_MAX, NULL);
        m_bUpdating = TRUE;
        int nResult = m_lActiveAnimations[i]->Update(fFrameTime);
        m_bUpdating = FALSE;
        if (nResult == TRUE)
        {
            m_lActiveAnimations[i]->m_nFlags &= ~ANIMATION_FLAG_ACTIVE;
            m_lActiveAnimations.DelIndex(i);
            i--;
        }
    }
    while (m_lPostponedCleanup.num)
    {
        int nLast = m_lPostponedCleanup.num - 1;
        CleanAnimList(m_lPostponedCleanup[nLast].m_pObject, *m_lPostponedCleanup[nLast].m_plAnimations);
        m_lPostponedCleanup.DelIndex(nLast);
    }
}
