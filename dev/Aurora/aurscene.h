#ifndef AURSCENE_H
#define AURSCENE_H

#include "aurora.h"
#include "aurlist.h"
#include "aurpointer.h"
#include "aurmodel.h"
#include "../Math3D/math3d.h"

class CAurObject;
class CAurRoom;
class CAurRenderOptions;
class CAurTexture;
class CAurTriangleBin;
class CBaseMaterial;
class Gob;
class LightManager;
class MdlNode;
class MdlNodeTriMesh;
class Model;
class ISortedRenderable;
class Part;
class PartAABB;
class PartCloth;
class PartEmitter;
class PartLight;
class PartTriMesh;
class PartTrigger;
class Plane;
class Scene;
class SceneNode;
class WindManager;

enum RoomAdjacencyType
{
    ROOM_ADJACENCY_LOCAL = 0,
    ROOM_ADJACENCY_WALKABLE_VISIBLE = 3
};

class CHitInfo
{
public:
    enum { MAX_MATERIAL_REQUIREMENTS = 8 };
    enum HitType { HIT_TYPE_VISUAL_EFFECT_GROUND = 1 };
    enum HitCategory { HIT_STATIC = 1, HIT_GOB = 2 };

    CHitInfo(int nType, int nFlags);

    void ClearOutput();
    void SetOutputPosition(const Vector& vPosition) { m_vOutputPosition = vPosition; }
    void Reset(int nType, int nFlags);
    void ClearMaterialRequirements();
    void SetMaterialRequirement(AuroraFaceMaterialProperty nProperty, bool bRequired);
    bool MatchesMaterialRequirements(int nMaterial);
    int GetMaterialRequirement(AuroraFaceMaterialProperty, bool);

    int m_nType;
    AuroraFaceMaterialProperty m_anRequiredProperties[MAX_MATERIAL_REQUIREMENTS];
    int m_nRequiredProperties;
    AuroraFaceMaterialProperty m_anExcludedProperties[MAX_MATERIAL_REQUIREMENTS];
    int m_nExcludedProperties;
    List<CAurObject*> m_lIgnoreObjects;
    int m_nFlags;
    int m_nOutputFlags;
    Vector m_vOutputPosition;
    Vector m_vOutputVector;
    int m_nOutputMaterial;
    SafePointer<CAurObject> m_pOutputObject;
    int m_nOutputType;
    Vector m_vOutputNormal;
    char* m_sOutputPartName;
    void* m_pOutputHitData;
    CAurRoom* m_pOutputRoom;
    int m_nResult;
    unsigned char m_bIgnoreCutSceneObjects;
    unsigned char m_bIgnoreCharacters;
    unsigned char m_bIgnoreFaded;
    unsigned char m_bUseIgnoreHitCheck;
    unsigned char m_bSkipStatic;
    unsigned char m_bVisibleObjectsOnly;
    unsigned char m_bHitEmitterBounds;
    unsigned char m_bReservedA7;
    unsigned char m_bReservedA8;
    unsigned char m_bReservedA9;
};

class SceneManager
{
public:
    virtual ~SceneManager() {}
    virtual void SetScene(Scene* pScene) = 0;
    virtual void ClearAll() = 0;
    virtual void AddGob(Gob* pGob) = 0;
    virtual void RemoveGob(Gob* pGob) = 0;
    virtual void AddStaticPart(Part* pPart) = 0;
    virtual void RemoveStaticPart(Part* pPart) = 0;
    virtual void SetupLocalNodes(SceneNode* pNode) = 0;
    virtual void SetupLocalParts(List<Plane>& lstPlanes) = 0;
    virtual void SetupLocalStaticParts(List<Plane>& lstPlanes) = 0;
    virtual void SetupLocalDynamicParts(List<Plane>& lstPlanes) = 0;
    virtual void GetAllEmitters(List<PartEmitter*>& lstEmitters) = 0;
    virtual void GetDynamicEmitters(List<PartEmitter*>& lstEmitters) = 0;
    virtual void GetAllLights(List<PartLight*>& lstLights) = 0;
    virtual void GetDynamicLights(List<PartLight*>& lstLights) = 0;
    virtual void GetAllCloths(List<PartCloth*>& lstCloths) = 0;
    virtual void GetDynamicCloths(List<PartCloth*>& lstCloths) = 0;
    virtual int StaticGeometryHitCheck(Vector& vStart, Vector& vEnd, SceneNode** ppNode, Vector* pHit, CHitInfo& hitInfo) = 0;
    virtual bool GetNodeCullingEnabled() = 0;
    virtual void SetNodeCullingEnabled(bool bEnabled) = 0;
};

class CAurScene : public SafePointerList<CAurScene>
{
public:
    void SetAmbient(Vector vAmbient);
    enum
    {
        ENABLE_FADE = 1,
        DISABLE_FADE = 2,
        ALWAYS_FADE = 4
    };

    virtual ~CAurScene() {}
    virtual CAurRenderOptions* GetRenderOptions() = 0;
    virtual void SetFog(BOOL bFog) = 0;
    virtual Vector GetFogColor() = 0;
    virtual void SetFogColor(const Vector& vColor) = 0;
    virtual CAurObject* GetObjectA(char* sName) = 0;
    virtual void SetObjectScale(CAurObject* pObject, float fScale) = 0;
    virtual float GetObjectScale(CAurObject* pObject) = 0;
    virtual void Render() = 0;
    virtual void RenderStage(int nStage) = 0;
    virtual void FinishMultistageRender(int nStage) = 0;
    virtual void AnimateCameras(float fTimeStep) = 0;
    virtual void Animate(float fTimeStep, bool bCameras) = 0;
    virtual int HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo) = 0;
    virtual void GetFogRange(float& fNear, float& fFar) = 0;
    virtual void SetFogRange(float fNear, float fFar) = 0;
    virtual void SetSceneFocus(Vector vFocus) = 0;
    virtual unsigned char SetGeomFadeProperties(int nFade) = 0;
    virtual bool IsGeomFadeEnabled() = 0;
    virtual int GetObjectCount() = 0;
    virtual int GetNumRooms() = 0;
    virtual void EnableAnimations() = 0;
    virtual void DisableAnimations() = 0;
    virtual bool IsAnimating() = 0;
    virtual void EnableDesignerCutScene(bool bEnable) = 0;
    virtual CAurObject* GetClosestVisibleObjectToObject(CAurObject* pObject) = 0;
    virtual int SpawnRooms(char* sLayout) = 0;
    virtual CAurRoom* SpawnRoom(char* sName, const Vector& vPosition, const Quaternion& qOrientation) = 0;
    virtual CAurRoom* FindRoom(char* sName) = 0;
    virtual CAurRoom* GetRoom(int nRoom) = 0;
    virtual void SetCurrentRoom(CAurRoom* pRoom) = 0;
    virtual void SetCurrentRoom(int nRoom) = 0;
    virtual int GetIgnoreVisibilityGraph() = 0;
    virtual int EnableVisibilityGraph() = 0;
    virtual void DisableVisibilityGraph() = 0;
    virtual int SaveVisibility(char* sName, char* sPath) = 0;
    virtual int LoadVisibility(char* sName) = 0;
    virtual void AllowRoomLoading(bool bAllow) = 0;
    virtual void GetOceanWaveHeights(float& f0, float& f1, float& f2, float& f3) = 0;
    virtual void GetOceanWaveOffsets(float& f0, float& f1, float& f2, float& f3) = 0;
    virtual void GetOceanWaveFreqs(float& f0, float& f1, float& f2, float& f3) = 0;
    virtual void GetOceanWaveDirX(float& f0, float& f1, float& f2, float& f3) = 0;
    virtual void GetOceanWaveDirY(float& f0, float& f1, float& f2, float& f3) = 0;
    virtual void GetOceanClip(float& fNear, float& fFar) = 0;
    virtual float GetOceanPlaneHeight() = 0;
    virtual float GetOceanFresnel() = 0;
    virtual float GetOceanTiling() = 0;
    virtual void GetOceanBounds(Vector* pMinimum, Vector* pMaximum) = 0;
    virtual void SetOceanWaveHeights(float f0, float f1, float f2, float f3) = 0;
    virtual void SetOceanWaveOffsets(float f0, float f1, float f2, float f3) = 0;
    virtual void SetOceanWaveFreqs(float f0, float f1, float f2, float f3) = 0;
    virtual void SetOceanWaveDirX(float f0, float f1, float f2, float f3) = 0;
    virtual void SetOceanWaveDirY(float f0, float f1, float f2, float f3) = 0;
    virtual void SetOceanClip(float fNear, float fFar) = 0;
    virtual void SetOceanPlaneHeight(float fHeight) = 0;
    virtual void SetOceanFresnel(float fFresnel) = 0;
    virtual void SetOceanMaterial(CBaseMaterial* pMaterial) = 0;
    virtual void SetOceanTiling(float fTiling) = 0;
    virtual void SetOceanBounds(const Vector& vMinimum, const Vector& vMaximum) = 0;
    virtual void SetSceneSpeed(float fSpeed, int nChannel, bool bImmediate) = 0;
    virtual void MultiplySceneSpeed(float fMultiplier, int nChannel, bool bImmediate) = 0;
    virtual float GetSceneSpeed() = 0;
    virtual void SetEnvironmentSpeed(float fSpeed) = 0;
    virtual float GetEnvironmentSpeed() = 0;
    virtual void SetNeedRoomType(RoomAdjacencyType nType, bool bNeed) = 0;
    virtual bool GetNeedRoomType(RoomAdjacencyType nType) const = 0;
};

class RenderOptions : public CAurRenderOptions
{
public:
    RenderOptions()
    {
        m_pScene = 0;
        m_bBrightenEnabled = false;
    }
    virtual ~RenderOptions();
    virtual void SetBrightenEnabled(bool bEnabled) { m_bBrightenEnabled = bEnabled; }  // PC 0x005E7F80
    virtual bool GetBrightenEnabled() { return m_bBrightenEnabled; }  // PC 0x005E7F90
    virtual void SetFilmNoiseTexture(const char* sTexture);
    virtual const char* GetFilmNoiseTexture() const;
    virtual Scene* GetScene() { return m_pScene; }
    virtual void SetScene(Scene* pScene) { m_pScene = pScene; }

    Scene* m_pScene;
    bool m_bBrightenEnabled;
};

class Scene : public CAurScene
{
public:
    virtual ~Scene();
    virtual CAurRenderOptions* GetRenderOptions() { return &m_RenderOptions; }  // PC 0x005EBDA0
    virtual void SetFog(BOOL bFog) { m_bFog = bFog; }  // PC 0x005EF110
    virtual Vector GetFogColor() { return m_vFogColor; }  // PC 0x005EF120
    virtual void SetFogColor(const Vector& vColor) { m_vFogColor = vColor; }  // PC 0x005EF150
    virtual CAurObject* GetObjectA(char* sName);
    virtual void SetObjectScale(CAurObject* pObject, float fScale);
    virtual float GetObjectScale(CAurObject* pObject);
    virtual void Render();
    virtual void RenderStage(int nStage);
    virtual void FinishMultistageRender(int nStage);
    virtual void AnimateCameras(float fTimeStep);
    virtual void Animate(float fTimeStep, bool bCameras);
    virtual int HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo);
    // PC 0x005EF170
    virtual void GetFogRange(float& fNear, float& fFar)
    {
        fNear = m_fFogNear;
        fFar = m_fFogFar;
    }
    // PC 0x005EF190
    virtual void SetFogRange(float fNear, float fFar)
    {
        m_fFogNear = fNear;
        m_fFogFar = fFar;
    }
    virtual void SetSceneFocus(Vector vFocus) { m_vSceneFocus = vFocus; }  // PC 0x005EF1B0
    virtual unsigned char SetGeomFadeProperties(int nFade);
    virtual bool IsGeomFadeEnabled() { return geomFadeEnabled == ENABLE_FADE ? true : false; }  // PC 0x005EF1D0
    virtual int GetObjectCount() { return m_alstObjects[0].m_nCount + m_alstObjects[1].m_nCount; }  // PC 0x005EF1E0
    virtual int GetNumRooms();
    virtual void EnableAnimations();
    virtual void DisableAnimations();
    virtual bool IsAnimating();
    virtual void EnableDesignerCutScene(bool bEnable);
    virtual CAurObject* GetClosestVisibleObjectToObject(CAurObject* pObject);
    virtual int SpawnRooms(char* sLayout);
    virtual CAurRoom* SpawnRoom(char* sName, const Vector& vPosition, const Quaternion& qOrientation);
    virtual CAurRoom* FindRoom(char* sName);
    virtual CAurRoom* GetRoom(int nRoom);
    virtual void SetCurrentRoom(CAurRoom* pRoom);
    virtual void SetCurrentRoom(int nRoom);
    virtual int GetIgnoreVisibilityGraph();
    virtual int EnableVisibilityGraph();
    virtual void DisableVisibilityGraph();
    virtual int SaveVisibility(char* sName, char* sPath);
    virtual int LoadVisibility(char* sName);
    virtual void DoVisibilityTests(List<ISortedRenderable*>* pRenderables, List<int>& lstVisible);
    virtual void AddObject(CAurObject* pObject) { ChildAdd((Gob*)pObject, 1, 3); }  // PC 0x005EF1F0
    virtual void AllowRoomLoading(bool bAllow) { m_bAllowRoomLoading = bAllow; }  // PC 0x005EF210
    // PC 0x005EF220
    virtual void GetOceanWaveHeights(float& f0, float& f1, float& f2, float& f3)
    {
        f0 = m_afOceanWaveHeights[0];
        f1 = m_afOceanWaveHeights[1];
        f2 = m_afOceanWaveHeights[2];
        f3 = m_afOceanWaveHeights[3];
    }
    // PC 0x005EF260
    virtual void GetOceanWaveOffsets(float& f0, float& f1, float& f2, float& f3)
    {
        f0 = m_afOceanWaveOffsets[0];
        f1 = m_afOceanWaveOffsets[1];
        f2 = m_afOceanWaveOffsets[2];
        f3 = m_afOceanWaveOffsets[3];
    }
    // PC 0x005EF2A0
    virtual void GetOceanWaveFreqs(float& f0, float& f1, float& f2, float& f3)
    {
        f0 = m_afOceanWaveFreqs[0];
        f1 = m_afOceanWaveFreqs[1];
        f2 = m_afOceanWaveFreqs[2];
        f3 = m_afOceanWaveFreqs[3];
    }
    // PC 0x005EF2E0
    virtual void GetOceanWaveDirX(float& f0, float& f1, float& f2, float& f3)
    {
        f0 = m_afOceanWaveDirX[0];
        f1 = m_afOceanWaveDirX[1];
        f2 = m_afOceanWaveDirX[2];
        f3 = m_afOceanWaveDirX[3];
    }
    // PC 0x005EF320
    virtual void GetOceanWaveDirY(float& f0, float& f1, float& f2, float& f3)
    {
        f0 = m_afOceanWaveDirY[0];
        f1 = m_afOceanWaveDirY[1];
        f2 = m_afOceanWaveDirY[2];
        f3 = m_afOceanWaveDirY[3];
    }
    // PC 0x005EF360
    virtual void GetOceanClip(float& fNear, float& fFar)
    {
        fNear = m_fOceanClipNear;
        fFar = m_fOceanClipFar;
    }
    virtual float GetOceanPlaneHeight() { return m_fOceanPlaneHeight; }  // PC 0x005EF380
    virtual float GetOceanFresnel() { return m_fOceanFresnel; }  // PC 0x005EF390
    virtual float GetOceanTiling() { return m_fOceanTiling; }  // PC 0x005EF3A0
    // PC 0x005EF3B0
    virtual void GetOceanBounds(Vector* pMinimum, Vector* pMaximum)
    {
        if (pMinimum != 0)
        {
            *pMinimum = m_vOceanMinimum;
        }
        if (pMaximum != 0)
        {
            *pMaximum = m_vOceanMaximum;
        }
    }
    // PC 0x005EF400
    virtual void SetOceanWaveHeights(float f0, float f1, float f2, float f3)
    {
        m_afOceanWaveHeights[0] = f0;
        m_afOceanWaveHeights[1] = f1;
        m_afOceanWaveHeights[2] = f2;
        m_afOceanWaveHeights[3] = f3;
    }
    // PC 0x005EF430
    virtual void SetOceanWaveOffsets(float f0, float f1, float f2, float f3)
    {
        m_afOceanWaveOffsets[0] = f0;
        m_afOceanWaveOffsets[1] = f1;
        m_afOceanWaveOffsets[2] = f2;
        m_afOceanWaveOffsets[3] = f3;
    }
    // PC 0x005EF460
    virtual void SetOceanWaveFreqs(float f0, float f1, float f2, float f3)
    {
        m_afOceanWaveFreqs[0] = f0;
        m_afOceanWaveFreqs[1] = f1;
        m_afOceanWaveFreqs[2] = f2;
        m_afOceanWaveFreqs[3] = f3;
    }
    // PC 0x005EF490
    virtual void SetOceanWaveDirX(float f0, float f1, float f2, float f3)
    {
        m_afOceanWaveDirX[0] = f0;
        m_afOceanWaveDirX[1] = f1;
        m_afOceanWaveDirX[2] = f2;
        m_afOceanWaveDirX[3] = f3;
    }
    // PC 0x005EF4C0
    virtual void SetOceanWaveDirY(float f0, float f1, float f2, float f3)
    {
        m_afOceanWaveDirY[0] = f0;
        m_afOceanWaveDirY[1] = f1;
        m_afOceanWaveDirY[2] = f2;
        m_afOceanWaveDirY[3] = f3;
    }
    // PC 0x005EF4F0
    virtual void SetOceanClip(float fNear, float fFar)
    {
        m_fOceanClipNear = fNear;
        m_fOceanClipFar = fFar;
    }
    virtual void SetOceanPlaneHeight(float fHeight) { m_fOceanPlaneHeight = fHeight; }  // PC 0x005EF510
    virtual void SetOceanFresnel(float fFresnel) { m_fOceanFresnel = fFresnel; }  // PC 0x005EF520
    virtual void SetOceanTiling(float fTiling) { m_fOceanTiling = fTiling; }  // PC 0x005EF530
    // PC 0x005EF540
    virtual void SetOceanBounds(const Vector& vMinimum, const Vector& vMaximum)
    {
        m_vOceanMinimum = vMinimum;
        m_vOceanMaximum = vMaximum;
    }
    virtual void SetSceneSpeed(float fSpeed, int nChannel, bool bImmediate);
    virtual void MultiplySceneSpeed(float fMultiplier, int nChannel, bool bImmediate);
    virtual float GetSceneSpeed() { return m_fSceneSpeed; }  // PC 0x005EF580
    virtual void SetEnvironmentSpeed(float fSpeed) { m_fEnvironmentSpeed = fSpeed; }  // PC 0x005EF590
    virtual float GetEnvironmentSpeed() { return m_fEnvironmentSpeed; }  // PC 0x005EF5A0
    virtual void SetNeedRoomType(RoomAdjacencyType nType, bool bNeed);
    virtual bool GetNeedRoomType(RoomAdjacencyType nType) const;
    // PC 0x005EF5B0
    virtual void SetOceanMaterial(CBaseMaterial* pMaterial)
    {
        if (m_pOceanMaterial != 0)
        {
            delete m_pOceanMaterial;
        }
        m_pOceanMaterial = pMaterial;
    }
    virtual void ChildAdd(Gob* pGob, int nType, int nFlags);
    virtual void ChildRemove(Gob* pGob);
    virtual void RenderShadows();
    virtual void RenderStaticGeometry();
    virtual void RenderLensFlares();
    virtual void RenderOceanPlane();
    virtual void RenderMotionBlur();
    virtual Vector GetWindVector(Vector vPosition, float fRadius);
    virtual void DoMeshBuckets();
    virtual void DoBlurBuckets();
    virtual void DoPreRendering(List<int>* pVisible);
    virtual void DoPostRendering();
    virtual void DoRenderableBuckets(int nStage, List<int>& lstVisible);
    virtual void DoDistortionBuckets() {}
    virtual void DoBinBucket();
    virtual void GetShadowGobsForThisLight(PartLight& light, List<Gob*>& lstCasters, List<Gob*>& lstReceivers);
    virtual void ProjectAndDrawPerGobShadows(PartLight& light, float fOpacity, int nStencil, List<Gob*>& lstCasters);
    virtual void RenderStencilShadowsForThisLight(PartLight& light, float fOpacity, int nStencil);
    virtual void RenderFullScreenShadows(PartLight* pLight, float fRed, float fGreen, float fBlue, float fAlpha, int nStencil);
    virtual void DoEmitterBucket();
    virtual void SortEmitters(List<PartEmitter*>& lstEmitters);
    virtual void DoClothBucket();
    virtual void DoTriggerBucket();
    virtual void DoHighlightTriggers(bool bAdditive);
    virtual void DoFog();
    virtual void AddFacesToBins(PartAABB* pAABB, const Vector& vOffset, List<List<List<CAurTriangleBin*> > >& lstBins);
    virtual void SetupRenderInvariants();
    virtual void UnSetupRenderInvariants();
    virtual void RunOneTimeInitializations();
    virtual void SetupFrameCounters();
    virtual void RunSceneManagement(int nStage);
    virtual void RenderPreAnimation();
    virtual void RenderPostAnimation();
    Scene(char* sName);
    void UpdateEmitters();
    CAurObject* HitCheckGob(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo);
    CAurObject* HitCheckVisibleGob(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo);
    void LoadRoomAsynch(CAurRoom* pRoom);
    CAurRoom* LoadRoom(CAurRoom* pRoom);
    void UnloadRoom(CAurRoom* pRoom);
    void ClearWalkability();
    void ClearVisibility();
    void SetVisibility(CAurRoom* pRoom, CAurRoom* pVisibleRoom, BOOL bVisible);
    void SetWalkability(CAurRoom* pRoom, CAurRoom* pWalkableRoom, BOOL bWalkable);
    void SetupOceanVerts();
    int QueryVisibility(CAurRoom* pRoom, CAurRoom* pVisibleRoom);
    void RenderRoomBBoxes();
    void SetOceanTesselation(int, int);
    void SetOceanUVDir(float fDirX, float fDirY)
    {
        m_fOceanUVDirX = fDirX;
        m_fOceanUVDirY = fDirY;
    }

    enum { NUM_RENDERABLE_BUCKETS = 5 };
    enum { NUM_OBJECT_LISTS = 2 };
    enum { SCENE_SPEED_OBJECTS = 1, SCENE_SPEED_ENVIRONMENT = 2 };
    static float binsize;
    static Vector m_vLastCameraPosition;
    static Quaternion m_qLastCameraOrientation;

    static int geomFadeEnabled;

    RenderOptions m_RenderOptions;
    bool m_bAnimating;
    bool m_bBinsPopulated;
    void* m_pReserved20;
    float m_fReserved24;
    float m_fMipMapLODBias;
    CAurTexture* m_pFilmNoiseTexture;
    CAurTexture* m_pDistortionTexture;
    CAurTexture* m_pAccumMaskTexture;
    int m_nReserved38;
    List<Gob*> m_lstCameras;
    List<int> m_alstVisible[NUM_RENDERABLE_BUCKETS];
    Gob m_FocusGob;
    float m_afOceanWaveHeights[4];
    float m_afOceanWaveOffsets[4];
    float m_afOceanWaveFreqs[4];
    float m_afOceanWaveDirX[4];
    float m_afOceanWaveDirY[4];
    float m_fOceanUVDirX;
    float m_fOceanUVDirY;
    CBaseMaterial* m_pOceanMaterial;
    float m_fOceanClipNear;
    float m_fOceanClipFar;
    float m_fOceanPlaneHeight;
    float m_fOceanFresnel;
    float m_fOceanTiling;
    float m_fOceanUVSpeed;
    Vector m_vOceanMinimum;
    Vector m_vOceanMaximum;
    bool m_bOceanEnabled;
    bool m_bRendered;
    int m_nOceanGridWidth;
    int m_nOceanGridHeight;
    int m_nOceanVertexPool;
    int m_nOceanVertexCount;
    bool m_bOceanVertsValid;
    char m_sName[64];
    int m_nFrameCount;
    List<Gob*> m_alstObjects[NUM_OBJECT_LISTS];
    BOOL m_bFog;
    float m_fFogNear;
    float m_fFogFar;
    int m_nFogMode;
    float m_fFogDensity;
    Vector m_vFogColor;
    LightManager* m_pLightManager;
    WindManager* m_pWindManager;
    SceneManager* m_pSceneManager;
    Vector m_vAmbient;
    List<PartEmitter*> m_lstEmitters;
    List<PartCloth*> m_lstCloths;
    CAurTexture* m_pNormalizationCubeMap;
    CAurTexture* m_pRimLightMap;
    Vector m_vSceneFocus;
    float m_fHighlightTime;
    int m_nReserved488;
    List<CAurRoom*> m_lstRooms;
    CAurRoom* m_pCurrentRoom;
    int m_nNeedRoomTypes;
    List<MdlNodeTriMesh*> m_lstAnimatedMeshes;
    bool m_bAllowRoomLoading;
    float m_fEnvironmentSpeed;
    float m_fSceneSpeed;
    int m_nShadowCount;
    int m_nShadowGobCount;
};
void FindRoomGobNodes(MdlNode* pNode, char* sModelName, List<MdlNode*>& lstNonShadowed, List<MdlNode*>& lstShadowed);
void InitGrassBins(Vector vMin, Vector vMax, List<List<List<CAurTriangleBin*> > >& lstBins);

class SceneNode
{
public:
    SceneNode();
    ~SceneNode();

    List<PartTriMesh*> m_lstTriMeshes;
    List<PartEmitter*> m_lstEmitters;
    List<PartLight*> m_lstLights;
    List<PartCloth*> m_lstCloths;
    List<PartTrigger*> m_lstTriggers;
    List<CAurTriangleBin*> m_lstBins;
    PartAABB* m_pWalkMesh;                  // +72
};

class CAurRoom : public SceneNode
{
public:
    typedef void (CAurRoom::*LoadedCallback)(CAurRoom* pRoom);

    enum
    {
        ROOM_UNLOADED = 0,
        ROOM_LOADED = 1,
        ROOM_LOADING = 3
    };

    CAurRoom(char* sName);
    ~CAurRoom();
    int RoomGobCount();
    Gob* GetRoomGob(int nIndex);
    int PlayAnimation(char* sAnimation, float fSpeed, int nFlags, float fBlend, float fStart);

    Vector m_vMinimum;
    Vector m_vMaximum;
    TightList<CAurRoom*> m_lstVisibleRooms;
    TightList<CAurRoom*> m_lstWalkableRooms;
    TightList<Gob*> m_lstAnimatedObjects;
    TightList<Gob*> m_lstShadowedGobs;
    TightList<Gob*> m_lstNonShadowedGobs;
    int m_nReserved8C;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    LoadedCallback m_pLoadedCallback;
    char m_sName[64];
    char m_nLoadState;
    char m_bReservedF1;
    char m_bReservedF2;
    char m_bLocal;
};

class ISortEmittersContainer
{
public:
    // PC 0x005E6AD0
    virtual ~ISortEmittersContainer() {}
    virtual const Vector& GetPosition() const = 0;
    virtual PartEmitter** GetEmitterList() = 0;
    virtual int GetNumEmitters() const = 0;
    virtual void SortInternal() = 0;
    virtual unsigned int GetMemoryMarker() = 0;

    static Vector cm_vCameraPosition;
    static Vector cm_vCameraLook;
};

class SingleEmitterContainer : public ISortEmittersContainer
{
public:
    SingleEmitterContainer(PartEmitter* pEmitter);
    // PC 0x005E6A90
    virtual const Vector& GetPosition() const { return m_vPosition; }
    virtual PartEmitter** GetEmitterList();
    virtual int GetNumEmitters() const { return 1; }
    virtual void SortInternal() {}
    virtual unsigned int GetMemoryMarker() { return (unsigned int)m_pEmitter; }

    PartEmitter* m_pEmitter;
    Vector m_vPosition;
};

class MultipleSingleEmitterContainer : public ISortEmittersContainer
{
public:
    MultipleSingleEmitterContainer(const Vector& vPosition) : m_vPosition(vPosition) {}
    virtual ~MultipleSingleEmitterContainer() {}
    virtual const Vector& GetPosition() const { return m_vPosition; }
    virtual PartEmitter** GetEmitterList() { return m_lstEmitters.m_pList; }
    virtual int GetNumEmitters() const { return m_lstEmitters.m_nCount; }
    virtual void SortInternal();
    virtual unsigned int GetMemoryMarker();
    virtual void AddEmitter(PartEmitter* pEmitter) { m_lstEmitters.Add(pEmitter); }

    List<PartEmitter*> m_lstEmitters;
    Vector m_vPosition;
};

class GobEmitterContainer : public ISortEmittersContainer
{
public:
    GobEmitterContainer(Gob* pGob) : m_pGob(pGob) { m_bPositionValid = false; }
    virtual ~GobEmitterContainer() {}
    virtual const Vector& GetPosition() const;
    virtual PartEmitter** GetEmitterList() { return m_lstEmitters.m_pList; }
    virtual int GetNumEmitters() const { return m_lstEmitters.m_nCount; }
    virtual void SortInternal();
    virtual unsigned int GetMemoryMarker() { return (unsigned int)m_pGob; }
    virtual void AddEmitter(PartEmitter* pEmitter);
    virtual Gob* GetGob() { return m_pGob; }

    List<PartEmitter*> m_lstEmitters;
    Gob* m_pGob;
    Vector m_vPosition;
    bool m_bPositionValid;
};

extern List<Scene*> Scenes;
extern CHitInfo DefaultHitInfo;

CAurScene* NewCAurScene(char* sName);
Scene* FindScene(char* sName);
void SetShadowStencilBuffer();
void ProjectDynamicShadow(Gob* pGob, PartLight* pLight);
bool IsNonShadowedRoomGobName(char* sGobName, char* sModelName);
bool IsShadowedRoomGobName(char* sGobName, char* sModelName);
MdlNode* findnode(MdlNode* pNode, char* sName);
void ComputePartBBox(PartTriMesh* pTriMesh);
bool AurSetGlobalWind(Vector vWind);
Vector AurGetGlobalWind();
bool AurSetGlobalWindVariation(float fMaximumDeviation, float fVariation);
Vector AurGetGlobalWindVariation();
bool AurSetGlobalWindNoiseInterval(float fInterval);
void AurSetRimLightFadeEnabled(bool bEnabled);

#endif
