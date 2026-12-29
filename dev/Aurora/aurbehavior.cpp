#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#include "aurbehavior.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "../Math3D/math3d.h"

char* firstword(char* sMessage);
int Parse(char* sText, int& nValue);
int Parse(char* sValue, float& fValue);
int Parse(char* sText, Vector& vValue);


#define AUR_ATTACH_CALLBACK_DELAY 10.0f
#define GOB_OBJECT_FLAG_IN_VIEW_VOLUME 0x80000

// PC 0x005DDF00
CAurBehavior::CAurBehavior(CAurObject* pObject)
{
    m_pObject = pObject;
}

// PC 0x005DD890
void PropagateColorShifting(Gob* pSource, Gob* pTarget)
{
    pTarget->SetColorShifting(pSource->m_vColor, pSource->m_fAlpha, 1);
}
// PC 0x005DD8D0
void PropagateIllumination(Gob* pSource, Gob* pTarget)
{
    pTarget->SetIllumination(pSource->m_vIllumination, 1);
}
// PC 0x005DD910
void PropagateViewVolume(Gob* pSource, Gob* pTarget)
{
    if (pSource->GetObjectFlags(GOB_OBJECT_FLAG_IN_VIEW_VOLUME))
    {
        pTarget->EnableInViewVolume();
    }
}
// PC 0x005DD930
void PropagateSpeed(Gob* pSource, Gob* pTarget)
{
    pTarget->SetAnimationSpeed(pSource->GetAnimationSpeed());
}
// PC 0x005DD960
void PropagateBaseSpeed(Gob* pSource, Gob* pTarget)
{
    pTarget->SetBaseAnimationSpeed(pSource->GetBaseAnimationSpeed(), true);
}
// PC 0x005DD990
void PropagateModAlpha(Gob* pSource, Gob* pTarget)
{
    pTarget->SetModAlpha(pSource->GetModAlpha());
}

// PC 0x005DEA50
CAurBehavior::~CAurBehavior()
{
    int i;
    int nCount;
    SafePointer<CAurObject>* pDependency;
    nCount = m_lstDependencies.GetSize();
    for (i = 0; i < nCount; i++)
    {
        pDependency = m_lstDependencies.m_pList[i];
        delete pDependency;
    }
    m_lstDependencies.SetSize(0);
    if (m_pObject != NULL && ((Gob*)m_pObject)->m_pBehavior == this)
    {
        ((Gob*)m_pObject)->m_pBehavior = NULL;
    }
}

// PC 0x005DDF20
void CAurBehavior::AddDependency(CAurObject* pObject)
{
    SafePointer<CAurObject>* pDependency = new SafePointer<CAurObject>(pObject);
    List<SafePointer<CAurObject>*>& lstDependencies = m_lstDependencies;
    lstDependencies.Add(pDependency);
}
// PC 0x005DDFE0
void CAurBehavior::RemoveDependency(CAurObject* pObject)
{
    int nIndex;
    int nCount = m_lstDependencies.GetSize();
    for (nIndex = 0; nIndex < nCount; ++nIndex)
    {
        if (m_lstDependencies.m_pList[nIndex]->m_pObject == pObject)
        {
            delete m_lstDependencies.m_pList[nIndex];
            m_lstDependencies.DelIndex(nIndex);
            break;
        }
    }
}
// PC 0x005DE060
int CAurBehavior::Control(float fTimeStep)
{
    SafePointer<CAurObject> pObject(m_pObject);
    for (int i = m_lstDependencies.GetSize() - 1; i >= 0; i--)
    {
        Gob* pDependent = (Gob*)m_lstDependencies.m_pList[i]->m_pObject;
        if (pDependent)
        {
            pDependent->Animate(fTimeStep);
        }
        else
        {
            delete m_lstDependencies.m_pList[i];
            m_lstDependencies.DelIndex(i);
        }
    }
    if (!pObject)
    {
        return 0;
    }
    if (((Gob*)(CAurObject*)pObject)->GetBehavior(-1) != this)
    {
        return 0;
    }
    return 1;
}

// PC 0x005DD9C0
void CAurBehaviorAttach::AttachCallback(CAurObject* pObject, AuroraEvent nEvent,
                                        void* pData, void* pContext)
{
    CAurBehaviorAttach* pBehavior = (CAurBehaviorAttach*)pData;
    switch (nEvent)
    {
    case AURORA_EVENT_UPDATE_SCENE:
        pBehavior->SetScene(*(int*)pContext);
        break;
    case AURORA_EVENT_DYING:
        if (pBehavior->m_nDieWithoutParent != 0)
        {
            delete pBehavior->m_pObject;
            pBehavior->m_pObject = NULL;
        }
        break;
    case AURORA_EVENT_UPDATE_POSITION:
        pBehavior->UpdateGobPosition();
        break;
    case AURORA_EVENT_COLOR_SHIFTING:
        PropagateColorShifting((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        break;
    case AURORA_EVENT_ILLUMINATION:
        PropagateIllumination((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        break;
    case AURORA_EVENT_VIEW_VOLUME:
        PropagateViewVolume((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        break;
    case AURORA_EVENT_ANIMATION_SPEED:
        if (pBehavior->m_nPropagateFlags & PROPAGATE_ANIMATION_SPEED)
        {
            PropagateSpeed((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        }
        break;
    case AURORA_EVENT_BASE_ANIMATION_SPEED:
        if (pBehavior->m_nPropagateFlags & PROPAGATE_ANIMATION_SPEED)
        {
            PropagateBaseSpeed((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        }
        break;
    case AURORA_EVENT_MOD_ALPHA:
        if (pBehavior->m_nPropagateFlags & PROPAGATE_MOD_ALPHA)
        {
            PropagateModAlpha((Gob*)pObject, (Gob*)pBehavior->m_pObject);
        }
        break;
    }
}
// PC 0x005DDAE0
void CAurBehaviorAttach::UpdateGobPosition()
{
    Gob* pGob = (Gob*)m_pObject;
    m_pPart->GetWorld(pGob->m_vPosition, pGob->m_qOrientation);
    pGob->DoIDEvent(AURORA_EVENT_UPDATE_POSITION, 0);
}

// PC 0x005DEB80
CAurBehaviorAttach::CAurBehaviorAttach(CAurObject* pObject, CAurObject* pParent,
                                       CAurPart* pPart, int nPropagateFlags)
    : CAurBehavior(pObject)
{
    AddDependency(pParent);
    m_pParent = pParent;
    m_pPart = pPart;
    m_pCallBack = NULL;
    m_nReserved1C = 0;
    m_nDieWithoutParent = 0;
    Gob* pGob = (Gob*)m_pObject;
    pGob->SetScene(0, 1, 3);
    Gob* pParentGob = (Gob*)(CAurObject*)m_pParent;
    pGob->SetScene(pParentGob->m_pScene, pParentGob->GetSceneBucket(), 3);
    m_pPart->GetWorld(pGob->m_vPosition, pGob->m_qOrientation);
    pGob->DoIDEvent(AURORA_EVENT_UPDATE_POSITION, 0);
    pParentGob->AddAttachment(pGob);
    if (pParentGob->m_fScale != pGob->m_fScale / pGob->m_fBaseScale)
    {
        pGob->SetObjectScale(pParentGob->m_fScale * pGob->m_fBaseScale, false);
    }
    m_pCallBack = ((Gob*)(CAurObject*)m_pParent)->RegisterIDCallBack(
        AttachCallback, AURORA_EVENT_ALL, this, AUR_ATTACH_CALLBACK_DELAY, true);
    m_nPropagateFlags = nPropagateFlags;
}
// PC 0x005DECC0
CAurBehaviorAttach::~CAurBehaviorAttach()
{
    Gob* pParent = (Gob*)(CAurObject*)m_pParent;
    if (pParent)
    {
        if (m_pObject)
        {
            CAurBehaviorAttach* pAttach;
            if (pParent->m_pBehavior && (pAttach = pParent->m_pBehavior->AsBehaviorAttach()))
            {
                if (pAttach->m_pParent != m_pObject)
                {
                    pParent->RemoveAttachment((Gob*)m_pObject);
                }
            }
            else
            {
                pParent->RemoveAttachment((Gob*)m_pObject);
            }
        }
        pParent->DeregisterIDCallback(m_pCallBack);
    }
}

// PC 0x005DDB10
void CAurBehaviorAttach::Message(char* sMessage)
{
    if (stricmp("diewithoutparent", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 16, m_nDieWithoutParent);
    }
}

// PC 0x005DE1B0
int CAurBehaviorAttach::Control(float fTimeStep)
{
    bool bAnimate = true;
    if (currentscene)
    {
        if (!currentscene->IsAnimating())
        {
            bAnimate = false;
        }
    }
    Gob* pGob = (Gob*)m_pObject;
    SafePointer<CAurObject> pObject(m_pObject);
    if (bAnimate)
    {
        if (CAurBehavior::Control(fTimeStep) == 0)
        {
            return 0;
        }
    }
    if (((Gob*)(CAurObject*)pObject)->GetBehavior(-1) != this)
    {
        return 1;
    }
    if (m_pParent == NULL)
    {
        if (m_nDieWithoutParent)
        {
            delete m_pObject;
            return 1;
        }
        pGob->SetBehavior(0, true);
        return 1;
    }
    m_pPart->GetWorld(pGob->m_vPosition, pGob->m_qOrientation);
    return 1;
}

// PC 0x005DDED0
void CAurBehaviorAttach::SetScene(int nFlags)
{
    Gob* pParent = (Gob*)(CAurObject*)m_pParent;
    if (pParent != NULL)
    {
        Gob* pGob = (Gob*)m_pObject;
        pGob->SetScene(pParent->m_pScene, pParent->GetSceneBucket(), nFlags);
    }
}

// PC 0x005DED70
CAurBehaviorAttachTranslate::CAurBehaviorAttachTranslate(CAurObject* pObject,
                                                         CAurObject* pParent,
                                                         CAurPart* pPart,
                                                         int nPropagateFlags)
    : CAurBehaviorAttach(pObject, pParent, pPart, nPropagateFlags)
{
}

// PC 0x005DDB50
void CAurBehaviorAttachTranslate::Message(char* sMessage)
{
    CAurBehaviorAttach::Message(sMessage);
    if (stricmp("m_vTranslation", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 14, m_vTranslation);
    }
}

// PC 0x005DE300
int CAurBehaviorAttachTranslate::Control(float fTimeStep)
{
    int nResult = CAurBehaviorAttach::Control(fTimeStep);
    if (nResult)
    {
        if (m_nWorldSpace)
        {
            ((Gob*)m_pObject)->SetPosition(((Gob*)m_pObject)->GetPosition() +
                m_vTranslation);
        }
        else
        {
            ((Gob*)m_pObject)->SetPosition(((Gob*)m_pObject)->GetPosition() +
                ((Gob*)m_pObject)->GetOrientation() * m_vTranslation);
        }
    }
    return nResult;
}

// PC 0x005DEDC0
CAurBehaviorAttachRotate::CAurBehaviorAttachRotate(CAurObject* pObject,
                                                   CAurObject* pParent,
                                                   CAurPart* pPart,
                                                   int nPropagateFlags)
    : CAurBehaviorAttach(pObject, pParent, pPart, nPropagateFlags)
{
}

// PC 0x005DDBB0
void CAurBehaviorAttachRotate::Message(char* sMessage)
{
    CAurBehaviorAttach::Message(sMessage);
    if (stricmp("m_vRotation", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 11, m_vRotation);
    }
}

// PC 0x005DE4E0
int CAurBehaviorAttachRotate::Control(float fTimeStep)
{
    int nResult = CAurBehaviorAttach::Control(fTimeStep);
    if (nResult)
    {
        ((Gob*)m_pObject)->SetOrientation(((Gob*)m_pObject)->GetOrientation() *
            YawPitchRoll(m_vRotation.m_fZ, m_vRotation.m_fX, m_vRotation.m_fY));
    }
    return nResult;
}

// PC 0x005DEE10
CAurBehaviorAttachNoOrientation::CAurBehaviorAttachNoOrientation(
    CAurObject* pObject, CAurObject* pParent, CAurPart* pPart, int nPropagateFlags)
    : CAurBehaviorAttach(pObject, pParent, pPart, nPropagateFlags)
{
}

// PC 0x005DE5F0
int CAurBehaviorAttachNoOrientation::Control(float fTimeStep)
{
    Quaternion qOrientation = ((Gob*)m_pObject)->GetOrientation();
    int nResult = CAurBehaviorAttach::Control(fTimeStep);
    if (nResult)
    {
        ((Gob*)m_pObject)->SetOrientation(qOrientation);
    }
    return nResult;
}

// PC 0x005DEE50
CAurBehaviorCameraFollow::CAurBehaviorCameraFollow(CAurObject* pCamera,
                                                   CAurObject* pTarget)
    : CAurBehavior(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_vPosition = ((Gob*)pTarget)->GetPosition();
    m_vOffset = Vector(0.0f, 0.0f, 1.0f);
    m_fSpring = 1.0f;
    m_fDistance = 8.0f;
    m_fTurn = m_fYaw = 0.0f;
    m_fPitch = 45.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fClampYaw = m_fMinYaw = 0.0f;
    m_fClampPitch = m_fMinPitch = 0.0f;
    m_fClampDistance = m_fMinDistance = 0.0f;
    m_fMaxPitch = m_fMaxYaw = 360.0f;
    m_fMaxDistance = 10.0f;
}
// PC 0x005DEF70
CAurBehaviorCameraFollow::~CAurBehaviorCameraFollow()
{
}

// PC 0x005DDC10
void CAurBehaviorCameraFollow::Message(char* sMessage)
{
    if (stricmp("turn", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTurn);
    }
    if (stricmp("spring", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fSpring);
    }
    if (stricmp("dist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fDistance);
    }
    if (stricmp("offset", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_vOffset);
    }
    if (stricmp("yaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 3, m_fYaw);
    }
    if (stricmp("pitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fPitch);
    }
    if (stricmp("tilt", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTilt);
    }
    if (stricmp("speed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fSpeed);
    }
    if (stricmp("minyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fMinYaw);
    }
    if (stricmp("maxyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fMaxYaw);
    }
    if (stricmp("minpitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fMinPitch);
    }
    if (stricmp("maxpitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fMaxPitch);
    }
    if (stricmp("mindist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fMinDistance);
    }
    if (stricmp("maxdist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fMaxDistance);
    }
    if (stricmp("clampyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fClampYaw);
    }
    if (stricmp("clamppitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 10, m_fClampPitch);
    }
    if (stricmp("clampdist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 9, m_fClampDistance);
    }
}

// PC 0x005DE660
int CAurBehaviorCameraFollow::Control(float fTimeStep)
{
    Scene* pScene = currentscene;
    if (pScene)
    {
        pScene->IsAnimating();
    }
    Quaternion qOrientation;
    if (CAurBehavior::Control(fTimeStep))
    {
        Gob* pTarget = (Gob*)(CAurObject*)m_pTarget;
        if (!pTarget)
        {
            Gob* pGob = (Gob*)m_pObject;
            pGob->SetBehavior(0, true);
            return 1;
        }
        m_fYaw += fTimeStep * m_fTurn;
        m_fTurn = 0.0f;
        if (m_fClampYaw != 0.0f)
        {
            m_fYaw = max(m_fMinYaw, min(m_fYaw, m_fMaxYaw));
        }
        m_fPitch += fTimeStep * m_fTilt;
        m_fTilt = 0.0f;
        if (m_fClampPitch != 0.0f)
        {
            m_fPitch = max(m_fMinPitch, min(m_fPitch, m_fMaxPitch));
        }
        m_fDistance *= (float)pow(2.0f, fTimeStep * m_fSpeed * -0.5f);
        m_fSpeed = 0.0f;
        if (m_fClampDistance != 0.0f)
        {
            m_fDistance = max(m_fMinDistance, min(m_fDistance, m_fMaxDistance));
        }
        float fAmount = 1.0f - (float)pow(0.5f, fTimeStep * m_fSpring);
        Vector vTarget;
        vTarget = pTarget->GetPosition() + m_vOffset;
        Vector vPosition;
        vPosition = (1.0f - fAmount) * m_vPosition + fAmount * vTarget;
        qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        ((Gob*)m_pObject)->SetOrientation(normalize(slerp(
            ((Gob*)m_pObject)->GetOrientation(), qOrientation, fAmount)));
        ((Gob*)m_pObject)->SetPosition(vPosition +
            ((Gob*)m_pObject)->GetOrientation().zdir() * m_fDistance);
        m_vPosition = vPosition;
    }
    return 1;
}

Vector CAurBehaviorCameraFollow::GetTargetWorldPosition()
{
    return ((Gob*)(CAurObject*)m_pTarget)->m_vPosition;
}
