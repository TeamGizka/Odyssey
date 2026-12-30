#include "../Math3D/ssevector.h"
#include "aurora.h"
#include "aurtexman.h"
#include "aurmodel.h"
#include "aurrenderdx.h"
#include "aurscene.h"
#include "aurparse.h"
#include "aurconsole.h"
#include "aurbehavior.h"
#include "aurwindmanager.h"
#include "partcollision.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MIN_CLOTH_ANIMATION_SPEED 0.001f
#define CLAMP(value, low, high) ((value) < (low) ? (low) : ((value) > (high) ? (high) : (value)))
#define AURANIM_DEBUG 0

#pragma inline_recursion(on)
#pragma inline_depth(10)

unsigned char* g_pAnimTexData = NULL;
int AnimRun::m_AnimFlags = 0;
AnimRun* AnimRun::m_pTraceRun = NULL;
float AnimRun::m_AnimLength = 0;
float* pdanglybonecolliderscmpDistances = NULL;
bool g_bPlayAnimationNullCalled = false;
extern char* g_sConsoleBuffer;
extern List<Gob*> gobs;


const int enablegobanimations = 1;
const float CLOTH_MINIMUM_SCALE = 0.5f;
extern const int clothdynamicbbox = 1;
const float CLOTH_WIND_SCALE = 3.5f;
const float CLOTH_MAXIMUM_TIME_STEP = 0.04f;
const float DANGLY_BONE_DRAG = 10.0f;
const float DANGLY_BONE_MAXIMUM_DRAG = 50.0f;
const float DANGLY_BONE_COLLISION_PUSH = 0.5f;
const float DANGLY_BONE_SLIDE_PUSH = 0.2f;
const float DANGLY_BONE_INTERPOLATE_TIME = 0.3f;
const float DANGLY_BONE_MAXIMUM_SPEED = 100.0f;
const float DANGLY_BONE_MAXIMUM_ACCELERATION = 100.0f;
const float DANGLY_BONE_INERTIA = 0.2f;
const float DANGLY_BONE_SLIDE_FRICTION = 0.9f;
const float DANGLY_BONE_WIND_SCALE = 1.0f;
// The way out of a collision volume: turn in steps of five degrees, then halve the last step down to a tenth of a degree
const float DANGLY_BONE_COLLISION_ANGLE_STEP = 0.08726646f;
const float DANGLY_BONE_COLLISION_ANGLE_TOLERANCE = 0.0017453292f;
const float DANGLY_BONE_COLLISION_ANGLE_DIVISOR = 2.0f;
float position_scale_factor = 1.0f;
float animatehierarchylodfar = 24.0f;
float danglybonelodfar = 24.0f;
float windupdatelodfar = 24.0f;

CustomAnimation::CustomAnimation()
{
    m_pTree = NULL;
    m_pOutOfOrderRun = NULL;
    m_bDeactivated = false;
}

// PC 0x00602B30
CustomAnimation::~CustomAnimation()
{
    if (m_pTree != 0)
    {
        delete m_pTree;
    }
}

// PC 0x005FF880
Quaternion Interpolate(const Quaternion& qFirst, const Quaternion& qSecond, float fPosition)
{
    return slerp(qFirst, qSecond, fPosition);
}

// PC 0x005FF8C0
Vector PartCloth::GetFaceNormal(const Vector& vSecond, const Vector& vThird, const Vector& vFirst)
{
    Vector vFirstEdge;
    vFirstEdge = vSecond - vFirst;
    Vector vSecondEdge;
    vSecondEdge = vThird - vFirst;
    Vector vNormal;
    vNormal = cross(vFirstEdge, vSecondEdge);
    return vNormal;
}

// PC 0x006082D0
Animation::~Animation()
{
    if (m_nType != 0)
    {
        m_nType = 0;
        if (m_lEvents.m_nCount != 0)
        {
            m_lEvents.SetSize(0);
        }
    }
}

// PC 0x0060C3B0
LookAtAnimation::LookAtAnimation(CAurObject* pTarget, Part* pPart, Gob* pGob,
                                 Part* pHeadPart, float fHorizontalLimit,
                                 float fVerticalLimit, float fDuration,
                                 float fMaxDelta)
    : m_pTarget()
{
    m_pTarget = pTarget;
    m_pPart = pPart;
    m_pGob = pGob;
    m_pHeadPart = pHeadPart;
    m_fYawLimit = (fHorizontalLimit < 0.0f ? -fHorizontalLimit : fHorizontalLimit) < LOOKAT_MAX_ANGLE_DEGREES
        ? (fHorizontalLimit < 0.0f ? -fHorizontalLimit : fHorizontalLimit) : LOOKAT_MAX_ANGLE_DEGREES;
    m_fPitchLimit = (fVerticalLimit < 0.0f ? -fVerticalLimit : fVerticalLimit) < LOOKAT_MAX_ANGLE_DEGREES
        ? (fVerticalLimit < 0.0f ? -fVerticalLimit : fVerticalLimit) : LOOKAT_MAX_ANGLE_DEGREES;
    m_fDuration = fDuration < 0.0f ? -fDuration : fDuration;
    m_fMaxDistance = fMaxDelta < 0.0f ? -fMaxDelta : fMaxDelta;
    m_pEndOrientation = NULL;
    m_pStartOrientation = NULL;
    m_bRestoringOrientation = false;
    BuildAnimation();
}

// PC 0x0060DA10
LookAtAnimation::~LookAtAnimation()
{
    if (m_pOutOfOrderRun != 0)
    {
        int nIndex = m_pGob->m_lstAnimRuns.m_nCount;
        while (nIndex != 0)
        {
            if (m_pGob->m_lstAnimRuns[--nIndex] == m_pOutOfOrderRun)
            {
                m_pGob->m_lstAnimRuns.DelIndex(nIndex);
            }
        }
        DeleteAnimRun(m_pOutOfOrderRun);
    }
}

// PC 0x005FF970
bool LookAtAnimation::IsActive()
{
    return m_pOutOfOrderRun != NULL && m_pOutOfOrderRun->m_nState != AnimRun::STATE_DONE;
}

// PC 0x005FF990
void LookAtAnimation::Deactivate()
{
    m_bDeactivated = true;
}

// PC 0x00602B50
void LookAtAnimation::Control()
{
    if (m_pTarget == 0)
    {
        Deactivate();
    }
    if (m_pTarget != 0)
    {
        Gob* pTarget = (Gob*)(CAurObject*)m_pTarget;
        const Vector& vPosition = pTarget->m_vPosition;
        Vector vDistance = m_pGob->m_vPosition - vPosition;
        if (vDistance * vDistance > m_fMaxDistance * m_fMaxDistance)
        {
            Deactivate();
        }
    }
    if (!m_bDeactivated)
    {
        Quaternion& qLocal = m_pHeadPart->m_qOrientation;
        Quaternion qTarget;
        Vector vTarget;
        Quaternion qHead;
        Vector vHead;
        Vector vDirection;
        Vector vDelta;
        MdlNode* pNode = m_pHeadPart->m_pMdlNode;
        Quaternion qLook;
        m_pHeadPart->GetWorld(vHead, qHead);
        m_pPart->GetWorld(vTarget, qTarget);
        qLook = qHead * -qLocal;
        qLook = qLook * pNode->m_qOrientation;
        vDelta = vTarget - vHead;
        vDirection = -qLook * vDelta;
        float fYaw = Yaw(vDirection);
        float fPitch = Pitch(vDirection);
        fYaw = CLAMP(fYaw, -m_fYawLimit, m_fYawLimit);
        fPitch = CLAMP(fPitch, -m_fPitchLimit, m_fPitchLimit);
        Quaternion qRotation;
        qRotation = YawPitchRoll(fYaw, fPitch, 0.0f);
        qRotation = pNode->m_qOrientation * qRotation;
        m_pStartOrientation[0] = qLocal.m_fX;
        m_pStartOrientation[1] = qLocal.m_fY;
        m_pStartOrientation[2] = qLocal.m_fZ;
        m_pStartOrientation[3] = qLocal.m_fW;
        m_pEndOrientation[0] = qRotation.m_fX;
        m_pEndOrientation[1] = qRotation.m_fY;
        m_pEndOrientation[2] = qRotation.m_fZ;
        m_pEndOrientation[3] = qRotation.m_fW;
        m_pOutOfOrderRun->m_fPreviousTime = 0.0f;
        m_pOutOfOrderRun->m_fTime = 0.0f;
        m_pOutOfOrderRun->m_fBlendWeight = 1.0f;
        m_pOutOfOrderRun->m_nState = AnimRun::STATE_PLAYING;
    }
    else if (!m_bRestoringOrientation)
    {
        m_bRestoringOrientation = true;
        Quaternion& qLocal = m_pHeadPart->m_qOrientation;
        m_pStartOrientation[0] = qLocal.m_fX;
        m_pStartOrientation[1] = qLocal.m_fY;
        m_pStartOrientation[2] = qLocal.m_fZ;
        m_pStartOrientation[3] = qLocal.m_fW;
        m_pEndOrientation[0] = qLocal.m_fX;
        m_pEndOrientation[1] = qLocal.m_fY;
        m_pEndOrientation[2] = qLocal.m_fZ;
        m_pEndOrientation[3] = qLocal.m_fW;
        m_pOutOfOrderRun->m_fPreviousTime = 0.0f;
        m_pOutOfOrderRun->m_fTime = 0.0f;
        m_pOutOfOrderRun->m_nFlags = AnimRun::FLAG_SUPPRESS_KEY_REPORTS | AnimRun::FLAG_CURRENT_ANIMATION_PENDING;
        m_pOutOfOrderRun->StartFadingOut();
        ((Animation*)m_pTree)->m_fLength = 0.0f;
    }
}

// PC 0x0060B600
void LookAtAnimation::BuildAnimation()
{
    m_pTree = new Animation("LookAtAnimation");
    MdlNodeAnim* pLooking = new MdlNodeAnim("looking");
    pLooking->m_nNodeID = m_pHeadPart->m_pMdlNode->m_nNodeID;
    MdlNode* pRoot = pLooking;
    Part* pPart = m_pHeadPart;
    while (pPart->m_pParent != NULL)
    {
        MdlNodeAnim* pParent = new MdlNodeAnim("lookingParent");
        pParent->m_lChildren.Add(pRoot);
        pParent->m_nNodeID = pPart->m_pParent->m_pMdlNode->m_nNodeID;
        pRoot->m_pParentNode = pParent;
        pRoot->m_pModel = m_pTree;
        pRoot = pParent;
        pPart = pPart->m_pParent;
    }
    pRoot->m_pParentNode = NULL;
    pRoot->m_pModel = m_pTree;
    m_pTree->m_pRootNode = pRoot;

    pLooking->m_lControllers.SetSize(1);
    GenericController& cController = pLooking->m_lControllers[0];
    cController.m_nKeyIndex = pLooking->m_lControllerKeys.GetSize();
    pLooking->m_lControllerKeys.SetSize(pLooking->m_lControllerKeys.GetSize() + 2);
    pLooking->m_lControllerKeys[cController.m_nKeyIndex] = 0;
    pLooking->m_lControllerKeys[cController.m_nKeyIndex + 1] = (unsigned short)(LOOKAT_KEY_END_TIME * ANIMATION_KEY_TIME_SCALE);
    cController.m_nColumnIndex = pLooking->m_lControllerData.GetSize();
    pLooking->m_lControllerData.SetSize(pLooking->m_lControllerData.GetSize() + 8);
    pLooking->m_lControllerData[cController.m_nColumnIndex] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 1] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 2] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 3] = 1.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 4] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 5] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 6] = 0.0f;
    pLooking->m_lControllerData[cController.m_nColumnIndex + 7] = 1.0f;
    cController.m_nValueFormat = GenericController::VALUE_TYPE_QUATERNION;
    cController.m_nRows = 2;
    cController.m_nOffset = GenericController::OFFSET_ORIENTATION;
    cController.m_nNumKeys = GenericController::NODE_OFFSET_NONE;
    m_pStartOrientation = &pLooking->m_lControllerData[cController.m_nColumnIndex];
    m_pEndOrientation = &pLooking->m_lControllerData[cController.m_nColumnIndex + 4];
    ((Animation*)m_pTree)->m_fLength = m_fDuration;
    ((Animation*)m_pTree)->m_fTransitionTime = m_fDuration;
}

// PC 0x0060C500
void Gob::PlayOutOfOrderAnimation(char* sName, float* pfWeights, float* pfTimes, int nCount, float fLength)
{
    Animation* pAnimation = FindAnimation(this, sName, NULL);
    if (pAnimation == NULL)
    {
        return;
    }

    AnimRun* pRun = new OOAnimRun(pAnimation, pfWeights, pfTimes, nCount, fLength);
    pRun->m_fTime = 0.0f;
    pRun->m_fBlendWeight = 0.0f;
    pRun->m_fTransitionTime = pAnimation->m_fTransitionTime;
    pRun->m_nFlags = AnimRun::FLAG_OUT_OF_ORDER | AnimRun::FLAG_CURRENT_ANIMATION_PENDING | AnimRun::FLAG_SUPPRESS_KEY_REPORTS;
    pRun->m_nState = AnimRun::STATE_FADING_IN;
    m_lstAnimRuns.Insert(pRun, 0);
}

// PC 0x00603200
int Gob::StopOutOfOrderAnimation(char* sName)
{
    int nCount = m_lstAnimRuns.GetSize();
    int nIndex;

    if (nCount <= 0)
    {
        return 0;
    }

    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        AnimRun* pRun = m_lstAnimRuns[nIndex];
        if (pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER)
        {
            return PlayAnimation(sName, 1.0f, ANIMATION_FLAG_STOP_OUT_OF_ORDER, 0.0f, -1.0f, NULL);
        }
    }

    return nIndex;
}

// PC 0x0060C5D0
void Gob::PlayWeightedOutOfOrderAnimation(char* sName, float* pfWeights, unsigned char* pnParts, float* pfTimes, int nCount, float fLength, int nStride)
{
    Animation* pAnimation = FindAnimation(this, sName, NULL);
    if (pAnimation == NULL)
    {
        return;
    }

    AnimRun* pRun = new WeightedOOAnimRun(pAnimation, pfWeights, pnParts, pfTimes, nCount, fLength, nStride,
                                          GetEmotionalState(), GetPreviousEmotionalState());
    pRun->m_fTime = 0.0f;
    pRun->m_fBlendWeight = 0.0f;
    pRun->m_fTransitionTime = pAnimation->m_fTransitionTime;
    pRun->m_nFlags = AnimRun::FLAG_OUT_OF_ORDER | AnimRun::FLAG_CURRENT_ANIMATION_PENDING | AnimRun::FLAG_SUPPRESS_KEY_REPORTS;
    pRun->m_nState = AnimRun::STATE_FADING_IN;
    m_lstAnimRuns.Insert(pRun, 0);
}

char* setgobemotionalstate(char* sArguments)
{
    char sName[64];
    int nState;

    if (sscanf(sArguments, "%s%d", sName, &nState) < 2)
    {
        return "incorrect parameters  usage: setgobemotionalstate GobName State\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "could not find gob";
    }
    pGob->SetEmotionalState(nState);
    return "Success";
}

// PC 0x0060DB00
void Gob::BeginLookAtAnimate(CAurObject* pTarget, char* sTargetPart, char* sHeadPart, float fHorizontalLimit,
                             float fVerticalLimit, float fDuration, float fMaxDelta)
{
    Part* pTargetPart = FindPart(((Gob*)pTarget)->m_pRootPart, sTargetPart);
    Part* pHeadPart = FindPart(m_pRootPart, sHeadPart);
    if (pTargetPart == NULL || pHeadPart == NULL)
    {
        EndLookAtAnimate();
        return;
    }

    if (m_pLookAtAnimation != NULL)
    {
        AnimRun* pRun = m_pLookAtAnimation->m_pOutOfOrderRun;
        if (pRun != NULL)
        {
            m_lstAnimRuns.RemoveAny(pRun);
            SafePointer<CAurObject> pThis(this);
            LookAtAnimation* pLookAtAnimation = m_pLookAtAnimation;
            pLookAtAnimation->m_pOutOfOrderRun = NULL;
            DeleteAnimRun(pRun, false);
            if (pThis == 0)
            {
                return;
            }
        }
        delete m_pLookAtAnimation;
        m_pLookAtAnimation = NULL;
    }

    m_pLookAtAnimation = new LookAtAnimation(pTarget, pTargetPart, this, pHeadPart, fHorizontalLimit, fVerticalLimit,
                                             fDuration, fMaxDelta);
    Animation* pAnimation = (Animation*)m_pLookAtAnimation->m_pTree;
    AnimRun* pRun = new AnimRun(pAnimation);
    pRun->m_fTime = 0.0f;
    pRun->m_fBlendWeight = 0.0f;
    pRun->m_fTransitionTime = pAnimation->m_fTransitionTime;
    pRun->m_nFlags = AnimRun::FLAG_CURRENT_ANIMATION_PENDING;
    pRun->m_nState = AnimRun::STATE_PLAYING;
    m_lstAnimRuns.Insert(pRun, 0);
    m_pLookAtAnimation->m_pOutOfOrderRun = pRun;
}

// PC 0x005FF9A0
void Gob::EndLookAtAnimate()
{
    if (m_pLookAtAnimation != NULL)
    {
        m_pLookAtAnimation->Deactivate();
    }
}

char* beginlookatanimate(char* sArguments)
{
    char sLookingGob[32];
    char sLookingPart[32];
    char sLookAtGob[32];
    char sLookAtPart[32];

    if (sscanf(sArguments, "%s %s %s %s", sLookingGob, sLookingPart, sLookAtGob, sLookAtPart) != 4)
    {
        return "Usage: beginlookatanimate lookinggob lookingpart lookatgob lookatpart";
    }
    Gob* pLooking = FindGob(sLookingGob);
    if (pLooking == NULL)
    {
        return "Cannot find looking gob.";
    }
    Gob* pLookAt = FindGob(sLookAtGob);
    if (pLookAt == NULL)
    {
        return "Cannot find lookat gob.";
    }
    pLooking->BeginLookAtAnimate(pLookAt, sLookAtPart, sLookingPart, 60.0f, 45.0f, 0.25f, 10.0f);
    return "success";
}

char* endlookatanimate(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Cannot find gob.";
    }
    pGob->EndLookAtAnimate();
    return "success";
}

int animnoloop(char* sArguments)
{
    return Gob::ANIMATION_FLAG_NO_LOOP;
}

int animqueue(char* sArguments)
{
    return Gob::ANIMATION_FLAG_QUEUE;
}

int animremove(char* sArguments)
{
    return Gob::ANIMATION_FLAG_STOP;
}

// PC 0x005FF9C0
void AnimationParseField(void* pAnimation, char* sField)
{
    ((Animation*)pAnimation)->InternalParseField(sField);
}

// PC 0x00608360
Animation::Animation(char* sName)
    : MaxTree(sName), m_lEvents(0)
{
    m_pBinaryData = NULL;
    m_nType = MAXTREE_ANIMATION_ID;
    m_bGobAnimation = false;
    m_bSensitive = false;
    m_sAnimRoot[0] = 0;
    m_fLength = 1.0f;
    m_fTransitionTime = 0.25f;
    m_pfnParseField = AnimationParseField;
}

// PC 0x0060B8A0
AnimRun::AnimRun(Animation* pAnimation)
{
    m_pAnimation = pAnimation;
    m_fSpeed = 1.0f;
    m_nFlags = 0;
    m_fTime = 0.0f;
    m_fPreviousTime = 0.0f;
    m_fBlendWeight = 1.0f;
    m_fTransitionTime = 0.0f;
    m_nState = STATE_NONE;
    m_fScale = 1.0f;
    m_fFadeTime = 0.0f;
}

// PC 0x005FF9D0
void AnimRun::StartFadingOut()
{
    switch (m_nState)
    {
    case STATE_FADING_IN:
        m_nState = STATE_FADING_OUT;
        break;
    case STATE_PLAYING:
        m_fBlendWeight = 1.0f;
        m_fFadeTime = 0.0f;
        m_nState = STATE_FADING_OUT;
        break;
    }
}

// PC 0x0060B8E0
AnimRun::~AnimRun()
{
    m_nState = STATE_DELETED;
}

// PC 0x0060B8F0
OOAnimRun::OOAnimRun(Animation* pAnimation, float* pKeyTimes, float* pValues, int nCount, float fBlendTime)
    : AnimRun(pAnimation)
{
    m_pDeltaValues = new float[nCount];
    m_pStartValues = new float[nCount];

    int i;
    for (i = 0; i < nCount; i++)
    {
        m_pDeltaValues[i] = pValues[i] * pAnimation->m_fLength;
        m_pStartValues[i] = pKeyTimes[i];
    }

    m_nNumValues = nCount;
    m_fBlendTime = fBlendTime;
}

// PC 0x0060BAB0
OOAnimRun::~OOAnimRun()
{
    delete[] m_pDeltaValues;
    delete[] m_pStartValues;
    m_pDeltaValues = 0;
    m_pStartValues = 0;
    m_nState = STATE_DELETED;
}

// PC 0x0060BB30
WeightedOOAnimRun::WeightedOOAnimRun(Animation* pAnimation, float* pfWeights, unsigned char* pnParts, float* pfTimes, int nCount, float fBlendTime, int nStride, int nEmotionalState, int nPreviousEmotionalState)
    : OOAnimRun(pAnimation, pfWeights, (float*)pnParts, nCount, fBlendTime)
{
    int nIndex;
    int nBytes = nCount * (nStride + 3);
    m_pnParts = new unsigned char[nBytes];
    for (nIndex = 0; nIndex < nBytes; ++nIndex)
    {
        m_pnParts[nIndex] = pnParts[nIndex];
    }
    m_pfTimes = new float[7 * nCount];
    for (nIndex = 0; nIndex < 7 * nCount; ++nIndex)
    {
        m_pfTimes[nIndex] = pfTimes[nIndex];
    }
    m_nStride = nStride;
    m_nEmotionalState = nEmotionalState;
    m_nPreviousEmotionalState = nPreviousEmotionalState;
}

// PC 0x0060BC20
WeightedOOAnimRun::~WeightedOOAnimRun()
{
    delete[] m_pnParts;
    delete[] m_pfTimes;
}

// PC 0x0060C6C0
void DeleteAnimRun(AnimRun* pRun)
{
    if (pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER)
    {
        if (((OOAnimRun*)pRun)->IsWeightedOOAnimRun())
        {
            delete (WeightedOOAnimRun*)pRun;
        }
        else
        {
            delete (OOAnimRun*)pRun;
        }
    }
    else
    {
        delete pRun;
    }
}

// PC 0x00603250
Animation* FindRegularAnimation(Model* pModel, char* sName, bool bSearchSupermodels)
{
    int nAnimation;
    for (nAnimation = 0; nAnimation < pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (stricmp(pModel->m_lAnimations[nAnimation]->m_sName, sName) == 0)
        {
            return pModel->m_lAnimations[nAnimation];
        }
    }

    if (pModel->m_pSupermodel != NULL && bSearchSupermodels)
    {
        Animation* pAnimation = FindRegularAnimation(pModel->m_pSupermodel, sName, true);
        if (pAnimation != NULL)
        {
            return pAnimation;
        }
    }

    char sDefault[] = "default";
    for (nAnimation = 0; nAnimation < pModel->m_lAnimations.m_nCount; ++nAnimation)
    {
        if (stricmp(pModel->m_lAnimations[nAnimation]->m_sName, sDefault) == 0)
        {
            return pModel->m_lAnimations[nAnimation];
        }
    }
    return NULL;
}

bool Gob::CheckEvent(float fTime, bool bForce)
{
    return true;
}

// PC 0x00603470
Animation* FindAnimation(Gob* pGob, char* sName, Model** ppModel)
{
    if (ppModel != NULL)
    {
        *ppModel = NULL;
    }
    if (sName == NULL)
    {
        return NULL;
    }

    int nAnimation;
    for (nAnimation = 0; nAnimation < pGob->m_pModel->m_lAnimations.GetSize(); ++nAnimation)
    {
        if (stricmp(pGob->m_pModel->m_lAnimations[nAnimation]->m_sName, sName) == 0)
        {
            return pGob->m_pModel->m_lAnimations[nAnimation];
        }
    }

    for (int nAddIn = 0; nAddIn < pGob->m_lstAddInAnimations.GetSize(); ++nAddIn)
    {
        Animation* pAnimation = FindRegularAnimation(pGob->m_lstAddInAnimations[nAddIn].m_pModel, sName, false);
        if (pAnimation != NULL)
        {
            if (ppModel != NULL)
            {
                *ppModel = pGob->m_lstAddInAnimations[nAddIn].m_pModel;
            }
            return pAnimation;
        }
    }

    if (pGob->m_pModel->m_pSupermodel != NULL)
    {
        Animation* pAnimation = FindRegularAnimation(pGob->m_pModel->m_pSupermodel, sName, true);
        if (pAnimation != NULL)
        {
            return pAnimation;
        }
    }

    char sDefault[] = "default";
    for (nAnimation = 0; nAnimation < pGob->m_pModel->m_lAnimations.GetSize(); ++nAnimation)
    {
        if (stricmp(pGob->m_pModel->m_lAnimations[nAnimation]->m_sName, sDefault) == 0)
        {
            return pGob->m_pModel->m_lAnimations[nAnimation];
        }
    }
    return NULL;
}

StringCallBack::StringCallBack()
{
    m_pCallBack = 0;
    m_sEvent[0] = 0;
    m_pData = NULL;
    m_fDelay = 10.0f;
    m_bRepeat = false;
    m_bPending = false;
}

StringCallBack::StringCallBack(void (*pCallBack)(CAurObject*, char*, void*, void*), char* sEvent, void* pData, float fDelay, bool bRepeat)
{
    m_pCallBack = pCallBack;
    if (sEvent == NULL)
    {
        sEvent = "";
    }
    strncpy(m_sEvent, sEvent, 31);
    m_pData = pData;
    m_fDelay = fDelay;
    m_bRepeat = bRepeat;
    m_bPending = false;
}

IDCallBack::IDCallBack()
{
    m_pCallBack = 0;
    m_nEvent = AURORA_EVENT_NONE;
    m_pData = NULL;
    m_fDelay = 10.0f;
    m_bRepeat = false;
}

IDCallBack::IDCallBack(void (*pCallBack)(CAurObject*, AuroraEvent, void*, void*), AuroraEvent nEvent, void* pData, float fDelay, bool bRepeat)
{
    m_pCallBack = pCallBack;
    m_nEvent = nEvent;
    m_pData = pData;
    m_fDelay = fDelay;
    m_bRepeat = bRepeat;
}

// PC 0x006083F0
StringCallBack* Gob::RegisterStringCallBack(void (*pCallBack)(CAurObject*, char*, void*, void*), char* sEvent, void* pData, float fDelay, bool bRepeat)
{
    StringCallBack* pStringCallBack = new StringCallBack(pCallBack, sEvent, pData, fDelay, bRepeat);
    m_lStringCallBacks.Add(pStringCallBack);
    return pStringCallBack;
}

// PC 0x00608480
IDCallBack* Gob::RegisterIDCallBack(void (*pCallBack)(CAurObject*, AuroraEvent, void*, void*), AuroraEvent nEvent, void* pData, float fDelay, bool bRepeat)
{
    IDCallBack* pIDCallBack = new IDCallBack(pCallBack, nEvent, pData, fDelay, bRepeat);
    m_lIDCallBacks.Add(pIDCallBack);
    return pIDCallBack;
}

// PC 0x006035D0
void Gob::DeregisterStringCallback(StringCallBack* pCallBack)
{
    for (int nIndex = 0; nIndex < m_lStringCallBacks.GetSize(); ++nIndex)
    {
        if (pCallBack == m_lStringCallBacks[nIndex])
        {
            m_lStringCallBacks.DelIndex(nIndex);
            delete pCallBack;
            return;
        }
    }
}

// PC 0x00603640
void Gob::DeregisterIDCallback(IDCallBack* pCallBack)
{
    for (int nIndex = 0; nIndex < m_lIDCallBacks.GetSize(); ++nIndex)
    {
        if (pCallBack == m_lIDCallBacks[nIndex])
        {
            m_lIDCallBacks.DelIndex(nIndex);
            delete pCallBack;
            return;
        }
    }
}

// PC 0x0060C720
void Gob::DoStringEvent(char* sEvent, void* pData)
{
    SafePointer<CAurObject> pThis(this);
    int nIndex;
    for (nIndex = m_lStringCallBacks.GetSize() - 1; nIndex >= 0; --nIndex)
    {
        m_lStringCallBacks[nIndex]->m_bPending = true;
    }
    for (nIndex = m_lStringCallBacks.GetSize() - 1; nIndex >= 0; --nIndex)
    {
        StringCallBack* pCallBack = m_lStringCallBacks[nIndex];
        if (pCallBack->m_bPending)
        {
            pCallBack->m_bPending = false;
            if (pCallBack->m_sEvent[0] == 0 || pCallBack->m_sEvent[0] == '*' || stricmp(pCallBack->m_sEvent, sEvent) == 0)
            {
                pCallBack->m_pCallBack(this, sEvent, pCallBack->m_pData, pData);
                if (pThis == 0)
                {
                    return;
                }
                if (nIndex > m_lStringCallBacks.GetSize())
                {
                    nIndex = m_lStringCallBacks.GetSize();
                }
            }
        }
    }
}

// PC 0x006036B0
void Gob::DoIDEvent(AuroraEvent nEvent, void* pData)
{
    for (int nIndex = m_lIDCallBacks.GetSize() - 1; nIndex >= 0; --nIndex)
    {
        IDCallBack* pCallBack = m_lIDCallBacks[nIndex];
        if (pCallBack->m_nEvent == AURORA_EVENT_ALL || pCallBack->m_nEvent == nEvent)
        {
            pCallBack->m_pCallBack(this, nEvent, pCallBack->m_pData, pData);
        }
    }
}

char* dostringevent(const char* sArguments)
{
    char sName[256];
    char sEvent[256];

    int nArguments = sscanf(sArguments, "%s %s", sName, sEvent);
    if (nArguments < 0)
    {
        return "usage: dostringevent <gobname> <event>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Could not find gob.";
    }
    if (nArguments > 0)
    {
        pGob->DoStringEvent(sEvent, NULL);
        return "Done.";
    }
    return "usage: dostringevent <gobname> <event>";
}

// PC 0x00603700
void AnimateEvents(Gob* pGob, Animation* pAnimation, float fPreviousTime, float fTime, int nFlags)
{
    if (nFlags & Animation::EVENT_ALL)
    {
        AnimateEvents(pGob, pAnimation, -ANIMATION_EVENT_TIME_LIMIT, ANIMATION_EVENT_TIME_LIMIT,
                      nFlags & ~Animation::EVENT_ALL);
        return;
    }
    if (nFlags & Animation::EVENT_REVERSE)
    {
        if (fPreviousTime < fTime)
        {
            AnimateEvents(pGob, pAnimation, fPreviousTime, -ANIMATION_EVENT_TIME_LIMIT, nFlags);
            AnimateEvents(pGob, pAnimation, ANIMATION_EVENT_TIME_LIMIT, fTime, nFlags);
            return;
        }
    }
    else
    {
        if (fPreviousTime > fTime)
        {
            AnimateEvents(pGob, pAnimation, fPreviousTime, ANIMATION_EVENT_TIME_LIMIT, nFlags);
            AnimateEvents(pGob, pAnimation, -ANIMATION_EVENT_TIME_LIMIT, fTime, nFlags);
            return;
        }
    }
    if (nFlags & Animation::EVENT_REVERSE)
    {
        for (int nIndex = pAnimation->m_lEvents.GetSize() - 1; nIndex >= 0; nIndex--)
        {
            const EventKey& cEvent = pAnimation->m_lEvents[nIndex];
            if (cEvent.m_fTime >= fTime && cEvent.m_fTime < fPreviousTime)
            {
                pGob->DoStringEvent(pAnimation->m_lEvents[nIndex].m_sEvent, (void*)pAnimation->m_lEvents[nIndex].m_nFlags);
            }
        }
    }
    else
    {
        for (int nIndex = 0; nIndex < pAnimation->m_lEvents.GetSize(); nIndex++)
        {
            const EventKey& cEvent = pAnimation->m_lEvents[nIndex];
            if (cEvent.m_fTime <= fTime && cEvent.m_fTime > fPreviousTime)
            {
                pGob->DoStringEvent(pAnimation->m_lEvents[nIndex].m_sEvent, (void*)pAnimation->m_lEvents[nIndex].m_nFlags);
            }
        }
    }
}

// PC 0x0060C870
void GenericController::ReportKeys(Part* pPart, MdlNodeAnim* pNode, float fStartTime, float fEndTime)
{
    if (pPart->m_pAurObject == NULL)
    {
        return;
    }

    int nKeyIndex = m_nKeyIndex;
    float** ppfData = &pNode->m_lControllerData.m_pList;
    if (fStartTime < 0.0f)
    {
        fStartTime = 0.0f;
    }
    if (fEndTime > AnimRun::m_AnimLength)
    {
        fEndTime = AnimRun::m_AnimLength;
    }

    SWMGReportKeyData report;
    report.m_pPosition = NULL;
    report.m_pOrientation = NULL;
    report.m_bPositionKey = true;
    float fDelta = 0.0f;
    float fReportedTime = 0.0f;
    int nStartKey = 0;
    int nEndKey = 0;
    for (; nStartKey < m_nRows; ++nStartKey)
    {
        if (!(fStartTime > (*ppfData)[nStartKey + nKeyIndex]))
        {
            break;
        }
    }
    for (; nEndKey < m_nRows; ++nEndKey)
    {
        if (!(fEndTime > (*ppfData)[nEndKey + nKeyIndex]))
        {
            break;
        }
    }

    if (!(AnimRun::m_AnimFlags & AnimRun::FLAG_SUPPRESS_KEY_REPORTS))
    {
        if (fStartTime < fEndTime)
        {
            for (int nKey = nStartKey; nKey < nEndKey; ++nKey)
            {
                if (nKey == nStartKey)
                {
                    fDelta = (*ppfData)[nKey + nKeyIndex] - fStartTime;
                }
                else
                {
                    fDelta = (*ppfData)[nKey + nKeyIndex] -
                             (*ppfData)[nKey + nKeyIndex - 1];
                }
                ReportKey(pPart, pNode, nKey, fDelta);
                fReportedTime += fDelta;
            }
        }
        else
        {
            float fWrapTime;
            if (nStartKey == m_nRows)
            {
                fWrapTime = AnimRun::m_AnimLength - fStartTime;
            }
            else
            {
                fWrapTime = AnimRun::m_AnimLength - (*ppfData)[m_nRows + nKeyIndex - 1];
            }

            for (int nKey = nStartKey; nKey < m_nRows; ++nKey)
            {
                if (nKey == nStartKey && nKey < m_nRows)
                {
                    fDelta = (*ppfData)[nKey] - fStartTime;
                }
                else
                {
                    fDelta = (*ppfData)[nKey + nKeyIndex] -
                             (*ppfData)[nKey + nKeyIndex - 1];
                }
                ReportKey(pPart, pNode, nKey, fDelta);
                fReportedTime += fDelta;
            }
            for (int nKey = 0; nKey < nEndKey; ++nKey)
            {
                if (nKey == 0)
                {
                    fDelta = fWrapTime + (*ppfData)[nKeyIndex];
                }
                else
                {
                    fDelta = (*ppfData)[nKey + nKeyIndex] -
                             (*ppfData)[nKey + nKeyIndex - 1];
                }
                ReportKey(pPart, pNode, nKey, fDelta);
                fReportedTime += fDelta;
            }
        }
        report.m_pOrientation = NULL;
        report.m_pPosition = NULL;
        report.m_fTime = DeltaT - fReportedTime;
        report.m_bPositionKey = (m_nValueFormat & VALUE_TYPE_MASK) == VALUE_TYPE_VECTOR;
        pPart->m_pAurObject->DoIDEvent(AURORA_EVENT_REPORT_KEY, &report);
    }
}

// PC 0x0060BC80
void GenericController::ReportKey(Part* pPart, MdlNodeAnim* pNode, int nKey, float fDelta)
{
    SWMGReportKeyData report;
    report.m_fTime = fDelta;
    report.m_pPosition = NULL;
    report.m_pOrientation = NULL;
    report.m_bPositionKey = true;
    Gob* pObject = pPart->m_pAurObject;
    float fTime = pNode->m_lControllerData[nKey + m_nKeyIndex];

    int nValueType = m_nValueFormat & VALUE_TYPE_MASK;
    if (nValueType == VALUE_TYPE_FLOAT)
    {
        return;
    }

    if (nValueType == VALUE_TYPE_VECTOR)
    {
        Vector vPosition;
        GetVectorValue(fTime, pNode, vPosition);
        report.m_pPosition = &vPosition;
        report.m_bPositionKey = true;

        Quaternion qOrientation;
        int bFound = 0;
        for (int nController = 0; nController < pNode->m_lControllers.GetSize(); ++nController)
        {
            if (&pNode->m_lControllers[nController] != this &&
                pNode->m_lControllers[nController].m_nOffset == OFFSET_ORIENTATION)
            {
                bFound = pNode->m_lControllers[nController].GetQuaternionValue(fTime, pNode, qOrientation);
                if (bFound)
                {
                    break;
                }
            }
        }
        if (!bFound)
        {
            qOrientation = pPart->m_qOrientation;
        }
        report.m_pOrientation = &qOrientation;
        pObject->DoIDEvent(AURORA_EVENT_REPORT_KEY, &report);
    }
    else if (nValueType == VALUE_TYPE_QUATERNION || nValueType == VALUE_TYPE_COMPRESSED_QUATERNION ||
             nValueType == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        Quaternion qOrientation;
        GetQuaternionValue(fTime, pNode, qOrientation);
        report.m_pOrientation = &qOrientation;
        report.m_bPositionKey = false;

        Vector vPosition;
        for (int nController = 0; nController < pNode->m_lControllers.GetSize(); ++nController)
        {
            GenericController* pController = &pNode->m_lControllers[nController];
            if (pController != this && pController->m_nOffset == OFFSET_POSITION)
            {
                if (pController->GetVectorValue(fTime, pNode, vPosition))
                {
                    report.m_pPosition = &vPosition;
                    break;
                }
            }
        }
        pObject->DoIDEvent(AURORA_EVENT_REPORT_KEY, &report);
    }
}

// PC 0x005FFA00
void GenericController::GetKeyIndexAndAlpha(float fTime, MdlNodeAnim* pNode, int& nKey, float& fAlpha)
{
    unsigned short* pKeys = &pNode->m_lControllerKeys.m_pList[m_nKeyIndex];
    unsigned short nTime = (unsigned short)((fTime - 0.00001f) * ANIMATION_KEY_TIME_SCALE);
    unsigned short nRows = m_nRows;

    if (nRows != 0 && pKeys[0] < nTime)
    {
        if (pKeys[nRows - 1] < nTime)
        {
            nKey = nRows;
            fAlpha = 1.0f;
        }
        else
        {
            int nLow = 1;
            int nHigh = nRows - 1;
            while (nLow < nHigh)
            {
                int nMiddle = (nHigh + nLow) >> 1;
                if (pKeys[nMiddle] < nTime)
                {
                    nLow = nMiddle + 1;
                }
                else
                {
                    if (pKeys[nMiddle - 1] < nTime)
                    {
                        nLow = nMiddle;
                        break;
                    }
                    nHigh = nMiddle;
                }
            }

            nKey = nLow;
            float fInterval = (pKeys[nLow] - pKeys[nLow - 1]) * (1.0f / 256.0f);
            if (fInterval >= 1.0e-10f)
            {
                fAlpha = (nTime - pKeys[nLow - 1]) / (fInterval * 256.0f);
            }
            else
            {
                fAlpha = 0.0f;
            }
        }
    }
    else
    {
        nKey = 0;
        fAlpha = 1.0f;
    }
}

// PC 0x00603C40
int GenericController::GetFloatValue(float fTime, MdlNodeAnim* pNode, float& fValue)
{
    unsigned char nFormat = m_nValueFormat;
    if ((nFormat & VALUE_TYPE_MASK) != VALUE_TYPE_FLOAT)
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);
    bool bBezier = (nFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER;
    int nValues = bBezier ? 3 : 1;

    if (nKey == 0)
    {
        fValue = pNode->m_lControllerData[m_nColumnIndex];
    }
    else if (nKey == m_nRows)
    {
        fValue = pNode->m_lControllerData[nValues * (nKey - 1) + m_nColumnIndex];
    }
    else
    {
        if (bBezier)
        {
            int nIndex = nValues * (nKey - 1);
            nIndex += m_nColumnIndex;
            float* pData = pNode->m_lControllerData.m_pList;
            fValue = InterpolateBezier(pData[nIndex], pData[nIndex + 2], pData[nIndex + 3] + pData[nIndex],
                                       pData[nIndex + 4] + pData[nIndex + 2], fAlpha);
        }
        else
        {
            int nIndex = nValues * (nKey - 1);
            float* pfKey = &pNode->m_lControllerData[m_nColumnIndex + nIndex];
            fValue = (1.0f - fAlpha) * pfKey[0] + fAlpha * pfKey[1];
        }
    }
    return 1;
}

// PC 0x00603D60
int GenericController::GetWeightedFloatValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, float& fValue, float fBlend)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_FLOAT)
    {
        return 0;
    }

    TightList<float>& lData = pNode->m_lControllerData;
    int nKey;
    float fAlpha;
    float fTotal = 0.0f;
    float fTotalWeight = 0.0f;
    for (int nIndex = 0; nIndex < nCount / 2; ++nIndex)
    {
        float fWeight = pnWeights[2 * nIndex + 1] / 255.0f;
        GetKeyIndexAndAlpha(pnWeights[2 * nIndex] / 255.0f, pNode, nKey, fAlpha);
        fTotal = fWeight * lData[m_nColumnIndex + nKey] + fTotal;
        fTotalWeight = fWeight + fTotalWeight;
    }
    float fRemainingWeight = 1.0f - fTotalWeight;

    GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, fAlpha);
    int nColumn = m_nColumnIndex;
    int nFrameIndex = nColumn + nKey;
    GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, fAlpha);

    float fFrameValue;
    if (fBlend < 1.0f)
    {
        fFrameValue = (1.0f - fBlend) * lData[nKey + nColumn] + fBlend * lData[nFrameIndex];
    }
    else
    {
        fFrameValue = lData[nFrameIndex];
    }
    fValue = fFrameValue * fRemainingWeight + fTotal;
    return 1;
}

// PC 0x00603ED0
int GenericController::GetVectorValue(float fTime, MdlNodeAnim* pNode, Vector& vValue)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_VECTOR)
    {
        return 0;
    }
    int nKey;
    float fAlpha;
    GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);

    static Vector valuea;
    static Vector valueb;

    float fScale = 1.0f;
    if (m_nOffset == OFFSET_POSITION)
    {
        fScale = position_scale_factor;
    }

    bool bBezier = (m_nValueFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER;
    int nValues = bBezier ? 9 : 3;
    int nIndex;
    if (nKey == 0)
    {
        nIndex = m_nColumnIndex;
        vValue.m_fX = pNode->m_lControllerData[nIndex++];
        vValue.m_fY = pNode->m_lControllerData[nIndex++];
        vValue.m_fZ = pNode->m_lControllerData[nIndex];
        vValue = vValue * fScale;
    }
    else if (nKey == m_nRows)
    {
        nIndex = m_nColumnIndex + nValues * (nKey - 1);
        vValue.m_fX = pNode->m_lControllerData[nIndex++];
        vValue.m_fY = pNode->m_lControllerData[nIndex++];
        vValue.m_fZ = pNode->m_lControllerData[nIndex];
        vValue = vValue * fScale;
    }
    else
    {
        nIndex = nValues * (nKey - 1);
        if (bBezier)
        {
            nIndex += m_nColumnIndex;
            valuea.m_fX = pNode->m_lControllerData[nIndex];
            valuea.m_fY = pNode->m_lControllerData[nIndex + 1];
            valuea.m_fZ = pNode->m_lControllerData[nIndex + 2];
            valueb.m_fX = pNode->m_lControllerData[nIndex + 9];
            valueb.m_fY = pNode->m_lControllerData[nIndex + 10];
            valueb.m_fZ = pNode->m_lControllerData[nIndex + 11];

            Vector vTangentB;
            Vector vTangentA;
            vTangentA.m_fX = pNode->m_lControllerData[nIndex + 6];
            vTangentA.m_fY = pNode->m_lControllerData[nIndex + 7];
            vTangentA.m_fZ = pNode->m_lControllerData[nIndex + 8];
            vTangentB.m_fX = pNode->m_lControllerData[nIndex + 12];
            vTangentB.m_fY = pNode->m_lControllerData[nIndex + 13];
            vTangentB.m_fZ = pNode->m_lControllerData[nIndex + 14];
            vValue = InterpolateBezier(valuea, valueb, valuea + vTangentA, valueb + vTangentB, fAlpha) * fScale;
        }
        else
        {
            nIndex += m_nColumnIndex;
            valuea.m_fX = pNode->m_lControllerData[nIndex++];
            valuea.m_fY = pNode->m_lControllerData[nIndex++];
            valuea.m_fZ = pNode->m_lControllerData[nIndex++];
            valueb.m_fX = pNode->m_lControllerData[nIndex++];
            valueb.m_fY = pNode->m_lControllerData[nIndex++];
            valueb.m_fZ = pNode->m_lControllerData[nIndex];
            vValue = Interpolate(valuea, valueb, fAlpha) * fScale;
        }
    }
    return 1;
}

// PC 0x00604280
int GenericController::GetWeightedVectorValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, Vector& vValue, float fBlend)
{
    if ((m_nValueFormat & VALUE_TYPE_MASK) != VALUE_TYPE_VECTOR)
    {
        return 0;
    }
    int nKey;
    float fAlpha;
    Vector vOffset(0.0f, 0.0f, 0.0f);
    GetKeyIndexAndAlpha(0.0f, pNode, nKey, fAlpha);
    int nColumn = m_nColumnIndex;
    TightList<float>& lData = pNode->m_lControllerData;
    int nIndex = nKey + nColumn + 2 * nKey;
    Vector vRest;
    vRest.m_fX = lData[nIndex++];
    vRest.m_fY = lData[nIndex++];
    vRest.m_fZ = lData[nIndex];
    GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, fAlpha);
    nIndex = nKey + nColumn + 2 * nKey;
    Vector vFrame;
    vFrame.m_fX = lData[nIndex++];
    vFrame.m_fY = lData[nIndex++];
    vFrame.m_fZ = lData[nIndex];
    GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, fAlpha);
    nIndex = nKey + nColumn + 2 * nKey;
    Vector vBlendFrame;
    vBlendFrame.m_fX = lData[nIndex++];
    vBlendFrame.m_fY = lData[nIndex++];
    vBlendFrame.m_fZ = lData[nIndex];
    nCount /= 2;
    for (int nWeight = 0; nWeight < nCount; ++nWeight)
    {
        float fWeight = pnWeights[2 * nWeight + 1] / 255.0f;
        GetKeyIndexAndAlpha(pnWeights[2 * nWeight] / 255.0f, pNode, nKey, fAlpha);
        nIndex = nKey + m_nColumnIndex + 2 * nKey;
        Vector vKey;
        vKey.m_fX = lData[nIndex++];
        vKey.m_fY = lData[nIndex++];
        vKey.m_fZ = lData[nIndex];
        vOffset += (vKey - vRest) * fWeight;
    }
    if (fBlend < 1.0f)
    {
        vFrame = vBlendFrame * (1.0f - fBlend) + vFrame * fBlend;
    }
    vValue = vFrame - vRest + vOffset;
    return 1;
}

// PC 0x005FFB10
void GenericController::GetQuaternionFromIndexLocation(int nIndex, MdlNodeAnim* pNode, Quaternion& qValue)
{
    int nType = m_nValueFormat & VALUE_TYPE_MASK;
    float* pData = pNode->m_lControllerData.m_pList;
    if (nIndex < 0)
    {
        nIndex = 0;
    }
    else if (nIndex > m_nRows - 1)
    {
        nIndex = m_nRows - 1;
    }

    int nValues = (m_nValueFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER ? 3 : 1;
    if (nType == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        int nLocation = m_nColumnIndex + 2 * nIndex * nValues;
        qValue = UncompressQuaternion64Bit(pData[nLocation], pData[nLocation + 1]);
    }
    else if (nType == VALUE_TYPE_COMPRESSED_QUATERNION)
    {
        qValue = UncompressQuaternion32Bit(pData[m_nColumnIndex + nIndex * nValues]);
    }
    else if (nType == VALUE_TYPE_QUATERNION)
    {
        int nLocation = m_nColumnIndex + 4 * nIndex * nValues;
        qValue.m_fX = pData[nLocation++];
        qValue.m_fY = pData[nLocation++];
        qValue.m_fZ = pData[nLocation++];
        qValue.m_fW = pData[nLocation];
    }
}

// PC 0x00608500
void GenericController::GetQuaternionsForKeyframe(int nKey, MdlNodeAnim* pNode, List<Quaternion>& lstQuaternions)
{
    unsigned char nFormat = m_nValueFormat;
    int nType = nFormat & VALUE_TYPE_MASK;
    int nValues = (nFormat & INTERPOLATION_MASK) == INTERPOLATION_BEZIER ? 3 : 1;
    int nCount = nValues + 1;
    lstQuaternions.SetSize(nCount);
    nKey = nKey - 1 < 0 ? 0 : nKey - 1;
    int nQuaternion;
    TightList<float>& lData = pNode->m_lControllerData;
    if (nType == VALUE_TYPE_QUATERNION)
    {
        int nIndex = m_nColumnIndex + 4 * nKey * nValues;
        for (nQuaternion = 0; nQuaternion < nCount; ++nQuaternion)
        {
            lstQuaternions[nQuaternion].m_fX = lData[nIndex++];
            lstQuaternions[nQuaternion].m_fY = lData[nIndex++];
            lstQuaternions[nQuaternion].m_fZ = lData[nIndex++];
            lstQuaternions[nQuaternion].m_fW = lData[nIndex++];
        }
    }
    else if (nType == VALUE_TYPE_COMPRESSED_QUATERNION)
    {
        int nIndex = m_nColumnIndex + nKey * nValues;
        for (nQuaternion = 0; nQuaternion < nCount; ++nQuaternion)
        {
            float fPacked = lData[nIndex + nQuaternion];
            lstQuaternions[nQuaternion] = UncompressQuaternion32Bit(fPacked);
        }
    }
    else if (nType == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        int nIndex = m_nColumnIndex + 2 * nKey * nValues;
        for (nQuaternion = 0; nQuaternion < nCount; ++nQuaternion)
        {
            lstQuaternions[nQuaternion] = UncompressQuaternion64Bit(lData[nIndex], lData[nIndex + 1]);
            nIndex += 2;
        }
    }
}

// PC 0x00608810
int GenericController::GetQuaternionValue(float fTime, MdlNodeAnim* pNode, Quaternion& qValue)
{
    int nType = m_nValueFormat & VALUE_TYPE_MASK;
    unsigned char nInterpolation = m_nValueFormat & INTERPOLATION_MASK;
    bool bBezier = nInterpolation == INTERPOLATION_BEZIER;
    if ((nType != VALUE_TYPE_QUATERNION && nType != VALUE_TYPE_COMPRESSED_QUATERNION &&
         nType != VALUE_TYPE_COMPRESSED_QUATERNION_64) ||
        ((m_nValueFormat & INTERPOLATION_MASK) != 0 && (m_nValueFormat & INTERPOLATION_MASK) != INTERPOLATION_BEZIER))
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);
    if (nKey == 0)
    {
        GetQuaternionFromIndexLocation(0, pNode, qValue);
        return 1;
    }
    if (nKey == m_nRows)
    {
        GetQuaternionFromIndexLocation(m_nRows, pNode, qValue);
    }
    else if (!bBezier)
    {
        Quaternion qFirst;
        Quaternion qSecond;
        GetQuaternionFromIndexLocation(nKey - 1, pNode, qFirst);
        GetQuaternionFromIndexLocation(nKey, pNode, qSecond);
        qValue = Interpolate(qFirst, qSecond, fAlpha);
    }
    else
    {
        List<Quaternion> lstQuaternions;
        GetQuaternionsForKeyframe(nKey, pNode, lstQuaternions);
        qValue = InterpolateBezier(lstQuaternions[0], lstQuaternions[3], lstQuaternions[1], lstQuaternions[2], fAlpha);
    }
    return 1;
}

// PC 0x00608A00
int GenericController::GetWeightedQuaternionValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, Quaternion& qValue, float fBlend)
{
    int nType = m_nValueFormat & VALUE_TYPE_MASK;
    unsigned char nInterpolation = m_nValueFormat & INTERPOLATION_MASK;
    bool bBezier = nInterpolation == INTERPOLATION_BEZIER;
    if ((nType != VALUE_TYPE_QUATERNION && nType != VALUE_TYPE_COMPRESSED_QUATERNION &&
         nType != VALUE_TYPE_COMPRESSED_QUATERNION_64) ||
        ((m_nValueFormat & INTERPOLATION_MASK) != 0 && (m_nValueFormat & INTERPOLATION_MASK) != INTERPOLATION_BEZIER))
    {
        return 0;
    }

    int nKey;
    float fAlpha;
    Quaternion qFrame;
    Quaternion qTotal;
    Quaternion qRest;
    Quaternion qBlendFrame;
    List<Quaternion> lstQuaternions;
    List<float> lstWeights;
    GetKeyIndexAndAlpha(0.0f, pNode, nKey, fAlpha);
    GetQuaternionFromIndexLocation(nKey, pNode, qRest);
    GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, fAlpha);
    GetQuaternionFromIndexLocation(nKey, pNode, qFrame);
    GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, fAlpha);
    GetQuaternionFromIndexLocation(nKey, pNode, qBlendFrame);

    int nIndex = 0;
    int nPairs = nCount / 2;
    for (; nIndex < nPairs; ++nIndex)
    {
        float fTime = pnWeights[2 * nIndex] / 255.0f;
        GetKeyIndexAndAlpha(fTime, pNode, nKey, fAlpha);
        GetQuaternionFromIndexLocation(nKey, pNode, qTotal);
        float fWeight = pnWeights[2 * nIndex + 1] / 255.0f;
        lstQuaternions.Add(slerp(qRest, qTotal, fWeight));
        lstWeights.Add(fWeight);
    }

    qTotal = lstQuaternions[0];
    float fTotalWeight = lstWeights[0];
    int nQuaternions = lstQuaternions.m_nCount - 1;
    for (int i = 1; i < nQuaternions; ++i)
    {
        fTotalWeight += lstWeights[i];
        if (lstWeights[i] != 0.0f && fTotalWeight != 0.0f)
        {
            qTotal = slerp(qTotal, lstQuaternions[i], lstWeights[i] / fTotalWeight);
        }
    }

    if (fBlend < 1.0f)
    {
        qFrame = slerp(qBlendFrame, qFrame, fBlend);
    }
    qTotal = qFrame * -qRest * qTotal;
    qValue = qTotal;
    return 1;
}

// PC 0x006090A0
void GenericController::Control(Part* pPart, MdlNodeAnim* pNode, float fTime, float fPreviousTime, float fBlend)
{
    int nFormat = m_nValueFormat & VALUE_TYPE_MASK;
    if (nFormat == VALUE_TYPE_FLOAT)
    {
        float* pValue = (float*)((char*)pPart + m_nOffset);

        static float value;
        static float value0;
        static float value_old;
        value_old = *pValue;
        GetFloatValue(fPreviousTime, pNode, value);
        if (m_nNumKeys != NODE_OFFSET_NONE)
        {
            value += *(float*)((char*)pPart->m_pMdlNode + m_nNumKeys);
        }
        if (fTime < ANIMATION_TRANSITION_TIME_LIMIT)
        {
            *pValue = (1.0f - fBlend) * value_old + value * fBlend;
        }
        else
        {
            float fClamped = fTime < 0.0f ? 0.0f : (fTime > 256.0f ? 256.0f : fTime);
            GetFloatValue(fClamped, pNode, value0);
            *pValue = (1.0f - fBlend) * value0 + value * fBlend;
        }
    }
    else if (nFormat == VALUE_TYPE_VECTOR)
    {
        static Vector value0;
        static Vector value;
        Vector* pValue = (Vector*)((char*)pPart + m_nOffset);
        GetVectorValue(fPreviousTime, pNode, value);
        if (fTime < ANIMATION_TRANSITION_TIME_LIMIT)
        {
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                value += *(Vector*)((char*)pPart->m_pMdlNode + m_nNumKeys);
            }
            *pValue = Interpolate(*pValue, value, fBlend);
        }
        else
        {
            float fClamped = fTime < 0.0f ? 0.0f : (fTime > 256.0f ? 256.0f : fTime);
            GetVectorValue(fClamped, pNode, value0);
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                Vector* pBaseValue = (Vector*)((char*)pPart->m_pMdlNode + m_nNumKeys);
                value += *pBaseValue;
                value0 += *pBaseValue;
            }
            *pValue = Interpolate(value0, value, fBlend);
        }
    }
    else if (nFormat == VALUE_TYPE_QUATERNION || nFormat == VALUE_TYPE_COMPRESSED_QUATERNION ||
             nFormat == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        static Quaternion value0;
        static Quaternion value;
        Quaternion* pValue = (Quaternion*)((char*)pPart + m_nOffset);
        GetQuaternionValue(fPreviousTime, pNode, value);
        if (fTime < ANIMATION_TRANSITION_TIME_LIMIT)
        {
            *pValue = Interpolate(*pValue, value, fBlend);
        }
        else
        {
            float fClamped = fTime < 0.0f ? 0.0f : (fTime > 256.0f ? 256.0f : fTime);
            GetQuaternionValue(fClamped, pNode, value0);
            *pValue = Interpolate(value0, value, fBlend);
        }
    }
}

static float Interpolate(const float& fFirst, const float& fSecond, float fPosition)
{
    return (1.0f - fPosition) * fFirst + fSecond * fPosition;
}

// The last keys of a face node's weights are the poses of the speech sounds.
#define NUM_VISEMES 21
#define ANIMATION_TRANSITION_TIME_OFFSET 100.0f

// PC 0x006094F0
void GenericController::ControlWeighted(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnPreviousWeights, unsigned char* pnWeights, float fBlend, int nCount, int nFrame, int nBlendFrame, float fFrameBlend)
{
    int nType = m_nValueFormat & VALUE_TYPE_MASK;
    if (nType == VALUE_TYPE_FLOAT)
    {
        float* pValue = (float*)((char*)pPart + m_nOffset);

        static float fResult;
        static float valuePrev;
        static float value0;
        static float fWeight0;
        static float fWeight;
        static float value;
        static float a;
        static float value_old;
        value_old = *pValue;
        int nKey;
        TightList<float>& lData = pNode->m_lControllerData;
        if (pNode->m_nVisemeIndex > nCount + 3)
        {
            GetKeyIndexAndAlpha(pNode->m_nVisemeIndex / 24.0f, pNode, nKey, a);
            value = lData[m_nColumnIndex + nKey];
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                value += *(float*)((char*)pPart->m_pMdlNode + m_nNumKeys);
            }
            fWeight = (pnWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
            if (fBlend >= ANIMATION_TRANSITION_TIME_LIMIT)
            {
                fWeight0 = (pnPreviousWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
                fWeight = Interpolate(fWeight0, fWeight, fBlend);
            }
            GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, a);
            value0 = lData[m_nColumnIndex + nKey];
            GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, a);
            valuePrev = lData[m_nColumnIndex + nKey];
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                float* pBaseValue = (float*)((char*)pPart->m_pMdlNode + m_nNumKeys);
                value0 += *pBaseValue;
                valuePrev += *pBaseValue;
            }
            if (fFrameBlend < 1.0f)
            {
                value0 = Interpolate(valuePrev, value0, fFrameBlend);
            }
            fResult = Interpolate(value0, value, fWeight);
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(value_old, fResult, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                *pValue = fResult;
            }
        }
        else
        {
            GetWeightedFloatValue(pnWeights, pNode, nCount, nFrame, nBlendFrame, value, fFrameBlend);
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                value += *(float*)((char*)pPart->m_pMdlNode + m_nNumKeys);
            }
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(value_old, value, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                GetWeightedFloatValue(pnPreviousWeights, pNode, nCount, nFrame, nBlendFrame, value0, fFrameBlend);
                *pValue = Interpolate(value0, value, fBlend);
            }
        }
    }
    else if (nType == VALUE_TYPE_VECTOR)
    {
        static float fWeight0;
        static float fWeight;
        static float a;
        Vector* pValue = (Vector*)((char*)pPart + m_nOffset);
        Vector vFrameValue;
        Vector vValue;
        Vector vResult;
        Vector* pBaseValue = 0;
        Vector vOldValue = *pValue;
        int nKey;
        TightList<float>& lData = pNode->m_lControllerData;
        if (pNode->m_nVisemeIndex > nCount + 3)
        {
            GetKeyIndexAndAlpha(pNode->m_nVisemeIndex / 24.0f, pNode, nKey, a);
            int nIndex = m_nColumnIndex + 3 * nKey;
            vValue.m_fX = lData[nIndex];
            vValue.m_fY = lData[nIndex + 1];
            vValue.m_fZ = lData[nIndex + 2];
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                vValue += *(Vector*)((char*)pPart->m_pMdlNode + m_nNumKeys);
            }
            fWeight = (pnWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
            if (fBlend >= ANIMATION_TRANSITION_TIME_LIMIT)
            {
                fWeight0 = (pnPreviousWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
                fWeight = Interpolate(fWeight0, fWeight, fBlend);
            }
            GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, a);
            vFrameValue.m_fX = lData[m_nColumnIndex + 3 * nKey];
            vFrameValue.m_fY = lData[m_nColumnIndex + 3 * nKey + 1];
            vFrameValue.m_fZ = lData[m_nColumnIndex + 3 * nKey + 2];
            GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, a);
            vResult.m_fX = lData[m_nColumnIndex + 3 * nKey];
            vResult.m_fY = lData[m_nColumnIndex + 3 * nKey + 1];
            vResult.m_fZ = lData[m_nColumnIndex + 3 * nKey + 2];
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                pBaseValue = (Vector*)((char*)pPart->m_pMdlNode + m_nNumKeys);
                vFrameValue += *pBaseValue;
                vResult += *pBaseValue;
            }
            if (fFrameBlend < 1.0f)
            {
                vFrameValue = Interpolate(vResult, vFrameValue, fFrameBlend);
            }
            vResult = Interpolate(vFrameValue, vValue, fWeight);
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(vOldValue, vResult, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                *pValue = vResult;
            }
        }
        else
        {
            GetWeightedVectorValue(pnWeights, pNode, nCount, nFrame, nBlendFrame, vValue, fFrameBlend);
            if (m_nNumKeys != NODE_OFFSET_NONE)
            {
                pBaseValue = (Vector*)((char*)pPart->m_pMdlNode + m_nNumKeys);
                vValue += *pBaseValue;
            }
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(vOldValue, vValue, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                GetWeightedVectorValue(pnPreviousWeights, pNode, nCount, nFrame, nBlendFrame, vFrameValue, fFrameBlend);
                if (m_nNumKeys != NODE_OFFSET_NONE)
                {
                    vFrameValue += *pBaseValue;
                }
                *pValue = Interpolate(vFrameValue, vValue, fBlend);
            }
        }
    }
    else if (nType == VALUE_TYPE_QUATERNION || nType == VALUE_TYPE_COMPRESSED_QUATERNION || nType == VALUE_TYPE_COMPRESSED_QUATERNION_64)
    {
        static float fWeight0;
        static float fWeight;
        static float a;
        Quaternion* pValue = (Quaternion*)((char*)pPart + m_nOffset);
        Quaternion qFrameValue;
        Quaternion qValue;
        Quaternion qResult;
        Quaternion qBlendFrameValue;
        Quaternion qOldValue = *pValue;
        int nKey;
        if (pNode->m_nVisemeIndex > nCount + 3)
        {
            GetKeyIndexAndAlpha(pNode->m_nVisemeIndex / 24.0f, pNode, nKey, a);
            GetQuaternionFromIndexLocation(nKey, pNode, qValue);
            fWeight = (pnWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
            if (fBlend >= ANIMATION_TRANSITION_TIME_LIMIT)
            {
                fWeight0 = (pnPreviousWeights + nCount)[pNode->m_nVisemeIndex - NUM_VISEMES] / 255.0f;
                fWeight = Interpolate(fWeight0, fWeight, fBlend);
            }
            GetKeyIndexAndAlpha(nFrame / 24.0f, pNode, nKey, a);
            GetQuaternionFromIndexLocation(nKey, pNode, qFrameValue);
            GetKeyIndexAndAlpha(nBlendFrame / 24.0f, pNode, nKey, a);
            GetQuaternionFromIndexLocation(nKey, pNode, qBlendFrameValue);
            if (fFrameBlend < 1.0f)
            {
                qFrameValue = slerp(qBlendFrameValue, qFrameValue, fFrameBlend);
            }
            qResult = Interpolate(qFrameValue, qValue, fWeight);
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(qOldValue, qResult, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                *pValue = qResult;
            }
        }
        else
        {
            GetWeightedQuaternionValue(pnWeights, pNode, nCount, nFrame, nBlendFrame, qValue, fFrameBlend);
            if (fBlend < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                *pValue = Interpolate(qOldValue, qValue, fBlend + ANIMATION_TRANSITION_TIME_OFFSET);
            }
            else
            {
                GetWeightedQuaternionValue(pnPreviousWeights, pNode, nCount, nFrame, nBlendFrame, qFrameValue, fFrameBlend);
                *pValue = Interpolate(qFrameValue, qValue, fBlend);
            }
        }
    }
}

// PC 0x0060DCE0
void MdlNodeAnim::Control(Part* pPart, bool bReportKeys, float fTime, float fPreviousTime, float fBlend)
{
    int nType = m_nAnimatedNodeType;
    if (nType == MDLNODE_GOB_ID)
    {
        ControlMdlNodeGob(pPart, bReportKeys, fTime, fPreviousTime, fBlend);
    }
    else if (nType == MDLNODE_EMITTER_ID)
    {
        PartEmitter* pEmitter = pPart->AsPartEmitter();
        ControlBase(pPart, fTime, fPreviousTime, fBlend);
        pEmitter->CalculateRadius();
    }
    else
    {
        ControlBase(pPart, fTime, fPreviousTime, fBlend);
    }
}

// PC 0x0060A050
void MdlNodeAnim::ControlWeighted(Part* pPart, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime)
{
    for (int nController = 0; nController < m_lControllers.GetSize(); ++nController)
    {
        m_lControllers[nController].ControlWeighted(pPart, this, pnWeights, pnParts, fBlend, nCount, nFrame, nBlendFrame, fTime);
    }
}

char* isgobanimating(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Could not find gob";
    }

    bool bAnimateRuns;
    bool bAnimatePhysics;
    bool bBehavior;
    bool bAnimateHierarchy;
    Scene* pScene = (Scene*)pGob->GetScene();
    int nOldFrame = pGob->m_nAnimationFrame;
    if (pScene != NULL)
    {
        pGob->m_nAnimationFrame = pScene->m_nFrameCount - 1;
    }
    bool bAnimate = pGob->NeedToAnimate(0.0f, bAnimateRuns, bAnimatePhysics, bBehavior, bAnimateHierarchy);
    pGob->m_nAnimationFrame = nOldFrame;
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue),
                "AtAll: %s, Hierarchy: %s, Events: %s, Behavior: %s, Collisions: %s, HasAnimruns: %s",
                bAnimate ? "Yes" : "No", bAnimateRuns ? "Yes" : "No", bAnimatePhysics ? "Yes" : "No",
                bBehavior ? "Yes" : "No", bAnimateHierarchy ? "Yes" : "No",
                pGob->m_lstAnimRuns.GetSize() ? "Yes" : "No");
    return g_sConsoleBuffer;
}

// PC 0x0060CBE0
void MdlNodeAnim::ControlBase(Part* pPart, float fTime, float fPreviousTime, float fBlend)
{
    for (int nController = 0; nController < m_lControllers.GetSize(); ++nController)
    {
        m_lControllers[nController].Control(pPart, this, fTime, fPreviousTime, fBlend);
        if (AnimRun::m_pTraceRun != NULL)
        {
            if (fTime < ANIMATION_TRANSITION_TIME_LIMIT)
            {
                m_lControllers[nController].ReportKeys(pPart, this, ANIMATION_TRANSITION_TIME_ORIGIN - fTime, fPreviousTime);
            }
            else
            {
                m_lControllers[nController].ReportKeys(pPart, this, fTime, fPreviousTime);
            }
        }
    }
}

// PC 0x0060CC70
void MdlNodeAnim::ControlMdlNodeGob(Part* pPart, bool bReportKeys, float fTime, float fPreviousTime, float fBlend)
{
    Quaternion qPartOrientation = pPart->m_qOrientation;
    Vector vPartPosition = pPart->m_vPosition;
    Vector vGobPosition = pPart->m_pAurObject->m_vPosition;
    ControlBase(pPart, fTime, fPreviousTime, fBlend);
    if (pPart->AsPartGob()->m_bMoveGob)
    {
        pPart->m_pAurObject->SetPosition(Vector(0.0f, 0.0f, 0.0f));
        pPart->m_pAurObject->SetOrientation(pPart->m_qOrientation * -qPartOrientation * pPart->m_pAurObject->m_qOrientation);
        Vector vDelta = pPart->m_vPosition - vPartPosition;
        pPart->m_pAurObject->SetPosition(vGobPosition + pPart->m_pAurObject->m_qOrientation * vDelta);
    }
}

void MdlNodeAnim::ControlMdlNodeEmitter(Part* pPart, float fTime, float fPreviousTime, float fBlend)
{
    PartEmitter* pEmitter = pPart->AsPartEmitter();
    ControlBase(pPart, fTime, fPreviousTime, fBlend);
    pEmitter->CalculateRadius();
}

// PC 0x0060A0B0
void ProceduralAnimateHierarchy(Part* pPart, float fTimeStep)
{
    PartTriMesh* pMesh = pPart->AsPartTriMesh();
    MdlNodeTriMesh* pNode;
    if (pMesh != NULL)
    {
        pNode = pMesh->m_pMdlNode->AsMdlNodeTriMesh();
    }
    else
    {
        pNode = NULL;
    }
    if (pNode != NULL && pNode->HasUVAnimInfo())
    {
        if (pNode->m_nTexCoord0Offset != NO_VERTEX_ARRAY_OFFSET && (currentscene == NULL || !currentscene->m_lstAnimatedMeshes.Contains(pNode)))
        {
            F32vec4* pTexCoords = (F32vec4*)(g_pAnimTexData + (pNode->m_pVertexData->m_anOffset[2] + pNode->m_nTexCoord0Offset));
            SSEVector4 vDirection(pNode->m_fUVDirectionX, pNode->m_fUVDirectionY, pNode->m_fUVDirectionX, pNode->m_fUVDirectionY);
            int nCount = (pNode->m_nVertexCount + 1) >> 1;
            if (nCount > 0)
            {
                do
                {
                    *pTexCoords = *pTexCoords + vDirection;
                    ++pTexCoords;
                } while (--nCount);
            }
            if (currentscene != NULL)
            {
                currentscene->m_lstAnimatedMeshes.Add(pNode);
            }
        }
    }
    for (int nChild = 0; nChild < pPart->m_lstChildren.GetSize(); ++nChild)
    {
        ProceduralAnimateHierarchy(pPart->m_lstChildren[nChild], fTimeStep);
    }
}
// PC 0x0060A3E0
bool FindAnimationRoot(Part* pPart, MdlNodeAnim* pNode, Part** ppRootPart, MdlNodeAnim** ppRootNode)
{
    *ppRootPart = NULL;
    *ppRootNode = NULL;
    if (pPart == NULL || pNode == NULL)
    {
        return false;
    }

    Part* pStartPart = pPart;
    MdlNodeAnim* pStartNode = pNode;
    while (pStartNode->m_lChildren.m_nCount == 1 && pStartNode->m_lControllers.m_nCount == 0)
    {
        MdlNodeAnim* pChildNode = (MdlNodeAnim*)pStartNode->m_lChildren[0];
        int nNodeID = pChildNode->m_nNodeID;
        int nCount = pStartPart->m_lstChildren.m_nCount;
        Part** ppChildren = pStartPart->m_lstChildren.m_pList;
        int nChild;
        for (nChild = 0; nChild < nCount; ++nChild)
        {
            if (ppChildren[nChild]->m_pMdlNode->m_nNodeID == nNodeID)
            {
                pStartPart = ppChildren[nChild];
                pStartNode = pChildNode;
                break;
            }
        }
        if (nChild == nCount)
        {
            return false;
        }
    }

    Part* pRootPart = pStartPart;
    Model* pModel = pPart->m_pMdlNode->m_pModel->AsModel();
    MdlNode* pAnimationRoot = (MdlNode*)pModel->m_pBinaryData;
    if (pAnimationRoot == NULL)
    {
        return false;
    }
    bool bFound = false;
    if (pAnimationRoot == pModel->m_pRootNode)
    {
        bFound = true;
    }
    else
    {
        for (; pStartPart != NULL; pStartPart = pStartPart->m_pParent)
        {
            if (pStartPart->m_pMdlNode == pAnimationRoot)
            {
                bFound = true;
                break;
            }
        }
    }
    if (bFound)
    {
        *ppRootPart = pRootPart;
        *ppRootNode = pStartNode;
        return true;
    }

    MdlNode* pStartPartNode = pRootPart->m_pMdlNode;
    List<int> lstPath;
    MdlNode* pPathNode = pAnimationRoot;
    while (pPathNode->m_pParentNode != NULL)
    {
        int nCount = pPathNode->m_pParentNode->m_lChildren.m_nCount;
        MdlNode** ppChildren = pPathNode->m_pParentNode->m_lChildren.m_pList;
        for (int nChild = 0; nChild < nCount; ++nChild)
        {
            if (ppChildren[nChild] == pPathNode)
            {
                lstPath.Add(nChild);
                break;
            }
        }
        if (pPathNode->m_pParentNode == pStartPartNode)
        {
            break;
        }
        pPathNode = pPathNode->m_pParentNode;
    }
    if (pPathNode->m_pParentNode == NULL)
    {
        return false;
    }

    Part* pPathPart = pRootPart;
    for (int nStep = lstPath.m_nCount - 1; nStep >= 0; --nStep)
    {
        int nChild = lstPath[nStep];
        pPathPart = pPathPart->m_lstChildren[nChild];
        int nNodeID = pPathPart->m_pMdlNode->m_nNodeID;
        int nCount = pStartNode->m_lChildren.m_nCount;
        MdlNode** ppChildren = pStartNode->m_lChildren.m_pList;
        int nTry;
        for (nTry = 0; nTry < nCount; ++nTry)
        {
            int nIndex = (nTry + nChild) % nCount;
            if (nNodeID == ppChildren[nIndex]->m_nNodeID)
            {
                pStartNode = (MdlNodeAnim*)ppChildren[nIndex];
                break;
            }
        }
        if (nTry == nCount)
        {
            return false;
        }
    }
    *ppRootPart = pPathPart;
    *ppRootNode = pStartNode;
    return true;
}

// PC 0x0060E8F0
void AnimateHierarchy(Part* pPart, MdlNodeAnim* pNode, bool bReportKeys, float fTime, float fPreviousTime, float fBlend)
{
    Part* pRootPart;
    MdlNodeAnim* pRootNode;
    if (FindAnimationRoot(pPart, pNode, &pRootPart, &pRootNode))
    {
        float fClampedTime;
        if (fPreviousTime < 0.0f)
        {
            fClampedTime = 0.0f;
        }
        else if (fPreviousTime > 256.0f)
        {
            fClampedTime = 256.0f;
        }
        else
        {
            fClampedTime = fPreviousTime;
        }
        AnimateHierarchyR(pRootPart, pRootNode, bReportKeys, fTime, fClampedTime, fBlend);
    }
}

// PC 0x0060BE50
void WeightedAnimateHierarchy(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime)
{
    Part* pRootPart;
    MdlNodeAnim* pRootNode;
    if (FindAnimationRoot(pPart, pNode, &pRootPart, &pRootNode))
    {
        WeightedAnimateHierarchyR(pRootPart, pRootNode, pnWeights, pnParts, fBlend, nCount, nFrame, nBlendFrame, fTime);
    }
}

// PC 0x0060DD70
void AnimateHierarchyR(Part* pPart, MdlNodeAnim* pNode, bool bReportKeys, float fTime, float fPreviousTime, float fBlend)
{
    if ((pPart->m_pAurObject->GetLODDistance() <= pPart->m_pMdlNode->m_fMaxAnimDistance ||
         !pPart->m_pAurObject->GetObjectFlags(Gob::GOB_FLAG_ANIMATION_LOD)) &&
        pPart->m_nInstanceState == 0)
    {
        pNode->Control(pPart, bReportKeys, fTime, fPreviousTime, fBlend);
    }

    int nParts = pPart->m_lstChildren.GetSize();
    int nNodes = pNode->m_lChildren.GetSize();
    Part** ppParts = pPart->m_lstChildren.m_pList;
    MdlNode** ppNodes = pNode->m_lChildren.m_pList;
    int nNodeIndex = nNodes;
    for (int nPart = 0; nPart < nParts; ++nPart)
    {
        Part* pChild = ppParts[nPart];
        int nNodeID = pChild->m_pMdlNode->m_nNodeID;
        bool bFound = false;
        int nIndex;
        for (nIndex = nNodeIndex + 1; nIndex < nNodes; ++nIndex)
        {
            if (ppNodes[nIndex]->m_nNodeID == nNodeID)
            {
                bFound = true;
                break;
            }
        }
        if (!bFound)
        {
            for (nIndex = 0; nIndex < nNodeIndex; ++nIndex)
            {
                if (ppNodes[nIndex]->m_nNodeID == nNodeID)
                {
                    bFound = true;
                    break;
                }
            }
        }
        if (bFound)
        {
            AnimateHierarchyR(pChild, (MdlNodeAnim*)ppNodes[nIndex], bReportKeys, fTime, fPreviousTime, fBlend);
            nNodeIndex = nIndex;
        }
    }
}

// PC 0x0060A690
void WeightedAnimateHierarchyR(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime)
{
    if (pPart->m_pAurObject->GetLODDistance() <= pPart->m_pMdlNode->m_fMaxAnimDistance && pPart->m_nInstanceState == 0)
    {
        pNode->ControlWeighted(pPart, pnWeights, pnParts, fBlend, nCount, nFrame, nBlendFrame, fTime);
    }

    int nChildren = pPart->m_lstChildren.GetSize();
    MdlNode** ppNodes = pNode->m_lChildren.m_pList;
    int nNodes = pNode->m_lChildren.GetSize();
    for (int i = 0; i < nChildren; ++i)
    {
        Part* pChild = pPart->m_lstChildren[i];
        int nNodeID = pChild->m_pMdlNode->m_nNodeID;
        for (int j = 0; j < nNodes; ++j)
        {
            int nNodeIndex = (j + i) % nNodes;
            if (nNodeID == ppNodes[nNodeIndex]->m_nNodeID)
            {
                WeightedAnimateHierarchyR(pChild, (MdlNodeAnim*)ppNodes[nNodeIndex], pnWeights, pnParts, fBlend, nCount, nFrame, nBlendFrame, fTime);
                break;
            }
        }
    }
}

void Part::Animate(float fTimeStep)
{
}

// PC 0x005FFC00
void PartWeaponTrail::Animate(float fTimeStep)
{
    MdlNodeWeaponTrail* pNode = (MdlNodeWeaponTrail*)m_pMdlNode;
    if (m_pAurObject != NULL && m_pAurObject->m_pScene != NULL && m_pAurObject->m_nAnimationFrame < m_pAurObject->m_pScene->m_nFrameCount - 1)
    {
        ClearPoses();
    }
    fTimeStep = fTimeStep > pNode->m_fMinDeltaT ? fTimeStep : pNode->m_fMinDeltaT;

    short nSegment = m_nFirstSegment;
    short nRemoved = 0;
    for (short nIndex = 0; nIndex < m_nSegments; ++nIndex)
    {
        m_afSegmentAge[nSegment] += fTimeStep;
        if (m_afSegmentAge[nSegment] > pNode->m_fSegmentLife && m_nSegments - nRemoved > 1)
        {
            ++nRemoved;
            if (++m_nFirstSegment == SEGMENT_CAPACITY)
            {
                m_nFirstSegment = 0;
            }
        }
        if (++nSegment == SEGMENT_CAPACITY)
        {
            nSegment = 0;
        }
    }
    m_nSegments -= nRemoved;

    if (m_fScale >= CLOTH_MINIMUM_SCALE)
    {
        Vector vPosition;
        Quaternion qOrientation;
        GetWorld(vPosition, qOrientation);
        if (!equal(vPosition, m_vLastPosition))
        {
            Vector* pVertices = pNode->m_pVertexPositions;
            Vector vEdge = pVertices[2] - pVertices[0];
            float fLengthSquared = vEdge * vEdge;
            Quaternion qPrevious;
            Vector vPrevious;
            if (m_nSegments > 0)
            {
                int nPrevious = m_nNextSegment - 1;
                if (nPrevious < 0)
                {
                    nPrevious += SEGMENT_CAPACITY;
                }
                qPrevious = m_aqSegmentOrientation[nPrevious];
                vPrevious = m_avSegmentPosition[nPrevious];
            }
            else
            {
                qPrevious = m_qLastOrientation;
                vPrevious = m_vLastPosition;
            }
            float fThreshold = fLengthSquared * 0.5f;
            for (short nVertex = 0; nVertex < 2; ++nVertex)
            {
                Vector vOldVertex;
                vOldVertex = qPrevious * pVertices[nVertex] + vPrevious;
                Vector vNewVertex;
                vNewVertex = qOrientation * pVertices[nVertex] + vPosition;
                Vector vDelta;
                vDelta = vNewVertex - vOldVertex;
                if (vDelta * vDelta > fThreshold)
                {
                    m_afSegmentAge[m_nNextSegment] = 0.0f;
                    m_avSegmentPosition[m_nNextSegment] = vPosition;
                    m_aqSegmentOrientation[m_nNextSegment] = qOrientation;
                    ++m_nNextSegment;
                    if (m_nNextSegment >= SEGMENT_CAPACITY)
                    {
                        m_nNextSegment = 0;
                    }
                    if (m_nSegments != SEGMENT_CAPACITY)
                    {
                        ++m_nSegments;
                    }
                    else
                    {
                        ++m_nFirstSegment;
                        if (m_nFirstSegment == SEGMENT_CAPACITY)
                        {
                            m_nFirstSegment = 0;
                        }
                    }
                    break;
                }
            }
            m_vLastPosition = vPosition;
        }
        m_qLastOrientation = qOrientation;
    }
}

// PC 0x00600280
void PartWeaponTrail::ClearPoses()
{
    m_nSegments = 0;
    m_nFirstSegment = 0;
    m_nNextSegment = 0;
}

// PC 0x006002A0
void PartCloth::SetNewAnimationSpeed(float fOldSpeed, float fNewSpeed)
{
    int nVertices = ((MdlNodeTriMesh*)m_pMdlNode)->m_nVertexCount;
    if (fNewSpeed > MIN_CLOTH_ANIMATION_SPEED)
    {
        for (int i = 0; i < nVertices; i++)
        {
            Vector& vOldPosition = m_pOldPositions[i];
            Vector& vPosition = m_pPositions[i];
            vOldPosition = vPosition - (vPosition - vOldPosition) * fOldSpeed / fNewSpeed;
        }
    }
    else
    {
        for (int i = 0; i < nVertices; i++)
        {
            m_pOldPositions[i] = m_pPositions[i];
        }
    }
}

// PC 0x0060AB40
void PartCloth::AnimateFromBucket(float fTimeStep)
{
    if (currentscene != NULL)
    {
        if (m_pAurObject->GetBaseAnimationSpeed() >= 0.05f)
        {
            AccumulateForces();
            MoveVerts();
        }
        SatisfyConstraints();
        DoCollisions();
        CalculateNormals();
        CalculateBounds();
    }
}

// PC 0x00600780
void normalizedcross(Vector& vResult, const Vector& vFirst, const Vector& vSecond)
{
    vResult = cross(vFirst, vSecond);
    float fLength = magnitude(vResult);
    if (fLength >= 0.00001f)
    {
        vResult /= fLength;
    }
    else
    {
        vResult = Orth(vFirst);
    }
}

// PC 0x00604550
void PartCloth::AccumulateForces()
{
    float fTimeStep = DeltaT > 1.0f / 30.0f ? DeltaT : 1.0f / 30.0f;
    Scene* pScene = currentscene;
    Vector vPosition;
    Quaternion qOrientation;
    GetWorld(vPosition, qOrientation);
    Vector vWind = pScene->m_pWindManager->GetGlobalWindNoPoint(vPosition, fTimeStep, false) / fTimeStep * CLOTH_WIND_SCALE;
    float fWind = magnitude(vWind);
    if (fWind != 0.0f)
    {
        vWind = vWind / fWind;
    }

    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    int nVertices = pNode->m_nVertexCount;
    fWind *= pNode->m_fWindMultiplier;
    for (int i = 0; i < nVertices; i++)
    {
        if (m_pAurObject->m_pPartGob != NULL)
        {
            pNode->m_lPreviousPositions[i] = m_pAurObject->m_pPartGob->m_fGravityMultiplier * pNode->m_vGravity;
        }
        else
        {
            pNode->m_lPreviousPositions[i] = pNode->m_vGravity;
        }
        Vector vNormal = m_pNormals[i];
        pNode->m_lPreviousPositions[i] += vNormal * (vNormal * vWind * fWind);
    }
}

// PC 0x00604B50
void PartCloth::MoveVerts()
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    int nVertices = pNode->m_nVertexCount;
    float fSpeed = m_pAurObject->GetBaseAnimationSpeed();
    float fTimeStep = 1.0f / 30.0f * fSpeed;
    float fTimeStepSquared = fTimeStep * fTimeStep;
    float fDampening;
    if (m_pAurObject->m_pPartGob != NULL)
    {
        fDampening = 1.0f - fSpeed * (m_pAurObject->m_pPartGob->m_fFrictionMultiplier * pNode->m_fFriction);
    }
    else
    {
        fDampening = 1.0f - fSpeed * pNode->m_fFriction;
    }
    fTimeStepSquared *= 0.09f;
    for (int i = 0; i < nVertices; i++)
    {
        Vector& vOldPosition = m_pOldPositions[i];
        Vector& vPosition = m_pPositions[i];
        vOldPosition = vPosition + (vPosition - vOldPosition) * fDampening + fTimeStepSquared * pNode->m_lPreviousPositions[i];
    }
    Vector* pPositions = m_pPositions;
    m_pPositions = m_pOldPositions;
    m_pOldPositions = pPositions;
}

// PC 0x00604FA0
void PartCloth::SatisfyConstraints()
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    int nIndex;
    for (nIndex = 0; nIndex < m_lHardConstraints.GetSize(); ++nIndex)
    {
        HardConstraint& cConstraint = m_lHardConstraints[nIndex];
        Vector vPosition;
        Quaternion qOrientation;
        cConstraint.m_pPart->GetWorld(vPosition, qOrientation);
        m_pPositions[cConstraint.m_nVertex] = qOrientation * cConstraint.m_vPosition + vPosition;
    }

    Vector vDelta;
    float fStretch = 1.0f;
    if (pNode->m_lFixedConstraints.GetSize() != 0)
    {
        MdlNodeCloth::ClothConstraint& cConstraint = pNode->m_lFixedConstraints[0];
        vDelta = m_pPositions[cConstraint.m_nVertex1] - m_pPositions[cConstraint.m_nVertex2];
        float fLength = magnitude(vDelta);
        if (cConstraint.m_fRestLength != 0.0f)
        {
            fStretch = fabsf(fLength - cConstraint.m_fRestLength) / cConstraint.m_fRestLength;
        }
    }

    float fIterations = logf(fStretch) / logf(2.0f) + 1.0f;
    if (fIterations < 1.0f)
    {
        fIterations = 1.0f;
    }
    else if (fIterations > 4.0f)
    {
        fIterations = 4.0f;
    }
    if (DeltaT > CLOTH_MAXIMUM_TIME_STEP)
    {
        fIterations = 1.0f;
    }
    float fAccuracy = (float)pNode->m_nAccuracy;
    if (m_pAurObject->m_pPartGob != NULL)
    {
        fAccuracy *= m_pAurObject->m_pPartGob->m_fAccuracyMultiplier;
    }
    fAccuracy *= fIterations;

    for (int nIteration = 0; (float)nIteration < fAccuracy; ++nIteration)
    {
        for (nIndex = 0; nIndex < pNode->m_lFixedConstraints.GetSize(); ++nIndex)
        {
            MdlNodeCloth::ClothConstraint& cConstraint = pNode->m_lFixedConstraints[nIndex];
            vDelta = m_pPositions[cConstraint.m_nVertex1] - m_pPositions[cConstraint.m_nVertex2];
            Vector vDouble = vDelta * 2.0f;
            float fRestSquared = cConstraint.m_fRestLength * cConstraint.m_fRestLength;
            float fScale = fRestSquared / (vDelta * vDelta + fRestSquared) - 0.5f;
            vDelta = vDouble * fScale;
            m_pPositions[cConstraint.m_nVertex2] -= vDelta;
        }
        for (nIndex = 0; nIndex < pNode->m_lMovableConstraints.GetSize(); ++nIndex)
        {
            MdlNodeCloth::ClothConstraint& cConstraint = pNode->m_lMovableConstraints[nIndex];
            vDelta = m_pPositions[cConstraint.m_nVertex2] - m_pPositions[cConstraint.m_nVertex1];
            float fRestSquared = cConstraint.m_fRestLength * cConstraint.m_fRestLength;
            float fScale = fRestSquared / (vDelta * vDelta + fRestSquared) - 0.5f;
            vDelta = vDelta * fScale;
            m_pPositions[cConstraint.m_nVertex1] -= vDelta;
            m_pPositions[cConstraint.m_nVertex2] += vDelta;
        }
    }
}

// PC 0x00605560
void PartCloth::DoCollisions()
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    int i;
    int j;
    int k;
    if (m_pAurObject->IsAllRooms())
    {
        for (int nList = 0; nList < Scene::NUM_OBJECT_LISTS; ++nList)
        {
            for (i = 0; i < currentscene->m_alstObjects[nList].GetSize(); ++i)
            {
                Gob* pGob = currentscene->m_alstObjects[nList][i];
                if (pGob->GetObjectFlags(Gob::GOB_FLAG_HAS_COLLISIONS) && pGob != m_pAurObject)
                {
                    Vector vCenter = m_pPositions[pNode->m_nCenterVertex];
                    if ((vCenter - pGob->m_vPosition) * (vCenter - pGob->m_vPosition) < (pGob->m_fMinimumBoundingSphereRadius + pNode->m_fSphereRadius) * (pGob->m_fMinimumBoundingSphereRadius + pNode->m_fSphereRadius))
                    {
                        Vector vClosest;
                        for (j = 0; j < pGob->m_lstCollisions.GetSize(); ++j)
                        {
                            PartCollision* pCollision = pGob->m_lstCollisions[j];
                            if (pCollision->m_pMdlNode->AsMdlNodeCollision()->m_bCollideWithRoomsOnly)
                            {
                                bool bInRange;
                                int nType = pCollision->m_pMdlNode->AsMdlNodeCollision()->m_nNodeType;
                                if (nType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
                                {
                                    float fDistance = (vCenter - pCollision->AsPartCollisionSphere()->GetCenter()) *
                                                      (vCenter - pCollision->AsPartCollisionSphere()->GetCenter());
                                    bInRange = fDistance < (pCollision->GetClothRadius() + pNode->m_fSphereRadius) * (pCollision->GetClothRadius() + pNode->m_fSphereRadius);
                                }
                                else if (nType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
                                {
                                    Vector vStart;
                                    Vector vEnd;
                                    PartCollisionCapsule* pPartCollisionCapsule = pCollision->AsPartCollisionCapsule();
                                    vStart = pPartCollisionCapsule->m_vCenter;
                                    vEnd = *pCollision->AsPartCollisionCapsule()->GetEnd2();
                                    float fDistance = DistPointSeg(vCenter, vStart, vEnd, &vClosest);
                                    bInRange = fDistance < (pCollision->GetClothRadius() + pNode->m_fSphereRadius) * (pCollision->GetClothRadius() + pNode->m_fSphereRadius);
                                }
                                else
                                {
                                    float fDistance = DistPointParallelogram(vCenter, *pCollision->AsPartCollisionLozenge()->GetParallelogram(),
                                                                             *pCollision->AsPartCollisionLozenge()->GetNormal(), &vClosest);
                                    bInRange = fDistance < (pCollision->GetClothRadius() + pNode->m_fSphereRadius) * (pCollision->GetClothRadius() + pNode->m_fSphereRadius);
                                }
                                if (bInRange)
                                {
                                    for (k = 0; k < pNode->m_nVertexCount; ++k)
                                    {
                                        Vector& vPosition = m_pPositions[k];
                                        Vector vPushOut;
                                        if (pCollision->CollidePoint(vPosition, vPushOut))
                                        {
                                            vPosition = vPushOut;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    Vector vPushOut;
    {
        Vector vMinimum;
        Vector vMaximum;
        for (i = 0; i < m_lColliders.GetSize(); ++i)
        {
            PartCollision* pCollision = m_lColliders[i];
            pCollision->GetCollisionBox(vMinimum, vMaximum, pCollision->GetClothRadius());
            for (j = 0; j < pNode->m_nVertexCount; ++j)
            {
                Vector& vPosition = m_pPositions[j];
                bool bOutside = vPosition.m_fX < vMinimum.m_fX;
                bOutside |= vPosition.m_fX > vMaximum.m_fX;
                bOutside |= vPosition.m_fY < vMinimum.m_fY;
                bOutside |= vPosition.m_fY > vMaximum.m_fY;
                bOutside |= vPosition.m_fZ < vMinimum.m_fZ;
                bOutside |= vPosition.m_fZ > vMaximum.m_fZ;
                if (!bOutside && pCollision->CollidePoint(vPosition, vPushOut))
                {
                    vPosition = vPushOut;
                }
            }
        }
    }

    List<HardConstraint>& lHardConstraints = m_lHardConstraints;
    for (i = 0; i < lHardConstraints.GetSize(); ++i)
    {
        HardConstraint& cConstraint = lHardConstraints[i];
        Vector vPosition;
        Quaternion qOrientation;
        cConstraint.m_pPart->GetWorld(vPosition, qOrientation);
        m_pPositions[cConstraint.m_nVertex] = qOrientation * cConstraint.m_vPosition + vPosition;
    }
}

// PC 0x00605D20
void PartCloth::CalculateNormals()
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    int nIndex;
    nIndex = 0;
    while (nIndex < pNode->m_lFaces.GetSize())
    {
        MaxFace& cFace = pNode->m_lFaces[nIndex];
        Vector& vSecond = m_pPositions[cFace.m_anVertexIndices[1]];
        Vector& vThird = m_pPositions[cFace.m_anVertexIndices[2]];
        Vector& vFirst = m_pPositions[cFace.m_anVertexIndices[0]];
        cFace.m_vNormal = GetFaceNormal(vSecond, vThird, vFirst);
        nIndex++;
    }

    for (nIndex = 0; nIndex < pNode->m_nVertexCount; ++nIndex)
    {
        Vector vNormal = Vector(0.0f, 0.0f, 0.0f);
        for (int nFace = 0; nFace < pNode->m_lVertexFaces[nIndex].GetSize(); ++nFace)
        {
            vNormal += pNode->m_lFaces[pNode->m_lVertexFaces[nIndex][nFace]].m_vNormal;
        }
        vNormal = normalize(vNormal);
        m_pNormals[nIndex] = vNormal;
    }
}

// PC 0x00605E80
void PartCloth::CalculateBounds()
{
    List<int>& lVertices = ((MdlNodeCloth*)m_pMdlNode)->m_lBoundsVertices;
    Vector& vFirst = m_pPositions[lVertices[0]];
    m_vMinimum = vFirst;
    m_vMaximum = vFirst;
    for (int nIndex = 1; nIndex < lVertices.GetSize(); ++nIndex)
    {
        Vector& vPosition = m_pPositions[lVertices[nIndex]];
        if (vPosition.m_fX < m_vMinimum.m_fX)
        {
            m_vMinimum.m_fX = vPosition.m_fX;
        }
        else if (vPosition.m_fX > m_vMaximum.m_fX)
        {
            m_vMaximum.m_fX = vPosition.m_fX;
        }
        if (vPosition.m_fY < m_vMinimum.m_fY)
        {
            m_vMinimum.m_fY = vPosition.m_fY;
        }
        else if (vPosition.m_fY > m_vMaximum.m_fY)
        {
            m_vMaximum.m_fY = vPosition.m_fY;
        }
        if (vPosition.m_fZ < m_vMinimum.m_fZ)
        {
            m_vMinimum.m_fZ = vPosition.m_fZ;
        }
        else if (vPosition.m_fZ > m_vMaximum.m_fZ)
        {
            m_vMaximum.m_fZ = vPosition.m_fZ;
        }
    }
}

void PartDanglyBone::AnimateDanglyBones(Part* pPart, const Vector& vPosition, const Quaternion& qOrientation)
{
    if (currentscene != NULL)
    {
        PartDanglyBone* pDanglyBone = pPart->AsPartDanglyBone();
        if (pPart->m_pAurObject->GetBaseAnimationSpeed() < 0.05f)
        {
            return;
        }
        pDanglyBone->AnimateDanglyBone(vPosition, qOrientation, false);
    }
}

// PC 0x00605F80
void PartDanglyBone::SetupAnimationState(DanglyBoneAnimationState nState, const Vector& vPosition, const Quaternion& qOrientation, bool bReset)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    Vector vBonePosition = vPosition + qOrientation * pNode->m_vPosition;
    switch (nState)
    {
    case DANGLY_BONE_STATE_PHYSICAL:
        m_fAngularSpeed = 0.0f;
        m_vAngularAxis = Vector(1.0f, 0.0f, 0.0f);
        m_vPreviousPosition = vBonePosition;
        m_vLastPosition = vBonePosition;
        m_qLastOrientation = qOrientation;
        m_fTimeStep = 0.05f;
        break;
    case DANGLY_BONE_STATE_INTERPOLATE_TO_NORMAL:
        m_vPreviousPosition = -qOrientation * m_vBoneDirection;
        m_fTimeStep = 0.0f;
        m_fAngularSpeed = DANGLY_BONE_INTERPOLATE_TIME;
        break;
    default:
        return;
    }
    m_nState = nState;
    if (bReset)
    {
        Vector vEnd = vBonePosition + m_vBoneDirection * pNode->GetLength();
        Quaternion qWorld = qOrientation * m_qOrientation;
        for (int nChild = 0; nChild < m_lstChildren.m_nCount; ++nChild)
        {
            PartDanglyBone* pChild = m_lstChildren[nChild]->AsPartDanglyBone();
            if (pChild != NULL)
            {
                pChild->SetupAnimationState(nState, vEnd, qWorld, bReset);
            }
        }
    }
}

// PC 0x00606C00
void PartDanglyBone::AnimateDanglyBoneInterpolateToNormal(const Vector& vPosition, const Quaternion& qOrientation, bool* pbCollided, bool* pbMoved, float fTimeStep)
{
    MdlNode* pNode = m_pMdlNode;
    float& fElapsed = m_fTimeStep;
    float& fDuration = m_fAngularSpeed;
    fElapsed += fTimeStep;
    if (fElapsed >= fDuration)
    {
        Quaternion qWorld = qOrientation * pNode->m_qOrientation;
        m_vBoneDirection = qWorld.xdir();
        m_qOrientation = pNode->m_qOrientation;
        SetupAnimationState(DANGLY_BONE_STATE_PHYSICAL, vPosition, qOrientation, false);
    }
    else
    {
        float fRatio = fElapsed / fDuration;
        Vector vStart = m_vPreviousPosition;
        Vector vAxis;
        Vector vEnd = pNode->m_qOrientation.xdir();
        float fCosine = vStart * vEnd;
        if (fCosine != 0.0f)
        {
            float fStartSquared = vStart * vStart;
            float fEndSquared = vEnd * vEnd;
            fCosine /= sqrtf(fStartSquared * fEndSquared);
            if (fCosine < -1.0f)
            {
                fCosine = -1.0f;
            }
            else if (fCosine > 1.0f)
            {
                fCosine = 1.0f;
            }
        }
        normalizedcross(vAxis, vStart, vEnd);
        m_vBoneDirection = qOrientation * RobustRotation(vStart, vAxis, acosf(fCosine) * fRatio);
        Quaternion qRotation = RotationArc(xaxis, m_vBoneDirection);
        m_qOrientation = -qOrientation * qRotation;
        m_qOrientation = m_qOrientation * Quaternion(xaxis, RollWithRespectTo(m_qOrientation, pNode->m_qOrientation, xaxis) * -0.017453292f);
    }
}

// PC 0x00607190
void PartDanglyBone::Integrate(const Vector& vPosition, const Quaternion& qOrientation, Vector& vDirection, Vector& vVelocity, float& fAngle, bool bCollide, float fTimeStep)
{
    Vector vBonePosition = qOrientation * m_vPosition + vPosition;
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fLength = pNode->m_fLength;
    fAngle = m_fAngularSpeed;
    vVelocity = m_vAngularAxis;
    vDirection = m_vBoneDirection;
    Vector vEnd = fLength * vDirection + vBonePosition;
    Vector vForce = CalculateForce(qOrientation, fTimeStep, vEnd);
    if (!bCollide && fTimeStep != 0.0f && m_fTimeStep != 0.0f)
    {
        Vector vPreviousVelocity = (m_vLastPosition - m_vPreviousPosition) / m_fTimeStep;
        Vector vCurrentVelocity = (vBonePosition - m_vLastPosition) / fTimeStep;
        Vector vAcceleration = (vCurrentVelocity - vPreviousVelocity) / ((fTimeStep + m_fTimeStep) * 0.5f);
        if (magnitude(vAcceleration) <= DANGLY_BONE_MAXIMUM_ACCELERATION)
        {
            const Vector& vInertia = vAcceleration * (pNode->m_fMass * -DANGLY_BONE_INERTIA);
            vForce += vInertia;
        }
    }
    if (fTimeStep != 0.0f)
    {
        Vector vLastVelocity = (vBonePosition - m_vLastPosition) / fTimeStep;
        Vector vDrag = -vLastVelocity * DANGLY_BONE_DRAG;

        if (magnitude(vDrag) > DANGLY_BONE_MAXIMUM_DRAG)
        {
            vDrag = normalize(vDrag) * DANGLY_BONE_MAXIMUM_DRAG;
        }
        vForce += vDrag;
    }
    if (bCollide)
    {
        Vector& vTotalForce = vForce;
        vTotalForce.m_fX = 0.0f;
        vTotalForce.m_fY = 0.0f;
        vTotalForce.m_fZ = 0.0f;
    }

    Vector vTangent(0.0f, 0.0f, 0.0f);
    Vector vTorque = cross(vDirection, vForce);
    float fTorque = magnitude(vTorque);
    float fAcceleration = (fTorque * fLength) / (fLength * pNode->m_fMass);
    vTorque /= fTorque;
    fAngle *= 1.0f - fTimeStep * m_fDampening;
    if (fAngle > 0.0f)
    {
        Vector vOldTangent;
        Vector vNewTangent;
        vOldTangent = fLength * fAngle * cross(m_vAngularAxis, vDirection);
        vNewTangent = fAcceleration * fTimeStep * cross(vTorque, vDirection);
        vTangent = vOldTangent + vNewTangent;
        vVelocity = cross(vDirection, vTangent);
        fAngle = magnitude(vVelocity) / fLength;
        if (fAngle >= 0.000001f)
        {
            vVelocity /= fAngle * fLength;
        }
        else
        {
            vVelocity = xaxis;
            fAngle = 0.0f;
        }
    }
    else
    {
        fAngle = fAcceleration * fTimeStep;
        if (fAngle > 0.000001f)
        {
            vVelocity = vTorque;
        }
        else
        {
            vVelocity = xaxis;
            fAngle = 0.0f;
        }
    }

    if (bCollide)
    {
        vVelocity = xaxis;
        fAngle = 0.0f;
    }
    else if (fAngle > 0.000001f)
    {
        float fRotation = fTimeStep * fAngle;
        fRotation = fRotation > 0.0f ? fRotation : 0.0f;
        vDirection = RobustRotation(vDirection, vVelocity, fRotation);
    }
    if (bCollide)
    {
        vDirection = qOrientation * (-m_qLastOrientation * vDirection);
    }
    vDirection /= magnitude(vDirection);
}

// PC 0x00600800
Vector PartDanglyBone::CalculateForce(const Quaternion& qOrientation, float fTimeStep, const Vector& vWind)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fGravityMultiplier = 1.0f;
    WindManager* pWindManager = 0;
    if (m_pAurObject->m_pScene != NULL)
    {
        pWindManager = m_pAurObject->m_pScene->m_pWindManager;
    }
    if (m_pAurObject->m_pPartGob != NULL)
    {
        fGravityMultiplier = m_pAurObject->m_pPartGob->m_fGravityMultiplier;
    }
    Vector vForce;
    Vector vLocalGravity = qOrientation * (pNode->m_qOrientation * pNode->m_vLocalGravity);
    vForce += vLocalGravity * (fGravityMultiplier * pNode->m_fMass);
    vForce += pNode->m_vGlobalGravity * (fGravityMultiplier * pNode->m_fMass);
    if (pWindManager != NULL)
    {
        vForce += pWindManager->GetGlobalWindNoPoint(vWind, fTimeStep, false) * DANGLY_BONE_WIND_SCALE;
    }
    return vForce;
}

// PC 0x0060E980
void PartDanglyBone::AnimateDanglyBone(const Vector& vPosition, const Quaternion& qOrientation, bool bForce)
{
    bool bMoved;
    float fSpeed = m_pAurObject->GetBaseAnimationSpeed();
    float fTimeStep = ((DeltaT < 0.05f ? DeltaT : 0.05f) * fSpeed);
    switch (m_nState)
    {
    case DANGLY_BONE_STATE_PHYSICAL:
        AnimateDanglyBonePhysical(vPosition, qOrientation, &bForce, &bMoved, fTimeStep);
        break;
    case DANGLY_BONE_STATE_INTERPOLATE_TO_NORMAL:
        AnimateDanglyBoneInterpolateToNormal(vPosition, qOrientation, &bForce, &bMoved, fTimeStep);
        break;
    default:
        return;
    }
    Vector vBonePosition = vPosition + qOrientation * m_vPosition;
    Quaternion qWorld = qOrientation * m_qOrientation;
    for (int nChild = 0; nChild < m_lstChildren.m_nCount; ++nChild)
    {
        PartDanglyBone* pChild = m_lstChildren[nChild]->AsPartDanglyBone();
        if (pChild != NULL)
        {
            pChild->AnimateDanglyBone(vBonePosition, qWorld, bForce);
        }
    }
}

// PC 0x0060E1D0
void PartDanglyBone::AnimateDanglyBonePhysical(const Vector& vPosition, const Quaternion& qOrientation, bool* pbCollided, bool* pbMoved, float fTimeStep)
{
    bool bCollided = *pbCollided;
    MdlNode* pNode = m_pMdlNode;
    Vector vBonePosition;
    vBonePosition = qOrientation * m_vPosition + vPosition;
    Vector vAxis;
    vAxis = m_vAngularAxis;
    float fSpeed = m_fAngularSpeed;
    Vector vDirection(0.0f, 0.0f, 0.0f);
    vDirection = m_vBoneDirection;
    Vector vNewDirection;
    vNewDirection = m_vBoneDirection;
    int nResult;
    {
        Vector vNormal(0.0f, 0.0f, 0.0f);
        float fCollisionAngle;
        nResult = CollisionConstraint(vNewDirection, vNormal, &fCollisionAngle, vBonePosition, vDirection);
    }
    if (nResult == 0 || nResult == 1)
    {
        if (nResult == 1)
        {
            vDirection = vNewDirection;
        }
        vNewDirection = vDirection;
        Integrate(vPosition, qOrientation, vNewDirection, vAxis, fSpeed, bCollided, fTimeStep);
        int bSatisfied = SatisfyConstraints(vPosition, qOrientation, vDirection, vNewDirection, vAxis, fSpeed, &bCollided, fTimeStep);
        if (!bSatisfied)
        {
            if (fabsf(fSpeed) > DANGLY_BONE_MAXIMUM_SPEED)
            {
                fSpeed = (fSpeed > 0.0f ? 1 : -1) * DANGLY_BONE_MAXIMUM_SPEED;
            }
            m_qOrientation = RotationArc(xaxis, -qOrientation * vNewDirection);
            m_qOrientation = m_qOrientation * Quaternion(xaxis, RollWithRespectTo(m_qOrientation, pNode->m_qOrientation, xaxis) * -0.017453292f);
            m_vBoneDirection = vNewDirection;
            m_vAngularAxis = vAxis;
            m_fAngularSpeed = fSpeed;
            m_vPreviousPosition = m_vLastPosition;
            m_vLastPosition = vBonePosition;
            m_fTimeStep = fTimeStep;
            m_qLastOrientation = qOrientation;
            *pbCollided = bCollided;
            return;
        }
    }
    SetupAnimationState(DANGLY_BONE_STATE_INTERPOLATE_TO_NORMAL, vPosition, qOrientation, false);
}

// PC 0x00600B00
void PartDanglyBone::ConeConstraint(Vector& vDirection, const Quaternion& qOrientation)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fConstraintAngle = pNode->m_fConstraintAngle;
    if (fConstraintAngle == -1.0f)
    {
        return;
    }
    Vector vAxis = pNode->m_vLocalGravity;
    if (vAxis.m_fX != 0.0f || vAxis.m_fY != 0.0f || vAxis.m_fZ != 0.0f)
    {
        vAxis = (qOrientation * pNode->m_qOrientation) * vAxis;
        vAxis.Normalize();
        float fCosine = vAxis * vDirection;
        if (fCosine < fConstraintAngle)
        {
            Vector vPerpendicular = cross(vAxis, vDirection);
            Quaternion qRotation(vPerpendicular, acos(fConstraintAngle));
            vDirection = qRotation * vAxis;
        }
    }
}

// PC 0x0060CFE0
int PartDanglyBone::SatisfyConstraints(const Vector& vPosition, const Quaternion& qOrientation, const Vector& vOrigin, Vector& vDirection, Vector& vVelocity, float& fAngle, bool* pbCollided, float fTimeStep)
{
    Vector vBonePosition = qOrientation * m_vPosition + vPosition;
    Vector vNormal(0.0f, 0.0f, 0.0f);
    ConeConstraint(vDirection, qOrientation);
    Vector vNewDirection = vDirection;
    float fCollisionAngle;
    int nResult = CollisionConstraint(vNewDirection, vNormal, &fCollisionAngle, vBonePosition, vOrigin);
    if (nResult == 0)
    {
        return 0;
    }
    if (nResult == 1)
    {
        vDirection = vNewDirection;
        vNormal.Normalize();
        RotateInPlaneOfCollision(vDirection, vVelocity, fAngle, vNormal, (1.0f - fCollisionAngle) * fTimeStep, vBonePosition);
        return 0;
    }
    return 1;
}

// PC 0x0060BEB0
void PartDanglyBone::RotateInPlaneOfCollision(Vector& vDirection, Vector& vVelocity, float& fAngle, const Vector& vNormal, float fTimeStep, const Vector& vPosition)
{
    float fLength = ((MdlNodeDanglyBone*)m_pMdlNode)->m_fLength;
    Vector vTangent = fLength * fAngle * cross(vVelocity, vDirection);
    float fDot = vTangent * vNormal;
    vTangent -= fDot * vNormal;
    Vector vAxis;
    float fNewAngle;
    bool bSlide = false;
    if (!(magnitude(vTangent) <= 0.000001f))
    {
        float fSpeed = magnitude(vTangent);
        Vector vNewTangent = vTangent + magnitude(vTangent) * vNormal * DANGLY_BONE_SLIDE_PUSH;
        vNewTangent *= fSpeed / magnitude(vNewTangent);
        vAxis = cross(vDirection, vNewTangent) / fLength;
        fNewAngle = magnitude(vAxis);
        if (!(fNewAngle <= 0.000001f))
        {
            vAxis /= fNewAngle;
            bSlide = true;
        }
    }
    if (!bSlide)
    {
        vVelocity = xaxis;
        fAngle = 0.0f;
    }
    else
    {
        fNewAngle *= DANGLY_BONE_SLIDE_FRICTION;
        Vector vNewDirection = RobustRotation(vDirection, vAxis, fNewAngle * fTimeStep);
        if (CollisionOccurs(vNewDirection, vPosition, 0.0f))
        {
            float fSpeed = magnitude(vTangent);
            Vector vNewTangent = vTangent + magnitude(vTangent) * vNormal * DANGLY_BONE_COLLISION_PUSH;
            vNewTangent *= fSpeed / magnitude(vNewTangent);
            vVelocity = cross(vDirection, vNewTangent) / fLength;
            fAngle = magnitude(vVelocity);
            if (fAngle <= 0.000001f)
            {
                vVelocity = xaxis;
                fAngle = 0.0f;
            }
            else
            {
                vVelocity /= fAngle;
            }
        }
        else
        {
            vDirection = vNewDirection;
            vVelocity = vAxis;
            fAngle = fNewAngle;
        }
    }
}

// PC 0x00600EF0
bool DCTestLozengeCollide(float fAngle, float* pfOffsets, float fOffset, float* pfCos, float fCos,
                          float* pfSin, float fSin, float fLength, float fHalfHeight, float fRadiusSq,
                          const Vector& vPosition, Vector* pvCorners, const Vector& vCosAxis,
                          const Vector& vSinAxis)
{
    float fAngleCos = cos(fAngle);
    float fAngleSin = sin(fAngle);
    float fHeight = (fAngleCos * fCos + fAngleSin * fSin) * fLength + fOffset;
    if (fabs(fHeight) >= fHalfHeight)
    {
        return false;
    }
    float afDistances[4];
    int i;
    for (i = 0; i < 4; i++)
    {
        afDistances[i] = (fAngleCos * pfCos[i] + fAngleSin * pfSin[i]) * fLength + pfOffsets[i];
        if (afDistances[i] >= 0.0f && afDistances[i] * afDistances[i] + fHeight * fHeight >= fRadiusSq)
        {
            return false;
        }
    }
    for (i = 0; i < 4; i++)
    {
        int nNext = (i + 1) & 3;
        if (afDistances[i] >= 0.0f && afDistances[nNext] >= 0.0f)
        {
            float fDeltaX = (fAngleCos * vCosAxis.m_fX + fAngleSin * vSinAxis.m_fX) * fLength + (vPosition.m_fX - pvCorners[nNext].m_fX);
            float fDeltaY = (fAngleSin * vSinAxis.m_fY + fAngleCos * vCosAxis.m_fY) * fLength + (vPosition.m_fY - pvCorners[nNext].m_fY);
            float fDeltaZ = (fAngleSin * vSinAxis.m_fZ + fAngleCos * vCosAxis.m_fZ) * fLength + (vPosition.m_fZ - pvCorners[nNext].m_fZ);
            if (fDeltaZ * fDeltaZ + fDeltaY * fDeltaY + fDeltaX * fDeltaX >= fRadiusSq)
            {
                return false;
            }
        }
    }
    return true;
}

// PC 0x0060ABA0
void PartDanglyBone::GetPossibleColliders(List<PartCollision*>& lstColliders, const Vector& vPosition)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    lstColliders.m_nCount = 0;
    lstColliders.allocate(100);
    lstColliders.m_nCount = 0;
    if (pNode->m_bLocalCollisions)
    {
        lstColliders.EnsureCapacity(m_lColliders.GetSize());
        memcpy(lstColliders.m_pList + lstColliders.GetSize(), m_lColliders.m_pList, m_lColliders.GetSize() * sizeof(PartCollision*));
        lstColliders.m_nCount += m_lColliders.GetSize();
    }
}

// PC 0x0060AC20
void PartDanglyBone::FilterColliders(List<PartCollision*>& lstFiltered, const List<PartCollision*>& lstColliders, const Vector& vPosition, float fRadius)
{
    float fBoneRadius = ((MdlNodeDanglyBone*)m_pMdlNode)->m_fRadius;
    lstFiltered.EnsureCapacity(lstColliders.GetSize());
    lstFiltered.m_nCount = 0;
    for (int nIndex = 0; nIndex < lstColliders.GetSize(); ++nIndex)
    {
        PartCollision* pCollider = lstColliders[nIndex];
        if (pCollider->CollideSphere(vPosition, fBoneRadius, pCollider->GetClothRadius() - fRadius))
        {
            lstFiltered.Add(pCollider);
        }
    }
}

int danglybonecolliderscmp(const void* pFirst, const void* pSecond)
{
    float fFirst = pdanglybonecolliderscmpDistances[*(const int*)pFirst];
    float fSecond = pdanglybonecolliderscmpDistances[*(const int*)pSecond];
    if (fFirst < fSecond)
        return -1;
    if (fFirst > fSecond)
        return 1;
    return 0;
}

void PartDanglyBone::SortColliders(List<PartCollision*>& lstColliders, const Vector& vPosition)
{
    List<float> lstDistances;
    lstDistances.SetSize(lstColliders.m_nCount);
    for (int i = 0; i < lstColliders.m_nCount; i++)
    {
        lstDistances[i] = lstColliders[i]->DistanceToPoint(vPosition, lstColliders[i]->GetClothRadius());
    }

    List<int> lstOrder;
    lstOrder.SetSize(lstColliders.m_nCount);
    for (int i = 0; i < lstOrder.m_nCount; i++)
    {
        lstOrder[i] = i;
    }
    pdanglybonecolliderscmpDistances = lstDistances.m_pList;
    qsort(lstOrder.m_pList, lstOrder.m_nCount, sizeof(int), danglybonecolliderscmp);

    List<PartCollision*> lstUnsorted(lstColliders);
    for (int i = 0; i < lstColliders.m_nCount; i++)
    {
        lstColliders[i] = lstUnsorted[lstOrder[i]];
    }
}

// PC 0x00607B40
PartCollision* PartDanglyBone::GetTopCollider(const List<PartCollision*>& lstColliders, const Vector& vPosition)
{
    if (lstColliders.GetSize() == 0)
    {
        return NULL;
    }

    int nTop = 0;
    float fTopDistance = lstColliders[0]->DistanceToPoint(vPosition, lstColliders[0]->GetClothRadius());
    for (int nIndex = 1; nIndex < lstColliders.GetSize(); ++nIndex)
    {
        PartCollision* pCollider = lstColliders[nIndex];
        float fDistance = pCollider->DistanceToPoint(vPosition, pCollider->GetClothRadius());
        if (fDistance < fTopDistance)
        {
            fTopDistance = fDistance;
            nTop = nIndex;
        }
    }
    return lstColliders[nTop];
}

// PC 0x0060ACE0
bool PartDanglyBone::CollisionOccurs(const Vector& vDirection, const Vector& vOrigin, float fRadius)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fLength = pNode->m_fLength;
    Vector vEnd = fLength * vDirection + vOrigin;
    List<PartCollision*> lstPossible;
    List<PartCollision*> lstFiltered;
    GetPossibleColliders(lstPossible, vEnd);
    FilterColliders(lstFiltered, lstPossible, vEnd, fRadius);
    return lstFiltered.GetSize() > 0;
}

// PC 0x0060ADE0
int PartDanglyBone::CollisionConstraint(Vector& vDirection, Vector& vNormal, float* pfAngle, const Vector& vPosition, const Vector& vOrigin)
{
    List<PartCollision*> lstPossible;
    List<PartCollision*> lstColliders;
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fLength = pNode->m_fLength;
    Vector vEnd = fLength * vDirection + vPosition;
    GetPossibleColliders(lstPossible, vEnd);
    FilterColliders(lstColliders, lstPossible, vEnd, 0.0f);
    if (lstColliders.GetSize() == 0)
    {
        return 0;
    }

    List<PartCollision*> lstOriginColliders;
    Vector vOriginEnd;
    vOriginEnd = fLength * vOrigin + vPosition;
    FilterColliders(lstOriginColliders, lstPossible, vOriginEnd, 0.0f);
    Vector vAxis(0.0f, 0.0f, 0.0f);
    bool bMoved = true;
    PartCollision* pCollision;
    float fAngle;
    float fRotated;
    int nResult;
    if (lstOriginColliders.GetSize() != 0)
    {
        pCollision = GetTopCollider(lstOriginColliders, vOriginEnd);
        Vector vSurface = pCollision->NormalAtPoint(vPosition);
        normalizedcross(vAxis, vOrigin, vSurface);
        float fCosine = (vSurface * vOrigin) / sqrtf(magnitudesqr(vSurface) * magnitudesqr(vOrigin));
        fAngle = acosf(fCosine);
        vDirection = vOrigin;
        bMoved = false;
    }
    else
    {
        float fMagnitude = (vDirection * vDirection) * (vOrigin * vOrigin);
        float fCosine = vDirection * vOrigin;
        fCosine /= sqrtf(fMagnitude);
        fAngle = acosf(fCosine);
        normalizedcross(vAxis, vDirection, vOrigin);
        pCollision = GetTopCollider(lstColliders, vEnd);
    }

    float fRemaining = fAngle;
    int nIteration = 0;
    PartCollision* pLastCollision;
    while (pCollision != NULL && fRemaining > 0.0f && nIteration < 5)
    {
        nResult = RotateOutOfCollisionVolume(pCollision, vPosition, vDirection, vAxis, fRemaining, &fRotated);
        if (nResult != 0)
        {
            if (nIteration == 0 && lstOriginColliders.GetSize() == 0)
            {
                vDirection = vOrigin;
                fRotated = fAngle;
                nResult = 0;
                pLastCollision = pCollision;
            }
            pCollision = NULL;
            break;
        }
        vDirection = RobustRotation(vDirection, vAxis, fRotated);
        fRemaining -= fRotated;
        vEnd = fLength * vDirection + vPosition;
        FilterColliders(lstColliders, lstPossible, vEnd, 0.0f);
        if (lstColliders.GetSize() != 0)
        {
            pCollision = GetTopCollider(lstColliders, vEnd);
            ++nIteration;
        }
        else
        {
            pLastCollision = pCollision;
            pCollision = NULL;
        }
    }
    bool bBlocked = pCollision != NULL || nResult != 0;
    if (bBlocked)
    {
        return 2;
    }

    if (bMoved && 0.0f < fAngle)
    {
        *pfAngle = (fAngle - fRotated) / fAngle;
        *pfAngle = *pfAngle < 0.0f ? 0.0f : (*pfAngle > 1.0f ? 1.0f : *pfAngle);
    }
    else
    {
        *pfAngle = 1.0f;
    }
    if (IsNan(vDirection) || fabsf(magnitude(vDirection) - 1.0f) >= 0.001f)
    {
        return 100;
    }
    vNormal = pLastCollision->NormalAtPoint(vEnd);
    vDirection = normalize(vDirection);
    return 1;
}

// PC 0x00607BE0
int PartDanglyBone::RotateOutOfCollisionVolume(PartCollision* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle)
{
    int nType = pCollision->m_pMdlNode->AsMdlNodeCollision()->m_nNodeType;
    if (nType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
    {
        return RotateOutOfCollisionSphere(pCollision, vPosition, vStart, vEnd, fLength, pfAngle);
    }
    else if (nType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
    {
        return RotateOutOfCollisionCapsule(pCollision->AsPartCollisionCapsule(), vPosition, vStart, vEnd, fLength, pfAngle);
    }
    else if (nType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
    {
        return RotateOutOfCollisionLozenge(pCollision->AsPartCollisionLozenge(), vPosition, vStart, vEnd, fLength, pfAngle);
    }
    return 100;
}

// PC 0x00601090
int PartDanglyBone::RotateOutOfCollisionSphere(PartCollision* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    Vector vDelta;
    float fBoneRadius = pNode->m_fRadius;
    float fRadius = pCollision->GetClothRadius() + fBoneRadius;
    float fRadiusSquared = fRadius * fRadius;
    float fBoneLength = pNode->m_fLength;
    Vector vBoneEnd;
    vBoneEnd = fBoneLength * vStart + vPosition;
    float fBoneLengthSquared = fBoneLength * fBoneLength;
    Vector vCenter;
    vCenter = pCollision->GetCenter();
    Vector vDistance;
    vDistance = vBoneEnd - vCenter;
    if (!(vDistance * vDistance <= fRadiusSquared))
    {
        *pfAngle = 0.0f;
        return 0;
    }

    vDelta = vPosition - vCenter;
    float fDistance = magnitude(vDelta);
    Vector vDirection;
    if (fDistance != 0.0f)
    {
        vDirection = vDelta / fDistance;
    }
    else
    {
        vDirection = vStart;
    }
    Vector vProjected;
    vProjected = vDirection - (vDirection * vEnd) * vEnd;
    Vector vOut;
    vOut = vProjected * fBoneLength + vPosition;
    if (magnitudesqr(vOut - vCenter) >= fRadiusSquared)
    {
        Vector vBone = vStart;
        Vector vPerpendicular;
        vPerpendicular = cross(vEnd, vStart);
        float fBone = vBone * vDirection;
        float fPerpendicular = vPerpendicular * vDirection;
        float fTarget = (fRadiusSquared - fDistance * fDistance - fBoneLengthSquared) / (2.0f * (fDistance * fBoneLength));
        float fAngle = 1000.0f;
        if (fPerpendicular == 0.0f)
        {
            float fCos = fTarget / fBone;
            if (fCos < -1.0f)
            {
                fCos = -1.0f;
            }
            else if (fCos > 1.0f)
            {
                fCos = 1.0f;
            }
            fAngle = atan2f(sqrtf(1.0f - fCos * fCos), fCos);
            if (fAngle < 0.0f)
            {
                fAngle += 6.2831855f;
            }
        }
        else
        {

            float fRoot = (fPerpendicular * fPerpendicular + fBone * fBone) - fTarget * fTarget;
            if (!(fRoot > 0.0f))
            {
                fRoot = 0.0f;
            }
            float fSign = 1.0f;
            fRoot = sqrtf(fRoot);
            for (int nRoot = 0; nRoot < 2; ++nRoot)
            {
                float fCos = (fRoot * (fSign * fPerpendicular) + fTarget * fBone) / (fPerpendicular * fPerpendicular + fBone * fBone);
                if (-1.01f < fCos && fCos < 1.01f)
                {
                    if (fCos < -1.0f)
                    {
                        fCos = -1.0f;
                    }
                    else if (fCos > 1.0f)
                    {
                        fCos = 1.0f;
                    }
                    float fSin = (fTarget - fCos * fBone) / fPerpendicular >= 0.0f ? sqrtf(1.0f - fCos * fCos) : -sqrtf(1.0f - fCos * fCos);
                    float fRootAngle = atan2f(fSin, fCos);
                    if (fRootAngle < 0.0f)
                    {
                        fRootAngle += 6.2831855f;
                    }
                    if (fRootAngle < fAngle)
                    {
                        fAngle = fRootAngle;
                    }
                }
                fSign *= -1.0f;
            }
        }
        if (fAngle > fLength || fAngle < 0.0f)
        {
            return 2;
        }
        float fCosine = cosf(fAngle);
        float fSine = sinf(fAngle);
        vBoneEnd = fCosine * vBone + fSine * vPerpendicular;
        vDistance = vBoneEnd - vCenter;
        if (vDistance * vDistance <= fRadiusSquared)
        {
            float fHigh = fAngle + 0.0087266462f < fLength ? fAngle + 0.0087266462f : fLength;
            fCosine = cosf(fHigh);
            fSine = sinf(fHigh);
            vBoneEnd = fCosine * vBone + fSine * vPerpendicular;
            vDistance = vBoneEnd - vCenter;
            if (vDistance * vDistance <= fRadiusSquared)
            {
                return 2;
            }
            float fLow = fAngle;
            while (fLow + 0.00017453292f < fHigh)
            {
                fAngle = (fLow + fHigh) * 0.5f;
                fCosine = cosf(fAngle);
                fSine = sinf(fAngle);
                vBoneEnd = fCosine * vBone + fSine * vPerpendicular;
                vDistance = vBoneEnd - vCenter;
                if (vDistance * vDistance <= fRadiusSquared)
                {
                    fLow = fAngle;
                }
                else
                {
                    fHigh = fAngle;
                }
            }
            fAngle = fHigh;
        }
        *pfAngle = fAngle;
        return 0;
    }
    return 2;
}

// PC 0x00601950
int PartDanglyBone::RotateOutOfCollisionCapsule(PartCollisionCapsule* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle)
{
    Vector vSide;
    Vector vCapsule;
    Vector vOther;
    Vector vBone;
    Vector vDelta;
    vCapsule = *pCollision->GetEnd2() - pCollision->m_vCenter;
    float fCapsuleLength = magnitude(vCapsule);
    if (fCapsuleLength < 0.001f)
    {
        return RotateOutOfCollisionSphere(pCollision, vPosition, vStart, vEnd, fLength, pfAngle);
    }
    vCapsule /= fCapsuleLength;
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    float fBoneLength = pNode->m_fLength;
    float fBoneRadius = pNode->m_fRadius;
    float fRadius = pCollision->GetClothRadius() + fBoneRadius;
    vBone = vStart;
    Vector vPerpendicular;
    vPerpendicular = cross(vEnd, vBone);
    vDelta = vPosition - pCollision->m_vCenter;
    normalizedcross(vSide, vCapsule, vDelta);
    vOther = cross(vSide, vCapsule);
    float fDeltaCapsule = vDelta * vCapsule;
    float fDeltaOther = vDelta * vOther;
    float fBoneOther = vBone * vOther;
    float fBoneSide = vBone * vSide;
    float fBoneCapsule = vBone * vCapsule;
    float fPerpendicularOther = vPerpendicular * vOther;
    float fPerpendicularSide = vPerpendicular * vSide;
    float fPerpendicularCapsule = vPerpendicular * vCapsule;
    float fLow = 0.0f;
    bool bFound = false;
    bool bLast = false;
    float fRadiusSquared = fRadius * fRadius;
    float fHigh = DANGLY_BONE_COLLISION_ANGLE_STEP;
    do
    {
        if (fHigh >= fLength)
        {
            fHigh = fLength;
            bLast = true;
        }
        float fCos = cosf(fHigh);
        float fSin = sinf(fHigh);
        float fOther = (fPerpendicularOther * fSin + fCos * fBoneOther) * fBoneLength + fDeltaOther;
        float fSide = (fPerpendicularSide * fSin + fCos * fBoneSide) * fBoneLength;
        float fAlong = (fSin * fPerpendicularCapsule + fCos * fBoneCapsule) * fBoneLength + fDeltaCapsule;
        float fSideSquared = fSide * fSide;
        float fOtherSquared = fOther * fOther;
        if (fOtherSquared + fSideSquared >= fRadiusSquared ||
            (fAlong < 0.0f && fAlong * fAlong + fOtherSquared + fSideSquared >= fRadiusSquared) ||
            (fAlong > fCapsuleLength && (fAlong - fCapsuleLength) * (fAlong - fCapsuleLength) + fOtherSquared + fSideSquared >= fRadiusSquared))
        {
            bFound = true;
            bLast = true;
        }
        fHigh += DANGLY_BONE_COLLISION_ANGLE_STEP;
    } while (!bLast);
    if (!bFound)
    {
        return 2;
    }

    while (fLow + DANGLY_BONE_COLLISION_ANGLE_TOLERANCE < fHigh)
    {
        float fAngle = (fHigh + fLow) / DANGLY_BONE_COLLISION_ANGLE_DIVISOR;
        float fCos = cosf(fAngle);
        float fSin = sinf(fAngle);
        float fOther = (fPerpendicularOther * fSin + fCos * fBoneOther) * fBoneLength + fDeltaOther;
        float fSide = (fPerpendicularSide * fSin + fCos * fBoneSide) * fBoneLength;
        float fAlong = (fSin * fPerpendicularCapsule + fCos * fBoneCapsule) * fBoneLength + fDeltaCapsule;
        float fSideSquared = fSide * fSide;
        float fOtherSquared = fOther * fOther;
        if (fOtherSquared + fSideSquared >= fRadiusSquared ||
            (fAlong < 0.0f && fAlong * fAlong + fOtherSquared + fSideSquared >= fRadiusSquared) ||
            (fAlong > fCapsuleLength && (fAlong - fCapsuleLength) * (fAlong - fCapsuleLength) + fOtherSquared + fSideSquared >= fRadiusSquared))
        {
            fHigh = fAngle;
        }
        else
        {
            fLow = fAngle;
        }
    }
    *pfAngle = fHigh;
    return 0;
}
// PC 0x00601EF0
int PartDanglyBone::RotateOutOfCollisionLozenge(PartCollisionLozenge* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle)
{
    Vector vDelta;
    const CCdParallelogram* pParallelogram = pCollision->GetParallelogram();
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    Vector vNormal;
    Vector vBone;
    Vector vBoneEnd;
    float fBoneLength = pNode->m_fLength;
    float fBoneRadius = pNode->m_fRadius;
    float fRadius = pCollision->GetClothRadius() + fBoneRadius;
    vBoneEnd = fBoneLength * vStart + vPosition;
    vNormal = cross(pParallelogram->GetVertex(1) - pParallelogram->GetVertex(0), pParallelogram->GetVertex(3) - pParallelogram->GetVertex(0));
    DistPointParallelogram(vBoneEnd, *pParallelogram, vNormal, NULL);
    vNormal /= magnitude(vNormal);

    vDelta = vPosition - pParallelogram->GetVertex(0);
    Vector avCorners[4];
    float fOffset = vNormal * vDelta;
    Vector avEdges[4];
    Vector avNormals[4];
    float afOffsets[4];
    float afCos[4];
    float afSin[4];
    if (fOffset >= 0.0f)
    {
        avCorners[0] = pParallelogram->GetVertex(0);
        avCorners[1] = pParallelogram->GetVertex(1);
        avCorners[2] = pParallelogram->GetVertex(2);
        avCorners[3] = pParallelogram->GetVertex(3);
    }
    else
    {
        fOffset = -fOffset;
        vNormal = -vNormal;
        avCorners[0] = pParallelogram->GetVertex(0);
        avCorners[1] = pParallelogram->GetVertex(3);
        avCorners[2] = pParallelogram->GetVertex(2);
        avCorners[3] = pParallelogram->GetVertex(1);
    }
    for (int i = 0; i < 4; i++)
    {
        avEdges[i] = normalize(avCorners[(i + 1) & 3] - avCorners[i]);
    }
    for (int i = 0; i < 4; i++)
    {
        avNormals[i] = cross(avEdges[i], vNormal);
        afOffsets[i] = (vPosition - avCorners[i]) * avNormals[i];
    }
    vBone = vStart;
    Vector vPerpendicular;
    vPerpendicular = cross(vEnd, vBone);
    for (int i = 0; i < 4; i++)
    {
        afCos[i] = vBone * avNormals[i];
        afSin[i] = vPerpendicular * avNormals[i];
    }
    float fCos = vBone * vNormal;
    float fSin = vPerpendicular * vNormal;
    float fRadiusSquared = fRadius * fRadius;
    const float fAngleStep = DANGLY_BONE_COLLISION_ANGLE_STEP;
    const float fAngleTolerance = DANGLY_BONE_COLLISION_ANGLE_TOLERANCE;
    float fLow = 0.0f;
    bool bFound = false;
    bool bLast = false;
    float fHigh = fAngleStep;
    do
    {
        if (fHigh >= fLength)
        {
            fHigh = fLength;
            bLast = true;
        }
        bool bCollide = DCTestLozengeCollide(fHigh, afOffsets, fOffset, afCos, fCos, afSin, fSin, fBoneLength, fRadius, fRadiusSquared, vPosition, avCorners, vBone, vPerpendicular);
        if (!bCollide)
        {
            bFound = true;
            bLast = true;
        }
        fHigh += fAngleStep;
    } while (!bLast);
    if (!bFound)
    {
        return 2;
    }

    while (fLow + fAngleTolerance < fHigh)
    {
        float fAngle = (fHigh + fLow) / DANGLY_BONE_COLLISION_ANGLE_DIVISOR;
        bool bCollide = DCTestLozengeCollide(fAngle, afOffsets, fOffset, afCos, fCos, afSin, fSin, fBoneLength, fRadius, fRadiusSquared, vPosition, avCorners, vBone, vPerpendicular);
        if (bCollide)
        {
            fLow = fAngle;
        }
        else
        {
            fHigh = fAngle;
        }
    }
    *pfAngle = fHigh;
    return 0;
}

// PC 0x00607CA0
void Gob::ResetPhysicalStates()
{
    Vector vPosition;
    Quaternion qOrientation;
    for (int nIndex = 0; nIndex < m_lstDanglyBones.GetSize(); ++nIndex)
    {
        PartDanglyBone* pDanglyBone = m_lstDanglyBones[nIndex];
        if (pDanglyBone->m_pParent != NULL)
        {
            pDanglyBone->m_pParent->GetWorld(vPosition, qOrientation);
        }
        else
        {
            vPosition = m_vPosition;
            qOrientation = m_qOrientation;
        }
        pDanglyBone->SetToDefaultPosition(vPosition, qOrientation);
    }
}

char* resetphysicalstates(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "resetphysicalstates <gobname>";
    }
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Could not find gob";
    }
    pGob->ResetPhysicalStates();
    return "Success";
}

char* loadaddin(char* sArguments)
{
    char sName[64];
    char sModel[64];

    if (sscanf(sArguments, "%s %s", sName, sModel) != 2)
    {
        return "Incorrect number of params";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Couldn't find Gob";
    }
    pGob->LoadAddInAnimations(sModel, 0);
    return "SUCCESS";
}

char* removeaddin(char* sArguments)
{
    char sName[64];
    char sModel[64];

    int nArguments = sscanf(sArguments, "%s%s", sName, sModel);
    if (nArguments <= 0)
    {
        return "Incorrect number of params";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Couldn't find Gob";
    }
    pGob->PlayAnimation("NULL", 1.0f, 0, 0.0f, -1.0f, NULL);
    if (nArguments == 2)
    {
        pGob->RemoveAddInAnimations(sModel);
    }
    else
    {
        pGob->RemoveAddInAnimations(NULL);
    }
    return "Removed add-in anims";
}

// PC 0x00607D70
int Gob::GetAddInAnimationIndex(char* sName) const
{
    for (int nIndex = 0; nIndex < m_lstAddInAnimations.GetSize(); ++nIndex)
    {
        if (stricmp(sName, m_lstAddInAnimations[nIndex].m_pModel->m_sName) == 0)
        {
            return nIndex;
        }
    }
    return -1;
}

// PC 0x0060B490
void Gob::GetAddInAnimations(List<Model*>& lstModels) const
{
    lstModels.SetSize(m_lstAddInAnimations.GetSize());
    for (int nIndex = 0; nIndex < lstModels.GetSize(); ++nIndex)
    {
        lstModels[nIndex] = m_lstAddInAnimations[nIndex].m_pModel;
    }
}

// PC 0x0060C230
int Gob::LoadAddInAnimations(char* sName, int nPriority)
{
    Model* pModel;
    int nIndex = GetAddInAnimationIndex(sName);
    if (nIndex != -1)
    {
        pModel = m_lstAddInAnimations[nIndex].m_pModel;
        m_lstAddInAnimations.DelIndex(nIndex);
    }
    else
    {
        pModel = FindModel(sName);
        if (pModel == NULL)
        {
            char sMessage[256];
            safesprintf(sMessage, 256, "Could not find requested add in animation model %s.mdl", sName);
            return 0;
        }
        pModel->AddRef(this);
    }

    AddInAnimData cData;
    cData.m_pModel = pModel;
    cData.m_nFlags = nPriority;
    int nInsert;
    for (nInsert = 0; nInsert < m_lstAddInAnimations.GetSize(); ++nInsert)
    {
        if (m_lstAddInAnimations[nInsert].m_nFlags < nPriority)
        {
            break;
        }
    }
    m_lstAddInAnimations.Insert(cData, nInsert);
    return 1;
}

// PC 0x0060F720
void Gob::RemoveAddInAnimations(char* sName)
{
    if (sName == NULL)
    {
        for (int nIndex = m_lstAddInAnimations.GetSize() - 1; nIndex >= 0; --nIndex)
        {
            RemoveAddInAnimationModel(nIndex);
        }
    }
    else
    {
        int nIndex = GetAddInAnimationIndex(sName);
        if (nIndex != -1)
        {
            RemoveAddInAnimationModel(nIndex);
        }
    }
}

// PC 0x00607DB0
bool Gob::IsAddInAnimationLoaded(char* sName) const
{
    return GetAddInAnimationIndex(sName) != -1;
}

// PC 0x0060E760
void Gob::RemoveAddInAnimationModel(int nIndex)
{
    Model* pModel = m_lstAddInAnimations[nIndex].m_pModel;
    m_lstAddInAnimations.DelIndex(nIndex);
    if (pModel != NULL)
    {
        SafePointer<CAurObject> pThis(this);
        for (int nRun = m_lstAnimRuns.GetSize() - 1; nRun >= 0; --nRun)
        {
            AnimRun* pRun = m_lstAnimRuns[nRun];
            if ((Model*)pRun->m_pAnimation->m_pBinaryData == pModel)
            {
                m_lstAnimRuns.DelIndex(nRun);
                DeleteAnimRun(pRun, false);
                if (pThis == 0)
                {
                    return;
                }
            }
        }
        pModel->DelRef(this);
    }
}

// PC 0x0060D1D0
void Gob::DeleteAnimRun(AnimRun* pRun, bool bDeleteLookAt)
{
    SafePointer<CAurObject> pThis(this);
    if (pRun->m_pAnimation != NULL)
    {
        char sEvent[64];
        safesprintf(sEvent, 64, "done%s", pRun->m_pAnimation->m_sName);
        DoStringEvent(sEvent, NULL);
    }
    if (pThis != 0 && bDeleteLookAt)
    {
        if (m_pLookAtAnimation != NULL && m_pLookAtAnimation->m_pOutOfOrderRun == pRun)
        {
            m_pLookAtAnimation->m_pOutOfOrderRun = NULL;
            delete m_pLookAtAnimation;
            m_pLookAtAnimation = NULL;
        }
    }
    ::DeleteAnimRun(pRun);
}

// PC 0x00607DD0
bool Gob::IsForceAnimated()
{
    if (GetObjectFlags(GOB_FLAG_FORCE_ANIMATE) || GetObjectFlags(GOB_FLAG_ANIMATE_ALWAYS) ||
        GetObjectFlags(GOB_FLAG_SINGLE_FRAME_ANIMATE) || IsInCutscene())
    {
        return true;
    }
    for (int nIndex = 0; nIndex < m_lstAnimRuns.GetSize(); ++nIndex)
    {
        if (m_lstAnimRuns[nIndex]->m_nFlags & ANIMATION_FLAG_FORCE_ANIMATE)
        {
            return true;
        }
    }
    return false;
}

float CAurRenderOptions::GetAnimateHierarchyLODFarDefault()
{
    return 24.0f;
}

float CAurRenderOptions::GetAnimateHierarchyLODFar()
{
    return animatehierarchylodfar;
}

// PC 0x00602780
void CAurRenderOptions::SetAnimateHierarchyLODFar(float fDistance)
{
    animatehierarchylodfar = fDistance;
}

// PC 0x00602790
bool Gob::NeedToAnimate(float fTimeStep, bool& bAnimateRuns, bool& bAnimatePhysics, bool& bBehavior, bool& bAnimateHierarchy)
{
    if (m_pScene != NULL)
    {
        if (m_nAnimationFrame == m_pScene->m_nFrameCount)
        {
            return false;
        }
        CAurCamera* pCamera = AsCAurCamera();
        if (!m_pScene->IsAnimating() && pCamera == NULL)
        {
            return false;
        }
    }

    if (m_pModel == NULL)
    {
        bAnimateRuns = true;
        bAnimatePhysics = true;
        bAnimateHierarchy = true;
        bBehavior = m_pBehavior != NULL;
        return true;
    }

    bBehavior = m_pBehavior != NULL;
    if (IsForceAnimated() || GetObjectFlags(GOB_FLAG_ALWAYS_RENDER | GOB_FLAG_ANIMATE_ALWAYS) || m_bHasLights ||
        (char)m_pModel->m_Classification.m_bEmitterBounds || (char)m_pModel->m_Classification.m_bSelector ||
        (char)m_pModel->m_Classification.m_bSkipVisibilityCheck || (char)m_pModel->m_Classification.m_bDoor)
    {
        bAnimateRuns = true;
        bAnimatePhysics = true;
        bAnimateHierarchy = true;
        return true;
    }

    if (GetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME))
    {
        bool bNear = m_fLODDistance <= animatehierarchylodfar && m_fLODAlpha > 0.000001f;
        bAnimateHierarchy = bNear;
        bAnimateRuns = bNear;
        bAnimatePhysics = bNear || GetLODFadingEnabled();
        return true;
    }

    bAnimateRuns = false;
    bAnimateHierarchy = false;
    bAnimatePhysics = GetLODFadingEnabled();
    return true;
}

void Gob::UpdateAnimationCaches(bool bAnimated, bool bUpdated)
{
    if ((bAnimated || bUpdated) && m_pScene != NULL)
    {
        m_nAnimationFrame = m_pScene->m_nFrameCount;
    }
    if (bAnimated)
    {
        SetObjectFlags(GOB_FLAG_LOOSE_BOUNDING_BOX);
    }
}

// PC 0x00602930
void Gob::UpdateWind()
{
    if (GetObjectFlags(GOB_FLAG_WIND) && m_pScene != NULL && m_pScene->m_pWindManager != NULL)
    {
        float fRadius = m_fWindX == 0.0f ? 1.2f : m_fWindX;
        float fSpeed;
        if (m_fWindZ == 0.0f)
        {
            fSpeed = magnitude(m_vPosition - m_vPreviousPosition);
        }
        else
        {
            fSpeed = m_fWindZ;
        }
        if (fSpeed > 1.0f / 30.0f)
        {
            m_pScene->m_pWindManager->AddPointSourceWind(m_vPosition, fRadius, fSpeed, m_fWindY);
        }
    }
}

float GetDeltaBlendAlpha(AnimRun* pRun, float fTimeStep)
{
    float fTransitionTime = pRun->m_fTransitionTime;
    if (fTransitionTime <= 0.0f || pRun->m_fFadeTime + fTimeStep >= fTransitionTime)
    {
        return 1.0f;
    }

    return fTimeStep / fTransitionTime;
}

// PC 0x00602A20
void Gob::StartAnimRun(AnimRun* pRun)
{
    if ((pRun->m_nFlags & ANIMATION_FLAG_OUT_OF_PLACE) || pRun->m_fTransitionTime == 0.0f)
    {
        SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
    }
    if (pRun->m_nFlags & AnimRun::FLAG_NO_PART_GOB_RESET)
    {
        pRun->m_nFlags -= AnimRun::FLAG_NO_PART_GOB_RESET;
    }
    else
    {
        ResetPartGob();
    }
    char sEvent[64];
    safesprintf(sEvent, 64, "start%s", pRun->m_pAnimation->m_sName);
    DoStringEvent(sEvent, NULL);
}

float CAurRenderOptions::GetDanglyBoneLODFarDefault()
{
    return 24.0f;
}

float CAurRenderOptions::GetDanglyBoneLODFar()
{
    return danglybonelodfar;
}

// PC 0x00602AB0
void CAurRenderOptions::SetDanglyBoneLODFar(float fDistance)
{
    danglybonelodfar = fDistance;
}

// PC 0x00602AC0
float CAurRenderOptions::GetWindUpdateLODFarDefault()
{
    return 24.0f;
}

float CAurRenderOptions::GetWindUpdateLODFar()
{
    return windupdatelodfar;
}

// PC 0x00602AD0
void CAurRenderOptions::SetWindUpdateLODFar(float fDistance)
{
    windupdatelodfar = fDistance;
}

// PC 0x00610BD0
void Gob::Animate(float fTimeStep)
{
    if (!enablegobanimations)
    {
        return;
    }
    bool bAnimateRuns;
    bool bAnimatePhysics;
    bool bBehavior;
    bool bAnimateHierarchy;
    if (!NeedToAnimate(fTimeStep, bAnimateRuns, bAnimatePhysics, bBehavior, bAnimateHierarchy))
    {
        return;
    }

    SafePointer<CAurObject> pSafeObject(this);
    float fAnimationStep = fTimeStep * (GetAnimationSpeed() * GetBaseAnimationSpeed());
    if (bBehavior)
    {
        if (m_pBehavior == NULL)
        {
            return;
        }
        m_pBehavior->Control(fTimeStep);
        if (pSafeObject == 0)
        {
            return;
        }
    }

    if (bAnimateRuns)
    {
        if (m_pLookAtAnimation)
        {
            if (m_pLookAtAnimation->IsActive())
            {
                m_pLookAtAnimation->Control();
            }
            else
            {
                AnimRun* pRun = m_pLookAtAnimation->m_pOutOfOrderRun;
                if (pRun)
                {
                    m_lstAnimRuns.Remove(pRun);
                    m_pLookAtAnimation->m_pOutOfOrderRun = NULL;
                    DeleteAnimRun(pRun, false);
                    if (pSafeObject == 0)
                    {
                        return;
                    }
                }
                delete m_pLookAtAnimation;
                m_pLookAtAnimation = NULL;
            }
        }
        if (m_pModel && m_pModel->m_bAnimatedUVs)
        {
            int nVertexPool = m_pModel->m_pnVertexPools[7];
            g_pAnimTexData = (unsigned char*)D3DRender::LockPool(nVertexPool, 0, 0, D3DLOCK_DISCARD);
            ProceduralAnimateHierarchy(m_pRootPart, fAnimationStep);
            D3DRender::UnlockPool(m_pModel->m_pnVertexPools[7]);
            g_pAnimTexData = NULL;
        }
    }
    if (bAnimateRuns || bAnimatePhysics)
    {
        AnimateAnimRuns(fAnimationStep, bAnimateRuns, bAnimatePhysics);
        if (pSafeObject == 0)
        {
            return;
        }
    }
    if (bAnimateRuns)
    {
        for (int nTrail = 0; nTrail < m_lstWeaponTrails.GetSize(); ++nTrail)
        {
            ((PartWeaponTrail*)m_lstWeaponTrails[nTrail])->Animate(fAnimationStep);
        }
        if (m_fLODDistance < windupdatelodfar && m_fLODAlpha > 0.000001f)
        {
            UpdateWind();
        }
    }
    if (bAnimateHierarchy)
    {
        for (int nCollision = 0; nCollision < m_lstCollisions.GetSize(); ++nCollision)
        {
            m_lstCollisions[nCollision]->UpdatePos();
        }
    }
    if (bAnimateRuns)
    {
        if (GetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET))
        {
            ResetPhysicalStates();
            for (int nCloth = 0; nCloth < m_lstCloths.GetSize(); ++nCloth)
            {
                if (m_lstCloths[nCloth]->m_bWorldSpace)
                {
                    Vector vPosition;
                    Quaternion qOrientation;
                    m_lstCloths[nCloth]->Part::GetWorld(vPosition, qOrientation);
                    m_lstCloths[nCloth]->Move(vPosition, qOrientation);
                    for (int nStep = 0; nStep < 10; ++nStep)
                    {
                        m_lstCloths[nCloth]->AnimateFromBucket(fAnimationStep);
                    }
                }
            }
            ClearObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
        }
        if (m_fLODDistance < danglybonelodfar && m_fLODAlpha > 0.000001f)
        {
            Vector vPosition;
            Quaternion qOrientation;
            for (int nIndex = 0; nIndex < m_lstDanglyBones.GetSize(); ++nIndex)
            {
                PartDanglyBone* pDanglyBone = m_lstDanglyBones[nIndex];
                if (pDanglyBone->m_pParent != NULL)
                {
                    pDanglyBone->m_pParent->GetWorld(vPosition, qOrientation);
                }
                else
                {
                    vPosition = m_vPosition;
                    qOrientation = m_qOrientation;
                }
                PartDanglyBone::AnimateDanglyBones(pDanglyBone, vPosition, qOrientation);
            }
        }
    }
    if (bAnimatePhysics || bAnimateRuns)
    {
        if (m_pScene)
        {
            m_nAnimationFrame = m_pScene->m_nFrameCount;
        }
        if (bAnimateRuns)
        {
            SetObjectFlags(GOB_FLAG_LOOSE_BOUNDING_BOX);
        }
    }
}

// A key of a weighted run turns the head about three axes and each eye about two.
#define FACE_ANGLES 7

// PC 0x0060F760
void Gob::AnimateAnimRuns(float fTimeStep, bool bAnimateHierarchy, bool bAnimateEvents)
{
    SafePointer<CAurObject> pThis(this);
    int nRun;
    for (nRun = m_lstAnimRuns.m_nCount - 1; nRun >= 0; --nRun)
    {
        AnimRun* pRun = m_lstAnimRuns[nRun];
        if (pRun->m_nState == AnimRun::STATE_DONE)
        {
            List<AnimRun*>& lstRuns = m_lstAnimRuns;
            lstRuns.DelIndex(nRun);
            DeleteAnimRun(pRun, true);
            if (pThis == 0)
            {
                return;
            }
        }
    }

    bool bStartNext = true;
    bool bTransition = false;
    for (nRun = m_lstAnimRuns.m_nCount - 1; nRun >= 0; --nRun)
    {
        if (pThis == 0)
        {
            return;
        }
        AnimRun* pRun = m_lstAnimRuns[nRun];
        if (pRun->m_pAnimation == NULL)
        {
            pRun->m_nState = AnimRun::STATE_DONE;
            continue;
        }
        if (pRun->m_nState == AnimRun::STATE_DONE || pRun->m_nState == AnimRun::STATE_NONE)
        {
            continue;
        }
        if (pRun->m_nFlags & AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED)
        {
            if (!bStartNext)
            {
                continue;
            }
            pRun->m_nFlags -= AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED;
            StartAnimRun(pRun);
        }
        bStartNext = false;

        float fStep = fTimeStep * pRun->m_fSpeed;
        if (pRun->m_nState == AnimRun::STATE_FADING_IN || pRun->m_nState == AnimRun::STATE_FADING_OUT)
        {
            float fBlend;
            if (pRun->m_fTransitionTime <= 0.0f)
            {
                fBlend = 1.0f;
            }
            else if (fStep + pRun->m_fFadeTime >= pRun->m_fTransitionTime)
            {
                fBlend = 1.0f;
            }
            else
            {
                fBlend = fStep / pRun->m_fTransitionTime;
            }
            pRun->m_fFadeTime += fTimeStep;
            if (pRun->m_nState == AnimRun::STATE_FADING_IN)
            {
                pRun->m_fBlendWeight += fBlend;
                if (pRun->m_fBlendWeight >= 1.0f)
                {
                    pRun->m_fBlendWeight = 1.0f;
                    pRun->m_nState = AnimRun::STATE_PLAYING;
                    if (!(pRun->m_nFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING))
                    {
                        for (int nOther = nRun + 1; nOther < m_lstAnimRuns.m_nCount; ++nOther)
                        {
                            m_lstAnimRuns[nOther]->m_nState = AnimRun::STATE_DONE;
                        }
                    }
                    else
                    {
                        for (int nOther = nRun + 1; nOther < m_lstAnimRuns.m_nCount; ++nOther)
                        {
                            AnimRun* pOther = m_lstAnimRuns[nOther];
                            if (!(pOther->m_nFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING))
                            {
                                break;
                            }
                            if (pOther->m_nFlags & ANIMATION_FLAG_SETTABLE)
                            {
                                pOther->m_nState = AnimRun::STATE_DONE;
                            }
                        }
                    }
                }
            }
            else
            {
                pRun->m_fBlendWeight -= fBlend;
                if (pRun->m_fBlendWeight <= 0.0f)
                {
                    pRun->m_fBlendWeight = 0.0f;
                    pRun->m_nState = AnimRun::STATE_DONE;
                    continue;
                }
            }
        }

        if (pRun->m_nState != AnimRun::STATE_FADING_OUT)
        {
            pRun->m_fPreviousTime = pRun->m_fTime;
            pRun->m_fTime += fStep;
            float fLength;
            if (pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER)
            {
                fLength = ((OOAnimRun*)pRun)->m_fBlendTime;
            }
            else
            {
                fLength = pRun->m_pAnimation->m_fLength;
            }
            if ((pRun->m_fSpeed < 0.0f && pRun->m_fTime < 0.0f) ||
                (pRun->m_fSpeed >= 0.0f && pRun->m_fTime > fLength) ||
                (pRun->m_nFlags & ANIMATION_FLAG_STOP_OUT_OF_ORDER))
            {
                if (pRun->m_nFlags & ANIMATION_FLAG_NO_LOOP)
                {
                    bStartNext = true;
                    pRun->m_fFadeTime = 0.0f;
                    if (pRun->m_fSpeed < 0.0f)
                    {
                        pRun->m_fTime = 0.0f;
                    }
                    else
                    {
                        pRun->m_fTime = fLength;
                    }
                    if ((pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER) && pRun->m_fTransitionTime > 0.0f)
                    {
                        pRun->StartFadingOut();
                    }
                    else
                    {
                        pRun->m_nState = AnimRun::STATE_DONE;
                    }
                }
                else
                {
                    if (pRun->m_nFlags & AnimRun::FLAG_REPORT_LOOP_EVENTS)
                    {
                        char sEvent[64];
                        safesprintf(sEvent, 64, "loop%s", pRun->m_pAnimation->m_sName);
                        DoStringEvent(sEvent, NULL);
                    }
                    if (pRun->m_fSpeed >= 0.0f)
                    {
                        pRun->m_fTime -= pRun->m_pAnimation->m_fLength;
                        if (pRun->m_fTime > pRun->m_pAnimation->m_fLength)
                        {
                            pRun->m_fTime = pRun->m_pAnimation->m_fLength;
                        }
                    }
                    else
                    {
                        pRun->m_fTime += pRun->m_pAnimation->m_fLength;
                        if (pRun->m_fTime < 0.0f)
                        {
                            pRun->m_fTime = 0.0f;
                        }
                    }
                }
            }
        }

        int nEventFlags = 0;
        nEventFlags |= pRun->m_fSpeed < 0.0f ? 1 : 0;
        if (!(pRun->m_nFlags & ANIMATION_FLAG_NO_LOOP))
        {
            nEventFlags |= fStep > pRun->m_pAnimation->m_fLength ? Animation::EVENT_ALL : 0;
        }
        position_scale_factor = pRun->m_fScale;
        if (pRun->m_nFlags & AnimRun::FLAG_REPORT_KEYS)
        {
            AnimRun::m_pTraceRun = pRun;
            AnimRun::m_AnimFlags = nEventFlags;
            AnimRun::m_AnimLength = pRun->m_pAnimation->m_fLength;
        }

        if (bAnimateHierarchy)
        {
            if (pRun->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER)
            {
                OOAnimRun* pOutOfOrder = (OOAnimRun*)pRun;
                int nKey = 0;
                float fAlpha;
                float fTime = pOutOfOrder->m_fTime / pOutOfOrder->m_fBlendTime;
                if (pOutOfOrder->IsWeightedOOAnimRun())
                {
                    WeightedOOAnimRun* pWeighted = (WeightedOOAnimRun*)pRun;
                    for (; pWeighted->m_pStartValues[nKey] < fTime && nKey < pWeighted->m_nNumValues; ++nKey)
                    {
                    }
                    if (nKey == 0 || nKey == pWeighted->m_nNumValues)
                    {
                        fAlpha = 0.0f;
                    }
                    else
                    {
                        fAlpha = (fTime - pOutOfOrder->m_pStartValues[nKey - 1]) /
                                 (pOutOfOrder->m_pStartValues[nKey] - pOutOfOrder->m_pStartValues[nKey - 1]);
                    }
                }
                else
                {
                    for (; pOutOfOrder->m_pStartValues[nKey] < fTime && nKey < pOutOfOrder->m_nNumValues; ++nKey)
                    {
                    }
                    if (nKey == 0 || nKey == pOutOfOrder->m_nNumValues)
                    {
                        fAlpha = 0.0f;
                    }
                    else
                    {
                        fAlpha = (fTime - pOutOfOrder->m_pStartValues[nKey - 1]) /
                                 (pOutOfOrder->m_pStartValues[nKey] - pOutOfOrder->m_pStartValues[nKey - 1]);
                    }
                }

                if (pOutOfOrder->IsWeightedOOAnimRun())
                {
                    WeightedOOAnimRun* pWeighted = (WeightedOOAnimRun*)pRun;
                    int nPreviousKey = nKey - 1 < 0 ? 0 : nKey - 1;
                    Quaternion qFirst = YawPitchRoll(pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 2] * -2.0f, pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 1] * -2.0f, pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey] * 2.0f);
                    Quaternion qSecond = YawPitchRoll(pWeighted->m_pfTimes[FACE_ANGLES * nKey + 2] * -2.0f, pWeighted->m_pfTimes[FACE_ANGLES * nKey + 1] * -2.0f, pWeighted->m_pfTimes[FACE_ANGLES * nKey] * 2.0f);
                    float fYaw;
                    float fPitch;
                    Quaternion qHead = slerp(qFirst, qSecond, fAlpha);
                    fPitch = pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 3] * 2.0f;
                    fYaw = pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 4] * -2.0f;
                    qFirst = YawPitchRoll(fYaw, fPitch, 0.0f);
                    fPitch = pWeighted->m_pfTimes[FACE_ANGLES * nKey + 3] * 2.0f;
                    fYaw = pWeighted->m_pfTimes[FACE_ANGLES * nKey + 4] * -2.0f;
                    qSecond = YawPitchRoll(fYaw, fPitch, 0.0f);
                    Quaternion qLeftEye = slerp(qFirst, qSecond, fAlpha);
                    fPitch = pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 5] * 2.0f;
                    fYaw = pWeighted->m_pfTimes[FACE_ANGLES * nPreviousKey + 6] * -2.0f;
                    qFirst = YawPitchRoll(fYaw, fPitch, 0.0f);
                    fPitch = pWeighted->m_pfTimes[FACE_ANGLES * nKey + 5] * 2.0f;
                    fYaw = pWeighted->m_pfTimes[FACE_ANGLES * nKey + 6] * -2.0f;
                    qSecond = YawPitchRoll(fYaw, fPitch, 0.0f);
                    Quaternion qRightEye = slerp(qFirst, qSecond, fAlpha);

                    if (m_pHeadPart == NULL)
                    {
                        m_pHeadPart = FindPart(m_pRootPart, "head_bob");
                    }
                    if (m_pLeftEyePart == NULL)
                    {
                        m_pLeftEyePart = FindPart(m_pRootPart, "FBeyeL");
                    }
                    if (m_pRightEyePart == NULL)
                    {
                        m_pRightEyePart = FindPart(m_pRootPart, "FBeyeR");
                    }
                    if (m_pHeadPart != NULL && m_pLeftEyePart != NULL && m_pRightEyePart != NULL)
                    {
                        if (pRun->m_nState == AnimRun::STATE_FADING_OUT)
                        {
                            unsigned char nNoWeight = 0xff;
                            WeightedAnimateHierarchy(m_pRootPart, (MdlNodeAnim*)pRun->m_pAnimation->m_pRootNode, &nNoWeight,
                                                     &pWeighted->m_pnParts[nKey * (pWeighted->m_nStride + 3)],
                                                     pRun->m_fBlendWeight - 100.0f, pWeighted->m_nStride,
                                                     pWeighted->m_nEmotionalState, pWeighted->m_nPreviousEmotionalState, pWeighted->m_fTime);
                            m_pHeadPart->m_qOrientation = Interpolate(m_pHeadPart->m_pMdlNode->m_qOrientation, qHead, pRun->m_fBlendWeight);
                            m_pLeftEyePart->m_qOrientation = Interpolate(m_pLeftEyePart->m_qOrientation, qLeftEye * m_pLeftEyePart->m_qOrientation, pRun->m_fBlendWeight);
                            m_pRightEyePart->m_qOrientation = Interpolate(m_pRightEyePart->m_qOrientation, qRightEye * m_pRightEyePart->m_qOrientation, pRun->m_fBlendWeight);
                        }
                        else
                        {
                            WeightedAnimateHierarchy(m_pRootPart, (MdlNodeAnim*)pRun->m_pAnimation->m_pRootNode,
                                                     &pWeighted->m_pnParts[nPreviousKey * (pWeighted->m_nStride + 3)],
                                                     &pWeighted->m_pnParts[nKey * (pWeighted->m_nStride + 3)],
                                                     fAlpha, pWeighted->m_nStride,
                                                     pWeighted->m_nEmotionalState, pWeighted->m_nPreviousEmotionalState, pWeighted->m_fTime);
                            m_pHeadPart->m_qOrientation = qHead;
                            m_pLeftEyePart->m_qOrientation = qLeftEye * m_pLeftEyePart->m_qOrientation;
                            m_pRightEyePart->m_qOrientation = qRightEye * m_pRightEyePart->m_qOrientation;
                        }
                    }
                }
                else if (pRun->m_nState == AnimRun::STATE_FADING_OUT)
                {
                    AnimateHierarchy(m_pRootPart, (MdlNodeAnim*)pRun->m_pAnimation->m_pRootNode, pRun->m_pAnimation->m_bGobAnimation,
                                     ANIMATION_TRANSITION_TIME_ORIGIN, pOutOfOrder->m_pDeltaValues[nKey], pRun->m_fBlendWeight);
                }
                else
                {
                    int nPreviousKey = nKey - 1 < 0 ? 0 : nKey - 1;
                    AnimateHierarchy(m_pRootPart, (MdlNodeAnim*)pRun->m_pAnimation->m_pRootNode, pRun->m_pAnimation->m_bGobAnimation,
                                     pOutOfOrder->m_pDeltaValues[nPreviousKey], pOutOfOrder->m_pDeltaValues[nKey], fAlpha);
                }
            }
            else
            {
                AnimateHierarchy(m_pRootPart, (MdlNodeAnim*)pRun->m_pAnimation->m_pRootNode, pRun->m_pAnimation->m_bGobAnimation,
                                 ANIMATION_TRANSITION_TIME_ORIGIN - pRun->m_fPreviousTime, pRun->m_fTime, pRun->m_fBlendWeight);
                SetObjectFlags(GOB_FLAG_ANIMATION_LOD);
                if (pRun->m_nState == AnimRun::STATE_FADING_IN)
                {
                    bTransition = true;
                }
            }
            if (GetObjectFlags(GOB_FLAG_ANIMATE_ALWAYS))
            {
                SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
                ClearObjectFlags(GOB_FLAG_ANIMATE_ALWAYS);
            }
            ClearObjectFlags(GOB_FLAG_SINGLE_FRAME_ANIMATE);
        }
        AnimRun::m_pTraceRun = NULL;
        AnimRun::m_AnimFlags = 0;
        AnimRun::m_AnimLength = 0.0f;

        if (bTransition && m_pModel->m_lTransitionSnaps.GetSize() != 0)
        {
            List<Part*> lstParts;
            Vector vParentPosition;
            Vector vSecondPosition;
            Quaternion qParentOrientation;
            Quaternion qSecondOrientation;
            MakeInlinePartList(m_pRootPart, lstParts);
            for (int nSnap = 0; nSnap < m_pModel->m_lTransitionSnaps.m_nCount; ++nSnap)
            {
                TransitionSnap* pSnap = &m_pModel->m_lTransitionSnaps[nSnap];
                Part* pFirst = 0;
                Part* pSecond = 0;
                for (int nPart = 0; nPart < lstParts.m_nCount; ++nPart)
                {
                    if (lstParts[nPart]->m_pMdlNode == pSnap->m_pFirstNode)
                    {
                        pFirst = lstParts[nPart];
                        if (pFirst && pSecond)
                        {
                            break;
                        }
                    }
                    if (lstParts[nPart]->m_pMdlNode == pSnap->m_pSecondNode)
                    {
                        pSecond = lstParts[nPart];
                        if (pFirst && pSecond)
                        {
                            break;
                        }
                    }
                }
                if (pFirst && pSecond)
                {
                    if (pFirst->m_pParent != NULL)
                    {
                        pFirst->m_pParent->GetWorld(vParentPosition, qParentOrientation);
                    }
                    else
                    {
                        vParentPosition = m_vPosition;
                        qParentOrientation = m_qOrientation;
                    }
                    pSecond->GetWorld(vSecondPosition, qSecondOrientation);
                    Vector vPosition;
                    vPosition = qSecondOrientation * pSnap->m_vPosition + vSecondPosition;
                    Vector vDelta = vPosition - vParentPosition;
                    pFirst->m_vPosition = -qParentOrientation * vDelta;
                }
            }
        }
        if (bAnimateEvents)
        {
            float fPreviousTime = pRun->m_fPreviousTime;
            float fCurrentTime = pRun->m_fTime;
            Animation* pAnimation = pRun->m_pAnimation;
            AnimateEvents(this, pAnimation, fPreviousTime, fCurrentTime, nEventFlags);
        }
    }
}

void Gob::DoFirstAnimation()
{
    SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
}

// PC 0x00607E40
void Gob::AddAnimationFlag(int nFlag)
{
    int nIndex = m_lstAnimRuns.GetSize() - 1;
    if (nIndex >= 0)
    {
        m_lstAnimRuns[nIndex]->m_nFlags |= nFlag;
    }
}

// PC 0x00607E60
void Gob::RemoveAnimationFlag(int nFlag)
{
    int nIndex = m_lstAnimRuns.GetSize() - 1;
    if (nIndex >= 0)
    {
        AnimRun* pRun = m_lstAnimRuns[nIndex];
        if (pRun->m_nFlags != 0 && nFlag != 0)
        {
            pRun->m_nFlags -= nFlag;
        }
    }
}

// PC 0x00602AE0
void Gob::SetNeedsSpecialAnimReset()
{
    SetObjectFlags(GOB_FLAG_SPECIAL_ANIM_RESET);
}

char* addflag(char* sArguments)
{
    char sName[64];
    int nFlag;

    if (sscanf(sArguments, "%s %d", sName, &nFlag) != 2)
    {
        return "Usage: addflag <gobname> <flag>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Failure - could not find gob with that name.";
    }
    pGob->AddAnimationFlag(nFlag);
    return "Success";
}

// PC 0x00607E90
AnimRun* CurrentAnimation(Gob* pGob)
{
    for (int nIndex = 0; nIndex < pGob->m_lstAnimRuns.GetSize(); ++nIndex)
    {
        if (!(pGob->m_lstAnimRuns[nIndex]->m_nFlags &
              (AnimRun::FLAG_CURRENT_ANIMATION_PENDING | AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED)))
        {
            return pGob->m_lstAnimRuns[nIndex];
        }
    }
    return NULL;
}

// PC 0x00607ED0
float FindAnimScale(Gob* pGob, Model* pModel, Animation* pAnimation, Model* pAnimationModel)
{
    if (pGob->m_fOverrideAnimScale >= 0.000001f)
    {
        return pGob->m_fOverrideAnimScale;
    }

    Model* pCurrent = pAnimationModel;
    float fScale = 1.0f;
    if (pAnimationModel != NULL)
    {
        fScale = pModel->m_fAnimationScale;
    }
    else
    {
        pCurrent = pModel;
    }

    while (pCurrent != NULL && !pCurrent->m_lAnimations.Contains(pAnimation))
    {
        fScale *= pCurrent->m_fAnimationScale;
        pCurrent = pCurrent->m_pSupermodel;
    }
    if (pCurrent == NULL)
    {
        return 1.0f;
    }
    return fScale;
}

void Gob::Reset()
{
    for (int i = 0; i < m_lstAnimRuns.m_nCount; i++)
    {
        AnimRun* pRun = m_lstAnimRuns[i];
        Model* pModel;
        Animation* pAnimation = FindAnimation(this, pRun->m_pAnimation->m_sName, &pModel);
        pRun->m_fScale = FindAnimScale(this, m_pModel, pAnimation, pModel);
    }
    position_scale_factor = 1.0f;
    List<Part*> lstParts;
    MakeInlinePartList(m_pRootPart, lstParts);
    for (int nPart = 0; nPart < lstParts.m_nCount; nPart++)
    {
        lstParts[nPart]->ResetDefaultValues();
    }
}

float Gob::SetAnimationTime(char* sName, float fTime)
{
    if (sName == NULL || sName[0] == 0)
    {
        return ANIMATION_TIME_UNAVAILABLE;
    }

    AnimRun* pRun = 0;
    for (int nRun = m_lstAnimRuns.m_nCount - 1; nRun >= 0; nRun--)
    {
        if (stricmp(m_lstAnimRuns[nRun]->m_pAnimation->m_sName, sName) == 0)
        {
            pRun = m_lstAnimRuns[nRun];
            break;
        }
    }
    if (pRun == NULL)
    {
        return ANIMATION_TIME_UNAVAILABLE;
    }

    if (fTime < 0.0f)
    {
        pRun->m_fTime = 0.0f;
        return 0.0f;
    }
    if (fTime > pRun->m_pAnimation->m_fLength)
    {
        pRun->m_fTime = pRun->m_pAnimation->m_fLength;
        return pRun->m_fTime;
    }
    pRun->m_fTime = fTime;
    return fTime;
}

float Gob::SetAnimationPercentage(char* sName, float fPercentage)
{
    if (sName == NULL || sName[0] == 0)
    {
        return ANIMATION_TIME_UNAVAILABLE;
    }

    AnimRun* pRun = 0;
    for (int nRun = m_lstAnimRuns.m_nCount - 1; nRun >= 0; nRun--)
    {
        if (stricmp(m_lstAnimRuns[nRun]->m_pAnimation->m_sName, sName) == 0)
        {
            pRun = m_lstAnimRuns[nRun];
            break;
        }
    }
    if (pRun == NULL)
    {
        return ANIMATION_TIME_UNAVAILABLE;
    }

    if (fPercentage <= 0.0f)
    {
        pRun->m_fTime = 0.0f;
        return 0.0f;
    }
    if (fPercentage >= 1.0f)
    {
        pRun->m_fTime = pRun->m_pAnimation->m_fLength;
    }
    else
    {
        pRun->m_fTime = pRun->m_pAnimation->m_fLength * fPercentage;
    }
    return pRun->m_fTime;
}

// PC 0x0060D2F0
int Gob::PlayAnimation(char* sName, float fSpeed, int nFlags, float fBlend, float fStart, int* pnHandle)
{
    nFlags &= ~AnimRun::FLAG_OUT_OF_ORDER;
    if ((nFlags & ANIMATION_FLAG_REMOVE_QUEUED) || (nFlags & ANIMATION_FLAG_STOP))
    {
        if (!(nFlags & ANIMATION_FLAG_STOP) || (sName != NULL && *sName != 0))
        {
            SafePointer<CAurObject> pThis(this);
            bool bNullCalled = g_bPlayAnimationNullCalled;
            g_bPlayAnimationNullCalled = true;
            for (int nIndex = m_lstAnimRuns.m_nCount - 1; pThis != 0 && nIndex >= 0; --nIndex)
            {
                while (nIndex >= m_lstAnimRuns.m_nCount)
                {
                }
                AnimRun* pRun = m_lstAnimRuns[nIndex];
                if (((nFlags & ANIMATION_FLAG_STOP) || (pRun->m_nFlags & ANIMATION_FLAG_QUEUE)) &&
                    (sName == NULL || *sName == 0 || stricmp(pRun->m_pAnimation->m_sName, sName) == 0))
                {
                    AnimRun* pOldRun = m_lstAnimRuns[nIndex];
                    m_lstAnimRuns.DelIndex(nIndex);
                    DeleteAnimRun(pOldRun, true);
                }
            }
            g_bPlayAnimationNullCalled = bNullCalled;
        }
        return 1;
    }

    if (sName == NULL || *sName == 0 || stricmp("NULL", sName) == 0)
    {
        bool bNullCalled = g_bPlayAnimationNullCalled;
        g_bPlayAnimationNullCalled = true;
        SafePointer<CAurObject> pThis(this);
        while (pThis != 0 && m_lstAnimRuns.m_nCount != 0)
        {
            AnimRun* pRun = m_lstAnimRuns[m_lstAnimRuns.m_nCount - 1];
            m_lstAnimRuns.m_nCount--;
            DeleteAnimRun(pRun, true);
        }
        g_bPlayAnimationNullCalled = bNullCalled;
        return 1;
    }

    if (g_bPlayAnimationNullCalled)
    {
        return 1;
    }

    bool bFound = false;
    SafePointer<AnimRun> pRun;
    if (!(nFlags & ANIMATION_FLAG_RESTART))
    {
        for (int nIndex = m_lstAnimRuns.m_nCount - 1; nIndex >= 0; --nIndex)
        {
            if (stricmp(m_lstAnimRuns[nIndex]->m_pAnimation->m_sName, sName) == 0)
            {
                pRun = m_lstAnimRuns[nIndex];
                if (nFlags & ANIMATION_FLAG_STOP_OUT_OF_ORDER)
                {
                    pRun->m_nFlags |= ANIMATION_FLAG_STOP_OUT_OF_ORDER;
                    pRun->m_nFlags |= ANIMATION_FLAG_NO_LOOP;
                    return 1;
                }
                bFound = true;
                break;
            }
        }
    }
    if (pRun == 0 && stricmp(sName, "current") == 0)
    {
        pRun = CurrentAnimation(this);
    }
    if (pRun != 0)
    {
        m_lstAnimRuns.Remove(pRun);
    }

    Model* pModel = 0;
    Animation* pAnimation = FindAnimation(this, sName, &pModel);
    if (fBlend < 0.0f)
    {
        fBlend = 0.0f;
    }
    if (pAnimation != NULL)
    {
        while (fBlend > pAnimation->m_fLength)
        {
            fBlend -= pAnimation->m_fLength;
        }
    }
    if (pRun == 0)
    {
        if (pAnimation == NULL)
        {
            if (pnHandle != NULL)
            {
                *pnHandle = 1;
            }
            return 0;
        }
        pRun = new AnimRun(pAnimation);
        if (fSpeed == 0.0f)
        {
            pRun->m_fTime = 0.0f;
        }
        if (fSpeed < 0.0f)
        {
            pRun->m_fTime = pAnimation->m_fLength + ANIMATION_EVENT_TIME_EPSILON;
        }
        if (fSpeed > 0.0f)
        {
            pRun->m_fTime = -ANIMATION_EVENT_TIME_EPSILON;
        }
        if (fBlend != 0.0f)
        {
            pRun->m_fTime = fBlend;
        }
        if (!(nFlags & ANIMATION_FLAG_OUT_OF_PLACE))
        {
            if (fStart != -1.0f)
            {
                pRun->m_fTransitionTime = fStart;
            }
            else
            {
                pRun->m_fTransitionTime = pRun->m_pAnimation->m_fTransitionTime;
            }
            pRun->m_fBlendWeight = 0.0f;
            pRun->m_nState = AnimRun::STATE_FADING_IN;
            pRun->m_fFadeTime = 0.0f;
        }
        else
        {
            pRun->m_fBlendWeight = 1.0f;
            pRun->m_nState = AnimRun::STATE_PLAYING;
            pRun->m_fFadeTime = 0.0f;
        }
    }
    else if (pRun->m_nState == AnimRun::STATE_DONE || pRun->m_nState == AnimRun::STATE_FADING_OUT)
    {
        pRun->m_fBlendWeight = 1.0f;
        pRun->m_nState = AnimRun::STATE_PLAYING;
    }
    pRun->m_fScale = FindAnimScale(this, m_pModel, pAnimation, pModel);
    pRun->m_fSpeed = fSpeed;
    pRun->m_nFlags = nFlags;
    pRun->m_fTransitionLength = fBlend;

    int nRunFlags = pRun->m_nFlags;
    int nIndex = 0;
    if (nRunFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING)
    {
        while (nIndex < m_lstAnimRuns.m_nCount)
        {
            if (!(m_lstAnimRuns[nIndex]->m_nFlags & AnimRun::FLAG_OUT_OF_ORDER))
            {
                break;
            }
            ++nIndex;
        }
    }
    else
    {
        while (nIndex < m_lstAnimRuns.m_nCount)
        {
            int nOtherFlags = m_lstAnimRuns[nIndex]->m_nFlags;
            if (!(nOtherFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING) &&
                ((nRunFlags & ANIMATION_FLAG_QUEUE) || !(nOtherFlags & ANIMATION_FLAG_QUEUE)))
            {
                break;
            }
            ++nIndex;
        }
    }
    m_lstAnimRuns.Insert(pRun, nIndex);

    if ((nFlags & ANIMATION_FLAG_SYNCHRONIZE) && m_lstAnimRuns.m_nCount > nIndex + 1)
    {
        pRun->m_fTime = m_lstAnimRuns[nIndex + 1]->m_fTime;
    }
    else if (!(nFlags & (AnimRun::FLAG_CURRENT_ANIMATION_PENDING | ANIMATION_FLAG_QUEUE)))
    {
        SafePointer<CAurObject> pThis(this);
        while (m_lstAnimRuns.m_nCount > nIndex + 1)
        {
            AnimRun* pOldRun = m_lstAnimRuns[m_lstAnimRuns.m_nCount - 1];
            m_lstAnimRuns.m_nCount--;
            DeleteAnimRun(pOldRun, true);
            if (pRun == 0 || pThis == 0)
            {
                if (pnHandle != NULL)
                {
                    *pnHandle = (pRun != 0) + 2;
                }
                return 0;
            }
        }
        if (!bFound)
        {
            StartAnimRun(pRun);
        }
    }

    if ((nFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING) && pRun->m_nState == AnimRun::STATE_PLAYING)
    {
        for (int nNext = nIndex + 1; nNext < m_lstAnimRuns.m_nCount; ++nNext)
        {
            AnimRun* pNextRun = m_lstAnimRuns[nIndex];
            if (!(pNextRun->m_nFlags & AnimRun::FLAG_CURRENT_ANIMATION_PENDING))
            {
                break;
            }
            if (pNextRun->m_nFlags & ANIMATION_FLAG_SETTABLE)
            {
                pNextRun->m_nState = AnimRun::STATE_DONE;
            }
        }
    }
    return 1;
}

// PC 0x00607F60
void Gob::SetAnimationFlag(const char* sName, int nFlag, bool bSet)
{
    if (sName != NULL)
    {
        int nMask = nFlag & (ANIMATION_FLAG_NO_LOOP | ANIMATION_FLAG_OUT_OF_PLACE | ANIMATION_FLAG_FORCE_ANIMATE | ANIMATION_FLAG_SETTABLE);
        for (int nIndex = 0; nIndex < m_lstAnimRuns.GetSize(); ++nIndex)
        {
            if (stricmp(sName, m_lstAnimRuns[nIndex]->m_pAnimation->m_sName) == 0)
            {
                if (bSet)
                {
                    m_lstAnimRuns[nIndex]->m_nFlags |= nMask;
                }
                else
                {
                    m_lstAnimRuns[nIndex]->m_nFlags &= ~nMask;
                }
            }
        }
    }
}

// PC 0x00607FE0
bool Gob::GetAnimationInfo(char* sName, float* pfLength, const char** psModelName)
{
    Model* pModel;
    Animation* pAnimation = FindAnimation(this, sName, &pModel);
    if (pAnimation == NULL)
    {
        if (pfLength != NULL)
        {
            *pfLength = 0.0f;
        }
        if (psModelName != NULL)
        {
            *psModelName = "";
        }
        return false;
    }

    if (pfLength != NULL)
    {
        *pfLength = pAnimation->m_fLength;
    }
    if (psModelName != NULL)
    {
        *psModelName = ((Model*)pAnimation->m_pBinaryData)->m_sName;
    }
    return true;
}

// PC 0x00608040
void* Gob::GetAnimation(char* sName, float* pfTime, float* pfLength)
{
    if (sName == NULL || this == NULL)
    {
        *pfTime = ANIMATION_TIME_UNAVAILABLE;
        *pfLength = ANIMATION_TIME_UNAVAILABLE;
        return NULL;
    }

    AnimRun* pRun = 0;
    for (int nRun = 0; nRun < m_lstAnimRuns.GetSize(); ++nRun)
    {
        if (stricmp(m_lstAnimRuns[nRun]->m_pAnimation->m_sName, sName) == 0)
        {
            pRun = m_lstAnimRuns[nRun];
            break;
        }
    }

    if (pRun != NULL)
    {
        if (pfTime != NULL)
        {
            *pfTime = pRun->m_fTime;
        }
        if (pfLength != NULL)
        {
            *pfLength = pRun->m_pAnimation->m_fLength;
        }
    }
    else
    {
        Animation* pAnimation = FindAnimation(this, sName, NULL);
        if (pfTime != NULL)
        {
            *pfTime = ANIMATION_TIME_UNAVAILABLE;
        }
        if (pfLength != NULL)
        {
            if (pAnimation != NULL)
            {
                *pfLength = pAnimation->m_fLength;
            }
            else
            {
                *pfLength = ANIMATION_TIME_UNAVAILABLE;
            }
        }
    }
    return pRun;
}

// PC 0x00602AF0
int Gob::GetNumberAnimations()
{
    return m_lstAnimRuns.m_nCount;
}

// PC 0x00608130
int Gob::GetAnimationState(int nIndex, char** psName, float* pfTime, float* pfLength, int* pnFlags, float* pfSpeed)
{
    AnimRun* pRun = 0;
    if (nIndex < m_lstAnimRuns.GetSize())
    {
        pRun = m_lstAnimRuns[nIndex];
        *psName = pRun->m_pAnimation->m_sName;
        *pfTime = pRun->m_fTime;
        *pfLength = pRun->m_pAnimation->m_fLength;
        *pnFlags = pRun->m_nFlags;
        *pfSpeed = pRun->m_fSpeed;
    }
    return (int)pRun;
}

// PC 0x00608180
int Gob::GetCurrentAnimationState(char** psName, float* pfTime, float* pfLength, int* pnFlags, float* pfSpeed)
{
    AnimRun* pRun = 0;
    for (int nIndex = m_lstAnimRuns.GetSize() - 1; nIndex >= 0; --nIndex)
    {
        AnimRun* pCurrent = m_lstAnimRuns[nIndex];
        if (pCurrent->m_nFlags &
            (AnimRun::FLAG_CURRENT_ANIMATION_PENDING | AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED))
        {
            break;
        }
        pRun = pCurrent;
        if (pRun->m_nState != AnimRun::STATE_FADING_OUT)
        {
            break;
        }
    }
    if (pRun != NULL)
    {
        *psName = pRun->m_pAnimation->m_sName;
        *pfTime = pRun->m_fTime;
        *pfLength = pRun->m_pAnimation->m_fLength;
        *pnFlags = pRun->m_nFlags;
        *pfSpeed = pRun->m_fSpeed;
    }
    return (int)pRun;
}

char* animadvance(char* sArguments)
{
    float fAdvance = 0.0f;
    char sName[64];

    sName[0] = 0;
    sscanf(sArguments, "%s %f", sName, &fAdvance);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "No Object with that name";
    }
    AnimRun* pRun = CurrentAnimation(pGob);
    if (pRun == NULL)
    {
        return "No Current Animation";
    }
    pRun->m_fTime += fAdvance;
    if (pRun->m_nFlags & Gob::ANIMATION_FLAG_NO_LOOP)
    {
        if (pRun->m_fTime > pRun->m_pAnimation->m_fLength)
        {
            pRun->m_fTime = pRun->m_pAnimation->m_fLength;
        }
        if (pRun->m_fTime < 0.0f)
        {
            pRun->m_fTime = 0.0f;
        }
    }
    else
    {
        if (pRun->m_fTime > pRun->m_pAnimation->m_fLength)
        {
            pRun->m_fTime -= pRun->m_pAnimation->m_fLength;
        }
        if (pRun->m_fTime < 0.0f)
        {
            pRun->m_fTime += pRun->m_pAnimation->m_fLength;
        }
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%s %s %f", sName, pRun->m_pAnimation->m_sName, pRun->m_fTime);
    return g_sConsoleBuffer;
}

char* play(char* sArguments)
{
    char sObject[64];
    char sAnimation[64];
    float fSpeed = 1.0f;
    int nFlags = 0;
    float fStartTime = 0.0f;
    float fTransitionTime = -1.0f;

    if (sscanf(sArguments, "%s %s %f %d %f %f %s", sObject, sAnimation, &fSpeed, &nFlags, &fStartTime, &fTransitionTime) <= 0)
    {
        return "usage:  play object anim [speed] [flags] [starttime] [transtime]";
    }
    Gob* pGob = FindGob(sObject);
    if (pGob == NULL)
    {
        return "unable to find object by that name";
    }
    if (pGob->PlayAnimation(sAnimation, fSpeed, nFlags, fStartTime, fTransitionTime, NULL) == 0)
    {
        return "didn't find animation by that name";
    }
    return "success";
}

char* getanim(char* sArguments)
{
    char sObject[64];
    char sAnimation[64];
    float fTime;
    float fLength;

    if (sscanf(sArguments, "%s %s", sObject, sAnimation) != 2)
    {
        return "usage:  getanim object anim";
    }
    Gob* pGob = FindGob(sObject);
    if (pGob == NULL)
    {
        return "unable to find object by that name";
    }
    if (pGob->GetAnimation(sAnimation, &fTime, &fLength) == NULL)
    {
        return "animation not found on that gob";
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "animation found: time=%.2f, length=%.2f", fTime, fLength);
    return g_sConsoleBuffer;
}

char* resetgob(char* sArguments)
{
    char sName[64];

    sName[0] = 0;
    sscanf(sArguments, "%s", sName);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "No Object with that name";
    }
    pGob->Reset();
    return "Gob has been reset";
}

// PC 0x006081F0
bool Gob::IsPlayingAnimatedGob()
{
    for (int nIndex = 0; nIndex < m_lstAnimRuns.GetSize(); ++nIndex)
    {
        AnimRun* pRun = m_lstAnimRuns[nIndex];
        if (pRun->m_nState != AnimRun::STATE_DONE && pRun->m_nState != AnimRun::STATE_NONE &&
            !(pRun->m_nFlags & AnimRun::FLAG_CURRENT_ANIMATION_SUPPRESSED) && pRun->m_pAnimation->m_bGobAnimation)
        {
            return true;
        }
    }
    return false;
}

char* setoverridemaxanimdistance(char* sArguments)
{
    float fDistance;

    if (sArguments != NULL && sscanf(sArguments, "%f", &fDistance) == 1)
    {
        List<Part*> lstParts;
        for (int nGob = 0; nGob < gobs.GetSize(); nGob++)
        {
            lstParts.m_nCount = 0;
            if (gobs[nGob]->m_pRootPart != NULL)
            {
                MakeInlinePartList(gobs[nGob]->m_pRootPart, lstParts);
                for (int nPart = 0; nPart < lstParts.GetSize(); nPart++)
                {
                    lstParts[nPart]->m_pMdlNode->m_fMaxAnimDistance = fDistance;
                }
            }
        }
    }

    fDistance = 0.0f;
    for (int nGob = 0; nGob < gobs.GetSize(); nGob++)
    {
        if (gobs[nGob]->m_pRootPart != NULL)
        {
            fDistance = gobs[nGob]->m_pRootPart->m_pMdlNode->m_fMaxAnimDistance;
            break;
        }
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%f", fDistance);
    return g_sConsoleBuffer;
}

char* setlocalmaxanimdistance(char* sArguments)
{
    char sGob[256];
    char sPart[256];
    float fDistance;

    if (sArguments == NULL || strlen(sArguments) >= sizeof(sGob))
    {
        return "setlocalmaxanimdistance <gobname> <partname> [<maxanimdistance>]";
    }
    int nArguments = sscanf(sArguments, "%s %s %f", sGob, sPart, &fDistance);
    if (nArguments < 2)
    {
        return "setlocalmaxanimdistance <gobname> <partname> [<maxanimdistance>]";
    }
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "could not find gob";
    }
    Part* pPart = pGob->GetPart(sPart);
    if (pPart == NULL)
    {
        return "could not find part";
    }
    if (nArguments == 3)
    {
        pPart->m_pMdlNode->m_fMaxAnimDistance = fDistance;
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%f", pPart->m_pMdlNode->m_fMaxAnimDistance);
    return g_sConsoleBuffer;
}

char* setgobmaxanimdistance(char* sArguments)
{
    char sGob[256];
    float fDistance;

    if (sArguments == NULL || strlen(sArguments) >= sizeof(sGob))
    {
        return "setlocalmaxanimdistance <gobname> [<maxanimdistance>]";
    }
    if (sscanf(sArguments, "%s %f", sGob, &fDistance) < 2)
    {
        return "setlocalmaxanimdistance <gobname> [<maxanimdistance>]";
    }
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "could not find gob";
    }
    if (pGob->m_pRootPart == NULL)
    {
        return "no parts on this gob";
    }
    List<Part*> lstParts;
    MakeInlinePartList(pGob->m_pRootPart, lstParts);
    for (int nPart = 0; nPart < lstParts.GetSize(); nPart++)
    {
        lstParts[nPart]->m_pMdlNode->m_fMaxAnimDistance = fDistance;
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%f", lstParts[0]->m_pMdlNode->m_fMaxAnimDistance);
    return g_sConsoleBuffer;
}
