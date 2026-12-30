#ifndef AURORA_H
#define AURORA_H
extern float DeltaT;
#include "aurpointer.h"
#include "../Math3D/math3d.h"
#include "aurtypes.h"
void safestrcpy(char* sDest, const char* sSource, int nSize);
void safesprintf(char* sDest, int nSize, const char* sFormat, ...);
void safestrcat(char* sDest, const char* sSource, int nSize);
class Vector;
class Quaternion;
class CAurCamera;
class CAurScene;
class CAurPart;
class CAurBehavior;
class OOAnimRun;
class StringCallBack;
class IDCallBack;
class CHitInfo;
class Part;
class Model;
class CBaseMaterial;
class CNodeMaterial;
enum AuroraEvent
{
    AURORA_EVENT_UPDATE_POSITION = 0,
    AURORA_EVENT_COLOR_SHIFTING = 1,
    AURORA_EVENT_VIEW_VOLUME = 2,
    AURORA_EVENT_ILLUMINATION = 3,
    AURORA_EVENT_ANIMATION_SPEED = 4,
    AURORA_EVENT_BASE_ANIMATION_SPEED = 5,
    AURORA_EVENT_MOD_ALPHA = 6,
    AURORA_EVENT_UPDATE_SCENE = 7,
    AURORA_EVENT_EMITTER_TARGET = 8,
    AURORA_EVENT_REPORT_KEY = 9,
    AURORA_EVENT_DYING = 10,
    AURORA_EVENT_ALL = 11,
    AURORA_EVENT_NONE = 12
};
#define AUR_PROPAGATE_ALL 3
class CAurObject : public SafePointerList<CAurObject>
{
public:
    void DieWithoutParent();
    CAurObject() {}
    virtual ~CAurObject() {}
    virtual CAurCamera* AsCAurCamera() = 0;
    virtual char* GetName() = 0;
    virtual char* GetModelName() = 0;
    virtual void Render() = 0;
    virtual void AnimateExternal(float fTimeStep) = 0;
    virtual int PlayAnimation(char* sName, float fSpeed, int nFlags,
                              float fBlend = 0.0f, float fStart = -1.0f, int* pnHandle = NULL) = 0;
    virtual bool GetAnimationInfo(char* sName, float* pfLength, const char** psModelName) = 0;
    virtual void SetAnimationFlag(const char* sName, int nFlag, bool bSet) = 0;
    virtual void* GetAnimation(char* sName, float* pfTime, float* pfLength) = 0;
    virtual int LoadAddInAnimations(char* sName, int nFlags) = 0;
    virtual void RemoveAddInAnimations(char* sName) = 0;
    virtual bool IsAddInAnimationLoaded(char* sName) const = 0;
    virtual int GetNumberAnimations() = 0;
    virtual int GetAnimationState(int nIndex, char** psName, float* pfTime,
                                  float* pfLength, int* pnFlags, float* pfWeight) = 0;
    virtual int GetCurrentAnimationState(char** psName, float* pfTime, float* pfLength,
                                         int* pnFlags, float* pfWeight) = 0;
    virtual void SetForceAnimate(bool bForce) = 0;
    virtual void SetNeedsSpecialAnimReset() = 0;
    virtual bool IsForceAnimated() = 0;
    virtual bool IsPlayingAnimatedGob() = 0;
    virtual float GetAnimationScale() = 0;
    virtual void ForceSingleFrameAnimate() = 0;
    virtual void ClearObjectFlags(unsigned int nFlags) = 0;
    virtual void SetObjectFlags(unsigned int nFlags) = 0;
    virtual bool GetObjectFlags(unsigned int nFlags) const = 0;
    virtual StringCallBack* RegisterStringCallBack(void (*pCallBack)(CAurObject*, char*, void*, void*),
                                                   char* sEvent, void* pData, float fDelay = 10.0f,
                                                   bool bRepeat = true) = 0;
    virtual void DeregisterStringCallback(StringCallBack* pCallBack) = 0;
    virtual IDCallBack* RegisterIDCallBack(void (*pCallBack)(CAurObject*, AuroraEvent, void*, void*),
                                           AuroraEvent nEvent, void* pData, float fDelay,
                                           bool bRepeat) = 0;
    virtual void DeregisterIDCallback(IDCallBack* pCallBack) = 0;
    virtual int ReplaceTexture(char* sOld, char* sNew) = 0;
    virtual int ReplaceAllTextures(char* sNew) = 0;
    virtual int RestoreTexture() = 0;
    virtual int SetCanDownSample(char bCanDownSample) = 0;
    virtual int SetTextureAttributes(char* sTexture, char* sAttributes) = 0;
    virtual int SetEnvironmentMap(char* sName) = 0;
    virtual int AttachToScene(CAurScene* pScene, int nFlags = AUR_PROPAGATE_ALL) = 0;
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart, int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL) = 0;
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL) = 0;
    virtual void SetBehavior(CAurBehavior* pBehavior, bool bDelete = true) = 0;
    virtual Vector SetPosition(Vector vPosition) = 0;
    virtual Quaternion SetOrientation(Quaternion qOrientation) = 0;
    virtual Vector SetPositionFar(Vector vPosition) = 0;
    virtual Quaternion SetOrientationFar(Quaternion qOrientation) = 0;
    virtual Vector GetPosition() = 0;
    virtual Quaternion GetOrientation() = 0;
    virtual Vector GetPreviousPosition() = 0;
    virtual void ResetPhysicalStates() = 0;
    virtual void* GetExternalData() = 0;
    virtual void SetExternalData(void* pData) = 0;
    virtual int GetExternalDataType() = 0;
    virtual void SetExternalDataType(int nType) = 0;
    virtual void InheritExternal(CAurObject* pSource) = 0;
    virtual CAurObject* HitCheckHack(Vector vStart, Vector vEnd, Vector* pHit) = 0;
    virtual CAurObject* HitCheckPart(CAurPart* pPart, Vector vStart, Vector vEnd,
                                     Vector* pHit, CHitInfo* pInfo) = 0;
    virtual CAurObject* HitCheck(Vector vStart, Vector vEnd, Vector* pHit,
                                 CHitInfo* pInfo) = 0;
    virtual void SetIgnoreHitCheck(bool bIgnore) = 0;
    virtual int SetPartPosition(char* sPart, Vector vPosition,
                                Quaternion qOrientation) = 0;
    virtual int GetPartPosition(char* sPart, Vector* pPosition,
                                Quaternion* pOrientation) = 0;
    virtual int SetPartLocalPosition(char* sPart, Vector vPosition,
                                     Quaternion qOrientation) = 0;
    virtual int GetPartLocalPosition(char* sPart, Vector* pPosition,
                                     Quaternion* pOrientation) = 0;
    virtual bool GetAnimatedGobPositionOffset(Vector* pOffset) = 0;
    virtual bool SetAnimatedGobPositionOffset(const Vector& vOffset) = 0;
    virtual bool GetAnimatedGobOrientationOffset(Quaternion* pOffset) = 0;
    virtual bool SetAnimatedGobOrientationOffset(const Quaternion& qOffset) = 0;
    virtual void ReattachReference(CAurObject* pObject, char* sPart) = 0;
    virtual void BehaviorMessage(char* sMessage) = 0;
    virtual int Append(char* sModel, char* sPart) = 0;
    virtual int Amputate(char* sPart) = 0;
    virtual void SetColorShifting(Vector vColor, float fAlpha, BOOL bPropagate) = 0;
    virtual void SetModAlpha(float fAlpha) = 0;
    virtual float GetModAlpha() = 0;
    virtual void SetLODFadingEnabled(bool bEnabled) = 0;
    virtual bool GetLODFadingEnabled() const = 0;
    virtual void SetIllumination(Vector vColor, BOOL bPropagate) = 0;
    virtual void TurnOffShadows() = 0;
    virtual void TurnOnFullShadows() = 0;
    virtual void TurnOnHalfShadows() = 0;
    virtual void GraftShadowModel(char* sModel) = 0;
    virtual void SetShadowScale(float fScale) = 0;
    virtual float GetLODAlpha() = 0;
    virtual void SetLightPriority(int nPriority) = 0;
    virtual float GetMaximumLightRadius() = 0;
    virtual bool SetObjectScale(float fScale, bool bBaseScale) = 0;
    virtual void EnableRenderGobBBox(const Vector& vBoundingBox) = 0;
    virtual void DisableRenderGobBBox() = 0;
    virtual void SetWind(bool bWind, float fWindY, float fWindX, float fWindZ) = 0;
    virtual void DisableFog() = 0;
    virtual void EnableFog() = 0;
    virtual void GetBoundingBox(Vector& vMinimum, Vector& vMaximum) = 0;
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum) = 0;
    virtual void GetLooseBoundingBox(Vector& vMinimum, Vector& vMaximum) = 0;
    virtual void EnableDistortion() = 0;
    virtual void DisableDistortion() = 0;
    virtual bool IsInViewVolume() = 0;
    virtual bool CheckPositionInView(const Vector& vPosition, CAurCamera* pCamera) = 0;
    virtual void SetAsCharacter() = 0;
    virtual CAurScene* GetScene() = 0;
    virtual CAurBehavior* GetBehavior(int nIndex) = 0;
    virtual Part* GetPart(char* sName) = 0;
    virtual void EnumParts(int (*pFilter)(CAurPart*), List<CAurPart*>* pParts) = 0;
    virtual void SetPersonalSpace(float fRadius) = 0;
    virtual void BeginLookAtAnimate(CAurObject* pTarget, char* sTargetPart,
                                    char* sHeadPart, float fHorizontalLimit,
                                    float fVerticalLimit, float fDuration,
                                    float fMaxDelta) = 0;
    virtual void EndLookAtAnimate() = 0;
    virtual void PlayOutOfOrderAnimation(char* sName, float* pfWeights,
                                         float* pfTimes, int nCount,
                                         float fLength) = 0;
    virtual int StopOutOfOrderAnimation(char* sName) = 0;
    virtual void PlayWeightedOutOfOrderAnimation(char* sName, float* pfWeights,
                                                 unsigned char* pnParts, float* pfTimes,
                                                 int nCount, float fLength, int nFlags) = 0;
    virtual void AddAnimationFlag(int nFlag) = 0;
    virtual void RemoveAnimationFlag(int nFlag) = 0;
    virtual bool EnableControllingFrom(char* sPart, bool bEnable) = 0;
    virtual void EnableAlwaysRender() = 0;
    virtual void DisableAlwaysRender() = 0;
    virtual void EnableInCutscene() = 0;
    virtual void DisableInCutscene() = 0;
    virtual void RenderBlur() = 0;
    virtual void EnableRenderBumpedOut(char* sTexture, float fHeight) = 0;
    virtual void DisableRenderBumpedOut() = 0;
    virtual void SetAnimationSpeed(float fSpeed) = 0;
    virtual float GetAnimationSpeed() = 0;
    virtual void SetBaseAnimationSpeed(float fSpeed, bool bAll) = 0;
    virtual float GetBaseAnimationSpeed() = 0;
    virtual void SetLocalMaterialProperty(int nProperty, float fValue) = 0;
    virtual void SetLocalMaterialProperty(int nProperty, Vector& vValue) = 0;
    virtual void DeleteLocalMaterial() = 0;
    virtual void GetMaterialsList(List<unsigned int>& lstMaterials) = 0;
    virtual bool SetLocalMaterial(char* sMaterial) = 0;
    virtual void SetLocalMaterial(unsigned int nMaterial) = 0;
    virtual void SetLocalMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials) = 0;
    virtual bool SetPartLocalMaterial(char* sPart, char* sMaterial) = 0;
    virtual void SetPartLocalMaterial(char* sPart, unsigned int nMaterial) = 0;
    virtual bool SetOverrideMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials) = 0;
    virtual void SetEmotionalState(int nState) = 0;
    virtual int GetEmotionalState() = 0;
    virtual void SetOverrideAnimScale(float fScale) = 0;
};

class CAurPart
{
public:
    virtual ~CAurPart() {}
    virtual char* Name() = 0;
    virtual void GetLocal(Vector& vPosition, Quaternion& qOrientation) = 0;
    virtual void GetWorld(Vector& vPosition, Quaternion& qOrientation) = 0;
    virtual Part** GetChildren() = 0;
    virtual int GetNumChildren() = 0;
    virtual Part* GetParent() = 0;
    virtual CAurObject* GetAurObject() = 0;
    virtual CAurPart* HitCheck(Vector vStart, Vector vEnd, Vector* pHit,
                               CHitInfo* pInfo, float fRadius) = 0;
    virtual bool CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials) = 0;
    virtual bool SetLocalMaterial(CBaseMaterial* pMaterial) = 0;
    virtual void SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials,
                                            List<CNodeMaterial*>& lstNodeMaterials,
                                            Vector& vMultiplier) = 0;
    virtual void SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    Vector& vAmbient) = 0;
    virtual void SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    float fFresnel) = 0;
    virtual void SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials,
                                           List<CNodeMaterial*>& lstNodeMaterials,
                                           float fMultiplier) = 0;
    virtual void SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials,
                                                List<CNodeMaterial*>& lstNodeMaterials,
                                                float fMultiplier) = 0;
};

class CAurPathInfo
{
public:
    enum { COORDINATES_PER_POINT = 3 };
    virtual ~CAurPathInfo() {}
    CAurPathInfo();
    int m_nCoordinates;
    float* m_pfCoordinates;
};

enum AuroraFaceMaterialProperty
{
    AURORA_FACE_MATERIAL_WALKABLE = 0,
    AURORA_FACE_MATERIAL_HITCHECK = 1,
    AURORA_FACE_MATERIAL_CAMERA = 2,
    AURORA_FACE_MATERIAL_GRASS = 3,
    AURORA_FACE_MATERIAL_FOOTSTEPS = 4,
    AURORA_FACE_MATERIAL_PROPERTIES = 5
};
//
enum
{
    AURORA_MATERIAL_PROPERTY_AMBIENT = 0,
    AURORA_MATERIAL_PROPERTY_DECAL_MULTIPLIER = 1,
    AURORA_MATERIAL_PROPERTY_CUBE_MULTIPLIER = 2,
    AURORA_MATERIAL_PROPERTY_BUMP_COORD_MULTIPLIER = 3,
    AURORA_MATERIAL_PROPERTY_FRESNEL = 4
};

void AurSetFaceMaterials(int nCount, int nDefault, bool* pbWalkable, bool* pbHitCheck,
                         bool* pbCamera, bool* pbGrass, bool* pbFootsteps);
bool AurGetFaceMaterialFlag(int nMaterial, AuroraFaceMaterialProperty nProperty);
void AurSetGobLODEnabled(bool bEnabled);
bool AurGetGobLODEnabled();
extern int AUR_FACEMATERIAL_TRIGGER;
void AurMakeCurrent();
void AurInitExtensions();
const char* AurGetVersionStringOfAurIOVersion(int nVersion);
void AurEnableSpeedBlur();
void AurDisableSpeedBlur();
void AurEnableSaturation();
void AurDisableSaturation();
void AurEnableScanNoise();
void AurDisableScanNoise();
void AurSetSaturationParams(const Vector& vColor, float fSaturation);
void AurGetSaturationParams(Vector* pColor, float* pfSaturation);
void AurSetSaturationParams(const Vector& vColor, float fSaturation,
                            const Vector& vSecondColor, float fSecondSaturation);
void AurPersistDisplay();
void AurEnableDepthOfField(bool bEnable);
bool AurIsDepthOfFieldEnabled();
void AurSetDepthOfField(float fNear, float fFar);
void AurSetDepthOfFieldFuzzyness(int nFuzzyness);
void AurSetGamma(float fGamma);
float AurGetGamma();
void AurAddTextureToDelayFree(class CAurTexture* pTexture);
void AurUpdateDelayFreedTextures();
void AurDumpAllDelayFreedTextures();
void AurTextureSetFrame(char* sName, int nFrame, int nMode);
extern bool* g_rgbFaceMaterialsTable;
void AurIncrementGlobalFrameCounter();
class CAurRenderOptions
{
public:
    CAurRenderOptions() {}
    virtual ~CAurRenderOptions() {}
    virtual void SetBrightenEnabled(bool bEnabled) = 0;
    virtual bool GetBrightenEnabled() = 0;
    virtual void SetFilmNoiseTexture(const char* sTexture) = 0;
    virtual const char* GetFilmNoiseTexture() const = 0;
    static void SetAccumulationRatio(float fRatio);
    static float GetAccumulationRatio();
    static void SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha);
    static void GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha);
    static float GetShadowLODFarDefault();
    static void SetShadowLODFar(float fDistance);
    static int Get2PassOceanDefault();
    static void Set2PassOcean(int bTwoPass);
    static float GetClothLODFarDefault();
    static void SetClothLODFar(float fDistance);
    static float GetAnimateHierarchyLODFarDefault();
    static void SetAnimateHierarchyLODFar(float fDistance);
    static float GetDanglyBoneLODFarDefault();
    static void SetDanglyBoneLODFar(float fDistance);
    static float GetWindUpdateLODFarDefault();
    static void SetWindUpdateLODFar(float fDistance);
    static float GetGrassBinSizeDefault();
    static void SetGrassBinSize(float fSize);
    static void GetCharacterFadeDistanceDefault(float* pfNear, float* pfFar);
    static void GetCharacterFadeDistance(float* pfNear, float* pfFar);
    static void SetCharacterFadeDistance(float fNear, float fFar);
    static int Get2PassOcean();
    static float GetAnimateHierarchyLODFar();
    static void GetBrightenCurves(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue);
    static float GetClothLODFar();
    static float GetDanglyBoneLODFar();
    static float GetGrassBinSize();
    static float GetGrassFarClip();
    static float GetGrassNearClip();
    static float GetShadowLODFar();
    static float GetWindUpdateLODFar();
    static void SetBrightenCurves(const unsigned char* pRed, const unsigned char* pGreen, const unsigned char* pBlue, float fBrighten);
    static void SetBrightenDefault(float fBrightenDefault);
    static void SetGrassFarClip(float fGrassFarClip);
    static void SetGrassNearClip(float fGrassNearClip);
};
class PostedString
{
public:
    char m_szString[1024];
    int m_nLength;
    float m_fTimeRemaining;
    float m_fDuration;
    float m_fStartRed;
    float m_fStartGreen;
    float m_fStartBlue;
    float m_fStartAlpha;
    float m_fEndRed;
    float m_fEndGreen;
    float m_fEndBlue;
    float m_fEndAlpha;
    int m_nColumn;
    int m_nRow;
    void Post();
    PostedString(char* szString, int nColumn, int nRow, float fDuration);
    ~PostedString();
};
void AurPrintString(char* szString, int nColumn, int nRow);
void AurPostString(char* szString, int nColumn, int nRow, float fDuration);
void AurFinishGuiStringAsynchReads();
void AurFinishPostStringAsynchReads();
void AurInitFont();
void AurFreeFont();
void AurDeleteAllFonts();
void AurStringsFree();
void AurRenderStrings();
void DestroyCAurora();
char* AurGetVersionString(char* sArguments);
extern bool g_bKeepHistory;
extern float memoryfree;
extern int WindowActive;
extern float FPS;
extern int MouseX;
extern int MouseY;
extern int entertext;
int AurWindowUp();
#endif
