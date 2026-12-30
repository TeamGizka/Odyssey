#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#include "aurbehavior.h"
#include "aurcamera.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "../Math3D/math3d.h"

char* firstword(char* sMessage);
int Parse(char* sText, int& nValue);
int Parse(char* sValue, float& fValue);
int Parse(char* sText, Vector& vValue);



#define AUR_ATTACH_CALLBACK_DELAY 10.0f
#define AUR_LOOSE_FOLLOW_TURN 30.0f          // degrees each second, back to the target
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

void CAurBehavior::Message(char* sMessage)
{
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
    pGob->DoIDEvent(AURORA_EVENT_UPDATE_POSITION, NULL);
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
    m_nAttachFlags = 0;
    m_nDieWithoutParent = 0;
    Gob* pGob = (Gob*)m_pObject;
    pGob->SetScene(NULL, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    Gob* pParentGob = (Gob*)(CAurObject*)m_pParent;
    pGob->SetScene(pParentGob->m_pScene, pParentGob->GetSceneBucket(), CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    m_pPart->GetWorld(pGob->m_vPosition, pGob->m_qOrientation);
    pGob->DoIDEvent(AURORA_EVENT_UPDATE_POSITION, NULL);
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
        pGob->SetBehavior(NULL, true);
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

char* nullscene(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "hey, no Gob by that name";
    }
    pGob->SetScene(NULL, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    return "OK";
}

char* setscene(char* sArguments)
{
    char sGob[64];
    char sScene[64];

    if (sscanf(sArguments, "%s %s", sGob, sScene) != 2)
    {
        return "Must specify gobname and scenename!";
    }
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "hey, no Gob by that name";
    }
    Scene* pScene = FindScene(sScene);
    if (pScene == NULL)
    {
        return "hey, no Scene by that name";
    }
    pGob->SetScene(pScene, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    return "OK";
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

CAurBehaviorNavigate::CAurBehaviorNavigate(CAurObject* pObject)
    : CAurBehavior(pObject)
{
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fRaise = 0.0f;
    m_fStrafe = 0.0f;
    m_vForward = xaxis;
    m_vUp = zaxis;
}

CAurBehaviorNavigate::CAurBehaviorNavigate(CAurObject* pObject, Vector& vForward, Vector& vUp)
    : CAurBehavior(pObject)
{
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fRaise = 0.0f;
    m_fStrafe = 0.0f;
    m_vForward = vForward;
    m_vUp = vUp;
}

void CAurBehaviorNavigate::Message(char* sMessage)
{
    if (stricmp("turn", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTurn);
    }
    if (stricmp("tilt", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTilt);
    }
    if (stricmp("speed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fSpeed);
    }
    if (stricmp("raise", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fRaise);
    }
    if (stricmp("strafe", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fStrafe);
    }
}

int CAurBehaviorNavigate::Control(float fTimeStep)
{
    if ((currentscene && !currentscene->IsAnimating()) || CAurBehavior::Control(fTimeStep))
    {
        Quaternion qOrientation = m_pObject->GetOrientation();
        Vector vRight = qOrientation * cross(m_vUp, m_vForward);
        // Level the view first when it leans to one side.
        if (fabs(vRight.m_fZ) > 0.001f)
        {
            vRight = normalize(vRight);
            Vector vForward = normalize(qOrientation * m_vForward);
            Vector vLevel = normalize(cross(zaxis, vForward));
            float fAngle = acosf(max(min(vRight * vLevel, 1.0f), -1.0f));
            if (vForward * cross(vLevel, vRight) > 0.0f)
            {
                fAngle = -fAngle;
            }
            qOrientation = Quaternion(vForward, fAngle) * qOrientation;
            vRight = qOrientation * cross(m_vUp, m_vForward);
        }
        Quaternion qTurn(zaxis, m_fTurn * fTimeStep * 0.017453292f);
        m_fTurn = 0.0f;
        vRight.m_fZ = 0.0f;
        vRight = normalize(vRight);
        Quaternion qTilt(vRight, m_fTilt * fTimeStep * 0.017453292f);
        m_fTilt = 0.0f;
        if (m_fSpeed != 0.0f)
        {
            Vector vForward = qOrientation * m_vForward;
            m_pObject->SetPosition(m_pObject->GetPosition() + vForward * m_fSpeed * fTimeStep);
        }
        m_fSpeed = 0.0f;
        if (m_fStrafe != 0.0f)
        {
            Vector vSide = qOrientation * cross(m_vForward, m_vUp);
            m_pObject->SetPosition(m_pObject->GetPosition() + vSide * m_fStrafe * fTimeStep);
        }
        m_fStrafe = 0.0f;
        Vector vPosition = m_pObject->GetPosition();
        vPosition.m_fZ += fTimeStep * m_fRaise;
        m_pObject->SetPosition(vPosition);
        m_fRaise = 0.0f;
        m_pObject->SetOrientation(qTilt * qTurn * qOrientation);
        return 1;
    }
    return 0;
}

CAurBehaviorCameraOnAStick::CAurBehaviorCameraOnAStick(CAurObject* pCamera, CAurObject* pTarget)
    : CAurBehavior(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_fDist = 2.5f;
    m_fSpeed = 20.0f;
    m_fPitch = 70.0f;
    m_fHeight = 4.0f;
    m_bOrientWithTarget = 0;
    m_vDir = Vector(0.0f, 0.0f, 0.0f);
    m_fFieldOfView = 100.0f;
    Quaternion qOrientation = YawPitchRoll(0.0f, 70.0f, 0.0f);
    m_fYaw = 0.0f;
    m_pObject->SetOrientation(qOrientation);
    Vector vPosition = m_pTarget->GetPosition() + qOrientation.zdir() * m_fDist;
    vPosition.m_fZ = m_fHeight;
    m_pObject->SetPosition(vPosition);
    m_vPosition = vPosition;
}

CAurBehaviorCameraOnAStick::~CAurBehaviorCameraOnAStick()
{
}

void CAurBehaviorCameraOnAStick::Message(char* sMessage)
{
    if (stricmp("m_fDist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fDist);
    }
    if (stricmp("m_fSpeed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fSpeed);
    }
    if (stricmp("m_fPitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fPitch);
    }
    if (stricmp("m_fHeight", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 9, m_fHeight);
    }
    if (stricmp("m_bOrientWithTarget", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 19, m_bOrientWithTarget);
    }
    if (stricmp("m_vDir", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_vDir);
    }
}

int CAurBehaviorCameraOnAStick::Control(float fTimeStep)
{
    if (currentscene)
    {
        currentscene->IsAnimating();
    }
    if (CAurBehavior::Control(fTimeStep))
    {
        if (!m_pTarget)
        {
            m_pObject->SetBehavior(NULL, true);
            return 1;
        }
        Vector vPosition = m_pObject->GetPosition();
        Vector vTarget = m_pTarget->GetPosition();
        Vector vDelta(vTarget.m_fX - vPosition.m_fX, vTarget.m_fY - vPosition.m_fY, 0.0f);
        float fLength = (float)sqrt(magnitude(vDelta));
        float fMove = (fLength - m_fDist) / m_fDist * fTimeStep * m_fSpeed;
        vPosition.m_fX += vDelta.m_fX / fLength * fMove;
        vPosition.m_fY += vDelta.m_fY / fLength * fMove;
        vPosition.m_fZ = m_fHeight;
        if (m_bOrientWithTarget && magnitude(m_vDir) > 0.0f)
        {
            vDelta = Vector(vTarget.m_fX - vPosition.m_fX, vTarget.m_fY - vPosition.m_fY, 0.0f);
            float fDistance = magnitude(vDelta);
            vPosition = Vector(vTarget.m_fX - m_vDir.m_fX * fDistance, vTarget.m_fY - m_vDir.m_fY * fDistance, m_fHeight);
            m_pObject->SetOrientation(YawPitchRoll(Yaw(normalize(m_vDir)), m_fPitch, 0.0f));
        }
        else
        {
            m_pObject->SetOrientation(YawPitchRoll(Yaw(normalize(vDelta)), m_fPitch, 0.0f));
        }
        m_pObject->SetPosition(vPosition);
    }
    return 1;
}

CAurBehaviorCameraLooseFollow::CAurBehaviorCameraLooseFollow(CAurObject* pCamera, CAurObject* pTarget)
    : CAurBehavior(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_pCamera = (CAurCamera*)pCamera;
    m_vPosition = pTarget->GetPosition();
    m_fSpring = 750.0f;
    m_fDistance = 8.0f;
    m_fYaw = 0.0f;
    m_fPitch = 70.0f;
    m_vOffset = Vector(0.0f, 0.0f, 1.0f);
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fMinYaw = 0.0f;
    m_fMaxYaw = 360.0f;
    m_fClampYaw = 0.0f;
    m_fMinPitch = 45.0f;
    m_fMaxPitch = 70.0f;
    m_fClampPitch = 1.0f;
    m_fMinDistance = 6.0f;
    m_fMaxDistance = 9.0f;
    m_fClampDistance = 1.0f;
    m_fViewBorder = 1.5f;
    m_fRotationSpring = 4.0f;
    m_fHeightSpring = 1.0f;
    m_bTargetChanged = FALSE;
    m_bCenterOnTarget = TRUE;
    m_bCentering = FALSE;
}

CAurBehaviorCameraLooseFollow::~CAurBehaviorCameraLooseFollow()
{
}

void CAurBehaviorCameraLooseFollow::Message(char* sMessage)
{
}

int CAurBehaviorCameraLooseFollow::Control(float fTimeStep)
{
    if (currentscene)
    {
        currentscene->IsAnimating();
    }
    Quaternion qOrientation;
    if (CAurBehavior::Control(fTimeStep))
    {
        if (m_pTarget == NULL)
        {
            m_pObject->SetBehavior(NULL, TRUE);
            return 1;
        }
        if (m_pCamera == NULL)
        {
            AurPostString("There is no Spoon!", 0, 7, 15.0f);
        }
        else if (m_pCamera->ViewVolumeSet() && !m_bCenterOnTarget && !m_bCentering)
        {
            Vector vTarget = m_pTarget->GetPosition();
            Vector vCamera = m_pObject->GetPosition();
            Vector vDirection = -m_pObject->GetOrientation().zdir();
            vTarget.m_fZ = 0.0f;
            vCamera.m_fZ = 0.0f;
            vDirection.m_fZ = 0.0f;
            vDirection.Normalize();
            Vector vToTarget = vTarget - vCamera;
            vToTarget.Normalize();
            float fDot = vToTarget * vDirection;
            float fSide = cross(vDirection, vToTarget).m_fZ;
            float fDistance = (vTarget - vCamera) * vDirection;
            char szText[256];
            sprintf(szText, " %f  %f ", fDot, acos(fDot) * 180.0 / 3.14159265);
            float fAngle = (float)acos(fDot) * 180.0f / 3.14159265f;
            AurPostString(szText, 0, 8, 15.0f);
            if (fDistance > m_fMaxDistance || fDistance < m_fMinDistance)
            {
                if (fDistance > m_fMaxDistance)
                {
                    m_pObject->SetPosition(m_pObject->GetPosition() + vDirection * (fDistance - m_fMaxDistance));
                }
                else
                {
                    m_pObject->SetPosition(m_pObject->GetPosition() - vDirection * (m_fMinDistance - fDistance));
                }
                m_fTurn = fSide < 0.0f ? -fAngle : fAngle;
            }
            Plane cRight = m_pCamera->GetViewVolume(Camera::VIEW_PLANE_RIGHT);
            if (cRight.m_vNormal * m_pTarget->GetPosition() + cRight.m_fDistance + m_fViewBorder > 0.0f)
            {
                m_fTurn = -AUR_LOOSE_FOLLOW_TURN;
                AurPostString("Outside right plane!!", 0, 7, 0.2f);
            }
            Plane cLeft = m_pCamera->GetViewVolume(Camera::VIEW_PLANE_LEFT);
            if (cLeft.m_vNormal * m_pTarget->GetPosition() + cLeft.m_fDistance + m_fViewBorder > 0.0f)
            {
                m_fTurn = AUR_LOOSE_FOLLOW_TURN;
                AurPostString("Outside left plane!!", 0, 7, 0.2f);
            }
        }
        else
        {
            AurPostString("View volume not set! Camera can't track", 0, 7, 1.0f);
        }
        m_fYaw += fTimeStep * m_fTurn;
        m_fTurn = 0.0f;
        if (m_fClampYaw != 0.0f)
        {
            m_fYaw = max(m_fMinYaw, min(m_fYaw, m_fMaxYaw));
        }
        m_fDistance *= (float)pow(2.0f, fTimeStep * m_fSpeed * -0.5f);
        m_fSpeed = 0.0f;
        if (m_fClampDistance != 0.0f)
        {
            m_fDistance = max(m_fMinDistance, min(m_fDistance, m_fMaxDistance));
        }
        float fAmount = 1.0f - (float)pow(0.5f, fTimeStep * m_fSpring);
        qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        m_pObject->SetOrientation(normalize(slerp(m_pObject->GetOrientation(), qOrientation, fAmount)));
        if (m_bTargetChanged)
        {
            m_bTargetChanged = FALSE;
            m_bCentering = TRUE;
        }
        if (m_bCenterOnTarget)
        {
            m_vTargetPosition = m_pTarget->GetPosition() + m_vOffset;
            m_bCenterOnTarget = FALSE;
            m_bCentering = TRUE;
        }
        if (m_bCentering)
        {
            Vector vPosition = (1.0f - fAmount) * m_vPosition + fAmount * m_vTargetPosition;
            m_pObject->SetPosition(vPosition + m_pObject->GetOrientation().zdir() * m_fDistance);
            m_vPosition = vPosition;
            Vector vFinal = m_vTargetPosition + m_pObject->GetOrientation().zdir() * m_fDistance;
            if (equal(vFinal, m_pObject->GetPosition()))
            {
                m_bCentering = FALSE;
                m_fSpring = 5.0f;
            }
        }
    }
    return 1;
}

void CAurBehaviorCameraLooseFollow::CenterOnTarget()
{
    m_bCenterOnTarget = TRUE;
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
            pGob->SetBehavior(NULL, true);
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

char* navigate(char* sArguments)
{
    char sGob[256];
    char sMode[256];

    int nArguments = sscanf(sArguments, "%s %s", sGob, sMode);
    if (nArguments < 1)
    {
        return "hey, no Gob by that name";
    }
    Gob* pGob = FindGob(sGob);
    bool bAsCamera = nArguments >= 2 && strnicmp(sMode, "ascamera", 8) == 0;
    if (pGob == NULL)
    {
        return "hey, no Gob by that name";
    }
    Vector vForward = xaxis;
    Vector vUp = zaxis;
    if (bAsCamera)
    {
        vForward = -zaxis;
        vUp = yaxis;
    }
    Scene* pScene = pGob->m_pScene;
    pGob->SetBehavior(new CAurBehaviorNavigate(pGob, vForward, vUp), true);
    pGob->SetScene(pScene, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    return "OK";
}
