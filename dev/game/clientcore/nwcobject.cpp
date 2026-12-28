#include <stdio.h>
#include <string.h>
#include "nwcobject.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "nwcanimbase.h"
#include "aurcamera.h"
#include "auremitter.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "exobase.h"
#include "clientoptions.h"
#include "nwccreature.h"
#include "nwcdoor.h"
#include "nwcplaceable.h"
#include "nwctrigger.h"
#include "nwcvisualeffectonobject.h"
#include "nwsarea.h"
#include "nwsplaceable.h"
#include "nwsobject.h"
#include "serverexoapp.h"
#include "swguiingame.h"
#include "nwclass.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "worldtimer.h"
#include "clientaimaster.h"

#define NWCOBJECT_DEBUG 0

int RenderPosition = 0;
// PC 0x0063E530  Xbox 0x00098A90
CSWCObject::CSWCObject(unsigned char nObjectType)
    : CGameObject(nObjectType, OBJECT_INVALID)
{
    m_pArea = NULL;
    m_pAnimBase = NULL;
    m_pQueuedAnimationCallback = NULL;
    m_nCurrentAnimation = 0;
    m_nQueuedAnimation = 0;
    m_nLoopingAnimation = 0;
    m_nFireForgetTimeLeft = 0;
    m_nFireForgetCapacity = 8;
    m_pFireForgetAnimations = new CSWCFireForgetAnimation[8];
    m_nFireForgetCount = 0;
    m_pAIListPos = NULL;
    m_fAnimationSpeed = 1.0f;
    m_nFadeStartDay = 0;
    m_nFadeStartTime = 0;
    m_nFadeState = FADE_STATE_VISIBLE;
    m_nDesiredFadeState = FADE_STATE_VISIBLE;
    m_fFadeAlpha = 1.0f;
    m_bFadeFlag = FALSE;
    m_bVisibilityUpdated = FALSE;
    m_nFadeDelay = 0;
    m_bFadeHold = FALSE;
    m_bStoneTexture = FALSE;
    m_bBarkTexture = FALSE;
    m_bShadeTexture = FALSE;
    m_bOtherTexture = FALSE;
    m_pVocalization = NULL;
    m_pStreamingSound = NULL;
    m_bVocalizationFlag = FALSE;
    m_nIdleDay = 0;
    m_nIdleTime = 0;
    m_fHeadHitHeight = 2.1f;
    m_nIdleAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
    m_oidIdleTarget = CGameObjectArray::INVALIDOBJID;
    m_bShadowsVisible = TRUE;
    m_vGroundNormal = Vector(0.0f, 0.0f, 1.0f);
    m_nObjectIdState = 0;
    m_bFadeLocked = FALSE;
    m_nFeedbackTime = 0;
    m_bOutOfPlace = FALSE;
    m_bPlayedOutOfPlace = FALSE;
    m_pServerObject = NULL;
    m_nPortraitId = 0xFFFF;
}
// PC 0x0063BFD0  Xbox 0x00095FB0
inline CSWCFireForgetAnimation::CSWCFireForgetAnimation()
{
    m_bActive = FALSE;
    m_nAnimation = ANIMATION_NONE;
    m_nEndDay = 0;
    m_nEndTime = 0;
    m_nLength = DEFAULT_LENGTH;
    m_fSpeed = 1.0f;
    m_pData = NULL;
}
// PC 0x0063C000  Xbox 0x00095FE0
void CSWGuiInterfaceAction::Clear()
{
    m_sName = "";
    m_nAction = -1;
    m_pfnAction = NULL;
    m_oidTarget = OBJECT_INVALID;
    m_resIcon = "";
    m_bEnabled = 1;
    m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;
#ifndef _XBOX
    m_nStackSize = 1;
#endif
}
// PC 0x0063C060  Xbox 0x00096040
unsigned short CSWCObject::GetCurrentAnimation()
{
    return m_nCurrentAnimation;
}
// PC 0x0063C070  Xbox 0x00096050
CSWCAnimBase* CSWCObject::GetAnimationBase()
{
    return m_pAnimBase;
}
// PC 0x004015A0
void CSWCObject::HidePopUpBubble()
{
}
// PC 0x004015A0
void CSWCObject::KillPopUpBubble()
{
}
// PC 0x004015A0
void CSWCObject::UpdatePopUpBubble()
{
}
// PC 0x004015A0
void CSWCObject::UpdateFloatyText()
{
}
// PC 0x0060E760
void CSWCObject::SetPopUpBubblePortrait(const CResRef& cPortrait)
{
}
// PC 0x0060E760
void CSWCObject::SetPopUpBubbleDefaultText(const CExoString& sText)
{
}
// PC 0x0060E760
void CSWCObject::SetPopUpBubbleDefaultCreatureID(OBJECT_ID oidCreature)
{
}
// PC 0x0063C080  Xbox 0x00096060
CAurObject* CSWCObject::GetModel(unsigned char nSlot, BOOL bFlag)
{
    if (m_pAnimBase == NULL)
    {
        return NULL;
    }
    return m_pAnimBase->GetModel(nSlot);
}
// PC 0x0063C0A0  Xbox 0x00096080
BOOL CSWCObject::ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                                const CResRef& cNew, BOOL bRemember)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->ReplaceTexture(nModel, cOld, cNew, bRemember);
}
// PC 0x0063C0C0  Xbox 0x000960A0
BOOL CSWCObject::ReplaceTexture(const CResRef& cOld, const CResRef& cNew,
                                BOOL bRemember)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->ReplaceTexture(cOld, cNew, bRemember);
}
// PC 0x0063C0E0  Xbox 0x000960C0
float CSWCObject::GetAnimationLength(unsigned short nAnimation)
{
    if (m_pAnimBase == NULL)
    {
        return 1.0f;
    }
    return m_pAnimBase->GetAnimationLength(nAnimation);
}
// PC 0x0063C100  Xbox 0x000960E0
unsigned short CSWCObject::GetLoopingAnimation()
{
    return m_nLoopingAnimation;
}
// PC 0x0063C110  Xbox 0x000960F0
void CSWCObject::SetOrientation(const Vector& vOrientation)
{
    m_vOrientation = normalize(vOrientation);
    if (m_pAnimBase != NULL && !m_bOutOfPlace)
    {
        m_pAnimBase->SetOrientation(vOrientation);
    }
    UpdateWalkMesh();
}
// PC 0x0063C170  Xbox 0x00096150
BOOL CSWCObject::AnimationStationary(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_STATIONARY, &nValue))
    {
        return nValue != 0;
    }
    return TRUE;
}
// PC 0x0063C1E0  Xbox 0x00096220
BOOL CSWCObject::AnimationPause(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_PAUSE, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C240  Xbox 0x000962E0
BOOL CSWCObject::AnimationWalking(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_WALKING, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C2A0  Xbox 0x000963A0
BOOL CSWCObject::AnimationRunning(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_RUNNING, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063D820  Xbox 0x00097CE0
void CSWCObject::AttachToScene(CAurScene* pScene)
{
    if (NWCOBJECT_DEBUG)
    {
        EXOLOG("CSWCObject::AttachToScene() server object %p\n", GetServerObject());
    }
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->AttachToScene(pScene);
    }
}
// PC 0x0063D830  Xbox 0x00097D00
BOOL CSWCObject::SetLoopingAnimation(unsigned short nAnimation)
{
    BOOL bResult = AnimationLooping(nAnimation);
    if (bResult == TRUE)
    {
        m_nLoopingAnimation = nAnimation;
    }
    return bResult;
}
// PC 0x0063C300  Xbox 0x00096460
BOOL CSWCObject::AnimationLooping(unsigned short nAnimation)
{
    if (m_nObjectType == 5 && ((nAnimation >= 0x578 && nAnimation <= 0x5F7) ||
                               (nAnimation >= 0x640 && nAnimation <= 0x6BF)))
    {
        return TRUE;
    }
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_LOOPING, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C380  Xbox 0x00096550
BOOL CSWCObject::AnimationFireAndForget(unsigned short nAnimation)
{
    if ((m_nObjectType == 5 || m_nObjectType == 9) &&
        ((nAnimation >= 0x3E8 && nAnimation <= 0x467) ||
         (nAnimation >= 0x4B0 && nAnimation <= 0x52F)))
    {
        return TRUE;
    }
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_FIREFORGET, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C410  Xbox 0x00096640
BOOL CSWCObject::AnimationOverlay(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_OVERLAY, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C470  Xbox 0x00096700
BOOL CSWCObject::AnimationPlayOutOfPlace(unsigned short nAnimation)
{
    return (nAnimation >= 0x4B0 && nAnimation <= 0x52F) ||
           (nAnimation >= 0x640 && nAnimation <= 0x6BF);
}
// PC 0x0063C4A0  Xbox 0x00096730
BOOL CSWCObject::AnimationDialog(unsigned short nAnimation)
{
    BOOL bResult;

    if (!g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->IsFireForgetDialogAnimation(nAnimation))
    {
        bResult = g_pAppManager->GetClientExoApp()->GetInGameGui()
                      ->IsLoopingDialogAnimation(nAnimation);
        if (!bResult)
        {
            return bResult;
        }
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCObject::AnimationDamage(unsigned short nAnimation)
{
    int nDamage = 0;
    if (m_pAnimBase != NULL)
    {
        nAnimation = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    if (g_pRules->m_p2DArrays->m_pAnimations->GetINTEntry(
            nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_DAMAGE, &nDamage))
    {
        return nDamage != 0;
    }
    return FALSE;
}

// PC 0x0063C4F0  Xbox 0x00096780
BOOL CSWCObject::AnimationParry(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_PARRY, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCObject::AnimationDodge(unsigned short nAnimation)
{
    int nDodge = 0;
    if (m_pAnimBase != NULL)
    {
        nAnimation = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    if (g_pRules->m_p2DArrays->m_pAnimations->GetINTEntry(
            nAnimation, CTwoDimArrays::COL2DA_ANIMATIONS_DODGE, &nDodge))
    {
        return nDodge != 0;
    }
    return FALSE;
}

// PC 0x0063C550  Xbox 0x00096840
BOOL CSWCObject::AnimationAttack(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_ATTACK, &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063E800  Xbox 0x00098D60
CSWCObject::~CSWCObject()
{
    g_pAppManager->m_pClientExoApp->RemoveObjectFromHitcheckIgnoreList(m_nId);
    KillAllVisualEffects();
    CClientAIMaster* pAIMaster = g_pAppManager->m_pClientExoApp->GetClientAIMaster();
    pAIMaster->RemoveObject(this);

    if (m_pVocalization != NULL)
    {
        delete m_pVocalization;
        m_pVocalization = NULL;
    }
    if (m_pStreamingSound != NULL)
    {
        delete m_pStreamingSound;
        m_pStreamingSound = NULL;
    }
    if (m_pFireForgetAnimations != NULL)
    {
        delete[] m_pFireForgetAnimations;
        m_pFireForgetAnimations = NULL;
    }
    if (m_pServerObject != NULL)
    {
        m_pServerObject->DetachFromClientObject();
        m_pServerObject = NULL;
    }
}
// PC 0x0063E930  Xbox 0x00098E90
BOOL CSWCObject::SetAnimation(unsigned short nAnimation, int nFlags, int nParam)
{
    if (g_pAppManager->GetServerExoApp() != NULL && AsSWCCreature() != NULL)
    {
        CSWSCreature* pCreature = AsSWCCreature()->GetServerCreature();
        if ((pCreature == NULL || pCreature->GetDead() || pCreature->GetDeadTemp()) &&
            nAnimation != CREATURE_ANIMATION_LOOPING_DEAD && nAnimation != 10008 && nAnimation != CREATURE_ANIMATION_LOOPING_DEAD_PRONE)
            return FALSE;
    }
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bAnimatedCut &&
        m_bPlayedOutOfPlace)
        return FALSE;
    if (m_pAnimBase == NULL)
        return FALSE;
    if (!m_pAnimBase->AnimationExists(nAnimation))
        return FALSE;

    BOOL bTransformChanged = FALSE;
    if (m_bOutOfPlace)
    {
        Vector vPosition = m_vPosition;
        m_bOutOfPlace = FALSE;
        Vector vOrientation = m_vOrientation;
        m_pAnimBase->SetPosition(vPosition);
        m_pAnimBase->SetOrientation(vOrientation);
        m_pAnimBase->SetAlwaysRender(FALSE);
        m_pAnimBase->SetInCutscene(FALSE);
        bTransformChanged = TRUE;
    }
    if ((nAnimation >= CUTSCENE_ANIMATION_W_FIRST &&
         nAnimation <= CUTSCENE_ANIMATION_W_LAST) ||
        (nAnimation >= CUTSCENE_ANIMATION_WL_FIRST &&
         nAnimation <= CUTSCENE_ANIMATION_WL_LAST))
    {
        m_bOutOfPlace = TRUE;
        Vector vPosition;
        Quaternion qOrientation;
        m_pAnimBase->SetPosition(vPosition);
        m_pAnimBase->SetOrientation(qOrientation);
        m_pAnimBase->SetAlwaysRender(TRUE);
        m_pAnimBase->SetInCutscene(TRUE);
        bTransformChanged = TRUE;
        m_bPlayedOutOfPlace = TRUE;
    }
    if (AsSWCCreature() != NULL)
    {
        if (nAnimation != CREATURE_ANIMATION_LOOPING_PAUSE)
            AsSWCCreature()->StopAmbientPauseAnim();
        if (AnimationHideEquippedItems(nAnimation))
            AsSWCCreature()->HideEquippedItems(CResRef(), CResRef());
        else
            TestAndReEquipweapons(m_nCurrentAnimation, nAnimation);
    }

    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_LISTEN)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_LISTEN, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_LISTEN_INJURED)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_LISTEN_INJURED, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_NORMAL)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_NORMAL, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_INJURED)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_INJURED, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_PLEADING)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_PLEADING, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_LAUGHING)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_LAUGHING, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_TALK_SAD)
    {
        m_pAnimBase->SetOverlayAnimation(CREATURE_ANIMATION_LOOPING_TALK_SAD, FALSE);
        if (nParam == 1)
        {
            m_nLoopingAnimation = nAnimation;
            m_nCurrentAnimation = nAnimation;
            return TRUE;
        }
    }
    {
        int nPauseAnimation;
        if (AsSWCCreature() != NULL)
            nPauseAnimation = AsSWCCreature()->GetPauseReadyAnimation();
        else
            nPauseAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;

        if (AnimationLooping(nAnimation))
        {
            if (nAnimation != m_nLoopingAnimation)
            {
                if ((nAnimation == 0 && m_nLoopingAnimation == 1) ||
                    (nAnimation == 1 && m_nLoopingAnimation == 0))
                {
                    SetLoopingAnimation(nAnimation);
                    return TRUE;
                }
                for (int i = 0; i < m_nFireForgetCapacity; i++)
                    RemoveTopFireForgetAnimation();

                int nTransition = nPauseAnimation;
                int nNextAnimation = nPauseAnimation;
                if (nAnimation == CREATURE_ANIMATION_FIREFORGET_THROW_HIGH)
                    nTransition = 10129;
                else if (nAnimation == CREATURE_ANIMATION_FIREFORGET_THROW_LOW)
                    nTransition = 10130;
                else if (nAnimation == CREATURE_ANIMATION_LOOPING_MEDITATE || nAnimation == CREATURE_ANIMATION_LOOPING_WORSHIP)
                    nTransition = 10237;
                if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_MEDITATE || m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_WORSHIP)
                    nTransition = 10238;
                if (nAnimation == DOOR_ANIMATION_CLOSED)
                    nTransition = (m_nCurrentAnimation != DOOR_ANIMATION_OPEN1) + 336;
                if (m_nLoopingAnimation == DOOR_ANIMATION_CLOSED)
                {
                    if (nAnimation == DOOR_ANIMATION_OPEN1)
                    {
                        nTransition = 334;
                    }
                    else
                        nTransition = 335;
                }
                if (!(nAnimation == 10106 || nAnimation == 10107 ||
                    nAnimation == 10108 || nAnimation == 10110 ||
                    nAnimation == 10111 || nAnimation == 10112 ||
                    nAnimation == 10113 || nAnimation == 10114 ||
                    nAnimation == 10115 || nAnimation == 10116))
                {
                if (nAnimation == PLACEABLE_ANIMATION_OPEN)
                    nTransition = 312;
                if (m_nLoopingAnimation == PLACEABLE_ANIMATION_OPEN)
                    nTransition = 313;
                if (nAnimation == 10074)
                    nTransition = 314;
                if (m_nLoopingAnimation == PLACEABLE_ANIMATION_DEACTIVATE)
                    nTransition = 315;
                if (nAnimation == 10073)
                    nTransition = 315;
                if (m_nLoopingAnimation == PLACEABLE_ANIMATION_ACTIVATE)
                    nTransition = 314;
                }
                if (nAnimation == CREATURE_ANIMATION_LOOPING_PRONE)
                    nTransition = 85;
                if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_PRONE)
                    nTransition = 86;
                if (nAnimation == DOOR_ANIMATION_DESTROYED)
                {
                    if (m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                        nTransition = 306;
                    else if (m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                        nTransition = 329;
                }
                if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_DEAD)
                    nTransition = 10223;
                if (m_nLoopingAnimation == CREATURE_ANIMATION_DEAD1)
                    nTransition = 10224;
                if (m_nLoopingAnimation == 10005)
                {
                    nTransition = 10223;
                    if (nAnimation == CREATURE_ANIMATION_LOOPING_DEAD)
                        nTransition = 10221;
                }
                if (m_nLoopingAnimation == 10007)
                {
                    nTransition = 10224;
                    if (nAnimation == 10008)
                        nTransition = 10222;
                }
                if (nAnimation == 10005)
                    nTransition = 10219;
                else if (nAnimation == 10007)
                    nTransition = 10220;
                else if (nAnimation == CREATURE_ANIMATION_LOOPING_DEAD)
                {
                    AbortFireForgetAnimation(TRUE);
                    nTransition = 10221;
                    nNextAnimation = nPauseAnimation;
                }
                else if (nAnimation == 10008)
                {
                    AbortFireForgetAnimation(TRUE);
                    nTransition = 10222;
                    nNextAnimation = nPauseAnimation;
                }
                if (nAnimation == CREATURE_ANIMATION_LOOPING_DEAD || nAnimation == 10008)
                {
                    if (AsSWCCreature() != NULL)
                    {
                        int nDeathVFX;
                        BOOL bDeathVFX;
                        {
                            CExoString sDeathVFXColumn("DeathVFX");
                            bDeathVFX = g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
                                AsSWCCreature()->GetAppearance()->m_nAppearance,
                                sDeathVFXColumn, &nDeathVFX);
                        }
                        if (bDeathVFX)
                        {
                            CExoString sDeathVFXNode;
                            CAurObject* pModel = GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, FALSE);
                            bool bMissingNode;
                            {
                                CExoString sDeathVFXNodeColumn("DeathVFXNode");
                                bMissingNode = !g_pRules->Get2DArrays()->m_pAppearance->GetCExoStringEntry(
                                    AsSWCCreature()->GetAppearance()->m_nAppearance,
                                    sDeathVFXNodeColumn, &sDeathVFXNode);
                            }
                            if (bMissingNode)
                                sDeathVFXNode = "impact";
                            if (pModel != NULL)
                            {
                                Quaternion qOrientation;
                                Vector vPosition;
                                if (!pModel->GetPartPosition(sDeathVFXNode.CStr(),
                                                             &vPosition, &qOrientation))
                                    vPosition = m_vPosition + Vector(0.0f, 0.0f, 1.0f);
                                if (m_pArea != NULL)
                                    m_pArea->ApplyFireAndForgetVisualEffect(nDeathVFX, vPosition);
                            }
                        }
                    }
                }

                if (m_nLoopingAnimation == CREATURE_ANIMATION_FORCE_JUMP_TARGET)
                    nTransition = nPauseAnimation;
                if (m_nLoopingAnimation == CREATURE_ANIMATION_WHIRLWIND || m_nLoopingAnimation == CREATURE_ANIMATION_FORCE_PUSH)
                {
                    AbortFireForgetAnimation(TRUE);
                    CSWCAnimBase* pAnimBase = m_pAnimBase;
                    if (pAnimBase->m_nAnimSet == 1)
                    {
                        nTransition = 85;
                        nNextAnimation = 86;
                    }
                    else
                    {
                        nTransition = 272;
                        nNextAnimation = 273;
                    }
                }
                if (nAnimation == CREATURE_ANIMATION_LOOPING_DEAD_PRONE)
                {
                    CSWCAnimBase* pAnimBase = m_pAnimBase;
                    if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_PRONE)
                    {
                        nNextAnimation = nPauseAnimation;
                        if (pAnimBase->m_nAnimSet == 1)
                            nTransition = 374;
                        else
                            nTransition = nPauseAnimation;
                    }
                    else if (pAnimBase->m_nAnimSet == 1)
                    {
                        nTransition = 85;
                        nNextAnimation = 374;
                    }
                    else
                    {
                        nTransition = 272;
                        nNextAnimation = nPauseAnimation;
                    }
                }
                if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_DEAD_PRONE)
                {
                    nNextAnimation = nPauseAnimation;
                    nTransition = 86;
                    if (GetAnimationBase()->m_nAnimSet != 1)
                        nTransition = 273;
                }
                if (nAnimation == CREATURE_ANIMATION_LOOPING_KNEEL_TALK_ANGRY || nAnimation == CREATURE_ANIMATION_LOOPING_KNEEL_TALK_SAD)
                    nTransition = 383;
                if (m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_KNEEL_TALK_ANGRY || m_nLoopingAnimation == CREATURE_ANIMATION_LOOPING_KNEEL_TALK_SAD)
                {
                    if (nAnimation == CREATURE_ANIMATION_LOOPING_DEAD)
                        nTransition = 80;
                    else if (nAnimation != CREATURE_ANIMATION_LOOPING_KNEEL_TALK_ANGRY && nAnimation != CREATURE_ANIMATION_LOOPING_KNEEL_TALK_SAD)
                        nTransition = 10271;
                }
                if (nTransition != nPauseAnimation)
                {
                    if (nNextAnimation != nPauseAnimation)
                    {
                        CSWCCombatAttackData* pData = new CSWCCombatAttackData;
                        pData->m_bHit = CSWCCombatAttackData::EVENT_ANIMATION_TRANSITION;
                        pData->m_nNextAnimation = nNextAnimation;
                        pData->m_nAnimationLength = GetAnimationLength(nTransition);
                        pData->m_fAnimationSpeed = m_fAnimationSpeed;
                        AddFireForgetAnimation(nTransition, pData);
                        SetLoopingAnimation(nAnimation);
                    }
                    else
                    {
                        if (AnimationLooping(nAnimation))
                            SetLoopingAnimation(nAnimation);
                        else
                            SetLoopingAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                        AddFireForgetAnimation(nTransition, NULL);
                    }
                }
                else
                {
                    SetLoopingAnimation(nAnimation);
                }
            }
            if (!AnimationLooping(m_nCurrentAnimation) &&
                AnimationStationary(m_nCurrentAnimation) == TRUE && m_nFireForgetTimeLeft > 0)
                return TRUE;
        }
        if (nAnimation == CREATURE_ANIMATION_RUN)
            m_nIdleAnimation = CREATURE_ANIMATION_WALK;
        else
            m_nIdleAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
        if (m_nCurrentAnimation != nAnimation && AsSWCCreature() != NULL &&
            AsSWCCreature()->m_bBlurWeapon)
            AsSWCCreature()->BlurWeapon(FALSE);

        float fBlend = 0.0f;
        float fLength = m_pAnimBase->GetAnimationLength(m_nCurrentAnimation);
        if (fLength != 0.0f && m_nCurrentAnimation != nAnimation)
        {
            float fTime = m_pAnimBase->GetAnimationTime(m_nCurrentAnimation);
            fBlend = fTime / fLength * m_pAnimBase->GetAnimationLength(nAnimation) / 1000.0;
        }
        m_nCurrentAnimation = nAnimation;
        BOOL bResult;
        if (bTransformChanged)
            bResult = m_pAnimBase->SetAnimation(nAnimation, m_fAnimationSpeed, 2, fBlend);
        else
            bResult = m_pAnimBase->SetAnimation(nAnimation, m_fAnimationSpeed, 0, fBlend);
        return bResult;
    }
}
// PC 0x0063D850  Xbox 0x00097D20
void CSWCObject::TestAndReEquipweapons(int nFlag, unsigned short nAnimation)
{
    BOOL bReEquip = TRUE;
    if (AnimationHideEquippedItems(nAnimation))
    {
        bReEquip = FALSE;
    }
    if (AsSWCCreature() != NULL && AsSWCCreature()->m_bEquippedItemsHidden
        && bReEquip
        && g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState
            == 0)
    {
        AsSWCCreature()->ShowEquippedItems();
    }
}
// PC 0x0063C5B0  Xbox 0x00096900
BOOL CSWCObject::AnimationHideEquippedItems(unsigned short nAnimation)
{
    int nValue = 0;
    unsigned short nClient;
    if (m_pAnimBase != NULL)
    {
        nClient = m_pAnimBase->ServerToClientAnimation(nAnimation);
    }
    else
    {
        nClient = nAnimation;
    }
    C2DA* pAnimations = g_pRules->m_p2DArrays->m_pAnimations;
    if (pAnimations->GetINTEntry(
            nClient, CTwoDimArrays::COL2DA_ANIMATIONS_HIDEEQUIPPEDITEMS,
            &nValue))
    {
        return nValue != 0;
    }
    return FALSE;
}
// PC 0x0063C610  Xbox 0x000969C0
BOOL CSWCObject::GetTopFireForgetAnimation(unsigned short* pnAnimation,
                                           float* pfSpeed,
                                           unsigned long* pnLength,
                                           void** ppData)
{
    unsigned long nEndDay = m_pFireForgetAnimations[0].m_nEndDay;
    unsigned long nEndTime = m_pFireForgetAnimations[0].m_nEndTime;
    unsigned long nElapsed = g_pAppManager->GetClientExoApp()->GetWorldTimer()
                                 ->GetTimeDifferenceFromWorldTime(nEndDay, nEndTime);
    if (!m_pFireForgetAnimations[0].m_bActive)
    {
        *pnAnimation = CSWCFireForgetAnimation::ANIMATION_NONE;
        *ppData = NULL;
        *pfSpeed = 1.0f;
        *pnLength = CSWCFireForgetAnimation::DEFAULT_LENGTH;
        return FALSE;
    }
    if (nElapsed == 0)
    {
        unsigned long nDay, nTime;
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
        if (g_pAppManager->GetClientExoApp()->GetWorldTimer()->CompareWorldTimes(
                nDay, nTime, nEndDay, nEndTime) == -1)
        {
            *pnAnimation = CSWCFireForgetAnimation::ANIMATION_NONE;
            *ppData = NULL;
            *pfSpeed = 1.0f;
            *pnLength = CSWCFireForgetAnimation::DEFAULT_LENGTH;
            return FALSE;
        }
    }
    *pnAnimation = m_pFireForgetAnimations[0].m_nAnimation;
    *ppData = m_pFireForgetAnimations[0].m_pData;
    unsigned long nLength = m_pFireForgetAnimations[0].m_nLength;
    int nRemaining = nLength - nElapsed;
    if (nRemaining < CSWCFireForgetAnimation::MIN_REMAINING_LENGTH)
    {
        nRemaining = CSWCFireForgetAnimation::MIN_REMAINING_LENGTH;
    }
    *pnLength = nRemaining;
    *pfSpeed = ((float)nLength) * m_pFireForgetAnimations[0].m_fSpeed / ((float)nRemaining);
    return TRUE;
}
// PC 0x0063D8C0  Xbox 0x00097D90
void CSWCObject::AddFireForgetAnimation(unsigned short nAnimation, void* pData)
{
    if (AsSWCCreature() != NULL)
    {
        AsSWCCreature()->AddFireForgetAnimation(nAnimation, pData);
    }
    else if (AsSWCDoor() != NULL)
    {
        AsSWCDoor()->AddFireAndForgetAnimation(nAnimation, pData, 0);
    }
    else if (AsSWCPlaceable() != NULL)
    {
        AsSWCPlaceable()->AddFireAndForgetAnimation(nAnimation, pData, 0);
    }
    else if (AsSWCTrigger() != NULL)
    {
        AsSWCTrigger()->AddFireAndForgetAnimation(nAnimation, pData, 0);
    }
    else
    {
        InsertFireForgetAnimation(nAnimation, 500, 1.0f, pData, 0);
    }
}
// PC 0x0063C760  Xbox 0x00096B20
void CSWCObject::InsertFireForgetAnimation(unsigned short nAnimation,
                                           unsigned long nLength, float fSpeed,
                                           void* pData, unsigned long nDelay)
{
    AnimationFireAndForget(nAnimation);
    unsigned long nDay, nTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    if (m_nFireForgetCount == m_nFireForgetCapacity)
    {
        CSWCFireForgetAnimation* pAnimations =
            new CSWCFireForgetAnimation[m_nFireForgetCapacity + 8];
        for (int i = 0; i < m_nFireForgetCapacity; i++)
        {
            pAnimations[i].m_bActive = m_pFireForgetAnimations[i].m_bActive;
            pAnimations[i].m_nAnimation = m_pFireForgetAnimations[i].m_nAnimation;
            pAnimations[i].m_nEndDay = m_pFireForgetAnimations[i].m_nEndDay;
            pAnimations[i].m_nEndTime = m_pFireForgetAnimations[i].m_nEndTime;
            pAnimations[i].m_nLength = m_pFireForgetAnimations[i].m_nLength;
            pAnimations[i].m_fSpeed = m_pFireForgetAnimations[i].m_fSpeed;
            pAnimations[i].m_pData = m_pFireForgetAnimations[i].m_pData;
        }
        delete[] m_pFireForgetAnimations;
        m_nFireForgetCapacity += 8;
        m_pFireForgetAnimations = pAnimations;
    }
    unsigned long nEndDay, nEndTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->AddWorldTimes(
        nDay, nTime, 0, nDelay, &nEndDay, &nEndTime);
    int i;
    for (i = m_nFireForgetCount - 1; i >= 0; i--)
    {
        if (g_pAppManager->GetClientExoApp()->GetWorldTimer()->CompareWorldTimes(
                nEndDay, nEndTime, m_pFireForgetAnimations[i].m_nEndDay,
                m_pFireForgetAnimations[i].m_nEndTime) != -1)
            break;
        m_pFireForgetAnimations[i + 1].m_bActive = m_pFireForgetAnimations[i].m_bActive;
        m_pFireForgetAnimations[i + 1].m_nAnimation = m_pFireForgetAnimations[i].m_nAnimation;
        m_pFireForgetAnimations[i + 1].m_nEndDay = m_pFireForgetAnimations[i].m_nEndDay;
        m_pFireForgetAnimations[i + 1].m_nEndTime = m_pFireForgetAnimations[i].m_nEndTime;
        m_pFireForgetAnimations[i + 1].m_nLength = m_pFireForgetAnimations[i].m_nLength;
        m_pFireForgetAnimations[i + 1].m_fSpeed = m_pFireForgetAnimations[i].m_fSpeed;
        m_pFireForgetAnimations[i + 1].m_pData = m_pFireForgetAnimations[i].m_pData;
    }
    i++;
    m_pFireForgetAnimations[i].m_bActive = TRUE;
    m_pFireForgetAnimations[i].m_nAnimation = nAnimation;
    m_pFireForgetAnimations[i].m_nEndDay = nEndDay;
    m_pFireForgetAnimations[i].m_nEndTime = nEndTime;
    m_pFireForgetAnimations[i].m_nLength = nLength;
    m_pFireForgetAnimations[i].m_fSpeed = fSpeed;
    m_pFireForgetAnimations[i].m_pData = pData;
    m_nFireForgetCount++;
}
// PC 0x0063C9C0  Xbox 0x00096D80
void CSWCObject::RemoveTopFireForgetAnimation()
{
    for (int i = 1; i < m_nFireForgetCount; i++)
    {
        m_pFireForgetAnimations[i - 1].m_bActive =
            m_pFireForgetAnimations[i].m_bActive;
        m_pFireForgetAnimations[i - 1].m_nAnimation =
            m_pFireForgetAnimations[i].m_nAnimation;
        m_pFireForgetAnimations[i - 1].m_nEndDay =
            m_pFireForgetAnimations[i].m_nEndDay;
        m_pFireForgetAnimations[i - 1].m_nEndTime =
            m_pFireForgetAnimations[i].m_nEndTime;
        m_pFireForgetAnimations[i - 1].m_nLength =
            m_pFireForgetAnimations[i].m_nLength;
        m_pFireForgetAnimations[i - 1].m_fSpeed =
            m_pFireForgetAnimations[i].m_fSpeed;
        m_pFireForgetAnimations[i - 1].m_pData =
            m_pFireForgetAnimations[i].m_pData;
    }
    if (m_nFireForgetCount >= 1)
    {
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_bActive = FALSE;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_nAnimation = 10000;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_nEndDay = 0;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_nEndTime = 0;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_nLength = 500;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_fSpeed = 1.0f;
        m_pFireForgetAnimations[m_nFireForgetCount - 1].m_pData = NULL;
        m_nFireForgetCount--;
    }
}
// PC 0x0063CAB0  Xbox 0x00096E80
void CSWCObject::RemoveAllFireForgetAnimations()
{
    for (int nIndex = 0; nIndex < m_nFireForgetCapacity; nIndex++)
    {
        RemoveTopFireForgetAnimation();
    }
}
// PC 0x0063CAD0  Xbox 0x00096EA0
BOOL CSWCObject::AbortFireForgetAnimation(BOOL bAbort)
{
    m_nFireForgetTimeLeft = 0;
    if (!bAbort)
    {
        return SetAnimation(m_nLoopingAnimation, 0, 0);
    }
    return bAbort;
}
// PC 0x0063CB00  Xbox 0x00096ED0
BOOL CSWCObject::Hilite(const Vector& vColor, unsigned char nModel,
                        float fSpeed, BOOL bPulse)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->Hilite(vColor, nModel, bPulse);
}
// PC 0x0063CB30  Xbox 0x00096F00
BOOL CSWCObject::UnHilite(unsigned char nModel)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->UnHilite(nModel);
}
// PC 0x0063CB50  Xbox 0x00096F20
BOOL CSWCObject::SetAlpha(float fAlpha, unsigned char nModel)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->SetAlpha(fAlpha, nModel);
}

// Dead code: not in the PC executable
float CSWCObject::GetAlpha()
{
    if (m_pAnimBase == NULL)
    {
        return 0.0f;
    }
    return m_pAnimBase->m_fAlpha;
}

// PC 0x0063CB70  Xbox 0x00096F40
BOOL CSWCObject::SetEnvMap(int nType, BOOL bRemember, const CResRef& cEnvMap)
{
    CExoString sEnvMap;

    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (cEnvMap == "DEFAULT")
    {
        if (pModule != NULL)
        {
            CSWCArea* pArea = pModule->m_pArea;
            if (pArea != NULL)
            {
                pArea->GetDefaultEnvMap().CopyToString(sEnvMap);
            }
        }
        if (sEnvMap.GetLength() == 0)
        {
            return FALSE;
        }
    }
    else
    {
        cEnvMap.CopyToString(sEnvMap);
    }

    return m_pAnimBase->SetEnvMap(nType, bRemember, sEnvMap);
}
// PC 0x0063CCC0  Xbox 0x00097090
BOOL CSWCObject::SetEnvMap(unsigned char nModel, int nType, BOOL bRemember,
                           const CResRef& cEnvMap)
{
    CExoString sEnvMap;

    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (cEnvMap == "DEFAULT")
    {
        if (pModule != NULL)
        {
            CSWCArea* pArea = pModule->m_pArea;
            if (pArea != NULL)
            {
                pArea->GetDefaultEnvMap().CopyToString(sEnvMap);
            }
        }
        if (sEnvMap.GetLength() == 0)
        {
            return FALSE;
        }
    }
    else
    {
        cEnvMap.CopyToString(sEnvMap);
    }

    return m_pAnimBase->SetEnvMap(nModel, nType, bRemember, sEnvMap);
}
// PC 0x0063CE10  Xbox 0x000971E0
BOOL CSWCObject::RestoreEnvMap()
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->RestoreEnvMap();
}
// PC 0x0063CE30  Xbox 0x00097200
BOOL CSWCObject::RestoreTexture()
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->RestoreTexture();
}
// PC 0x0063CE40  Xbox 0x00097220
BOOL CSWCObject::RestoreTexture(unsigned char nModel)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->RestoreTexture(nModel);
}
// PC 0x0063CE60  Xbox 0x00097240
void CSWCObject::SetDesiredFadeState(unsigned char nState, BOOL bFade,
                                     unsigned long nDelay, unsigned long nDuration)
{
    if (this == NULL || m_bFadeLocked != TRUE)
    {
        m_nDesiredFadeState = nState;
        m_bFadeFlag = bFade;
        m_nFadeDelay = nDelay;
        m_nFadeDuration = nDuration;
        if (bFade)
        {
            g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
                &m_nFadeStartDay, &m_nFadeStartTime);
        }
        unsigned char nShadowMode = g_pAppManager->GetClientExoApp()
            ->GetClientOptions()->m_nObjectShadowMode;
        if (nState == FADE_STATE_VISIBLE)
        {
            if (m_pAnimBase != NULL)
            {
                if (nShadowMode == CClientOptions::OBJECT_SHADOWS_ALL)
                {
                    TurnOnShadows();
                    HideShadowBlob();
                }
                else if (nShadowMode == CClientOptions::OBJECT_SHADOWS_PLAYER)
                {
                    OBJECT_ID oidObject = m_nId;
                    if (oidObject == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        TurnOnShadows();
                        HideShadowBlob();
                    }
                    else
                    {
                        TurnOffShadows();
                        ShowShadowBlob();
                    }
                }
                else
                {
                    TurnOffShadows();
                    ShowShadowBlob();
                }
            }
            m_bShadowsVisible = TRUE;
        }
        else
        {
            if (m_pAnimBase != NULL)
            {
                if (nShadowMode == CClientOptions::OBJECT_SHADOWS_ALL)
                {
                    TurnOffShadows();
                    HideShadowBlob();
                }
                else if (nShadowMode == CClientOptions::OBJECT_SHADOWS_PLAYER)
                {
                    OBJECT_ID oidObject = m_nId;
                    if (oidObject == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        TurnOffShadows();
                        HideShadowBlob();
                    }
                    else
                    {
                        TurnOffShadows();
                        HideShadowBlob();
                    }
                }
                else
                {
                    TurnOffShadows();
                    ShowShadowBlob();
                }
            }
            m_bShadowsVisible = FALSE;
        }
    }
}
// PC 0x0063CFC0  Xbox 0x000973A0
void CSWCObject::SetPopUpBubbleText(const CExoString&, BOOL, float, float)
{
}

// Dead code: not in the PC executable
void CSWCObject::ShowPopUpBubble(const Vector& vPosition)
{
}

// PC 0x0063CFD0  Xbox 0x000973B0
void CSWCObject::SetPortrait(const CResRef& cPortrait)
{
    m_cPortrait.CResRef::operator=(cPortrait);
    GetPortrait(1);
}
// PC 0x0063D010  Xbox 0x000973F0
int CSWCObject::CalculateProjectileTimeToTarget(const Vector& vTarget,
                                                BOOL bFast)
{
    Vector vDelta(vTarget.m_fX - m_vPosition.m_fX,
                  vTarget.m_fY - m_vPosition.m_fY,
                  vTarget.m_fZ - m_vPosition.m_fZ);
    float fDistance = magnitude(vDelta);
    float fSpeed;
    if (bFast)
    {
        fSpeed = 37.0f;
    }
    else
    {
        fSpeed = 42.0f;
    }
    return (unsigned long)(fDistance / fSpeed * 1000.0f);
}
// PC 0x0063D070  Xbox 0x00097470
void CSWCObject::RemoveShadowBlob()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->RemoveShadowBlob();
        if (m_bShadowsVisible)
        {
            m_pAnimBase->TurnOnShadows();
        }
    }
}
// PC 0x0063D0A0  Xbox 0x000974A0
void CSWCObject::SetGroundNormal(const Vector& vNormal)
{
    m_vGroundNormal = vNormal;
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->SetShadowBlobOrientation(
            RotationArc(Vector(0.0f, 0.0f, 1.0f), vNormal));
    }
}
// PC 0x0063D140  Xbox 0x00097540
void CSWCObject::SetPortraitId(unsigned short nPortraitId)
{
    CSWPortrait cPortrait;
    if (cPortrait.SetPortraitId(nPortraitId))
    {
        SetPortrait(cPortrait.GetPortrait(0));
    }
    m_nPortraitId = nPortraitId;
}
// PC 0x0063D1D0  Xbox 0x000975E0
void CSWCObject::NewVocalization(const CResRef& cVocalization, BOOL bFlag)
{
    if (m_pVocalization != NULL)
    {
        delete m_pVocalization;
    }
    m_pVocalization = new CExoSoundSource(cVocalization);
    m_bVocalizationFlag = bFlag;
}
// PC 0x0063D270  Xbox 0x00097680
void CSWCObject::SetWind(BOOL bEnabled, float fStrength)
{
    CAurObject* pModel = GetModel(MODEL_SLOT_DEFAULT, FALSE);
    if (pModel != NULL)
    {
        if (g_pAppManager->GetClientExoApp()->GetActivePauseState() ==
                CClientExoAppInternal::PAUSE_STATE_COMBAT)
        {
            pModel->SetWind(false, 0.0f, 0.0f, 0.0f);
        }
        else
        {
            if (bEnabled)
            {
                pModel->SetWind(true, fStrength, 0.0f, 0.0f);
            }
            else
            {
                pModel->SetWind(false, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}
// PC 0x0060F560
int CSWCObject::BarkBubble(OBJECT_ID oidObject, const CExoString& sText,
                           const CResRef& cSound, BOOL bForceVisible)
{
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->ShowBarkBubble(oidObject, sText, cSound,
                                                  bForceVisible);
    return 1;
}
// PC 0x0063D2D0  Xbox 0x000976E0
void CSWCObject::SetFeedbackInfo(const CExoString& sFeedback)
{
    m_sFeedbackInfo = sFeedback;
    m_nFeedbackTime = 5000;
}
// PC 0x0063D300  Xbox 0x00097710
void CSWCObject::GetFeedbackInfo(CExoString& sFeedback, unsigned long& nTime)
{
    sFeedback = m_sFeedbackInfo;
    nTime = m_nFeedbackTime;
}
// PC 0x0063D970  Xbox 0x00097E40
BOOL CSWCObject::AddVisualEffect(unsigned short nEffect, BOOL bImpactOnly,
                               OBJECT_ID oidCreator,
                               OBJECT_ID oidTarget,
                               unsigned char nBeamFlag, unsigned char nFlags,
                               const Vector& vOffset)
{
    if (nEffect == CSWCVisualEffectOnObject::VFX_SINGLE_INSTANCE &&
        HasVisualEffectApplied(CSWCVisualEffectOnObject::VFX_SINGLE_INSTANCE))
        return TRUE;

    CSWCVisualEffectOnObject* pEffect = new CSWCVisualEffectOnObject;
    if (pEffect == NULL)
        return FALSE;
    if (!pEffect->LoadVisualEffect(nEffect, bImpactOnly, m_nId, oidCreator,
                                  oidTarget, nBeamFlag, nFlags, vOffset))
    {
        delete pEffect;
        return FALSE;
    }
    m_lstVisualEffects.AddTail(pEffect);
    pEffect->StartVisualEffect();
    pEffect->ShowVisualEffect(FALSE);
    pEffect->DetachVisualEffect();
    ActivateHardCodedVisualWithHighestPriority(
        pEffect->GetHardCodedEffectClass(), pEffect);
    return TRUE;
}
// PC 0x0063DAA0  Xbox 0x00097F70
void CSWCObject::StopAllVisualEffects()
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    while (pEffect != NULL)
    {
        if (pEffect != NULL)
        {
            pEffect->StopVisualEffect(TRUE);
        }
        pEffect = m_lstVisualEffects.GetNext(pPosition);
    }
}
// PC 0x0063DAE0  Xbox 0x00097FB0
void CSWCObject::KillAllVisualEffects()
{
    while (m_lstVisualEffects.GetHeadPos() != NULL)
    {
        CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.RemoveHead();
        if (pEffect != NULL)
        {
            pEffect->KillVisualEffect();
            delete pEffect;
        }
    }
}
// PC 0x0063DB20  Xbox 0x00097FF0
BOOL CSWCObject::RefreshVisualEffects(BOOL bFlag)
{
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    for (CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
         pPosition != NULL; pEffect = m_lstVisualEffects.GetNext(pPosition))
    {
        if (!pEffect->m_bVisualEffectDone &&
            pEffect->m_bVisualEffectShown)
        {
            pEffect->HideVisualEffect();
            pEffect->ShowVisualEffect(FALSE);
        }
    }
    return TRUE;
}
// PC 0x0063DB90  Xbox 0x00098060
void CSWCObject::ActivateHardCodedVisualWithHighestPriority(
    unsigned char nEffectClass, CSWCVisualEffectOnObject* pEffect)
{
    unsigned char nPriority = 255;
    CSWCVisualEffectOnObject* pHighestPriority = NULL;
    CSWCVisualEffectOnObject* pCurrent = m_lstVisualEffects.GetHead();
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
    while (pPosition != NULL)
    {
        if (!pCurrent->m_bVisualEffectDone &&
            pCurrent->GetHardCodedEffectClass() == nEffectClass)
        {
            if (pCurrent->m_nPriority == 0)
            {
                if (!pCurrent->m_bLightSourceShadows ||
                    g_pAppManager->GetClientExoApp()->GetModule()->m_pArea->GetIsDark())
                {
                    if (!pCurrent->m_bLightSourceApplied)
                        pCurrent->ReAttachVisualEffect();
                }
                else
                {
                    if (pCurrent->m_bLightSourceApplied)
                        pCurrent->DetachVisualEffect();
                }
            }
            else if (pCurrent->m_nPriority <= nPriority)
            {
                nPriority = pCurrent->m_nPriority;
                pHighestPriority = pCurrent;
            }
        }
        pCurrent = m_lstVisualEffects.GetNext(pPosition);
    }

    pCurrent = m_lstVisualEffects.GetHead();
    pPosition = m_lstVisualEffects.GetHeadPos();
    while (pPosition != NULL)
    {
        if (!pCurrent->m_bVisualEffectDone &&
            pCurrent->GetHardCodedEffectClass() == nEffectClass &&
            pCurrent->m_nPriority != 0)
        {
            if (pCurrent == pHighestPriority)
            {
                if (pCurrent->GetHardCodedEffectClass() ==
                        CSWCVisualEffectOnObject::HARDCODED_EFFECT_LIGHT)
                {
                    if (!pCurrent->m_bLightSourceShadows ||
                        g_pAppManager->GetClientExoApp()->GetModule()->m_pArea->GetIsDark())
                    {
                        if (pCurrent->m_bVisualEffectStopped)
                            pCurrent->StartVisualEffect();
                        if (!pCurrent->m_bLightSourceApplied)
                            pCurrent->ReAttachVisualEffect();
                    }
                    else if (pCurrent->m_bLightSourceApplied &&
                             !pCurrent->m_bVisualEffectStopped)
                        pCurrent->StopVisualEffect(FALSE);
                }
                else if (!pCurrent->m_bLightSourceApplied)
                    pCurrent->ReAttachVisualEffect();
            }
            else if (pCurrent->m_bLightSourceApplied)
                pCurrent->DetachVisualEffect();
        }
        pCurrent = m_lstVisualEffects.GetNext(pPosition);
    }
}
// PC 0x0063F340  Xbox 0x000998D0
void CSWCObject::SetPosition(const Vector& vPosition)
{
    m_vPosition = vPosition;
    if (RenderPosition && AsSWCCreature() != NULL)
    {

    }

    if (m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
        m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
        m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {

        BOOL bCanFade = TRUE;
        if (m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pServerPlaceable =
                AsSWCPlaceable()->GetServerPlaceable();
            if (pServerPlaceable != NULL && pServerPlaceable->m_bIsBodyBag &&
                !pServerPlaceable->m_bIsBodyBagVisible)
            {
                bCanFade = FALSE;
            }
        }
        if (bCanFade && m_pArea != NULL &&
            m_pArea->GetObjectsAtPositionVisible(vPosition))
        {
            SetFadeState(CSWCObject::FADE_STATE_VISIBLE);
            SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, FALSE, 0, 0);
        }
    }

    if (m_pAnimBase != NULL && !m_bOutOfPlace)
    {
        m_pAnimBase->SetPosition(vPosition);
    }
    UpdateWalkMesh();
}
// PC 0x0063F400  Xbox 0x00099990
BOOL CSWCObject::DeleteVisualEffect(unsigned short nEffect)
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    while (pPosition != NULL)
    {
        if (pEffect->m_nVisualEffect == nEffect &&
            !pEffect->m_bVisualEffectDone)
        {
            DetachVisualEffectsMatchingHardCodedClass(pEffect);
            pEffect->StopVisualEffect(TRUE);
            ActivateHardCodedVisualWithHighestPriority(
                pEffect->GetHardCodedEffectClass(), NULL);
            return TRUE;
        }
        pEffect = m_lstVisualEffects.GetNext(pPosition);
    }
    return FALSE;
}
// PC 0x0063F490  Xbox 0x00099A20
void CSWCObject::UpdateVisualEffectsList()
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    while (pEffect != NULL)
    {
        pEffect->Update(m_nTimeDelta);
        ActivateHardCodedVisualWithHighestPriority(
            pEffect->GetHardCodedEffectClass(), NULL);
        if (pEffect->IsDone())
        {
            if (pEffect->m_bPlayDurationAnimation == 0)
            {
                DetachVisualEffectsMatchingHardCodedClass(pEffect);
                ActivateHardCodedVisualWithHighestPriority(
                    pEffect->GetHardCodedEffectClass(), NULL);
            }
            CExoLinkedListNode* pNextPosition = pPosition;
            CSWCVisualEffectOnObject* pNextEffect =
                m_lstVisualEffects.GetNext(pNextPosition);
            m_lstVisualEffects.Remove(pPosition);
            pEffect->UnloadVisualEffect();
            delete pEffect;
            pEffect = pNextEffect;
            pPosition = pNextPosition;
        }
        else
        {
            pEffect = m_lstVisualEffects.GetNext(pPosition);
        }
    }
}
// PC 0x0063F570  Xbox 0x00099B00
void CSWCObject::SetArea(CSWCArea* pArea)
{
    CSWCArea* pOldArea = m_pArea;

    if (pOldArea != pArea)
    {
        if (pOldArea != NULL)
        {
            pOldArea->m_lstObjectIds.Remove(m_nId);
        }
        if (pArea != NULL)
        {
            pArea->m_lstObjectIds.AddUnique(m_nId);
            SetObjectVisibilityOnSetArea(pArea);
        }
    }
    m_pArea = pArea;
}
// PC 0x0063DD50  Xbox 0x00098220
void CSWCObject::DetachVisualEffectsMatchingHardCodedClass(
    CSWCVisualEffectOnObject* pNewEffect)
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetTailPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetTail();
    while (pPosition != NULL)
    {
        if (pNewEffect->GetHardCodedEffectClass() !=
                CSWCVisualEffectOnObject::HARDCODED_EFFECT_BEAM &&
            pNewEffect->GetHardCodedEffectClass() ==
                pEffect->GetHardCodedEffectClass() &&
            pNewEffect != pEffect &&
            pEffect->m_nPriority != 0 &&
            !pEffect->m_bVisualEffectDone)
        {
            if (pEffect->m_bLightSourceApplied)
            {
                pEffect->DetachVisualEffect();
            }
            return;
        }
        pEffect = m_lstVisualEffects.GetPrev(pPosition);
    }
}
// PC 0x0063DDF0  Xbox 0x000982C0
BOOL CSWCObject::HasVisualEffectApplied(unsigned long nEffect)
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetTailPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetTail();
    while (pPosition != NULL)
    {
        if (pEffect->m_nVisualEffect == nEffect)
        {
            return TRUE;
        }
        pEffect = m_lstVisualEffects.GetPrev(pPosition);
    }
    return FALSE;
}
// PC 0x0063DE50  Xbox 0x00098320
float CSWCObject::GetVisualEffectAlpha()
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetTailPos();

    const unsigned char nNoPriority = 255;
    unsigned char nPriority = nNoPriority;
    float fAlpha = -1.0f;
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetTail();

    while (pPosition != NULL)
    {
        if (pEffect->GetHardCodedEffectClass() ==
                CSWCVisualEffectOnObject::HARDCODED_EFFECT_ALPHA &&
            !pEffect->m_bVisualEffectDone &&
            pEffect->m_bLightSourceApplied &&
            pEffect->m_nPriority < nPriority)
        {
            fAlpha = pEffect->m_fAlpha;
            nPriority = pEffect->m_nPriority;
        }
        pEffect = m_lstVisualEffects.GetPrev(pPosition);
    }
    return fAlpha;
}
// PC 0x0063DEE0  Xbox 0x000983B0
float CSWCObject::GetFinalFadeAlpha()
{
    BOOL bCheckFade = TRUE;
    if (bCheckFade) {} else goto visible;
    if (AsSWCCreature() != NULL)
    {
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        if (pPlayer == NULL)
            goto visible;
        for (int i = 0; i < pPlayer->m_lstVisibilityList.num; i++)
        {
            if (pPlayer->m_lstVisibilityList[i]->m_oidObject == m_nId)
                return 1.0f;
        }
    }
check:
    if (m_nDesiredFadeState != FADE_STATE_VISIBLE)
        return 0.0f;
visible:
    {
        BOOL bVisible = TRUE;
        float fAlpha = GetVisualEffectAlpha();
        if (bVisible)
        {
            if (fAlpha != -1.0f)
                return fAlpha;
            return 1.0f;
        }
        goto check;
    }
}
// PC 0x0063DF60  Xbox 0x00098470
BOOL CSWCObject::FadeObject()
{
    if (m_nFadeState != m_nDesiredFadeState)
    {
        unsigned long nTimeDelta =
            g_pAppManager->GetClientExoApp()->GetWorldTimer()->
                GetSnapshotTimeDifference() / 1000;

        if (m_nDesiredFadeState == FADE_STATE_VISIBLE)
        {
            if (m_fFadeAlpha >= GetFinalFadeAlpha())
            {
                m_fFadeAlpha = GetFinalFadeAlpha();
                m_nFadeState = FADE_STATE_VISIBLE;
            }
            else
            {
                m_fFadeAlpha += nTimeDelta / 2000.0f;
                m_nFadeState = FADE_STATE_FADING_IN;
            }
        }
        else if (m_nDesiredFadeState == FADE_STATE_HIDDEN)
        {
            if (m_nFadeDuration != 0)
            {
                unsigned long nDay, nTime, nElapsedDay, nElapsedTime;
                g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
                    &nDay, &nTime);
                g_pAppManager->GetClientExoApp()->GetWorldTimer()->SubtractWorldTimes(
                    nDay, nTime, m_nFadeStartDay, m_nFadeStartTime,
                    &nElapsedDay, &nElapsedTime);
                if (nElapsedTime <= m_nFadeDuration)
                {
                    return FALSE;
                }
            }

            CSWCCreature* pCreature = AsSWCCreature();
            if (pCreature != NULL && pCreature->m_bInParty)
            {
                pCreature->SetInParty(FALSE);
            }
            if (m_fFadeAlpha <= GetFinalFadeAlpha())
            {
                m_fFadeAlpha = GetFinalFadeAlpha();
                m_nFadeState = FADE_STATE_HIDDEN;
                if (m_bFadeFlag)
                {
                    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
                        &m_nFadeStartDay, &m_nFadeStartTime);
                    GetAnimationBase()->AttachToScene(NULL);
                }
                pCreature = AsSWCCreature();
                if (pCreature != NULL && pCreature->m_bInParty)
                {
                    pCreature->SetInParty(FALSE);
                }
            }
            else
            {
                m_fFadeAlpha -= nTimeDelta / 2000.0f;
                m_nFadeState = FADE_STATE_FADING_OUT;
            }
        }

        if (m_fFadeAlpha < 0.0f)
        {
            m_fFadeAlpha = 0.0f;
        }
        else if (m_fFadeAlpha > 1.0f)
        {
            m_fFadeAlpha = 1.0f;
        }
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->SetAlpha(m_fFadeAlpha, CSWCAnimBase::MODEL_SLOT_MAIN);
        }
    }
    else if (m_bFadeFlag)
    {
        unsigned long nDay, nTime, nElapsedDay, nElapsedTime;
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
            &nDay, &nTime);
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->SubtractWorldTimes(
            nDay, nTime, m_nFadeStartDay, m_nFadeStartTime,
            &nElapsedDay, &nElapsedTime);
        if (nElapsedTime >= m_nFadeDelay + m_nFadeDuration)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x0063E220  Xbox 0x00098720
void CSWCObject::SetFadeState(unsigned char nState)
{
    if (this == NULL || m_bFadeLocked != TRUE)
    {
        m_nFadeState = nState;
        unsigned char nShadowMode = g_pAppManager->GetClientExoApp()
            ->GetClientOptions()->m_nObjectShadowMode;
        if (nState == FADE_STATE_VISIBLE)
        {
            if (m_pAnimBase != NULL)
            {
                if (nShadowMode == CClientOptions::OBJECT_SHADOWS_ALL)
                {
                    TurnOnShadows();
                    HideShadowBlob();
                }
                else if (nShadowMode == CClientOptions::OBJECT_SHADOWS_PLAYER)
                {
                    OBJECT_ID oidObject = m_nId;
                    if (oidObject == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        TurnOnShadows();
                        HideShadowBlob();
                    }
                    else
                    {
                        TurnOffShadows();
                        ShowShadowBlob();
                    }
                }
                else
                {
                    TurnOffShadows();
                    ShowShadowBlob();
                }
            }
            m_bShadowsVisible = TRUE;
            m_nDesiredFadeState = FADE_STATE_VISIBLE;
            m_fFadeAlpha = GetFinalFadeAlpha();
        }
        else
        {
            if (m_pAnimBase != NULL)
            {
                if (nShadowMode == CClientOptions::OBJECT_SHADOWS_ALL)
                {
                    TurnOffShadows();
                    HideShadowBlob();
                }
                else if (nShadowMode == CClientOptions::OBJECT_SHADOWS_PLAYER)
                {
                    OBJECT_ID oidObject = m_nId;
                    if (oidObject == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        TurnOffShadows();
                        HideShadowBlob();
                    }
                    else
                    {
                        TurnOffShadows();
                        HideShadowBlob();
                    }
                }
                else
                {
                    TurnOffShadows();
                    ShowShadowBlob();
                }
            }
            m_bShadowsVisible = FALSE;
            m_nDesiredFadeState = FADE_STATE_HIDDEN;
            m_fFadeAlpha = GetFinalFadeAlpha();
        }
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->SetAlpha(m_fFadeAlpha, CSWCAnimBase::MODEL_SLOT_MAIN);
        }
    }
}
// PC 0x0063E350  Xbox 0x00098850
void CSWCObject::SetObjectVisibilityOnSetArea(CSWCArea* pArea)
{
    Vector vPosition;

    if (m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
        m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
        m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        if (m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pServerPlaceable =
                AsSWCPlaceable()->GetServerPlaceable();
            if (pServerPlaceable != NULL && pServerPlaceable->m_bIsBodyBag &&
                !pServerPlaceable->m_bIsBodyBagVisible)
            {
                return;
            }
        }

        vPosition = m_vPosition;
        if (!equal(m_vPosition, Vector(0.0f, 0.0f, 0.0f)) &&
            pArea->GetObjectsAtPositionVisible(vPosition))
        {
            SetFadeState(FADE_STATE_VISIBLE);
            SetDesiredFadeState(FADE_STATE_VISIBLE, FALSE, 0, 0);
        }
        else
        {
            SetFadeState(FADE_STATE_HIDDEN);
            SetDesiredFadeState(FADE_STATE_HIDDEN, FALSE, 0, 0);
        }
    }
}
// PC 0x0063E450  Xbox 0x00098950
void CSWCObject::DetachVisualEffects()
{
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    for (CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
         pPosition != NULL; pEffect = m_lstVisualEffects.GetNext(pPosition))
    {
        if (!pEffect->m_bVisualEffectDone &&
            pEffect->m_bVisualEffectShown)
        {
            pEffect->DetachVisualEffect();
        }
    }
}
// PC 0x0063E4B0  Xbox 0x000989B0
void CSWCObject::ReAttachVisualEffects()
{
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();
    for (CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
         pPosition != NULL; pEffect = m_lstVisualEffects.GetNext(pPosition))
    {
        if (!pEffect->m_bVisualEffectDone &&
            pEffect->m_bVisualEffectShown)
        {
            pEffect->ReAttachVisualEffect();
        }
    }
}
// PC 0x0063E510  Xbox 0x00098A10
void QueuedCallbackFunction(CAurObject* pObject, char* sEvent, void* pUserData)
{
    ((CSWCObject*)pUserData)->QueuedCallback(pObject, sEvent);
}
// PC 0x0063D330  Xbox 0x00097740
void CSWCObject::QueuedCallback(CAurObject* pObject, char* sEvent)
{
    char sDone[64];
    if (m_nQueuedAnimation != 0)
    {
        if (strnicmp(sEvent, "DONE", 4) == 0)
        {
            sprintf(sDone, "done%s",
                    m_pAnimBase->GetAnimationName(m_nCurrentAnimation).CStr());
            if (stricmp(sEvent, sDone) == 0)
            {
                m_nCurrentAnimation = m_nQueuedAnimation;
                m_nQueuedAnimation = 0;
            }
        }
    }
}

// Dead code: not in the PC executable
BOOL CSWCObject::RemoveAnimation(unsigned short nAnimation)
{
    return FALSE;
}
// PC 0x0063D3F0  Xbox 0x00097840
void CSWCObject::ClientServerSyncHandler_Animation(int nAnimation, float fSpeed)
{
    m_fAnimationSpeed = fSpeed;
    if (nAnimation != m_nCurrentAnimation)
    {
        if (AnimationFireAndForget(nAnimation))
        {
            AddFireForgetAnimation(nAnimation, NULL);
        }
        else
        {
            SetAnimation(nAnimation, 0, 0);
        }
    }
}
// PC 0x0063D440  Xbox 0x00097890
BOOL CSWCObject::EnableBumpedOutShell(CResRef cShell, float fThickness)
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->EnableBumpedOutShell(cShell, fThickness);
}
// PC 0x0063D460  Xbox 0x000978C0
BOOL CSWCObject::DisableBumpedOutShell()
{
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }
    return m_pAnimBase->DisableBumpedOutShell();
}

// Dead code: not in the PC executable
BOOL CSWCObject::SetMotionBlur(BOOL bMotionBlur)
{
    if (m_pAnimBase != NULL)
    {
        return m_pAnimBase->SetMotionBlur(bMotionBlur);
    }
    return FALSE;
}
// PC 0x0063D470  Xbox 0x000978E0
void CSWCObject::ClearAllActions()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID nServerId = pServerExoApp->ClientToServerObjectId(m_nId);
    pServerExoApp->ClearAllActions(nServerId);
}
// PC 0x0063D490  Xbox 0x00097900
void CSWCObject::ClearAllQueuedCombatActions()
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID nServerId = pServerExoApp->ClientToServerObjectId(m_nId);
    pServerExoApp->ClearAllQueuedCombatActions(nServerId);
}
// PC 0x0063D4B0  Xbox 0x00097920
CSWSObject* CSWCObject::GetServerObject()
{
    if (m_pServerObject == NULL)
    {
        if (m_bFadeLocked)
        {
            return NULL;
        }
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp == NULL)
        {
            return NULL;
        }
        OBJECT_ID nServerId = m_nId;
        nServerId = pServerExoApp->ClientToServerObjectId(nServerId);
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CGameObject* pObject = pServerExoApp->GetGameObject(nServerId);
        if (pObject != NULL)
        {
            m_pServerObject = pObject->AsSWSObject();
            if (m_pServerObject != NULL)
            {
                m_pServerObject->AttachmentFromClientObject(this);
            }
        }
    }
    return m_pServerObject;
}
// PC 0x0063D520  Xbox 0x00097990
void CSWCObject::AttachmentFromServerObject(CSWSObject* pServerObject)
{
    m_pServerObject = pServerObject;
}
// PC 0x0063D530  Xbox 0x000979A0
void CSWCObject::DetachFromServerObject()
{
    m_pServerObject = NULL;
}

// Dead code: not in the PC executable
Vector CSWCObject::GetCutsceneDummyPosition()
{
    if (m_pAnimBase != NULL)
    {
        return m_pAnimBase->GetCutsceneDummyPosition();
    }
    return Vector(0.0f, 0.0f, 0.0f);
}
// PC 0x0063D540  Xbox 0x000979B0
void CSWCObject::EnableDistortion()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->EnableDistortion();
    }
}
// PC 0x0063D550  Xbox 0x000979D0
void CSWCObject::DisableDistortion()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->DisableDistortion();
    }
}
// PC 0x0063D560  Xbox 0x000979F0
unsigned char CSWCObject::GetReticlePoint(Vector& vPoint)
{
    int nResult = RETICLE_POINT_UNAVAILABLE;
    if (m_pAnimBase != NULL)
    {
        CAurObject* pModel = m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
        if (pModel != NULL)
        {
            Quaternion qOrientation;
            Part* pHook = pModel->GetPart("lookathook");
            if (pHook != NULL)
            {
                pHook->GetWorld(vPoint, qOrientation);
                CAurCamera* pCamera =
                    g_pAppManager->GetClientExoApp()->GetModuleCamera();
                Vector vView = -pCamera->GetOrientation().zdir();

                if (vView * vPoint > vView * pCamera->GetPosition())
                {
                    nResult = RETICLE_POINT_IN_FRONT;
                }
                else
                {
                    nResult = RETICLE_POINT_BEHIND;
                }

                vPoint = pCamera->MapToScreen(vPoint, true);
                vPoint.m_fX *=
                    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
                vPoint.m_fY *=
                    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;
                return nResult;
            }
        }

        nResult = m_pAnimBase->GetCenterPoint(vPoint);
    }
    return nResult;
}
// PC 0x0063D700  Xbox 0x00097C20
void CSWCObject::AcquireAnimationBase(CSWCObject* pSource)
{
    if (pSource != NULL)
    {
        if (m_pAnimBase != NULL)
        {
            delete m_pAnimBase;
        }
        if (pSource->AsSWCCreature() != NULL)
        {
            pSource->AsSWCCreature()->UnRegisterCallbacks();
        }
        m_pAnimBase = pSource->m_pAnimBase;
        pSource->m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT)
            ->SetExternalData(this);
        pSource->m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT)
            ->SetExternalDataType(m_nObjectType);
        pSource->m_pAnimBase = NULL;
    }
}

#ifndef _XBOX
float CSWCObject::GetStickyMouseThreshhold()  // PC 0x0063D780
{
    float fHeight = g_nScreenHeight * 0.1f;
    float fWidth = g_nScreenWidth * 0.1f;
    return fWidth * fWidth + fHeight * fHeight;
}
#endif

// Dead code: not in the PC executable
// Xbox 0x00098A30
void CSWCObject::MenuActionUseSecuritySpike(OBJECT_ID oidItem, CSWCCreature* pCreature)
{
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions();
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerInput_UnlockObject(m_nId, oidItem & ~OBJECT_LISTTYPE_MASK);
}

#ifdef _XBOX
#include "aurconsole.h"
ConsoleFunc ConVRenderPosition("RenderPosition", &RenderPosition);
#endif
