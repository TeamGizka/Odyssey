#ifndef AURMODEL_H
#define AURMODEL_H

#include <stdio.h>
#include <string.h>
#include "../Math3D/math3d.h"
#include "aurlist.h"
#include "aurpointer.h"
#include "aurora.h"
class Model;
class MdlNode;
class Gob;

class CAurScene;
class CAurPart;
class CAurBehavior;
class CAurCamera;
class CAurTexture;
class Camera;
class StringGob;
class Scene;
class CHitInfo;
class Material;
class Part;
class Plane;
class LightManager;
class AnimRun;

class Animation;
class VertexData;
struct RenderVertexT;
class CShadowGraft;
class MdlNodeAnim;
class PartCollision;

class MaxTree
{
public:
    enum { TYPE_MASK = 0x7f, BINARY_TYPE_FLAG = 0x80 };
    void (*m_pfnDestructor)(void*);
    void (*m_pfnParseField)(void*, char*);
    char m_sName[32];
    MdlNode* m_pRootNode;
    int m_nNodeCount;
    List<MdlNode*> m_lFreeNodes;
    List<unsigned long> m_lFreeTokens;
    void* m_pModelResource;
    unsigned char m_nType;
    int GetType();
    static void* operator new(size_t nSize);
    Model* AsModel();
    Animation* AsAnimation();
    ~MaxTree();
    void InternalDestructor();
    void AddToFreeTokenList(unsigned long nPool);
    void AddToFreeList(MdlNode* pNode);
    void ResetFreeLists();
    MaxTree(char* sName);
    void FreeTheFreeList();
    static void operator delete(void* pMemory);
    void InternalParseField(char* sField);
    void SynchronizeTree(MaxTree* pTree);
    static const char MAXTREE_BASE_ID;
    static const char MAXTREE_MODEL_ID;
    static const char MAXTREE_ANIMATION_ID;
};
struct SWMGReportKeyData
{
    float m_fTime;
    Vector* m_pPosition;
    Quaternion* m_pOrientation;
    unsigned char m_bPositionKey;
};

class GenericController
{
public:
    enum
    {
        VALUE_TYPE_MASK = 0x0f,
        VALUE_TYPE_FLOAT = 1,
        VALUE_TYPE_VECTOR = 2,
        VALUE_TYPE_QUATERNION = 3,
        VALUE_TYPE_COMPRESSED_QUATERNION = 4,
        VALUE_TYPE_COMPRESSED_QUATERNION_64 = 5
    };

    enum
    {
        INTERPOLATION_MASK = 0x30,
        INTERPOLATION_BEZIER = 0x10
    };

    enum
    {
        OFFSET_POSITION = 0x08,
        OFFSET_ORIENTATION = 0x14
    };

    enum { NODE_OFFSET_NONE = -1 };

    void GetKeyIndexAndAlpha(float fTime, MdlNodeAnim* pNode, int& nKey, float& fAlpha);
    void GetQuaternionFromIndexLocation(int nIndex, MdlNodeAnim* pNode, Quaternion& qValue);
    int GetFloatValue(float fTime, MdlNodeAnim* pNode, float& fValue);
    int GetWeightedFloatValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, float& fValue, float fBlend);
    int GetVectorValue(float fTime, MdlNodeAnim* pNode, Vector& vValue);
    int GetWeightedVectorValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, Vector& vValue, float fBlend);
    void GetQuaternionsForKeyframe(int nKey, MdlNodeAnim* pNode, List<Quaternion>& lstQuaternions);
    int GetQuaternionValue(float fTime, MdlNodeAnim* pNode, Quaternion& qValue);
    int GetWeightedQuaternionValue(unsigned char* pnWeights, MdlNodeAnim* pNode, int nCount, int nFrame, int nBlendFrame, Quaternion& qValue, float fBlend);
    void Control(Part* pPart, MdlNodeAnim* pNode, float fTime, float fPreviousTime, float fBlend);
    void ControlWeighted(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnPreviousWeights, unsigned char* pnWeights, float fBlend, int nCount, int nFrame, int nBlendFrame, float fFrameBlend);
    void ReportKey(Part* pPart, MdlNodeAnim* pNode, int nKey, float fDelta);
    void ReportKeys(Part* pPart, MdlNodeAnim* pNode, float fStartTime, float fEndTime);

    int m_nOffset;
    short m_nNumKeys;
    unsigned short m_nRows;
    unsigned short m_nKeyIndex;
    unsigned short m_nColumnIndex;
    unsigned char m_nValueFormat;
    //
};

class AurGenericKey
{
public:
    enum
    {
        SINGLE_AXIS_ANGLE_FIELD_COUNT = 4,
        AXIS_ANGLE_FIELD_COUNT = 5,
        BEZIER_AXIS_ANGLE_FIELD_COUNT = 13
    };

    enum
    {
        COMPRESSED_QUATERNION_FIELD_COUNT = 2,
        COMPRESSED_QUATERNION_64_FIELD_COUNT = 3,
        QUATERNION_XY_BITS = 11,
        QUATERNION_XY_MASK = 0x7ff,
        QUATERNION_XY_SCALE = 1023,
        QUATERNION_XY_MAX = 2046,
        QUATERNION_Z_SCALE = 511,
        QUATERNION_Z_MAX = 1022,
        QUATERNION64_XY_BITS = 21,
        QUATERNION64_XY_MASK = 0x1fffff,
        QUATERNION64_Y_HIGH_MASK = 0x3ff,
        QUATERNION64_XY_SCALE = 1048576,
        QUATERNION64_XY_MAX = 2097152,
        QUATERNION64_Z_SCALE = 2097152,
        QUATERNION64_Z_MAX = 4194304
    };

    float m_fTime;
    float m_afValues[12];
    int m_nValues;
};

class TransitionSnap_PostProcess
{
public:
    void ParseField(char* sField);

    char m_sFirstNode[64];
    char m_sSecondNode[64];
    Vector m_vPosition;
    Quaternion m_qOrientation;
};

extern bool disablepostprocessing;

class tmpCollider
{
public:
    char m_sName[32];
};

class TransitionSnap
{
public:
    TransitionSnap() {}
    ~TransitionSnap() {}

    MdlNode* m_pFirstNode;
    MdlNode* m_pSecondNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
};

class Model : public MaxTree
{
public:
    static const char SCALABLE_MODEL;
    static const char NON_SCALABLE_MODEL;

    Model(char* sName);
    ~Model();
    void InternalParseField(char* sField);
    int AddRef(Gob* pGob);
    int AddRef(Model* pModel);
    int DelRef(Gob* pGob);
    int DelRef(Model* pModel);
    void InternalDestructor();

    struct Classification
    {
        unsigned short m_bEmitterBounds : 1;
        unsigned short m_bSceneHitDisabled : 1;
        unsigned short m_bCharacter : 1;
        unsigned short m_bDoor : 1;
        unsigned short m_bRenderEarly : 1;
        unsigned short m_bAlternateShadowCaster : 1;
        unsigned short m_bSkipVisibilityCheck : 1;
        unsigned short m_bSceneHitExcluded : 1;
        unsigned short m_bAllRooms : 1;
        unsigned short m_bNoQuaternionCompression : 1;
        unsigned short m_bHitFilterOverride : 1;
        unsigned short m_bNoSceneAmbient : 1;
        unsigned short m_bShadow : 1;
        unsigned short m_bRenderAsScenery : 1;
        unsigned short m_bSelector : 1;
        unsigned short m_bTransparentLast : 1;
    } m_Classification;
    unsigned char m_bModelOptionEnabled;
    unsigned char m_nModelOptions;
    int m_nReferenceCount;
    List<Animation*> m_lAnimations;
    Model* m_pSupermodel;
    Vector m_vBoundingMin;
    Vector m_vBoundingMax;
    float m_fRadius;
    int m_nShadowMode;
    float m_fAnimationScale;
    char m_sSuperModel[32];
    void* m_pBinaryData;
    unsigned long m_nVertexPool;
    unsigned long GetVertexPool() { return m_nVertexPool; }
    unsigned long* m_pnVertexPools;
    int m_nVertexDataSize;
    void* m_pVertexResource;
    List<char*> m_lNames;
    char m_bAnimatedUVs;
    char m_bReservedCD;
    short m_nReservedCE;
    List<TransitionSnap> m_lTransitionSnaps;
};

class EventKey
{
public:
    EventKey()
    {
        m_fTime = 0.0f;
        m_nFlags = 0;
        m_sEvent[0] = 0;
    }

    float m_fTime;
    char m_sEvent[32];
    int m_nFlags;
};

class Animation : public MaxTree
{
public:
    enum
    {
        EVENT_REVERSE = 0x01,
        EVENT_ALL = 0x02
    };

    Animation(char* sName);
    ~Animation();
    void InternalParseField(char* sField);
    void PostProcess();
    void Prune(MdlNodeAnim* pNode);

    float m_fLength;
    float m_fTransitionTime;
    bool m_bGobAnimation;
    bool m_bSensitive;
    char m_sAnimRoot[32];
    List<EventKey> m_lEvents;
    unsigned char* m_pBinaryData;
};

#include "auremitter.h"
#include "aurmaterial.h"
#define ANIMATION_TRANSITION_TIME_LIMIT (-95.0f)
#define ANIMATION_TRANSITION_TIME_ORIGIN (-100.0f)
#define ANIMATION_TIME_UNAVAILABLE (-1.0f)
#define ANIMATION_EVENT_TIME_EPSILON 0.0000001f
#define ANIMATION_EVENT_TIME_LIMIT 1000000000.0f
#define LOOKAT_MAX_ANGLE_DEGREES 89.0f
#define LOOKAT_KEY_END_TIME 0.25f
#define ANIMATION_KEY_TIME_SCALE 256.0f
#define ANIMATION_KEY_TIME_LIMIT 256.0f

class StringCallBack
{
public:
    StringCallBack();
    StringCallBack(void (*pCallBack)(CAurObject*, char*, void*, void*), char* sEvent, void* pData, float fDelay, bool bRepeat);

    char m_sEvent[32];
    void (*m_pCallBack)(CAurObject*, char*, void*, void*);
    void* m_pData;
    float m_fDelay;
    bool m_bRepeat;
    bool m_bPending;
};

class IDCallBack
{
public:
    IDCallBack();
    IDCallBack(void (*pCallBack)(CAurObject*, AuroraEvent, void*, void*), AuroraEvent nEvent, void* pData, float fDelay, bool bRepeat);

    AuroraEvent m_nEvent;
    void (*m_pCallBack)(CAurObject*, AuroraEvent, void*, void*);
    void* m_pData;
    float m_fDelay;
    bool m_bRepeat;
};

class AnimRun : public SafePointerList<AnimRun>
{
public:
    static AnimRun* m_pTraceRun;
    static float m_AnimLength;
    static int m_AnimFlags;

    static const int FLAG_SUPPRESS_KEY_REPORTS = 0x1;
    static const int FLAG_REPORT_LOOP_EVENTS = 0x4;
    static const int FLAG_CURRENT_ANIMATION_PENDING = 0x8;
    static const int FLAG_CURRENT_ANIMATION_SUPPRESSED = 0x20;
    static const int FLAG_REPORT_KEYS = 0x100;
    static const int FLAG_OUT_OF_ORDER = 0x200;
    static const int FLAG_NO_PART_GOB_RESET = 0x4000;

    enum AnimRunState
    {
        STATE_NONE = 0,
        STATE_FADING_IN = 1,
        STATE_PLAYING = 2,
        STATE_FADING_OUT = 3,
        STATE_DONE = 4,
        STATE_DELETED = 5
    };

    AnimRun(Animation* pAnimation);
    ~AnimRun();
    void StartFadingOut();

    Animation* m_pAnimation;
    float m_fSpeed;
    int m_nFlags;
    float m_fPreviousTime;
    float m_fTime;
    float m_fBlendWeight;
    float m_fTransitionTime;
    float m_fTransitionLength;
    float m_fScale;
    int m_nState;
    float m_fFadeTime;
};

class OOAnimRun : public AnimRun
{
public:
    OOAnimRun(Animation* pAnimation, float* pKeyTimes, float* pValues, int nCount, float fBlendTime);
    ~OOAnimRun();
    virtual bool IsWeightedOOAnimRun() { return false; }

    float m_fBlendTime;
    float* m_pDeltaValues;
    float* m_pStartValues;
    int m_nNumValues;
};

class WeightedOOAnimRun : public OOAnimRun
{
public:
    WeightedOOAnimRun(Animation* pAnimation, float* pfWeights, unsigned char* pnParts, float* pfTimes, int nCount, float fBlendTime, int nStride, int nEmotionalState, int nPreviousEmotionalState);
    ~WeightedOOAnimRun();
    virtual bool IsWeightedOOAnimRun() { return true; }

    unsigned char* m_pnParts;
    float* m_pfTimes;
    int m_nStride;
    int m_nEmotionalState;
    int m_nPreviousEmotionalState;
};

class CustomAnimation
{
public:
    CustomAnimation();
    virtual ~CustomAnimation();
    virtual bool IsActive() = 0;
    virtual void Deactivate() = 0;
    virtual void Control() = 0;

    bool m_bDeactivated;
    MaxTree* m_pTree;
    AnimRun* m_pOutOfOrderRun;
};

class LookAtAnimation : public CustomAnimation
{
public:
    LookAtAnimation(CAurObject* pTarget, Part* pPart, Gob* pGob, Part* pHeadPart, float fHorizontalLimit, float fVerticalLimit, float fDuration, float fMaxDelta);
    virtual ~LookAtAnimation();
    virtual bool IsActive();
    virtual void Deactivate();
    virtual void Control();
    virtual void BuildAnimation();

    SafePointer<CAurObject> m_pTarget;
    Gob* m_pGob;
    Part* m_pPart;
    Part* m_pHeadPart;
    float m_fYawLimit;
    float m_fPitchLimit;
    float m_fDuration;
    float m_fMaxDistance;
    float* m_pEndOrientation;
    float* m_pStartOrientation;
    char m_bRestoringOrientation;
};

extern float position_scale_factor;
void AnimationParseField(void* pAnimation, char* sField);
Animation* FindRegularAnimation(Model* pModel, char* sName, bool bSearchSupermodels);
Animation* FindAnimation(Gob* pGob, char* sName, Model** ppModel);
AnimRun* CurrentAnimation(Gob* pGob);
float FindAnimScale(Gob* pGob, Model* pModel, Animation* pAnimation, Model* pAnimationModel);
void DeleteAnimRun(AnimRun* pRun);
void AnimateEvents(Gob* pGob, Animation* pAnimation, float fPreviousTime, float fTime, int nFlags);
void ProceduralAnimateHierarchy(Part* pPart, float fTimeStep);
bool FindAnimationRoot(Part* pPart, MdlNodeAnim* pNode, Part** ppRootPart, MdlNodeAnim** ppRootNode);
void WeightedAnimateHierarchyR(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime);
void AnimateHierarchyR(Part* pPart, MdlNodeAnim* pNode, bool bReportKeys, float fTime, float fPreviousTime, float fBlend);
Part* FindPart(Part* pPart, char* sName);
Gob* FindGob(char* sName);
void CleanGobs();
Part* CreateInstanceTree(MdlNode* pNode);
void CreateReferenceObjects(Gob* pGob, Part* pPart);
void GetAllNamedTextures(Part* pPart, List<CAurTexture*>& lTextures, char* sName);
void MakeInlineNodeList(MdlNode* pNode, List<MdlNode*>& lstNodes);
void MakeInlinePartList(Part* pPart, List<Part*>& lstParts);
void MaxTreeDestructor(void* pTree);
Model* FindModel(char* sName);
Model* LoadModel(FILE* pModelFile, FILE* pVertexFile, FILE* pExtraFile);
void InsertModel(Model* pModel);
void RemoveModel(Model* pModel);
void PostProcessModel(Model* pModel);
void WeightedAnimateHierarchy(Part* pPart, MdlNodeAnim* pNode, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime);
void AnimateHierarchy(Part* pPart, MdlNodeAnim* pNode, bool bReportKeys, float fTime, float fPreviousTime, float fBlend);
void normalizedcross(Vector& vResult, const Vector& vFirst, const Vector& vSecond);
Quaternion Interpolate(const Quaternion& qFirst, const Quaternion& qSecond, float fPosition);
Quaternion UncompressQuaternion32Bit(float fPacked);
Quaternion UncompressQuaternion64Bit(float fPackedHigh, float fPackedLow);

// PC 0x005AB360
inline char* MdlNode::TranslateNodeName()
{
    if (m_pModel->AsModel())
    {
        return m_pModel->AsModel()->m_lNames[m_nIndex];
    }
    else
    {
        return ((Model*)m_pModel->AsAnimation()->m_pBinaryData)->m_lNames[m_nIndex];
    }
}

// PC 0x005AB3C0
inline char* Part::Name()
{
    if (m_pMdlNode && m_pMdlNode->m_pModel && m_pMdlNode->m_pModel->AsModel())
        return m_pMdlNode->m_pModel->AsModel()->m_lNames[m_pMdlNode->m_nIndex];
    return "";
}

class MaxFace
{
public:
    enum { NO_ADJACENT_FACE = -1 };
    Vector m_vNormal;
    float m_fDistance;
    int m_nSurfaceType;
    short m_anVertexIndices[3];
    short m_nReserved1A;
    MaxFace();
    ~MaxFace();
};
class MaxFace_PostProcess
{
public:
    MaxFace_PostProcess();
    MaxFace_PostProcess(const MaxFace_PostProcess& other);
    ~MaxFace_PostProcess();
    MaxFace_PostProcess& operator=(const MaxFace_PostProcess& other);
    void SetTexIndices(int nChannel, const int* pIndices);
    void SetTexIndices(int nChannel, const Vector& vIndices);
    enum { INDEX_COUNT = 18 };

    int* m_pVertexIndices;
    int* m_pNormalIndices;
    int* m_pTexIndices0;
    int* m_pTexIndices1;
    int* m_pTexIndices2;
    int* m_pTexIndices3;
    int m_nSmoothingGroup;
    int m_nSurfaceType;
};

class MdlNodeTriMesh_PostProcess
{
public:
    MdlNodeTriMesh_PostProcess();
    ~MdlNodeTriMesh_PostProcess();
    void SetHasTexIndices(int nChannel);
    bool HasTexIndices(int nChannel) const;
    void ConsolidateAsciiFaces();

    List<Vector> m_lPositions;
    List<Vector> m_lTextureCoordinates0;
    List<Vector> m_lTextureCoordinates1;
    List<Vector> m_lTextureCoordinates2;
    List<Vector> m_lTextureCoordinates3;
    List<Vector> m_lColors;
    List<float> m_lVertexAlphas;
    List<MaxFace_PostProcess> m_lFaces;
    List<Vector> m_lTexIndices1;
    List<Vector> m_lTexIndices2;
    List<Vector> m_lTexIndices3;
    List<Vector> m_lNormals;
    List<VertexData*> m_lstVertices;
    int m_nTexIndexFlags;
};

//
#define VERTEX_FORMAT_POSITION 0x0001
#define VERTEX_FORMAT_TEXCOORD0 0x0002
#define VERTEX_FORMAT_TEXCOORD1 0x0004
#define VERTEX_FORMAT_TEXCOORD2 0x0008
#define VERTEX_FORMAT_TEXCOORD3 0x0010
#define VERTEX_FORMAT_NORMAL 0x0020
#define VERTEX_FORMAT_COLOR 0x0040
#define VERTEX_FORMAT_TANGENT_SPACE 0x0080
#define VERTEX_FORMAT_ALPHA 0x0800
#define VERTEX_FORMAT_TANGENT_BASIS 0x0800
#define NO_VERTEX_ARRAY_OFFSET      -1
#define UNMAPPED_BONE               -1
#define HIT_GEOM_EXCLUDED           -1
#define DEFAULT_LIGHT_PRIORITY      5

//
struct VertexStreams
{
    unsigned long m_anOffset[4];
    unsigned int m_anStride[4];
    int m_anSize[4];
    int m_anPoolIndex[4];
};

//
#define MDLNODE_TRIMESH_HAS_UV_ANIM_INFO 0x0001
#define MDLNODE_TRIMESH_LIGHTMAPPED 0x0002
#define MDLNODE_TRIMESH_BACKGROUND_GEOMETRY 0x0004
#define MDLNODE_TRIMESH_BEAMING 0x0008
#define MDLNODE_TRIMESH_MARKED_RENDERABLE 0x0010

class MdlNodeTriMesh : public MdlNode
{
public:
    static const int BASE_CAP;
    static const int NEIGHBOR_CAP;
    static const int FADEABLE;
    static const int DEFAULT_PROPERTIES;

    MdlNodeTriMesh(char* sName);
    ~MdlNodeTriMesh();
    unsigned char HasTangentBases();
    char HasUVAnimInfo();
    bool IsLightMapped();
    bool IsBackgroundGeometry();
    bool IsBeaming();
    bool IsMarkedRenderable();
    void SetHasUVAnimInfo(bool bSet);
    void SetIsLightMapped(bool bSet);
    void SetIsBackgroundGeometry(bool bSet);
    void SetIsBeaming(bool bSet);
    void SetIsMarkedRenderable(bool bSet);
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    PartTriMesh* InternalCreateInstance();
    MdlNodeBinarySize SizeTriMeshParts();
    void InternalParseField(char* sField);
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                     TightList<unsigned short>& lstControllerKeys,
                                     TightList<float>& lstControllerData);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    bool InternalAsciiPositionsEqual(int nFirst, int nSecond);
    void InternalUpdateIndicesForMergedAsciiPositions(const List<int>& lstMerged);
    void CreateInterleavedData();
    bool InternalVerifyValidTriMeshData();
    void InternalCreateProcessedVertices();
    bool AsciiPositionsEqualDispatch(int nFirst, int nSecond);
    void UpdateIndicesForMergedAsciiPositionsDispatch(const List<int>& lstMerged);
    void InternalCreateMergedAsciiPositions(const List<int>& lstMerged);
    void AddShadowFins();
    bool VerifyValidTriMeshDataDispatch();
    void InternalRemoveTemporaryArrays();
    void CreateMergedAsciiPositionsDispatch(const List<int>& lstMerged);
    void MergeAsciiVertices();
    void PostProcessAsciiVertices();
    void OptimizeFacesForTriLists();
    void CreateProcessedVerticesDispatch();
    void BuildIndexArrays();
    void CalculatePlaneValues();
    void CalculateTangentSpaceBasis();
    void RemoveTemporaryArraysDispatch();
    void ComputeLocalSurfaceArea(List<MaxFace>& lFaces, float& fArea);

    List<MaxFace> m_lFaces;
    Vector m_vMinimum;
    Vector m_vBMax;
    float m_fSphereRadius;
    Vector m_vSphereCenter;
    int m_nTransparencyHint;
    unsigned short m_nFlags;
    unsigned short m_nShadow;
    char m_sTexture1[32];
    int m_nIndexCount;
    int m_nIndexOffset;
    unsigned long m_nIndexPool;
    unsigned long GetIndexPool() { return m_nIndexPool; }
    int m_nPrimitiveType;
    MdlNodeTriMesh_PostProcess* m_pPostProcess;
    float m_fUVDirectionX;
    float m_fUVDirectionY;
    int m_nVertexStride;
    unsigned long m_nVertexFormat;
    int m_nPositionOffset;
    int m_nNormalOffset;
    int m_nColorOffset;
    int m_nTexCoord0Offset;
    int m_nTexCoord1Offset;
    int m_nTexCoord2Offset;
    int m_nTexCoord3Offset;
    int m_TangentBases;
    int m_TangentBases1;
    int m_TangentBases2;
    int m_TangentBases3;
    int m_nAlphaOffset;
    short m_nVertexCount;
    short m_nTextureCount;
    int m_nVertexOffset;
    CNodeMaterial* m_pNodeMaterial;
    unsigned int m_nMaterialID;
    int m_nMaterialGroupID;
    Vector m_vSelfIllumColor;
    float m_fAlpha;
    float m_fTextureWCoord;
    VertexStreams* m_pVertexData;
    int m_nPushBufferOffset;
    int m_nPushBufferSize;
};

class SkinVertexWeight
{
public:
    SkinVertexWeight();
    ~SkinVertexWeight();
    SkinVertexWeight& operator=(const SkinVertexWeight& other);
    void CopyStrings(const char* sBone0, const char* sBone1, const char* sBone2, const char* sBone3);
    void CopyStrings(const SkinVertexWeight& other);

    char* m_apBones[4];
    float m_afWeights[4];
    int m_anBoneIndices[4];
    int m_nWeights;
};

void GatherBones(Part* pPart, List<Vector>& tbones, List<Quaternion>& qbones,
                 const Vector& vTranslation, const Quaternion& qRotation);

#define MDL_MAX_SKIN_BONES 48

//
#define SKIN_BONE_CONSTANT_COUNT (MDL_MAX_SKIN_BONES * 3)
#define SKIN_BONE_FIRST_REGISTER 18
#define SKIN_BONE_FIRST_COUNT 51
#define SKIN_BONE_SECOND_REGISTER 96

#define MATERIAL_PROPERTY_TINT      1
#define GOB_FLAG_GATHER_BONES 0x200000

class MdlNodeSkin : public MdlNodeTriMesh
{
public:
    MdlNodeSkin(char* sName);
    ~MdlNodeSkin();
    Part* InternalCreateInstance();
    void InternalParseField(char* sField);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    void PostProcessBones(MdlNode* pAttachRoot);
    bool InternalAsciiPositionsEqual(int nFirst, int nSecond);
    bool InternalVerifyValidTriMeshData();
    void InternalRemoveTemporaryArrays();
    void InternalCreateMergedAsciiPositions(const List<int>& lstMerged);
    void InternalCreateProcessedVertices();
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    List<SkinVertexWeight> m_lstSkinWeights;
    int m_nSkinWeightOffset;
    int m_nBoneIndexOffset;
    short* m_pnBoneMap;
    int m_nBoneMap;
    List<Quaternion> m_lstQBoneRefInv;
    List<Vector> m_lstTBoneRefInv;
    List<int> m_lstBoneConstantIndices;
    short m_anBoneRemap[MDL_MAX_SKIN_BONES];
};

extern List<Quaternion> g_qbones;
extern List<Vector> g_tbones;

#define AABB_BOUNDING_TOLERANCE 0.01f

int HitCheckAABBnode(AABB* pNode, const Vector& vStart, Vector& vEnd, float fScale);

class MdlNodeCloth : public MdlNodeTriMesh
{
public:
    struct ClothConstraint
    {
        ClothConstraint() {}
        ClothConstraint& operator=(const ClothConstraint& other)
        {
            if (&other != this)
            {
                m_nVertex1 = other.m_nVertex1;
                m_nVertex2 = other.m_nVertex2;
                m_fRestLength = other.m_fRestLength;
            }
            return *this;
        }
        int m_nVertex1;
        int m_nVertex2;
        float m_fRestLength;
    };

    struct tmpHardConstraint
    {
        int m_nVertex;
        Vector m_vPosition;
        char m_sPart[32];
    };

    struct NormalCalc
    {
        int m_nVertex;
        int m_nFirst;
        int m_nSecond;

        bool operator==(const NormalCalc& other) const
        {
            return m_nVertex == other.m_nVertex;
        }
    };

    MdlNodeCloth(char* sName);
    Part* InternalCreateInstance();
    ~MdlNodeCloth();
    void InternalParseField(char* sField);
    void InternalUpdateIndicesForMergedAsciiPositions(const List<int>& lstMerged);
    void InternalCreateProcessedVertices();
    void InternalRemoveTemporaryArrays();
    bool InternalVerifyValidTriMeshData();
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    void GetVertexBuffer(unsigned long* pnBuffer, int* pnOffset);
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);
    void ReleaseVertexBuffer(unsigned long nBuffer);

    static const float cm_fBBoxOverflow;

    float m_fFriction;
    Vector m_vGravity;
    List<ClothConstraint> m_lMovableConstraints;
    List<tmpHardConstraint> m_lAttachments;
    List<ClothConstraint> m_lFixedConstraints;
    List<tmpCollider> m_lCollisionVolumes;
    List<List<int> > m_lVertexFaces;
    int m_nAccuracy;
    float m_fWindMultiplier;
    int m_nCenterVertex;
    List<NormalCalc> m_lNormalCalcs;
    List<Vector> m_lPreviousPositions;
    Vector* m_pVertexPositions;
    List<int> m_lBoundsVertices;
    char m_bVertexBufferUsed;
    char m_bReserved1A1;
    short m_nReserved1A2;
    int m_nVertexBuffer;
};

class MdlNodeAABB : public MdlNodeTriMesh
{
public:
    MdlNodeAABB(char* sName);
    Part* InternalCreateInstance();
    ~MdlNodeAABB();
    int GetTrianglesInCapsule(AABB* pNode, const Vector& vStart, const Vector& vEnd, const Vector& vDirection,
                               float fRadius, List<int>& lstTriangles);
    void InternalParseField(char* sField);
    void CreateCPUData();
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    AABB* m_pAABBTree;
    List<Vector> m_lVertices;
    List<RenderVertexT> m_lTextureCoordinates;
    List<float> m_lPuddleFaces;
};

class MdlNodeWeaponTrail : public MdlNodeTriMesh
{
public:
    enum { WEAPONTRAIL_ADDITIVE_BLEND = 0x01, WEAPONTRAIL_SPLINES = 0x02 };
    MdlNodeWeaponTrail(char* sName);
    Part* InternalCreateInstance();
    ~MdlNodeWeaponTrail();
    void InternalParseField(char* sField);
    bool InternalVerifyValidTriMeshData();
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    void EnableAdditiveBlend(bool bEnable);
    void EnableSplines(bool bEnable);
    bool IsAdditiveBlend();
    bool IsSplines();
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    Vector* m_pVertexPositions;
    float* m_pTextureCoordinates;
    Vector* m_pVertexNormals;
    int m_nTrailFlags;
    float m_fTaper;
    float m_fSegmentInterval;
    float m_fSegmentLife;
    float m_fMinDeltaT;
};

class MdlNodeDanglyBone : public MdlNode
{
public:
    MdlNodeDanglyBone(char* sName);
    ~MdlNodeDanglyBone();
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    void InternalParseField(char* sField);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    Part* InternalCreateInstance();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);
    float GetLength() const { return m_fLength; }
    float m_fLength;
    float m_fMass;
    float m_fRadius;
    float m_fDampening;
    float m_fConstraintAngle;
    float m_fConstraintRadius;
    float m_fDampeningVariance;
    float m_fInverseMass;
    bool m_bLocalCollisions;
    Vector m_vLocalGravity;
    Vector m_vGlobalGravity;
    List<tmpCollider> m_lCollisionVolumes;
};

class MdlNodeLight : public MdlNode
{
public:
    MdlNodeLight(char* sName);
    Part* InternalCreateInstance();
    ~MdlNodeLight();
    void InternalParseField(char* sField);
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                     TightList<unsigned short>& lstControllerKeys,
                                     TightList<float>& lstControllerData);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();
    void BinaryInternalDestructor();

    float m_fFlareRadius;
    List<CAurTexture*> m_lstTextures;
    List<float> m_lstFlareSizes;
    List<float> m_lstFlarePositions;
    List<Vector> m_lstFlareColorShifts;
    List<char*> m_lstTextureNames;
    int m_nPriority;
    BOOL m_bAmbientOnly;
    int m_nAffectType;
    BOOL m_bShadow;
    BOOL m_bFlareHitCheck;
    BOOL m_bFadingLight;
    BOOL m_bSceneAmbientOnly;
    Vector m_vColor;
    Vector m_vShadowColor;
    Vector m_vRimLightColor;
    float m_fRadius;
    float m_fShadowRadius;
    float m_fVerticalDisplacement;
    float m_fMultiplier;
    float m_fShadowFadeStart;
    float m_fShadowFadeEnd;
    float m_fShadowAlpha;
};

class MdlNodeCamera : public MdlNode
{
public:
    MdlNodeCamera(char* sName);
    void InternalParseField(char* szField);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);
};

class MdlNodeReference : public MdlNode
{
public:
    MdlNodeReference(char* sName);
    void InternalParseField(char* sField);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    static Gob* CreateReferenceObject(MdlNode* pNode);
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    char m_sRefModel[32];
    BOOL m_bReattachable;
    char m_sStartAnimation[32];
    float m_fRandomSpeed;
    float m_fRandomStartTime;
    float m_fScale;
    char m_sLightmapPrefix[32];
};

class MdlNodeGob : public MdlNode
{
public:
    MdlNodeGob(char* sName);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    void InternalParseField(char* sField);
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers,
                                     TightList<unsigned short>& lstControllerKeys,
                                     TightList<float>& lstControllerData);

    bool m_bMoveGob;
    bool m_bBillBoardGob;
    Vector m_vBillBoardAxis;
    float m_fFrictionMultiplier;
    float m_fAccuracyMultiplier;
    float m_fGravityMultiplier;
};

class MdlNodeAnim : public MdlNode
{
public:
    MdlNodeAnim(char* sName);
    ~MdlNodeAnim();
    void InternalParseField(char* sField);
    void ControlWeighted(Part* pPart, unsigned char* pnWeights, unsigned char* pnParts, float fBlend, int nCount, int nFrame, int nBlendFrame, float fTime);
    void ControlBase(Part* pPart, float fTime, float fPreviousTime, float fBlend);
    void ControlMdlNodeGob(Part* pPart, bool bReportKeys, float fTime, float fPreviousTime, float fBlend);
    void Control(Part* pPart, bool bReportKeys, float fTime, float fPreviousTime, float fBlend);
    void ControlMdlNodeEmitter(Part* pPart, float fTime, float fPreviousTime, float fBlend);
    void InternalDestructor();
    MdlNodeBinarySize InternalGetBinarySize();

    int m_nAnimatedNodeType;
    List<GenericController> m_lControllers;
    TightList<unsigned short> m_lControllerKeys;
    TightList<float> m_lControllerData;
    int m_nVisemeIndex;
};

class PartTriMesh : public Part
{
public:
    PartTriMesh(MdlNode* pNode);
    virtual ~PartTriMesh();
    virtual bool CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials);
    virtual bool SetLocalMaterial(CBaseMaterial* pMaterial);
    virtual void SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials, Vector& vMultiplier);
    virtual void SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials, Vector& vAmbient);
    virtual void SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials, float fFresnel);
    virtual void SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials, float fMultiplier);
    virtual void SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials, List<CNodeMaterial*>& lstNodeMaterials, float fMultiplier);
    virtual int HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pInfo, float fScale);
    virtual PartTriMesh* AsPartTriMesh() { return this; }
    virtual bool IsRenderable();
    virtual void Project(const Vector& vPoint, float fDistance, const Plane& cPlane, CAurShadowData* pShadowData);
    virtual void Mat();
    virtual void UnMat();
    virtual void Draw(bool bRenderChildren);
    virtual void GetMinimumSphere(Vector& vPosition, float& fRadius);
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius, AuroraBoundsType nType);
    virtual void ResetDefaultValues();
    virtual void DrawNormals();
    virtual void RotateTexture(float fAngle);
    virtual int WithinRange(Vector vPosition, float fRange);
    virtual float GetTextureAngle() { return m_fTextureAngle; }  // PC 0x005AC800
    virtual void TransformTextureMatrix();
    virtual void RestoreTextureMatrix();
    virtual void SetupVertexArrays();
    virtual void PushPrimitives();
    virtual void UnSetupVertexArrays();

    Vector m_vMinimum;
    Vector m_vMaximum;
    Vector m_vSelfIllumColor;
    char m_bFog;
    char m_bReserved69;
    short m_nReserved6A;
    float m_fAlpha;
    CBaseMaterial* m_pLocalMaterial;
    float m_fTextureWCoord;
    CAurTexture* m_pTexture1;
    float m_fTextureAngle;
};

class Bone
{
public:
    void SetData(Part* pPart, int nIndex);

    Part* m_pPart;
    int m_nIndex;
};

class PartSkin : public PartTriMesh
{
public:
    PartSkin(MdlNode* pNode) : PartTriMesh(pNode) {}
    virtual ~PartSkin();
    virtual int HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pHitInfo, float fRadius);
    virtual PartSkin* AsPartSkin() { return this; }
    virtual bool IsRenderable();
    virtual void Project(const Vector& vPoint, float fDistance, const Plane& cPlane, CAurShadowData* pShadowData);
    virtual void Draw(bool bRenderLast);
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius, AuroraBoundsType nType);
    virtual void DrawNormals();
};

class PartAABB : public PartTriMesh
{
public:
    PartAABB(MdlNode* pNode);
    virtual int HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pInfo, float fScale);
    virtual PartAABB* AsPartAABB() { return this; }
    Vector* GetVertex(int nIndex);
    virtual bool IsRenderable();
    virtual void Draw(bool bRenderChildren);
    virtual void GetTrianglesInCapsule(const Vector& vStart, const Vector& vEnd, float fRadius, List<int>& lstTriangles);
    void BeginVertexAccess();
    void EndVertexAccess();
};

class PartCloth : public PartTriMesh
{
public:
    PartCloth(MdlNode* pNode);
    virtual ~PartCloth();
    virtual void GetWorld(Vector& vPosition, Quaternion& qOrientation);
    virtual PartCloth* AsPartCloth() { return this; }
    virtual void Draw(bool bRenderChildren);
    virtual void PostProcess(Part* pPart);
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius, AuroraBoundsType nType);
    virtual int GetBoundsReferenceFrame();
    virtual void SetupVertexArrays();
    virtual void PushPrimitives();
    virtual void UnSetupVertexArrays();
    void SetNewAnimationSpeed(float fOldSpeed, float fNewSpeed);
    void AccumulateForces();
    void MoveVerts();
    void SatisfyConstraints();
    void DoCollisions();
    Vector GetFaceNormal(const Vector& vSecond, const Vector& vThird, const Vector& vFirst);
    void CalculateNormals();
    void CalculateBounds();
    void AnimateFromBucket(float fTimeStep);
    void DrawFromBucket(bool bRenderChildren);
    void Move(Vector& vPosition, Quaternion& qOrientation);
    void Translate(Vector& vOffset);
    void MoveToPartSpace(Vector& vPosition, Quaternion& qOrientation);
    void MoveToWorldSpace(Vector& vPosition, Quaternion& qOrientation);
    struct HardConstraint
    {
        int m_nVertex;
        Vector m_vPosition;
        Part* m_pPart;
    };

    Vector* m_pPositions;
    Vector* m_pNormals;
    Vector* m_pOldPositions;
    List<HardConstraint> m_lHardConstraints;
    List<PartCollision*> m_lColliders;
    Vector m_vWind;
    int m_nWindTime;
    char m_bWorldSpace;
    char m_bReservedB5;
    short m_nReservedB6;
    unsigned long m_nVertexPool;
    int m_nVertexOffset;
    int m_fTimeRemainder;
};

class PartLight : public Part
{
public:
    PartLight(MdlNode* pNode);
    virtual ~PartLight();
    virtual void OnGobCreated();
    virtual PartLight* AsPartLight() { return this; }
    virtual bool IsRenderable();
    virtual void Mat();
    virtual void Draw(bool bRenderChildren);
    virtual void ResetDefaultValues();
    void AddPointer(SafePointer<PartLight>* pPointer) { m_lstSafePointers.Add(pPointer); }
    void RemovePointer(SafePointer<PartLight>* pPointer) { m_lstSafePointers.Remove(pPointer); }

    Vector m_vColor;
    float m_fRadius;
    BOOL m_bShadow;
    float m_fShadowRadius;
    Vector m_vShadowColor;
    float m_fShadowAlpha;
    float m_fVerticalDisplacement;
    BOOL m_bAmbientOnly;
    int m_nAffectType;
    int m_nPriority;
    float m_fFadeAlpha;
    int m_nLightState;
    float m_fPriorityValue;
    float m_fPlaneDistance;
    float m_fFlareFade;
    float m_fMultiplier;
    BOOL m_bSceneAmbientOnly;
    Vector m_vWorldPosition;
    Vector m_vRimLightColor;
    float m_fShadowFadeStart;
    float m_fShadowFadeEnd;
    List<SafePointer<PartLight>*> m_lstSafePointers;
};

class PartWeaponTrail : public PartTriMesh
{
public:
    enum { SEGMENT_CAPACITY = 25 };
    PartWeaponTrail(MdlNode* pNode);
    virtual ~PartWeaponTrail();
    virtual PartWeaponTrail* AsPartWeaponTrail() { return this; }
    virtual void Draw(bool bRenderChildren);
    virtual void Animate(float fTimeStep);
    virtual void ClearPoses();

    float m_afSegmentAge[SEGMENT_CAPACITY];
    Vector m_avSegmentPosition[SEGMENT_CAPACITY];
    Quaternion m_aqSegmentOrientation[SEGMENT_CAPACITY];
    short m_nNextSegment;
    short m_nFirstSegment;
    short m_nSegments;
    Vector m_vLastPosition;
    Quaternion m_qLastOrientation;
};

class PartGob : public Part
{
public:
    PartGob(MdlNode* pNode);
    virtual PartGob* AsPartGob() { return this; }
    virtual void ResetDefaultValues();

    float m_fAccuracyMultiplier;
    float m_fGravityMultiplier;
    float m_fFrictionMultiplier;
    char m_bMoveGob;
    char m_bBillBoardGob;
    short m_nReserved52;
};

class PartReference : public Part
{
public:
    // PC 0x005B1E30
    PartReference(MdlNode* pNode) : Part(pNode) { m_pReferenceObject = NULL; }
    virtual ~PartReference() { delete m_pReferenceObject; }
    virtual PartReference* AsPartReference() { return this; }

    CAurObject* m_pReferenceObject;
};

enum DanglyBoneAnimationState
{
    DANGLY_BONE_STATE_PHYSICAL = 0,
    DANGLY_BONE_STATE_INTERPOLATE_TO_NORMAL = 1
};

class PartDanglyBone : public Part
{
public:
    PartDanglyBone(MdlNode* pNode);
    virtual ~PartDanglyBone();
    virtual PartDanglyBone* AsPartDanglyBone() { return this; }
    virtual bool IsRenderable();
    virtual void Draw(bool bRenderChildren);
    void Initialize();
    void SetToDefaultPosition(const Vector& vPosition, const Quaternion& qOrientation);
    Vector CalculateForce(const Quaternion& qOrientation, float fTimeStep, const Vector& vWind);
    void ConeConstraint(Vector& vDirection, const Quaternion& qOrientation);
    int RotateOutOfCollisionSphere(PartCollision* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle);
    int RotateOutOfCollisionCapsule(PartCollisionCapsule* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle);
    int RotateOutOfCollisionLozenge(PartCollisionLozenge* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle);
    void SetupAnimationState(DanglyBoneAnimationState nState, const Vector& vPosition, const Quaternion& qOrientation, bool bReset);
    void AnimateDanglyBoneInterpolateToNormal(const Vector& vPosition, const Quaternion& qOrientation, bool* pbCollided, bool* pbMoved, float fTimeStep);
    void Integrate(const Vector& vPosition, const Quaternion& qOrientation, Vector& vDirection, Vector& vVelocity, float& fAngle, bool bCollide, float fTimeStep);
    PartCollision* GetTopCollider(const List<PartCollision*>& lstColliders, const Vector& vPosition);
    int RotateOutOfCollisionVolume(PartCollision* pCollision, const Vector& vPosition, const Vector& vStart, const Vector& vEnd, float fLength, float* pfAngle);
    void GetPossibleColliders(List<PartCollision*>& lstColliders, const Vector& vPosition);
    void FilterColliders(List<PartCollision*>& lstFiltered, const List<PartCollision*>& lstColliders, const Vector& vPosition, float fRadius);
    bool CollisionOccurs(const Vector& vDirection, const Vector& vOrigin, float fRadius);
    int CollisionConstraint(Vector& vDirection, Vector& vNormal, float* pfAngle, const Vector& vPosition, const Vector& vOrigin);
    void RotateInPlaneOfCollision(Vector& vDirection, Vector& vVelocity, float& fAngle, const Vector& vNormal, float fTimeStep, const Vector& vPosition);
    int SatisfyConstraints(const Vector& vPosition, const Quaternion& qOrientation, const Vector& vOrigin, Vector& vDirection, Vector& vVelocity, float& fAngle, bool* pbCollided, float fTimeStep);
    void AnimateDanglyBonePhysical(const Vector& vPosition, const Quaternion& qOrientation, bool* pbCollided, bool* pbMoved, float fTimeStep);
    void AnimateDanglyBone(const Vector& vPosition, const Quaternion& qOrientation, bool bForce);
    static void AnimateDanglyBones(Part* pPart, const Vector& vPosition, const Quaternion& qOrientation);
    void SortColliders(List<PartCollision*>& lstColliders, const Vector& vPosition);

    List<PartCollision*> m_lColliders;
    float m_fDampening;
    Vector m_vBoneDirection;
    Vector m_vAngularAxis;
    float m_fAngularSpeed;
    Vector m_vPreviousPosition;
    Vector m_vLastPosition;
    float m_fTimeStep;
    Quaternion m_qLastOrientation;
    DanglyBoneAnimationState m_nState;
};

class CAurObjectLightContainer
{
public:
    CAurObjectLightContainer();
    virtual ~CAurObjectLightContainer();

    SafePointer<PartLight>* m_pRenderLights;
    float* m_pfRenderAlphas;
    int m_nRenderLights;
    int m_nAllocatedLights;
    SafePointer<PartLight> m_pShadowLight;
    float m_fShadowAlpha;
};

class AddInAnimData
{
public:
    AddInAnimData() {}

    Model* m_pModel;
    int m_nFlags;
};

class Gob : public CAurObject, public ISortedRenderable
{
public:
    enum
    {
        GOB_FLAG_FORCE_ANIMATE = 0x00000001,
        GOB_FLAG_IGNORE_HIT_CHECK = 0x00000002,
        GOB_FLAG_DISTORTION = 0x00000004,
        GOB_FLAG_ALWAYS_RENDER = 0x00000008,
        GOB_FLAG_IN_CUTSCENE = 0x00000010,
        GOB_FLAG_CUTSCENE_ACTOR = 0x00000020,
        GOB_FLAG_SINGLE_FRAME_ANIMATE = 0x00008000,
        GOB_FLAG_LOD_FADING = 0x00010000,
        GOB_FLAG_SPECIAL_ANIM_RESET = 0x00040000,
        GOB_FLAG_IN_VIEW_VOLUME = 0x00080000,
        GOB_FLAG_IN_CONSERVATIVE_VIEW_VOLUME = 0x00100000,
        GOB_FLAG_ANIMATION_LOD = 0x00400000,
        GOB_FLAG_ANIMATE_ALWAYS = 0x00800000,
        GOB_FLAG_HAS_COLLISIONS = 0x01000000,
        GOB_FLAG_WIND = 0x02000000,
        GOB_FLAG_PROCESS = 0x10000000,
        GOB_FLAG_LOOSE_BOUNDING_BOX = 0x40000000,
        GOB_FLAG_TEST_VISIBILITY = 0x08000000,
        GOB_FLAG_TRANSPARENT = 0x80000000
    };

    enum
    {
        GOB_SHADOWS_OFF = 0,
        GOB_SHADOWS_FULL = 1,
        GOB_SHADOWS_HALF = 2
    };

    static const int ANIMATION_FLAG_NO_LOOP = 0x1;
    static const int ANIMATION_FLAG_OUT_OF_PLACE = 0x2;
    static const int ANIMATION_FLAG_SYNCHRONIZE = 0x10;
    static const int ANIMATION_FLAG_QUEUE = 0x20;
    static const int ANIMATION_FLAG_RESTART = 0x40;
    static const int ANIMATION_FLAG_STOP = 0x80;
    static const int ANIMATION_FLAG_STOP_OUT_OF_ORDER = 0x400;
    static const int ANIMATION_FLAG_FORCE_ANIMATE = 0x800;
    static const int ANIMATION_FLAG_REMOVE_QUEUED = 0x1000;
    static const int ANIMATION_FLAG_SETTABLE = 0x2000;

    Gob(char* sName);
    virtual ~Gob();
    virtual CAurCamera* AsCAurCamera() { return NULL; }
    virtual Camera* AsCamera() { return NULL; }
    virtual CAurObject* AsCAurObject() { return this; }
    virtual StringGob* AsString() { return NULL; }
    virtual void SetObjectFlags(unsigned int nFlags) { m_nObjectFlags |= nFlags; }  // PC 0x005B4A40
    virtual char* GetModelName();
    virtual void Render();
    virtual void AnimateExternal(float fTimeStep);
    virtual int PlayAnimation(char* sName, float fSpeed, int nFlags, float fBlend, float fStart = -1.0f, int* pnHandle = NULL);
    virtual bool GetAnimationInfo(char* sName, float* pfLength, const char** psModelName = NULL);
    virtual void SetAnimationFlag(const char* sName, int nFlag, bool bSet);
    virtual void* GetAnimation(char* sName, float* pfTime, float* pfLength);
    virtual int LoadAddInAnimations(char* sName, int nPriority);
    virtual void RemoveAddInAnimations(char* sName);
    virtual bool IsAddInAnimationLoaded(char* sName) const;
    virtual int GetNumberAnimations();
    virtual int GetAnimationState(int nIndex, char** psName, float* pfTime, float* pfLength, int* pnFlags, float* pfSpeed);
    virtual int GetCurrentAnimationState(char** psName, float* pfTime, float* pfLength, int* pnFlags, float* pfSpeed);
    virtual void ClearObjectFlags(unsigned int nFlags) { m_nObjectFlags &= ~nFlags; }  // PC 0x005B4A50
    virtual void SetNeedsSpecialAnimReset();
    virtual bool IsForceAnimated();
    virtual bool IsPlayingAnimatedGob();
    // PC 0x005B4A60
    virtual bool GetObjectFlags(unsigned int nFlags) const
    {
        return (m_nObjectFlags & nFlags) != 0;
    }
    virtual void ForceSingleFrameAnimate() { SetObjectFlags(GOB_FLAG_SINGLE_FRAME_ANIMATE); }  // PC 0x005B4A70
    // PC 0x005B4A80
    virtual void SetForceAnimate(bool bForce)
    {
        if (bForce)
            SetObjectFlags(GOB_FLAG_FORCE_ANIMATE);
        else
            ClearObjectFlags(GOB_FLAG_FORCE_ANIMATE);
    }
    // PC 0x005B4AA0
    virtual float GetAnimationScale()
    {
        if (m_pModel)
            return m_pModel->m_fAnimationScale;
        return 0.0f;
    }
    virtual char* GetName() { return m_sName; }  // PC 0x005B4AC0
    virtual StringCallBack* RegisterStringCallBack(void (*pCallBack)(CAurObject*, char*, void*, void*), char* sEvent, void* pData, float fDelay = 10.0f, bool bRepeat = true);
    virtual void DeregisterStringCallback(StringCallBack* pCallBack);
    virtual IDCallBack* RegisterIDCallBack(void (*pCallBack)(CAurObject*, AuroraEvent, void*, void*), AuroraEvent nEvent, void* pData, float fDelay, bool bRepeat);
    virtual void DeregisterIDCallback(IDCallBack* pCallBack);
    virtual int ReplaceTexture(char* sOld, char* sNew);
    virtual int ReplaceAllTextures(char* sNew);
    virtual int RestoreTexture();
    virtual int SetCanDownSample(char bCanDownSample);
    virtual int SetTextureAttributes(char* sTexture, char* sAttributes);
    virtual int SetEnvironmentMap(char* sName);
    virtual int AttachToScene(CAurScene* pScene, int nFlags = AUR_PROPAGATE_ALL);
    virtual CAurBehavior* AttachToObject(CAurObject* pObject, char* sPart, int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL);
    virtual CAurBehavior* AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags, int nPropagateFlags = AUR_PROPAGATE_ALL);
    virtual void SetBehavior(CAurBehavior* pBehavior, bool bDelete = true);
    virtual Vector SetPosition(Vector vPosition);
    virtual Quaternion SetOrientation(Quaternion qOrientation);
    virtual Vector SetPositionFar(Vector vPosition);
    virtual Quaternion SetOrientationFar(Quaternion qOrientation);
    virtual Vector GetPosition() { return m_vPosition; }  // PC 0x005B4AD0
    virtual Quaternion GetOrientation() { return m_qOrientation; }  // PC 0x005B4AF0
    virtual Vector GetPreviousPosition() { return m_vPreviousPosition; }
    virtual void ResetPhysicalStates();
    virtual void SetPersonalSpace(float fRadius) { m_fPersonalSpaceRadius = fRadius; }  // PC 0x005B4B20
    virtual void SetExternalData(void* pData) { m_pExternalData = pData; }
    virtual void* GetExternalData() { return m_pExternalData; }  // PC 0x005B4B30
    virtual int GetExternalDataType() { return m_nExternalDataType; }  // PC 0x005B4B40
    virtual void InheritExternal(CAurObject* pSource);
    virtual CAurObject* HitCheckHack(Vector vStart, Vector vEnd, Vector* pHit);
    virtual CAurObject* HitCheckPart(CAurPart* pPart, Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo);
    virtual CAurObject* HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo);
    virtual void SetExternalDataType(int nType) { m_nExternalDataType = nType; }  // PC 0x005B4B50
    virtual int SetPartPosition(char* sPart, Vector vPosition, Quaternion qOrientation);
    virtual int GetPartPosition(char* sPart, Vector* pPosition, Quaternion* pOrientation);
    virtual int SetPartLocalPosition(char* sPart, Vector vPosition, Quaternion qOrientation);
    virtual int GetPartLocalPosition(char* sPart, Vector* pPosition, Quaternion* pOrientation);
    virtual bool GetAnimatedGobPositionOffset(Vector* pOffset);
    virtual bool SetAnimatedGobPositionOffset(const Vector& vOffset);
    virtual bool GetAnimatedGobOrientationOffset(Quaternion* pOffset);
    virtual bool SetAnimatedGobOrientationOffset(const Quaternion& qOffset);
    virtual void ReattachReference(CAurObject* pObject, char* sPart);
    virtual void BehaviorMessage(char* sMessage);
    virtual int Append(char* sModel, char* sPart);
    virtual int Amputate(char* sPart);
    virtual void SetColorShifting(Vector vColor, float fAlpha, BOOL bPropagate);
    virtual void SetModAlpha(float fAlpha);
    // PC 0x005B4B60
    virtual void SetIgnoreHitCheck(bool bIgnore)
    {
        if (bIgnore)
            SetObjectFlags(GOB_FLAG_IGNORE_HIT_CHECK);
        else
            ClearObjectFlags(GOB_FLAG_IGNORE_HIT_CHECK);
    }
    virtual void SetLODFadingEnabled(bool bEnabled);
    virtual bool GetLODFadingEnabled() const;
    virtual void SetIllumination(Vector vColor, BOOL bPropagate);
    virtual void TurnOffShadows() { m_nShadowMode = GOB_SHADOWS_OFF; }  // PC 0x005B4B80
    virtual void TurnOnFullShadows() { m_nShadowMode = GOB_SHADOWS_FULL; }  // PC 0x005B4B90
    virtual void TurnOnHalfShadows() { m_nShadowMode = GOB_SHADOWS_HALF; }  // PC 0x005B4BA0
    virtual void GraftShadowModel(char* sModel);
    virtual void SetShadowScale(float fScale);
    virtual float GetModAlpha() { return m_fModAlpha; }  // PC 0x005B4BB0
    virtual void SetLightPriority(int nPriority);
    virtual float GetMaximumLightRadius();
    virtual bool SetObjectScale(float fScale, bool bBaseScale);
    virtual void EnableRenderGobBBox(const Vector& vBoundingBox);
    virtual void DisableRenderGobBBox();
    virtual void SetWind(bool bWind, float fWindY, float fWindX, float fWindZ);
    virtual void DisableFog();
    virtual void EnableFog();
    virtual void GetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void GetLooseBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void SetupRimLighting(LightManager* pLightManager);
    virtual void Animate(float fTimeStep);
    virtual void GetAddInAnimations(List<Model*>& lstModels) const;
    virtual void DoStringEvent(char* sEvent, void* pData);
    virtual void DoIDEvent(AuroraEvent nEvent, void* pData);
    virtual bool IsNonShadowedRoomGob();
    virtual bool IsShadowedRoomGob();
    virtual void SetLODAlpha(float fAlpha) { m_fLODAlpha = fAlpha; }  // PC 0x005B4BC0
    virtual float GetLODAlpha() { return m_fLODAlpha; }  // PC 0x005B4BD0
    virtual bool IsInViewVolume() { return GetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME); }  // PC 0x005B4BE0
    virtual bool CheckPositionInView(const Vector& vPosition, CAurCamera* pCamera);
    // PC 0x005B4BF0
    virtual void SetAsCharacter()
    {
        Model* pModel = m_pModel;
        if (pModel)
            pModel->m_Classification.m_bCharacter = 1;
    }
    virtual CAurScene* GetScene() { return (CAurScene*)m_pScene; }  // PC 0x005B4C00
    virtual CAurBehavior* GetBehavior(int nIndex);
    virtual Part* GetPart(char* sName);
    virtual void EnumParts(int (*pFilter)(CAurPart*), List<CAurPart*>* pParts);
    virtual void EnableDistortion() { SetObjectFlags(GOB_FLAG_DISTORTION); }  // PC 0x005B4C10
    virtual void BeginLookAtAnimate(CAurObject* pTarget, char* sTargetPart, char* sHeadPart, float fHorizontalLimit, float fVerticalLimit, float fDuration, float fMaxDelta);
    virtual void EndLookAtAnimate();
    virtual void PlayOutOfOrderAnimation(char* sName, float* pfWeights, float* pfTimes, int nCount, float fLength);
    virtual int StopOutOfOrderAnimation(char* sName);
    virtual void PlayWeightedOutOfOrderAnimation(char* sName, float* pfWeights, unsigned char* pnParts, float* pfTimes, int nCount, float fLength, int nStride);
    virtual void AddAnimationFlag(int nFlag);
    virtual void RemoveAnimationFlag(int nFlag);
    virtual bool EnableControllingFrom(char* sPart, bool bEnable);
    virtual void EnableAlwaysRender();
    virtual void DisableAlwaysRender();
    virtual void EnableInCutscene();
    virtual void DisableInCutscene();
    virtual void RenderBlur();
    void PartDraw(Part* pPart, bool bRenderLast, bool bPartGob);
    void PartVolumeProject(Part* pPart, Vector vPoint, float fDistance, Plane cPlane);
    virtual void EnableRenderBumpedOut(char* sTexture, float fHeight);
    virtual void DisableRenderBumpedOut();
    virtual void DisableDistortion() { ClearObjectFlags(GOB_FLAG_DISTORTION); }  // PC 0x005B4C20
    virtual float GetAnimationSpeed() { return m_fAnimationSpeed; }  // PC 0x005B4C30
    virtual float GetBaseAnimationSpeed() { return m_fBaseAnimationSpeed; }  // PC 0x005B4C40
    // PC 0x005B4C50
    virtual void SetEmotionalState(int nState)
    {
        m_nPreviousEmotionalState = m_nEmotionalState;
        m_nEmotionalState = nState;
    }
    virtual void SetLocalMaterialProperty(int nProperty, float fValue);
    virtual void SetLocalMaterialProperty(int nProperty, Vector& vValue);
    virtual void DeleteLocalMaterial();
    virtual void GetMaterialsList(List<unsigned int>& lstMaterials);
    virtual bool SetLocalMaterial(char* sMaterial);
    virtual void SetLocalMaterial(unsigned int nMaterial);
    virtual void SetLocalMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials);
    virtual bool SetPartLocalMaterial(char* sPart, char* sMaterial);
    virtual void SetPartLocalMaterial(char* sPart, unsigned int nMaterial);
    virtual bool SetOverrideMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials);
    virtual int GetEmotionalState() { return m_nEmotionalState; }  // PC 0x005B4C70
    // PC 0x005B4C80
    virtual void SetAnimationSpeed(float fSpeed)
    {
        if (fSpeed != m_fAnimationSpeed)
        {
            m_fAnimationSpeed = fSpeed;
            DoIDEvent(AURORA_EVENT_ANIMATION_SPEED, NULL);
        }
    }
    int GetPreviousEmotionalState() { return m_nPreviousEmotionalState; }
    virtual void SetOverrideAnimScale(float fScale);
    // PC 0x005B4CC0
    virtual void SetBaseAnimationSpeed(float fSpeed, bool bNotify)
    {
        if (fSpeed != m_fBaseAnimationSpeed)
        {
            for (int i = 0; i < m_lstCloths.GetSize(); i++)
                m_lstCloths[i]->SetNewAnimationSpeed(fSpeed, m_fBaseAnimationSpeed);
            m_fBaseAnimationSpeed = fSpeed;
            if (bNotify)
                DoIDEvent(AURORA_EVENT_BASE_ANIMATION_SPEED, NULL);
        }
    }
    virtual float GetTotalAlpha();
    virtual void EnableInViewVolume();
    virtual void EnableInConservativeViewVolume();
    virtual void DisableInViewVolume();
    virtual void DisableInConservativeViewVolume();
    virtual void OnAddedToRenderBucket();
    virtual void GetLooseBoundingSphere(Vector& vPosition, float& fRadius);
    virtual void GetMinimumBoundingBox();
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void SetUpImposters(int nImposterType, float* pfImposterValues);
    virtual bool IsAlwaysRendering();
    virtual void CalculateDistance(Camera* pCamera);
    virtual void CalculateLOD();
    virtual float GetLODDistance();

    virtual void ISRDoPreRendering(Scene* pScene, float fDistance);
    virtual bool ISRShouldTestVisibility();
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void ISRRender(Scene* pScene);
    virtual void ISRDoPostRendering();
    virtual bool ISRIsEffect();
    virtual bool ISRIsTransparent();
    virtual float ISRGetDistance();
    virtual bool ISRIsGob() { return true; }
    void SetScene(Scene* pScene, int nBucket = 1, int nFlags = AUR_PROPAGATE_ALL);
    void BillBoard(Camera* pCamera);
    void ProcessGob();
    bool IsInCutscene();
    void SetMotionTrail(BOOL bEnable);
    bool IsSelector();
    bool ShouldWeCheckVisibilityHACK();
    bool IsAllRooms();
    bool IsAlternateShadowCaster();
    bool IsCharacter();
    bool IsSceneHitExcluded();
    int GetSceneBucket();
    PartGob* FindPartGob(Part* pPart);
    void ResetPartGob();
    void EnumParts(Part* pPart, int (*pFilter)(CAurPart*), List<CAurPart*>* pParts);
    void SetupShadowGraftBones();
    void CollectLights(List<PartLight*>& lstLights);
    void ProcessClothHookups();
    void ProcessDanglyBones();
    void AddAttachment(Gob* pAttachment);
    void RemoveAttachment(Gob* pAttachment);
    bool NeedToAnimate(float fTimeStep, bool& bAnimateRuns, bool& bAnimatePhysics, bool& bBehavior, bool& bAnimateHierarchy);
    void UpdateWind();
    void StartAnimRun(AnimRun* pRun);
    int GetAddInAnimationIndex(char* sName) const;
    void DeleteAnimRun(AnimRun* pRun, bool bDeleteLookAt);
    void RemoveAddInAnimationModel(int nIndex);
    void AnimateAnimRuns(float fTimeStep, bool bAnimateHierarchy, bool bAnimateEvents);
    bool HitCheckCollisions(Vector vStart, Vector vEnd, Vector* pHit, bool bLensFlare, CHitInfo* pInfo);
    bool CheckEvent(float fTime, bool bForce);
    void DoFirstAnimation();
    int MaterialInUse(Part* pExclude, CBaseMaterial* pMaterial);
    void Reset();
    float SetAnimationPercentage(char* sName, float fPercentage);
    float SetAnimationTime(char* sName, float fTime);
    void SetProcessFlag();
    void UpdateAnimationCaches(bool bAnimated, bool bUpdated);

    unsigned int m_nObjectFlags;
    float m_fDistance;
    int m_nImposters;
    int m_nImposterType;
    char m_sName[32];
    Model* m_pModel;
    Model* m_pModelX;
    Model* m_pModelZ;
    List<AddInAnimData> m_lstAddInAnimations;
    List<Part*> m_lstWeaponTrails;
    Scene* m_pScene;
    Part* m_pRootPart;
    Part* m_pRootPartX;
    Part* m_pRootPartZ;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    Vector m_vPreviousPosition;
    Quaternion m_qPreviousOrientation;
    Vector m_vMotionTrailPosition[4];
    Quaternion m_qMotionTrailOrientation[4];
    int m_nMotionTrailFrame;
    BOOL m_bHasLights;
    char m_bCanDownSample;
    char m_bDeleteBehavior;
    short m_nShadowMode;
    short m_bColorShifting;
    short m_bIllumination;
    Vector m_vColor;
    float m_fAlpha;
    float m_fModAlpha;
    float m_fLODAlpha;
    float m_fOverrideAnimScale;
    Vector m_vIllumination;
    List<Model*> m_lstAppendModels;
    List<Part*> m_lstAppendParts;
    List<PartCollision*> m_lstCollisions;
    List<PartCloth*> m_lstCloths;
    List<PartDanglyBone*> m_lstDanglyBones;
    float m_fPersonalSpaceRadius;
    float m_fCreatureRadius;
    CAurPathInfo m_PathInfo;
    Vector m_vBoundingBoxMinimum;
    Vector m_vBoundingBoxMaximum;
    Quaternion m_qLooseBoundingBoxOrientation;
    Vector m_vLooseBoundingBoxMinimum;
    Vector m_vLooseBoundingBoxMaximum;
    float m_fMinimumBoundingSphereRadius;
    Vector m_vMinimumBoundingSphere;
    float m_fLODDistance;
    float m_fWindX;
    float m_fWindY;
    float m_fWindZ;
    CAurObjectLightContainer* m_pLightContainer;
    CAurBehavior* m_pBehavior;
    int m_nAnimationFrame;
    List<StringCallBack*> m_lStringCallBacks;
    List<IDCallBack*> m_lIDCallBacks;
    CAurTexture* m_pEnvironmentMap;
    void* m_pExternalData;
    int m_nExternalDataType;
    float m_fScale;
    float m_fBaseScale;
    List<Gob*> m_lstAttachments;
    PartGob* m_pPartGob;
    Vector m_vRimLightColor;
    Vector m_vRimLightPosition;
    List<AnimRun*> m_lstAnimRuns;
    LookAtAnimation* m_pLookAtAnimation;
    float m_fAnimationSpeed;
    float m_fBaseAnimationSpeed;
    CShadowGraft* m_pShadowGraft;
    float m_fShadowScale;
    int m_nEmotionalState;
    int m_nPreviousEmotionalState;
    Part* m_pHeadPart;
    Part* m_pLeftEyePart;
    Part* m_pRightEyePart;
};
inline CAurObject* Part::GetAurObject()
{
    return m_pAurObject;
}

inline bool Gob::IsAllRooms()
{
    if (m_pModel)
    {
        return m_pModel->m_Classification.m_bAllRooms;
    }
    return false;
}

inline bool Gob::IsAlternateShadowCaster()
{
    if (m_pModel)
    {
        return m_pModel->m_Classification.m_bAlternateShadowCaster;
    }
    return false;
}

inline bool Gob::IsCharacter()
{
    if (m_pModel)
    {
        return m_pModel->m_Classification.m_bCharacter;
    }
    return false;
}

inline bool Gob::IsSceneHitExcluded()
{
    if (m_pModel)
    {
        return m_pModel->m_Classification.m_bSceneHitExcluded;
    }
    return false;
}

void MaxTreeParseField(void* pTree, char* szField);
void ModelDestructor(void* pModel);
void ModelParseField(void* pModel, char* szField);
bool TreeHasGeometry(Part* pPart);
char TreeSetGeometryFlags(Part* pPart);
bool TreeHasTransparency(Part* pPart);
void PartSetFog(Part* pPart, bool bFog);
int PartSetCanDownSample(Part* pPart, char bCanDownSample);
extern List<Model*> Models;
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);
extern int exportmembers;
void AurSetWeaponStreakEnabled(CAurObject* pObject, bool bEnabled);

#endif
