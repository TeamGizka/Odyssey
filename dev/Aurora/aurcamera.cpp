#include <math.h>
#include <string.h>
#include "aurcamera.h"
#include "aurrenderdx.h"

Camera* CurrentCamera = NULL;
extern const int wireframe = 0;

int g_maxclipdist = 10000;
Vector cameraposition;
Quaternion cameraorientation;
Camera* g_pLastCamera = NULL;

#define AUR_VIEW_PLANE_PIXEL_SIZE 0.01f

// PC 0x005E0BA0
Camera::Camera(char* sName)
    : Gob(sName), m_lstViewVolume(0)
{
    m_fViewAngle = 45.0f;
    m_fNearClip = 0.1f;
    m_fFarClip = 100.0f;
    m_fViewPlaneScale = 1.0f;
    m_pViewAngleAnimation = NULL;
    m_nViewPortHeight = 0;
    m_nViewPortWidth = 0;
    m_nViewPortY = 0;
    m_nViewPortX = 0;

    List<Plane>& lstViewVolume = m_lstViewVolume;
    lstViewVolume.allocate(6);
    lstViewVolume.m_nCount = 6;
    m_nRenderStage = 0;
    m_bStageRenderSkipped = false;
}

// PC 0x005E02A0
Camera::~Camera()
{
}

// PC 0x005DF0A0
void Camera::Render()
{
    if (CurrentCamera != this && CurrentCamera != NULL)
    {
        Gob::Render();
    }
}

void maxclipdist(int nDistance)
{
    g_maxclipdist = (int)(float)nDistance;
    if (CurrentCamera != NULL)
    {
        float fNear;
        float fFar;
        CurrentCamera->GetClipDist(fNear, fFar);
        CurrentCamera->SetClipDist(fNear, fFar);
    }
}
// PC 0x005DF0C0
void Camera::SetClipDist(float fNear, float fFar)
{
    m_fNearClip = fNear;
    m_fFarClip = fFar;
}
// PC 0x005DF0E0
void Camera::SetViewAngle(float fViewAngle)
{
    m_fViewAngle = fViewAngle;
}

char* beginviewangleanim(char* sArguments)
{
    float fAngle;
    float fLength;
    int nInterpType;

    if (sscanf(sArguments, "%f%f%d", &fAngle, &fLength, &nInterpType) != 3)
    {
        return "beginviewangleanim [angle] [length] [interpType]";
    }
    Camera* pCamera = (Camera*)FindGob("camera");
    pCamera->BeginViewAngleAnimation(fAngle, fLength, nInterpType);
    return "success";
}

char* endviewangleanim(char* sArguments)
{
    Camera* pCamera = (Camera*)FindGob("camera");
    pCamera->EndViewAngleAnimation(true);
    return "success";
}
// PC 0x005DF0F0
void Camera::BeginViewAngleAnimation(float fTarget, float fDuration, int nType)
{
    if (m_pViewAngleAnimation != NULL)
    {
        delete m_pViewAngleAnimation;
        m_fViewAngle = 45.0f;
    }

    m_pViewAngleAnimation = new ViewAngleAnimation;
    m_pViewAngleAnimation->m_fDuration = fDuration;
    m_pViewAngleAnimation->m_fElapsed = 0.0f;
    m_pViewAngleAnimation->m_fEndAngle = fTarget;
    m_pViewAngleAnimation->m_fStartAngle = m_fViewAngle;
    m_pViewAngleAnimation->m_nType = nType;
}
// PC 0x005DF160
void Camera::EndViewAngleAnimation(bool bReset)
{
    delete m_pViewAngleAnimation;
    m_pViewAngleAnimation = NULL;

    if (bReset)
    {
        m_fViewAngle = 45.0f;
    }
}
// PC 0x005DF1A0
void Camera::SetViewPort(int nX, int nY, int nWidth, int nHeight)
{
    m_nViewPortX = nX;
    m_nViewPortY = nY;

    if (nWidth <= 0)
    {
        nWidth = 1;
    }

    m_nViewPortWidth = nWidth;

    if (nHeight <= 0)
    {
        nHeight = 1;
    }

    m_nViewPortHeight = nHeight;
}

// PC 0x005E0CF0
bool Camera::SetupRenderTransforms()
{
    D3DRender::SetPolygonRenderMode(0, Aurora::FILL_SOLID);

    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PushCurrentMatrix();
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::PushCurrentMatrix();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PushCurrentMatrix();

    D3DRender::GetViewPort(m_anPreviousViewPort);

    float fWidth;
    float fHeight;
    if (m_nViewPortWidth != 0 || m_nViewPortHeight != 0)
    {
        if (m_nViewPortX >= g_nScreenWidth || m_nViewPortX + m_nViewPortWidth < 0 ||
            m_nViewPortY >= g_nScreenHeight || m_nViewPortY + m_nViewPortHeight < 0)
        {
            return false;
        }
        D3DRender::SetViewPortLight(m_nViewPortX, m_nViewPortY, m_nViewPortWidth, m_nViewPortHeight);
        fHeight = (float)m_nViewPortHeight;
        fWidth = (float)m_nViewPortWidth;
    }
    else
    {
        fHeight = (float)m_anPreviousViewPort[3];
        fWidth = (float)m_anPreviousViewPort[2];
    }
    float fAspect = fWidth / fHeight;
    m_fViewPlaneScale = fHeight * AUR_VIEW_PLANE_PIXEL_SIZE;

    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::LoadMatrixIdentity();

    m_lstViewVolume[VIEW_PLANE_NEAR] = Plane(Vector(0.0f, 0.0f, 1.0f), m_fNearClip);
    m_lstViewVolume[VIEW_PLANE_FAR] = Plane(Vector(0.0f, 0.0f, -1.0f), -m_fFarClip);

    float fViewAngle = m_fViewAngle;
    if (fViewAngle > 0.0f)
    {
        D3DRender::SetPerspectiveTransform(m_fViewAngle, fAspect, m_fNearClip, m_fFarClip);

        float fLeft = -tan(DegToRad(m_fViewAngle * 0.5f)) * fAspect;
        float fRight = tan(DegToRad(m_fViewAngle * 0.5f)) * fAspect;
        float fBottom = -tan(DegToRad(m_fViewAngle * 0.5f));
        float fTop = tan(DegToRad(m_fViewAngle * 0.5f));

        m_lstViewVolume[VIEW_PLANE_LEFT] = Plane(NormalOf(Vector(0.0f, 0.0f, 0.0f),
                                                          Vector(fLeft, fTop, -1.0f),
                                                          Vector(fLeft, fBottom, -1.0f)), 0.0f);
        m_lstViewVolume[VIEW_PLANE_RIGHT] = Plane(NormalOf(Vector(0.0f, 0.0f, 0.0f),
                                                           Vector(fRight, fBottom, -1.0f),
                                                           Vector(fRight, fTop, -1.0f)), 0.0f);
        m_lstViewVolume[VIEW_PLANE_TOP] = Plane(NormalOf(Vector(0.0f, 0.0f, 0.0f),
                                                         Vector(fRight, fTop, -1.0f),
                                                         Vector(fLeft, fTop, -1.0f)), 0.0f);
        m_lstViewVolume[VIEW_PLANE_BOTTOM] = Plane(NormalOf(Vector(0.0f, 0.0f, 0.0f),
                                                            Vector(fLeft, fBottom, -1.0f),
                                                            Vector(fRight, fBottom, -1.0f)), 0.0f);
    }
    else
    {
        D3DRender::SetOrthoTransform(0.0, (double)(fAspect * m_fViewPlaneScale), 0.0,
                                     m_fViewPlaneScale, m_fNearClip, m_fFarClip);

        m_lstViewVolume[VIEW_PLANE_LEFT] = Plane(Vector(-1.0f, 0.0f, 0.0f), 0.0f);
        m_lstViewVolume[VIEW_PLANE_RIGHT] = Plane(Vector(1.0f, 0.0f, 0.0f), -fAspect * m_fViewPlaneScale);
        m_lstViewVolume[VIEW_PLANE_TOP] = Plane(Vector(0.0f, -1.0f, 0.0f), 0.0f);
        m_lstViewVolume[VIEW_PLANE_BOTTOM] = Plane(Vector(0.0f, 1.0f, 0.0f), -(m_fViewPlaneScale));
    }

    const Vector& vPosition = m_vPosition;
    D3DRender::SetViewTransform(vPosition, m_qOrientation);

    for (int nPlane = 0; nPlane < VIEW_PLANE_COUNT; ++nPlane)
    {
        m_lstViewVolume[nPlane].m_vNormal = m_qOrientation * m_lstViewVolume[nPlane].m_vNormal;
        m_lstViewVolume[nPlane].m_fDistance = m_lstViewVolume[nPlane].m_fDistance -
                                              m_lstViewVolume[nPlane].m_vNormal.m_fZ * vPosition.m_fZ -
                                              m_lstViewVolume[nPlane].m_vNormal.m_fY * vPosition.m_fY -
                                              m_lstViewVolume[nPlane].m_vNormal.m_fX * vPosition.m_fX;
    }

    m_bViewVolumeSet = true;
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    return true;
}
// PC 0x005E1470
void Camera::UnSetupRenderTransforms()
{
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PopCurrentMatrix();

    if (m_nViewPortWidth != 0 || m_nViewPortHeight != 0)
    {
        D3DRender::SetViewPortLight(m_anPreviousViewPort[0], m_anPreviousViewPort[1],
                                    m_anPreviousViewPort[2], m_anPreviousViewPort[3]);
    }
}

// PC 0x005DF1E0
void Camera::RenderScene()
{
    if (m_pScene != NULL)
    {
        if (!SetupRenderTransforms())
        {
            ++m_pScene->m_nFrameCount;
            return;
        }

        CurrentCamera = this;
        m_pScene->Render();
        CurrentCamera = NULL;
        UnSetupRenderTransforms();
    }
}
// PC 0x005DF230
void Camera::RenderSceneStage(int nStage)
{
    if (m_pScene != NULL)
    {
        if (nStage == 0)
        {
            m_bStageRenderSkipped = false;
            g_pLastCamera = this;
        }
        else if (nStage == 1 && !SetupRenderTransforms())
        {
            m_bStageRenderSkipped = true;
            ++m_pScene->m_nFrameCount;
        }

        if (!m_bStageRenderSkipped)
        {
            CurrentCamera = this;
            m_pScene->RenderStage(nStage);
            CurrentCamera = NULL;
        }

        ++m_nRenderStage;

        if (nStage == 2)
        {
            if (!m_bStageRenderSkipped)
            {
                UnSetupRenderTransforms();
            }
            m_nRenderStage = 0;
        }
    }
}
// PC 0x005DF2D0
void Camera::FinishMultistageRender()
{
    if (m_pScene != NULL)
    {
        m_pScene->FinishMultistageRender(m_nRenderStage);
    }

    switch (m_nRenderStage)
    {
    case 2:
        if (!m_bStageRenderSkipped)
        {
            UnSetupRenderTransforms();
        }
        break;
    }
    m_nRenderStage = 0;
}
// PC 0x005DF310
int Camera::HitCheck(int nX, int nY, Vector* pHit, CHitInfo* pInfo)
{
    if (m_pScene == NULL)
    {
        return 0;
    }
    if (m_fViewAngle > 0.0f)
    {
        Vector vPoint = MouseDir(nX, nY);
        return m_pScene->HitCheck(vPoint * m_fNearClip + m_vPosition,
                                  m_fFarClip * vPoint + m_vPosition, pHit, pInfo);
    }
    else
    {
        int aViewport[4];
        for (int i = 0; i < 4; ++i)
        {
            aViewport[i] = (&m_nViewPortX)[i];
        }
        if (aViewport[2] == 0 || aViewport[3] == 0)
        {
            D3DRender::GetViewPort(aViewport);
        }
        nX -= aViewport[0];
        nY -= aViewport[1];
        if (nX < 0 || nY < 0 || nX >= aViewport[2] || nY >= aViewport[3])
        {
            return 0;
        }

        Vector vNear((nX + 0.5f) / aViewport[3] * m_fViewPlaneScale,
                     (nY + 0.5f) / aViewport[3] * m_fViewPlaneScale,
                     -m_fNearClip);
        Vector vFar = vNear;
        vFar.m_fZ -= m_fFarClip;
        return m_pScene->HitCheck(vNear + m_vPosition, vFar + m_vPosition,
                                  pHit, pInfo);
    }
}
// PC 0x005DF550
Vector Camera::MouseDir(int nX, int nY)
{
    int aViewport[4];
    for (int i = 0; i < 4; i++)
    {
        aViewport[i] = (&m_nViewPortX)[i];
    }

    if (aViewport[2] == 0 || aViewport[3] == 0)
    {
        D3DRender::GetViewPort(aViewport);
    }

    float fTan = tan(m_fViewAngle * 0.5f * DEG_TO_RAD);
    float fX = ((nX - aViewport[0]) - aViewport[2] * 0.5f) * fTan /
               (aViewport[3] * 0.5f);
    float fY = ((nY - aViewport[1]) - aViewport[3] * 0.5f) * fTan /
               (aViewport[3] * 0.5f);
    Vector vDirection(fX, fY, -1.0f);
    vDirection = m_qOrientation * vDirection;
    vDirection.Normalize();
    return vDirection;
}
// PC 0x005DF7A0
void Camera::DrawSphere(float fRadius, const Vector& vCenter,
                        const Vector& vColor, bool bWireframe)
{
    BOOL bOldSolids = rendervolumesassolids;
    CurrentCamera = this;
    rendervolumesassolids = !bWireframe;
    D3DRender::DrawSphere(fRadius, vCenter, vColor, Aurora::FILL_SOLID);
    rendervolumesassolids = bOldSolids;
    CurrentCamera = NULL;
}
// PC 0x005DF7F0
Vector Camera::MapToScreen(Vector vPoint, bool bNormalize)
{
    int aViewport[4];
    for (int i = 0; i != 4; ++i)
    {
        aViewport[i] = (&m_nViewPortX)[i];
    }

    if (aViewport[2] == 0 || aViewport[3] == 0)
    {
        D3DRender::GetViewPort(aViewport);
    }

    if (m_fViewAngle > 0.0f)
    {
        vPoint = vPoint - m_vPosition;
        vPoint = -m_qOrientation * vPoint;
        Vector vScreen = planelineintersection(
            Vector(0.0f, 0.0f, 1.0f), 1.0f, Vector(), vPoint);
        float fTan = tan(m_fViewAngle * 0.5f * DEG_TO_RAD);
        float fHalfHeight = aViewport[3] * 0.5f;
        float fX = (fHalfHeight / fTan) * vScreen.m_fX + aViewport[2] * 0.5f + aViewport[0];
        float fY = (fHalfHeight / fTan) * vScreen.m_fY + aViewport[1] + fHalfHeight;
        if (bNormalize)
        {
            fX /= aViewport[2];
            fY = 1.0f - fY / aViewport[3];
        }
        return Vector(fX, fY, 0.0f);
    }
    return Vector();
}
// PC 0x005DFAF0
Vector Camera::GetLookDir()
{
    return -m_qOrientation.zdir();
}
// PC 0x005DFB70
Vector Camera::GetUpDir()
{
    return m_qOrientation.ydir();
}
// PC 0x005DFBE0
Quaternion CAurCamera::GetLookAtOrientation(const Vector& vDirection,
                                            const Vector& vUp)
{
    Vector vLook = normalize(vDirection);
    Vector vUpDir = normalize(vUp);
    Quaternion qLook = RotationArc(-zaxis, vLook);
    Vector vLookUp = qLook.ydir();
    Vector vSide = cross(vLook, vLookUp);
    float fRoll = (float)atan2(vSide * vUpDir, vLookUp * vUpDir);
    Quaternion qRoll(vDirection, fRoll);
    return qRoll * qLook;
}
// PC 0x005DFDD0
CAurObject* Camera::HitCheck(Vector vStart, Vector vEnd, Vector* pHit)
{
    return Gob::HitCheck(vStart, vEnd, pHit, NULL);
}
// PC 0x005DFE20
void Camera::AnimateExternal(float fTimeStep)
{
    Gob::AnimateExternal(fTimeStep);
}
// PC 0x005DFE30
void Camera::Animate(float fTimeStep)
{
    if (m_pViewAngleAnimation != NULL)
    {
        m_pViewAngleAnimation->m_fElapsed =
            fTimeStep + m_pViewAngleAnimation->m_fElapsed;

        if (m_pViewAngleAnimation->m_fElapsed >
            m_pViewAngleAnimation->m_fDuration)
        {
            delete m_pViewAngleAnimation;
            m_pViewAngleAnimation = NULL;
        }
        else
        {
            int nType = m_pViewAngleAnimation->m_nType;
            float fPosition = m_pViewAngleAnimation->m_fElapsed /
                              m_pViewAngleAnimation->m_fDuration;

            if (nType == 0)
            {
                m_fViewAngle =
                    (1.0f - fPosition) * m_pViewAngleAnimation->m_fStartAngle +
                    fPosition * m_pViewAngleAnimation->m_fEndAngle;
            }
            else if (nType == 1)
            {
                fPosition = 1.0f - (cosf(fPosition * PI) + 1.0f) * 0.5f;
                m_fViewAngle =
                    (1.0f - fPosition) * m_pViewAngleAnimation->m_fStartAngle +
                    fPosition * m_pViewAngleAnimation->m_fEndAngle;
            }
            else if (nType == 2)
            {
                fPosition = 1.0f - cosf(fPosition * HALF_PI);
                m_fViewAngle =
                    (1.0f - fPosition) * m_pViewAngleAnimation->m_fStartAngle +
                    fPosition * m_pViewAngleAnimation->m_fEndAngle;
            }
            else if (nType == 3)
            {
                fPosition = sinf(fPosition * HALF_PI);
                m_fViewAngle =
                    (1.0f - fPosition) * m_pViewAngleAnimation->m_fStartAngle +
                    fPosition * m_pViewAngleAnimation->m_fEndAngle;
            }
        }
    }

    Gob::Animate(fTimeStep);
}
// PC 0x005DFF10
Vector Camera::SetPosition(Vector vPosition)
{
    m_vPosition = vPosition;
    return vPosition;
}
// PC 0x005DFF40
Quaternion Camera::SetOrientation(Quaternion qOrientation)
{
    if (IsNan(qOrientation.m_fX) || IsNan(qOrientation.m_fY) ||
        IsNan(qOrientation.m_fZ) || IsNan(qOrientation.m_fW))
    {
        qOrientation = Quaternion(zaxis, 0.0f);
    }
    m_qOrientation = qOrientation;
    return qOrientation;
}
// PC 0x005DFFF0
int Camera::PlayAnimation(const char* sName, float fSpeed, int nFlags,
                          float fBlend)
{
    return 0;
}
// PC 0x005E0000
int Camera::AttachToScene(CAurScene* pScene, int nFlags)
{
    SetScene((Scene*)pScene, 1, nFlags);
    return 1;
}

// PC 0x005E0540
float Camera::HitCheckViewVolumeNearest(const Vector& vStart,
                                        const Vector& vEnd, Vector* pHit,
                                        int* pPlane)
{
    float fNearest = m_fFarClip;
    Vector vHit;
    Vector vZero;

    if (pPlane != NULL)
    {
        *pPlane = 0;
    }

    for (int nPlane = 2; nPlane < 6; nPlane++)
    {
        vHit = planelineintersection(
            m_lstViewVolume[nPlane].m_vNormal,
            m_lstViewVolume[nPlane].m_fDistance, vStart, vEnd);
        if (!equal(vHit, vZero))
        {
            int nOther = 0;
            while (nOther < 6)
            {
                if (nOther != nPlane &&
                    vHit.m_fY * m_lstViewVolume[nOther].m_vNormal.m_fY +
                            vHit.m_fZ *
                                m_lstViewVolume[nOther].m_vNormal.m_fZ +
                            vHit.m_fX *
                                m_lstViewVolume[nOther].m_vNormal.m_fX +
                            m_lstViewVolume[nOther].m_fDistance >
                        0.0f)
                {
                    break;
                }
                nOther++;
                if (nOther >= 6)
                {
                    vHit -= m_vPosition;
                    Plane* pFarPlane = &m_lstViewVolume[1];
                    float fDistance = vHit.m_fY * pFarPlane->m_vNormal.m_fY +
                                      vHit.m_fZ * pFarPlane->m_vNormal.m_fZ +
                                      vHit.m_fX * pFarPlane->m_vNormal.m_fX;
                    if (fDistance < fNearest && fDistance > 0.0f)
                    {
                        fNearest = fDistance;
                        if (pHit != NULL)
                        {
                            *pHit = vHit;
                        }
                        if (pPlane != NULL)
                        {
                            *pPlane = 1;
                        }
                    }
                    break;
                }
            }
        }
    }

    return fNearest;
}
// PC 0x005E06D0
int Camera::SceneBoundaryCheck(const Vector& vStart, const Vector& vEnd,
                               const Plane& plane, Vector* pHit)
{

    Plane planeHorizontal(Vector(0.0f, 0.0f, 1.0f), 0.0f);
    int aAdjacent[VIEW_SIDE_PLANE_COUNT] =
    {
        VIEW_PLANE_TOP, VIEW_PLANE_BOTTOM, VIEW_PLANE_RIGHT, VIEW_PLANE_LEFT
    };
    Vector aIntersections[VIEW_SIDE_PLANE_COUNT];
    int nHighest = 0;
    float fHighest = 0.0f;

    for (int i = 0; i < VIEW_SIDE_PLANE_COUNT; i++)
    {
        Vector vDirection;
        vDirection = cross(
            m_lstViewVolume.m_pList[i + VIEW_PLANE_LEFT].m_vNormal,
            m_lstViewVolume.m_pList[aAdjacent[i]].m_vNormal);
        Vector& vIntersection = aIntersections[i];
        vIntersection = planelineintersection(
            planeHorizontal.m_vNormal, planeHorizontal.m_fDistance,
            m_vPosition, vDirection + m_vPosition);
        float fHeight = aIntersections[i] * plane.m_vNormal + plane.m_fDistance;
        if (fHeight > fHighest)
        {
            fHighest = fHeight;
            nHighest = i;
        }
    }

    if (fHighest == 0.0f)
    {
        return 0;
    }

    Vector vOffset = m_vPosition - aIntersections[nHighest];
    Vector vNormal;
    vNormal = normalize(cross(vOffset, vEnd - vStart));
    Plane planeHit;
    planeHit.m_vNormal = vNormal;
    planeHit.m_fDistance = 0.0f - vNormal * vStart;
    *pHit = planelineintersection(planeHit.m_vNormal, planeHit.m_fDistance,
                                 m_vPosition,
                                 m_vPosition +
                                     m_lstViewVolume.m_pList[VIEW_PLANE_FAR].m_vNormal);
    return 1;
}

// PC 0x005E0020
void Camera::SetFollow(CAurObject* pObject)
{
    if (pObject != NULL)
    {
        SetBehavior(new CAurBehaviorCameraFollow(this, pObject), true);
    }
    else
    {
        SetBehavior(NULL, true);
    }
}
// PC 0x005E00D0
void Camera::BehaviorMessage(char* sMessage)
{
    Gob::BehaviorMessage(sMessage);
}
// PC 0x005E00E0
float Camera::GetYaw()
{
    if (m_pBehavior != NULL && m_pBehavior->AsBehaviorCameraFollow() != NULL)
    {
        return ((CAurBehaviorCameraFollow*)m_pBehavior)->m_fYaw;
    }

    return 0.0f;
}
// PC 0x005E0110
float Camera::GetPitch()
{
    if (m_pBehavior != NULL && m_pBehavior->AsBehaviorCameraFollow() != NULL)
    {
        return ((CAurBehaviorCameraFollow*)m_pBehavior)->m_fPitch;
    }

    return 0.0f;
}
// PC 0x005E0140
float Camera::GetDist()
{
    if (m_pBehavior != NULL && m_pBehavior->AsBehaviorCameraFollow() != NULL)
    {
        return ((CAurBehaviorCameraFollow*)m_pBehavior)->m_fDistance;
    }

    return 0.0f;
}
// PC 0x005E0170
CAurBehavior* Camera::AttachToObject(CAurObject* pObject, char* sPart, int nFlags, int nType)
{
    return Gob::AttachToObject(pObject, sPart, nFlags, nType);
}
// PC 0x005E0180
CAurBehavior* Camera::AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags, int nType)
{
    return Gob::AttachToPart(pObject, pPart, nFlags, nType);
}
// PC 0x005E0190
CAurBehavior* Camera::GetBehavior(int nIndex)
{
    return Gob::GetBehavior(nIndex);
}
// PC 0x005E01A0
void Camera::SetBehavior(CAurBehavior* pBehavior, bool bDelete)
{
    Gob::SetBehavior(pBehavior, bDelete);
}

// PC 0x005E0A00
Plane Camera::GetViewVolume(int nIndex)
{
    return m_lstViewVolume[nIndex];
}

// PC 0x005E14E0
CAurCamera* NewCAurCamera(char* sName)
{
    return new Camera(sName);
}

void Camera::GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
}
