#ifndef AURCAMERA_H
#define AURCAMERA_H

class CAurBehavior;
class CAurObject;
class CAurPart;
class CAurRoom;
class CAurScene;
class CHitInfo;
class LightManager;
class Part;
class PartLight;
class Plane;
class Quaternion;
class Vector;
class WindManager;
#include "aurbehavior.h"
#include "aurmodel.h"
#include "../Math3D/math3d.h"
#include "aurscene.h"

class CAurCamera
{
public:
    virtual ~CAurCamera()
    {
    }
    virtual CAurObject* AsCAurObject() = 0;
    virtual void RenderScene() = 0;
    virtual void RenderSceneStage(int nStage) = 0;
    virtual void FinishMultistageRender() = 0;
    virtual void AnimateExternal(float fTimeStep) = 0;

    virtual int PlayAnimation(const char* sName, float fSpeed, int nFlags,
                              float fBlend) = 0;

    virtual int AttachToScene(CAurScene* pScene, int nFlags = AUR_PROPAGATE_ALL) = 0;
    virtual Vector SetPosition(Vector vPosition) = 0;
    virtual Quaternion SetOrientation(Quaternion qOrientation) = 0;
    virtual Vector GetPosition() = 0;
    virtual Quaternion GetOrientation() = 0;
    virtual Vector MapToScreen(Vector vPoint, bool bNormalize) = 0;
    virtual Vector GetLookDir() = 0;
    virtual Vector GetUpDir() = 0;
    virtual Vector MouseDir(int nX, int nY) = 0;
    virtual int HitCheck(int nX, int nY, Vector* pHit, CHitInfo* pInfo) = 0;
    virtual void SetViewPort(int nX, int nY, int nWidth, int nHeight) = 0;
    virtual int GetViewPortHeight() = 0;
    virtual void GetClipDist(float& fNear, float& fFar) = 0;
    virtual void SetClipDist(float fNear, float fFar) = 0;
    virtual void SetViewAngle(float fViewAngle) = 0;
    virtual float GetViewAngle() = 0;
    virtual float HitCheckViewVolumeNearest(const Vector& vStart,
                                            const Vector& vEnd, Vector* pHit,
                                            int* pPlane) = 0;
    virtual int SceneBoundaryCheck(const Vector& vStart,
                                   const Vector& vEnd, const Plane& plane,
                                   Vector* pHit) = 0;
    virtual void BeginViewAngleAnimation(float fTarget, float fDuration,
                                         int nType) = 0;
    virtual void EndViewAngleAnimation(bool bReset) = 0;
    virtual void SetFollow(CAurObject* pObject) = 0;
    virtual void BehaviorMessage(char* sMessage) = 0;
    virtual float GetYaw() = 0;
    virtual float GetPitch() = 0;
    virtual float GetDist() = 0;
    virtual CAurCamera* AsAurCamera()
    {
        return this;
    }
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart,
                                         int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL) = 0;
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart,
                                       int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL) = 0;
    virtual void SetBehavior(CAurBehavior* pBehavior, bool bDelete) = 0;
    virtual CAurBehavior* GetBehavior(int nIndex) = 0;
    virtual int ViewVolumeSet() = 0;
    virtual Plane GetViewVolume(int nIndex) = 0;
    virtual void DrawSphere(float fRadius, const Vector& vCenter,
                            const Vector& vColor, bool bWireframe) = 0;

    static Quaternion GetLookAtOrientation(const Vector& vDirection,
                                           const Vector& vUp);
};

class ViewAngleAnimation
{
public:
    float m_fDuration;
    float m_fElapsed;
    float m_fStartAngle;
    float m_fEndAngle;
    int m_nType;
};

class Camera : public CAurCamera, public Gob
{
public:
    Camera(char* sName);
    virtual ~Camera();

    virtual void Render();
    virtual int PlayAnimation(const char* sName, float fSpeed, int nFlags,
                              float fBlend);
    // PC 0x005E0320
    virtual CAurObject* AsCAurObject()
    {
        return this;
    }
    virtual void RenderScene();
    virtual void RenderSceneStage(int nStage);
    virtual void FinishMultistageRender();
    virtual void AnimateExternal(float fTimeStep);
    virtual int AttachToScene(CAurScene* pScene, int nFlags = AUR_PROPAGATE_ALL);
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart,
                                         int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL);
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart,
                                       int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL);
    virtual void SetBehavior(CAurBehavior* pBehavior, bool bDelete);
    virtual Vector SetPosition(Vector vPosition);
    virtual Quaternion SetOrientation(Quaternion qOrientation);
    // PC 0x005E0330
    virtual Vector GetPosition()
    {
        return m_vPosition;
    }
    // PC 0x005E0350
    virtual Quaternion GetOrientation()
    {
        return m_qOrientation;
    }
    // PC 0x005E0380
    virtual Vector GetPreviousPosition()
    {
        return m_vPreviousPosition;
    }
    virtual void BehaviorMessage(char* sMessage);
    virtual CAurBehavior* GetBehavior(int nIndex);
    virtual void Animate(float fTimeStep);

    virtual Vector MouseDir(int nX, int nY);
    // PC 0x005E03B0
    virtual int GetViewPortHeight()
    {
        return m_nViewPortHeight;
    }
    virtual void SetClipDist(float fNear, float fFar);
    // PC 0x005E03C0
    virtual void GetClipDist(float& fNear, float& fFar)
    {
        fNear = m_fNearClip;
        fFar = m_fFarClip;
    }
    virtual void SetViewAngle(float fViewAngle);
    // PC 0x005E03E0
    virtual float GetViewAngle()
    {
        return m_fViewAngle;
    }
    virtual void BeginViewAngleAnimation(float fTarget, float fDuration, int nType);
    virtual void EndViewAngleAnimation(bool bReset);
    virtual void SetViewPort(int nX, int nY, int nWidth, int nHeight);
    virtual CAurObject* HitCheck(Vector vStart, Vector vEnd, Vector* pHit);
    virtual int HitCheck(int nX, int nY, Vector* pHit, CHitInfo* pInfo);
    virtual void SetFollow(CAurObject* pObject);
    virtual float GetYaw();
    virtual float GetPitch();
    virtual float GetDist();
    // PC 0x005E03F0
    virtual void SetFadePlanes(Plane& planeNear, Plane& planeFar)
    {
        m_planeFadeNear = planeNear;
        m_planeFadeFar = planeFar;
    }
    // PC 0x005E0440
    virtual CAurCamera* AsCAurCamera()
    {
        return this;
    }
    virtual Camera* AsCamera()
    {
        return this;
    }
    // PC 0x005E0450
    virtual int ViewVolumeSet()
    {
        return m_bViewVolumeSet;
    }
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual Vector MapToScreen(Vector vPoint, bool bNormalize);
    virtual Vector GetLookDir();
    virtual Vector GetUpDir();
    virtual float HitCheckViewVolumeNearest(const Vector& vStart, const Vector& vEnd,
                                            Vector* pHit, int* pPlane);
    virtual int SceneBoundaryCheck(const Vector& vStart, const Vector& vEnd,
                                   const Plane& plane, Vector* pHit);
    virtual Plane GetViewVolume(int nIndex);
    virtual void DrawSphere(float fRadius, const Vector& vCenter,
                            const Vector& vColor, bool bWireframe);
    virtual bool SetupRenderTransforms();
    virtual void UnSetupRenderTransforms();

public:

    enum ViewVolumePlane
    {
        VIEW_PLANE_NEAR = 0,
        VIEW_PLANE_FAR = 1,
        VIEW_PLANE_LEFT = 2,
        VIEW_PLANE_RIGHT = 3,
        VIEW_PLANE_TOP = 4,
        VIEW_PLANE_BOTTOM = 5,
        VIEW_PLANE_COUNT = 6,
        VIEW_SIDE_PLANE_COUNT = 4
    };

    float m_fViewAngle;
    ViewAngleAnimation* m_pViewAngleAnimation;
    float m_fViewPlaneScale;
    float m_fNearClip;
    float m_fFarClip;
    int m_nViewPortX;
    int m_nViewPortY;
    int m_nViewPortWidth;
    int m_nViewPortHeight;
    BOOL m_bViewVolumeSet;
    List<Plane> m_lstViewVolume;

    Plane m_planeFadePerpendicular;
    Plane m_planeFadeNear;
    Plane m_planeFadeFar;
    bool m_bStageRenderSkipped;
    int m_nRenderStage;
    int m_anPreviousViewPort[4];
};

extern Camera* CurrentCamera;
extern Camera* g_pLastCamera;

CAurCamera* NewCAurCamera(char* sName);

#endif
