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

}

namespace Renderer
{
class Renderer;
}

namespace Eclipse
{

class IGraphics
{
public:
    virtual void StartRendering() = 0;
    virtual bool Initialize(void* a_pWindowHandle, int a_nWidth, int a_nHeight, bool a_bFullScreen, bool a_bVerticalSync, int a_nAdapter) = 0;
    virtual bool ChangeDisplayMode(int a_nWidth, int a_nHeight, int a_nRefreshRate, bool a_bWindowed) = 0;
    virtual bool Shutdown() = 0;
    virtual bool RemoveAllObjects() = 0;
    virtual void UpdateScenes() = 0;
    virtual void AddRenderObject(void* a_pObject) = 0;
    virtual void RemoveRenderObject(void* a_pObject) = 0;
    virtual void SetScene(Graphics::IScene* a_pScene) = 0;
    virtual Graphics::IScene* GetScene() = 0;
    virtual void SetFocusPosition(const Math::Vector4f& a_vPosition) = 0;
    virtual Graphics::IScene* CreateScene(int a_nSceneType) = 0;
    virtual void DestroyScene(Graphics::IScene* a_pScene) = 0;
    virtual void* CreateObject() = 0;
    virtual void DestroyObject(void* a_pObject) = 0;
    virtual int GetScreenHeight() = 0;
    virtual int GetScreenWidth() = 0;
    virtual void SetScreenSize(int a_nWidth, int a_nHeight) = 0;
    virtual bool IsRenderSuspended() = 0;
    virtual void RequestDeviceReset() = 0;
    virtual void Update(float a_fDeltaTime) = 0;
    virtual void Render(float a_fDeltaTime) = 0;
    virtual void PrepareRender(float a_fDeltaTime) = 0;
    virtual int GetRenderedFrameCount() = 0;
    virtual Renderer::Renderer* GetRenderer() = 0;
    virtual void SetFrameTime(float a_fFrameTime) = 0;
    virtual void SetGameTime(double a_fGameTime) = 0;
    virtual void SetTimePaused(bool a_bPaused) = 0;
    virtual void AddFrameListener(void* a_pListener) = 0;
    virtual void RemoveFrameListener(void* a_pListener) = 0;
    virtual void* CreateCubePrimitive(const Math::Vector4f& a_vMinimum, const Math::Vector4f& a_vMaximum) = 0;
    virtual void* CreatePrimitive(const void* a_pPrimitiveData) = 0;
    virtual Graphics::IModel* CreateModel(const ECBase::ECString& a_sName, int a_nFlags, int a_nLevelOfDetail, void* a_pOwner, bool a_bAsync) = 0;
    virtual Graphics::IModel* CreateMergedModel(const void* a_pModelNames, int a_nFlags, int a_nLevelOfDetail, void* a_pOwner, bool a_bAsync) = 0;
    virtual Graphics::IModel* CreateCrustModel(const ECBase::ECString& a_sName, const ECBase::ECString& a_sTargetName, int a_nFlags, int a_nLevelOfDetail, void* a_pOwner, bool a_bAsync) = 0;
    virtual void TakeScreenshot(const ECBase::ECString& a_sFileName, bool a_bHideGUI, bool a_bUpload) = 0;
    virtual void SaveScreenshots() = 0;
    virtual void SetScreenshotPrefix(const ECBase::ECString& a_sPrefix) = 0;
    virtual void SetRenderScene(bool a_bRenderScene) = 0;
    virtual void SetShadowsEnabled(bool a_bEnabled) = 0;
    virtual void SetAnimationEnabled(bool a_bEnabled) = 0;
    virtual void SetForceLowPixelShaders(bool a_bForceLow) = 0;
    virtual void SetFrameBufferEffectsEnabled(bool a_bEnabled) = 0;
    virtual void SetTreesEnabled(bool a_bEnabled) = 0;
    virtual void SetCharacterLightRigEnabled(bool a_bEnabled) = 0;
    virtual void SetDefaultPoolTexturesEnabled(bool a_bEnabled) = 0;
    virtual void SetDefaultSubmissionQueue(const ECBase::ECString& a_sQueueName) = 0;
    virtual void ApplyDriverSettings() = 0;
    virtual void ApplyRendererSettings() = 0;
    virtual void SetSceneQuality(int a_nQuality) = 0;
    virtual void* GetScaleformRenderer() = 0;
    virtual void AddScaleformMovie(void* a_pMovie, int a_nLayer, bool a_bTopmost) = 0;
    virtual void RemoveScaleformMovie(void* a_pMovie) = 0;
    virtual void SortScaleformMovies() = 0;
    virtual bool IsPresentSucceeded() = 0;
    virtual void SetPresentSucceeded(bool a_bSucceeded) = 0;
    virtual void ReinitializeShaders() = 0;
    virtual void SetRenderRegion(const Math::Vector4f& a_vRegion) = 0;
    virtual void AddOverlayObject(void* a_pObject) = 0;
    virtual void RemoveOverlayObject(void* a_pObject) = 0;
    virtual void SetLoadingGUIActive(bool a_bActive) = 0;
    virtual bool IsLoadingGUIActive() = 0;
    virtual bool IsRenderingStarted() = 0;
    virtual void BeginCinematicView() = 0;
    virtual void EndCinematicView() = 0;
    virtual ~IGraphics() {}
};

}

namespace Eclipse
{
void UseThreadedDriver(bool a_bUseThreadedDriver);
}

extern Eclipse::IGraphics* g_pGraphics;

inline Eclipse::IGraphics* GetGraphics()
{
    return g_pGraphics;
}

#endif // IGRAPHICSINTERFACE_H
