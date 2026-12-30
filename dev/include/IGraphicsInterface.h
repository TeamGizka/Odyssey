#ifndef IGRAPHICSINTERFACE_H
#define IGRAPHICSINTERFACE_H

#include "../Shared/Math/Vector.h"
#include "../Shared/BaseClasses/ECString.h"

namespace Graphics
{

enum
{
    MODEL_FLAG_IN_VIEW = 32,
    MODEL_FLAG_VISIBLE = 128
};

class IAnimationController
{
public:
    virtual ~IAnimationController() {}
    virtual void AddRef() = 0;
    virtual void GetType() = 0;
    virtual void Update() = 0;
    virtual void Reset() = 0;
    virtual void Play() = 0;
    virtual void Stop() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void IsPlaying() = 0;
    virtual void GetTime() = 0;
    virtual void SetTime() = 0;
    virtual void GetDuration() = 0;
    virtual void SetSpeed() = 0;
    virtual void GetSpeed() = 0;
    virtual void SetLooping() = 0;
    virtual void IsLooping() = 0;
    virtual void AddTrack() = 0;
    virtual void RemoveTrack() = 0;
    virtual void GetTrack() = 0;
    virtual void GetTrackCount() = 0;
    virtual void SetTrackWeight() = 0;
    virtual void GetTrackWeight() = 0;
    virtual void Blend() = 0;
    virtual void SetBlendTime() = 0;
    virtual void SetParameter(double dValue, unsigned int nParameter) = 0;
    virtual void GetParameter() = 0;
    virtual void SetFloatParameter() = 0;
    virtual void GetFloatParameter() = 0;
    virtual void SetIntParameter() = 0;
    virtual void GetIntParameter() = 0;
    virtual void SetVectorParameter() = 0;
    virtual void GetVectorParameter() = 0;
    virtual void SetBoolParameter() = 0;
    virtual void GetBoolParameter() = 0;
    virtual void ResetParameters() = 0;
    virtual void SetFlagParameter(double dValue, unsigned int nParameter) = 0;
};

class IModel
{
public:
    virtual ~IModel() {}
    virtual void AddRef() = 0;
    virtual void GetType() = 0;
    virtual void GetName() = 0;
    virtual void SetName() = 0;
    virtual void GetResource() = 0;
    virtual void Load() = 0;
    virtual void Unload() = 0;
    virtual void IsLoaded() = 0;
    virtual void Update() = 0;
    virtual void Render() = 0;
    virtual void SetPosition() = 0;
    virtual void GetPosition() = 0;
    virtual void SetOrientation() = 0;
    virtual void GetOrientation() = 0;
    virtual void SetScale() = 0;
    virtual void GetScale() = 0;
    virtual void GetBoundingBox() = 0;
    virtual void GetBoundingSphere() = 0;
    virtual IAnimationController* GetAnimationController() = 0;
    virtual void AttachModel() = 0;
    virtual void DetachModel() = 0;
    virtual void AttachEmitter() = 0;
    virtual void DetachEmitter() = 0;
    virtual void GetAttachment() = 0;
    virtual void SetAttachment() = 0;
    virtual void GetNodeCount() = 0;
    virtual void GetNode() = 0;
    virtual void FindNode() = 0;
    virtual void GetNodePosition() = 0;
    virtual void GetNodeOrientation() = 0;
    virtual void SetVisible() = 0;
    virtual void IsVisible() = 0;
    virtual void SetTint() = 0;
    virtual void GetTint() = 0;
    virtual void SetAlpha() = 0;
    virtual void GetAlpha() = 0;
    virtual void SetLightingModel() = 0;
    virtual void GetLightingModel() = 0;
    virtual void SetFlags(unsigned int nFlags) = 0;
    virtual void ClearFlags(unsigned int nFlags) = 0;
    virtual unsigned int GetFlags() = 0;
    virtual void SetLevelOfDetail() = 0;
    virtual void GetLevelOfDetail() = 0;
    virtual void SetShadowType() = 0;
    virtual void GetShadowType() = 0;
    virtual void SetMaterial() = 0;
    virtual void GetMaterial() = 0;
    virtual void SetMaterialParameter() = 0;
    virtual void GetMaterialParameter() = 0;
    virtual void AddLight() = 0;
    virtual void RemoveLight() = 0;
    virtual void SetRoom() = 0;
    virtual void GetRoom() = 0;
    virtual void SetSelected() = 0;
    virtual void IsSelected() = 0;
    virtual void SetHighlight() = 0;
    virtual void GetHighlight() = 0;
    virtual void PlayEffect() = 0;
    virtual void StopEffect() = 0;
    virtual void AddEmitter() = 0;
    virtual void RemoveEmitter() = 0;
    virtual void GetEmitter() = 0;
    virtual void GetEmitterCount() = 0;
    virtual void DetonateEmitter(int nEmitter) = 0;
};

class IWalkmesh
{
public:
    virtual ~IWalkmesh() {}
    virtual void Load() = 0;
    virtual void Unload() = 0;
    virtual bool IsLoaded() const = 0;
    virtual int GetFaceCount() const = 0;
    virtual int GetVertexCount() const = 0;
    virtual void GetFace() = 0;
    virtual void GetVertex() = 0;
    virtual void GetNormal() = 0;
    virtual void GetMaterial() = 0;
    virtual void FindFace() = 0;
    virtual void FindFaceInRoom() = 0;
    virtual void GetHeight() = 0;
    virtual void GetHeightInRoom() = 0;
    virtual void LineOfSight() = 0;
    virtual void LineOfSightInRoom() = 0;
    virtual void Intersect() = 0;
    virtual void IntersectInRoom() = 0;
    virtual void SnapPoint(Math::Vector4f& vPoint, int nSearchType, int nFlags, bool& bFound) = 0;
    virtual void GetRoomCount() = 0;
    virtual void GetBounds(Math::Vector3f* pCorners) = 0;
};

class ICamera
{
public:
    virtual ~ICamera() {}
    virtual void Update() = 0;
    virtual void SetPosition() = 0;
    virtual void GetPosition() = 0;
    virtual void SetOrientation() = 0;
    virtual void GetOrientation() = 0;
    virtual void SetFieldOfView() = 0;
    virtual void GetFieldOfView() = 0;
    virtual void SetNearPlane() = 0;
    virtual void GetNearPlane() = 0;
    virtual void SetFarPlane() = 0;
    virtual void GetFarPlane() = 0;
    virtual Math::Vector3f* GetTarget(Math::Vector3f& vTarget) = 0;
    virtual Math::Vector3f* GetEye(Math::Vector3f& vEye) = 0;
};

class IScene
{
public:
    virtual ~IScene() {}
    virtual void Update() = 0;
    virtual void Render() = 0;
    virtual void AddObject() = 0;
    virtual IWalkmesh* GetWalkmesh() = 0;
    virtual void RemoveObject(void* pObject, int nFlags) = 0;
};

class IFont
{
public:
    virtual ~IFont() {}
    virtual void RenderText(const ECBase::ECString& a_sText, int a_nX, int a_nY, unsigned int a_nColor) = 0;
    virtual void BeginRender() = 0;
    virtual void EndRender(int a_nPass) = 0;
};

class IGraphics
{
public:
    virtual ~IGraphics() {}
    virtual void Initialize() = 0;
    virtual void Shutdown() = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void Present() = 0;
    virtual void Resize() = 0;
    virtual void GetDriver() = 0;
    virtual void GetResourceManager() = 0;
    virtual IScene* GetScene() = 0;
};

}

namespace Eclipse
{
void UseThreadedDriver(bool a_bUseThreadedDriver);
}

extern Graphics::IGraphics* g_pGraphics;

inline Graphics::IGraphics* GetGraphics()
{
    return g_pGraphics;
}

#endif // IGRAPHICSINTERFACE_H
