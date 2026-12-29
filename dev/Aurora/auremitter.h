#ifndef AUREMITTER_H
#define AUREMITTER_H

#include "../Math3D/math3d.h"
#include "aurlist.h"
#include "aurpointer.h"
#include "aurmaterial.h"
#include "aurora.h"
#include "aurrenderdx.h"

class Gob;
class MaxTree;
class MdlNodeTriMesh;
class Scene;
class CallBack;
class IDCallBack;
class MdlNode;
class Part;
class WindManager;
class Material;
class CBaseMaterial;
class CNodeMaterial;
class CHitInfo;
class Model;
class PartTriMesh;
class TileData;
class PartLight;
class PartCamera;
class PartReference;
class PartEmitter;
class PartTrigger;
class PartWeaponTrail;
class PartAABB;
class PartCloth;
class PartSkin;
class PartGob;
class PartDanglyBone;
class PartCollision;
class PartCollisionSphere;
class PartCollisionCapsule;
class PartCollisionLozenge;
class PartEmitterData;
class LightningEmitter;
class CAurObject;
class CAurShadowData;
class Plane;
class RenderParticle;

extern int totalparticles;
extern Scene* currentscene;
extern int totalrenderedparticles;
extern int totalanimatedparticles;
extern int totaldeferedparticles;

enum AuroraBoundsType
{
    AURORA_BOUNDS_ALL = 0,
    AURORA_BOUNDS_RENDERABLE = 1
};

class Part : public CAurPart
{
public:
    Part(MdlNode* pNode);
    virtual ~Part();
    virtual char* Name();
    virtual void GetLocal(Vector& vPosition, Quaternion& qOrientation);
    virtual void GetWorld(Vector& vPosition, Quaternion& qOrientation);
    virtual Part** GetChildren() { return m_lstChildren.m_pList; }
    virtual int GetNumChildren() { return m_lstChildren.m_nCount; }
    // PC 0x005A3270
    virtual Part* GetParent() { return m_pParent; }
    virtual CAurObject* GetAurObject();
    virtual CAurPart* HitCheck(Vector vStart, Vector vEnd, Vector* pHit,
                               CHitInfo* pInfo, float fRadius);
    virtual bool CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials) { return false; }
    virtual bool SetLocalMaterial(CBaseMaterial* pMaterial) { return false; }
    virtual void SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials,
                                            List<CNodeMaterial*>& lstNodeMaterials,
                                            Vector& vMultiplier) {}
    virtual void SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    Vector& vAmbient) {}
    virtual void SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    float fFresnel) {}
    virtual void SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials,
                                           List<CNodeMaterial*>& lstNodeMaterials,
                                           float fMultiplier) {}
    virtual void SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials,
                                                List<CNodeMaterial*>& lstNodeMaterials,
                                                float fMultiplier) {}
    virtual int HitCheckGeom(const Vector& vStart, Vector& vEnd,
                             Vector* pHit, CHitInfo* pHitInfo, float fRadius);
    virtual void OnGobCreated() {}
    virtual void OnStaticPartCreated() {}
    virtual PartLight* AsPartLight() { return 0; }
    virtual PartCamera* AsPartCamera() { return 0; }
    virtual PartTriMesh* AsPartTriMesh() { return 0; }
    virtual PartWeaponTrail* AsPartWeaponTrail() { return 0; }
    virtual PartEmitter* AsPartEmitter() { return 0; }
    virtual PartReference* AsPartReference() { return 0; }
    virtual PartAABB* AsPartAABB() { return 0; }
    virtual PartCloth* AsPartCloth() { return 0; }
    virtual PartSkin* AsPartSkin() { return 0; }
    virtual PartTrigger* AsPartTrigger() { return 0; }
    virtual PartGob* AsPartGob() { return 0; }
    virtual PartDanglyBone* AsPartDanglyBone() { return 0; }
    virtual PartCollision* AsPartCollision() { return 0; }
    virtual PartCollisionSphere* AsPartCollisionSphere() { return 0; }
    virtual PartCollisionCapsule* AsPartCollisionCapsule() { return 0; }
    virtual PartCollisionLozenge* AsPartCollisionLozenge() { return 0; }
    virtual bool IsRenderable() { return false; }
    virtual void Project(const Vector& vPoint, float fDistance,
                         const Plane& cPlane, CAurShadowData* pShadowData) {}
    virtual void TransformModelviewMatrix();
    virtual void Mat() {}
    virtual void UnMat() {}
    virtual void Draw(bool bRenderChildren) {}
    virtual void Animate(float fTimeStep) {}
    virtual void PostProcess(Part* pPart);
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum,
                                       float fScale);
    virtual void GetMinimumSphere(Vector& vPosition, float& fRadius);
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType) { return 0; }
    virtual int GetBoundsReferenceFrame() { return 0; }
    virtual void ResetDefaultValues();

    void ForEachDescendant(void (*pFunction)(Part*, void*), void* pData);

    MdlNode* m_pNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    float m_fScale;
    char m_bIncludeChildBounds;
    TightList<Part*> m_lstChildren;
    Part* m_pParent;
    Gob* m_pAurObject;
    int m_nInstanceState;
    Part* m_pShadowPart;
};

class MdlNodeEmitter;
class GenericController;
class MdlNodeLight;
class MdlNodeCamera;
class MdlNodeReference;
class MdlNodeSkin;
class MdlNodeAABB;
class MdlNodeTrigger;
class MdlNodeGob;
class MdlNodeCloth;
class MdlNodeWeaponTrail;
class MdlNodeDanglyBone;
class MdlNodeAnim;
class MdlNodeCollision;
class MdlNodeCollisionSphere;
class MdlNodeCollisionCapsule;
class MdlNodeCollisionLozenge;

enum MdlNodeType
{
    MDL_NODE_HEADER = 0x00001,
    MDL_NODE_LIGHT = 0x00002,
    MDL_NODE_EMITTER = 0x00004,
    MDL_NODE_CAMERA = 0x00008,
    MDL_NODE_REFERENCE = 0x00010,
    MDL_NODE_TRIMESH = 0x00020,
    MDL_NODE_SKIN = 0x00040,
    MDL_NODE_AABB = 0x00200,
    MDL_NODE_TRIGGER = 0x00400,
    MDL_NODE_WEAPONTRAIL = 0x00800,
    MDL_NODE_GOB = 0x01000,
    MDL_NODE_COLLISION = 0x02000,
    MDL_NODE_CLOTH = 0x04000,
    MDL_NODE_SPHERE = 0x04000,
    MDL_NODE_CAPSULE = 0x08000,
    MDL_NODE_DANGLYBONE = 0x20000,
    MDL_NODE_LOZENGE = 0x20000,
    MDL_NODE_ANIM = 0x40000
};

// The bytes a node takes in the binary model file, by kind.
struct MdlNodeBinarySize
{
    MdlNodeBinarySize()
    {
        m_nTotal = 0;
        m_nNode = 0;
        m_nLists = 0;
        m_nStrings = 0;
        m_nVertices = 0;
        m_nArrays = 0;
        m_nFaces = 0;
        m_nControllers = 0;
    }
    MdlNodeBinarySize& operator+=(const MdlNodeBinarySize& other)
    {
        m_nNode += other.m_nNode;
        m_nLists += other.m_nLists;
        m_nStrings += other.m_nStrings;
        m_nVertices += other.m_nVertices;
        m_nArrays += other.m_nArrays;
        m_nFaces += other.m_nFaces;
        m_nControllers += other.m_nControllers;
        return *this;
    }
    void Sum()
    {
        m_nTotal = m_nNode + m_nLists + m_nStrings + m_nVertices + m_nArrays + m_nFaces + m_nControllers;
    }

    int m_nTotal;
    int m_nNode;
    int m_nLists;
    int m_nStrings;
    int m_nVertices;
    int m_nArrays;
    int m_nFaces;
    int m_nControllers;
};

// Two vertices of different meshes closer than this on every axis share one normal.
#define MDL_SKIN_SEAM_TOLERANCE 0.001f

class MdlNode
{
public:
    MdlNode(char* sName);
    ~MdlNode();
    static const int MDLNODE_BASE_ID;
    static const int MDLNODE_EMITTER_ID;
    static const int MDLNODE_LIGHT_ID;
    static const int MDLNODE_TRIMESH_ID;
    static const int MDLNODE_GOB_ID;
    static const int MDLNODE_SKIN_ID;
    static const int MDLNODE_AABB_ID;
    static const int MDLNODE_CAMERA_ID;
    static const int MDLNODE_REFERENCE_ID;
    static const int MDLNODE_TRIGGER_ID;
    static const int MDLNODE_WEAPONTRAIL_ID;
    static const int MDLNODE_COLLISION_ID;
    static const int MDLNODE_COLLISIONSPHERE_ID;
    static const int MDLNODE_COLLISIONCAPSULE_ID;
    static const int MDLNODE_COLLISIONLOZENGE_ID;
    static const int MDLNODE_CLOTH_ID;
    static const int MDLNODE_DANGLYBONE_ID;
    static const int MDLNODE_ANIM_ID;

    MdlNodeAABB* AsMdlNodeAABB();
    MdlNodeGob* AsMdlNodeGob();
    MdlNodeCollision* AsMdlNodeCollision();
    MdlNodeCollisionSphere* AsMdlNodeCollisionSphere();
    MdlNodeCollisionCapsule* AsMdlNodeCollisionCapsule();
    MdlNodeCollisionLozenge* AsMdlNodeCollisionLozenge();
    MdlNodeCamera* AsMdlNodeCamera();
    MdlNodeCloth* AsMdlNodeCloth();
    MdlNodeWeaponTrail* AsMdlNodeWeaponTrail();
    MdlNodeEmitter* AsMdlNodeEmitter();
    MdlNodeLight* AsMdlNodeLight();
    MdlNodeReference* AsMdlNodeReference();
    MdlNodeSkin* AsMdlNodeSkin();
    MdlNodeTriMesh* AsMdlNodeTriMesh();
    MdlNodeDanglyBone* AsMdlNodeDanglyBone();
    MdlNodeAnim* AsMdlNodeAnim();
    MdlNodeTrigger* AsMdlNodeTrigger()
    {
        if ((m_nNodeType & (MDL_NODE_HEADER | MDL_NODE_TRIGGER)) ==
            (MDL_NODE_HEADER | MDL_NODE_TRIGGER))
            return (MdlNodeTrigger*)this;
        return 0;
    }
    bool IsMdlNodeGob();
    bool IsMdlNodeCollision();
    bool IsMdlNodeCollisionSphere();
    bool IsMdlNodeCollisionCapsule();
    bool IsMdlNodeCollisionLozenge();
    bool IsMdlNodeAABB();
    bool IsMdlNodeCamera();
    bool IsMdlNodeCloth();
    bool IsMdlNodeEmitter();
    bool IsMdlNodeLight();
    bool IsMdlNodeReference();
    bool IsMdlNodeSkin();
    bool IsMdlNodeWeaponTrail();
    bool IsMdlNodeTriMesh();
    bool IsMdlNodeDanglyBone();
    bool IsMdlNodeAnim();

    Part* InternalCreateInstance();
    Part* CreateInstanceDispatch();
    char* TranslateNodeName();
    void PostProcessDispatch(int nPass, MdlNode* pRoot);
    float RecursiveGetMaxAnimDistance(Model* pSupermodel, MdlNode* pNode);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    int CreateSkinNodeList(List<MdlNodeTriMesh*>& lstNodes);
    bool ProcessExternalSkinSeams(const List<MdlNodeTriMesh*>& lstNodes, const Vector& vPosition,
                                  const Quaternion& qOrientation, const Vector& vPoint, Vector& vNormal,
                                  bool bTransformPoint);
    void ProcessSkinSeams();
    void ParseFieldDispatch(char* szField);
    void InternalParseField(char* szField);
    static void InternalParseControl(char* szField, List<GenericController>& lstControllers,
                                     TightList<unsigned short>& lstControllerKeys,
                                     TightList<float>& lstControllerData);
    void InternalDestructor();
    void DestructorDispatch();
    MdlNodeBinarySize GetBinarySizeDispatch();
    MdlNodeBinarySize InternalGetBinarySize();
    void AddToFreeList(MdlNode* pNode);
    void AddToFreeTokenList(unsigned long nPool);
    void ReorderChildren();
    bool IsMdlNodeTrigger();

    unsigned int m_nNodeType;
    short m_nNodeID;
    short m_nIndex;
    MaxTree* m_pModel;
    MdlNode* m_pParentNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    TightList<MdlNode*> m_lChildren;
    float m_fScale;
    float m_fMaxAnimDistance;
};

class MdlNodeEmitter : public MdlNode
{
public:
    enum RandomFlags { RANDOM_ENABLED = 1, RANDOM_ORDER = 2 };
    enum { POINT_TO_POINT_SELECTED = 1 };

    MdlNodeEmitter(char* sName);
    void InternalParseField(char* szField);
    static void InternalParseControl(char* szField, List<GenericController>& lstControllers,
                                     TightList<unsigned short>& lstControllerKeys,
                                     TightList<float>& lstControllerData);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();

    unsigned char IsAlwaysAnimating();
    unsigned char IsSortedAsRenderable();
    unsigned char IsSortedAsParticle();
    unsigned char IsRandomStart() { return (unsigned char)m_EmitterFlags.m_bRandom; }
    unsigned char IsRandomOrder() { return (unsigned char)m_EmitterFlags.m_bRandomOrder; }
    unsigned char IsInheritingVelocity() { return (unsigned char)m_EmitterFlags.m_bInheritingVelocity; }
    unsigned char IsNodeInheritingLocal() { return (unsigned char)m_EmitterFlags.m_bInheritingLocal; }
    unsigned char IsInheritingPart() { return (unsigned char)m_EmitterFlags.m_bInheritingPart; }
    unsigned char IsSplat() { return (unsigned char)m_EmitterFlags.m_bSplat; }
    unsigned char IsDistortion() { return (unsigned char)m_EmitterFlags.m_bDistortion; }

    void EnablePointToPoint();
    void EnablePointToPointSel();
    void EnableAffectedByWind();
    void EnableTinted();
    void EnableBouncing();
    void EnableRandomStart();
    void EnableRandomOrder();
    void EnableInheriting();
    void EnableInheritingLocal();
    void EnableInheritingPart();
    void EnableInheritingVelocity();
    void EnableSplat();
    void EnableDistortion();
    void EnableAlwaysAnimating();
    void EnableSortedAsRenderable(bool bEnable);
    void EnableSortedAsParticle(bool bEnable);
    unsigned char IsAffectedByWind();
    unsigned char IsBouncing();
    unsigned char IsInheriting();
    unsigned char IsPointToPoint();
    unsigned char IsPointToPointSel();
    unsigned char IsTinted();

    float m_fDeadSpace;
    float m_fBlastRadius;
    float m_fBlastLength;
    int m_nNumBranches;
    int m_nControlPointSmoothing;
    int m_nXGrid;
    int m_nYGrid;
    int m_nSpawnType;
    char m_sUpdate[32];
    char m_sRender[32];
    char m_sBlend[32];
    char m_sTexture[32];
    char m_sChunkName[16];
    int m_nTwoSidedTex;
    int m_nLoop;
    short m_nRenderOrder;
    bool m_bFrameBlending;
    int m_nDetonateCode;
    float m_fInitialRandomRotation;
    float m_fAlphaStart;
    float m_fAlphaMid;
    float m_fAlphaEnd;
    float m_fXSizeStart;
    float m_fXSizeMid;
    float m_fXSizeEnd;
    float m_fYSizeStart;
    float m_fYSizeMid;
    float m_fYSizeEnd;
    float m_fPercentStart;
    float m_fPercentMid;
    float m_fPercentEnd;
    Vector m_vColorStart;
    Vector m_vColorEnd;
    Vector m_vColorMid;
    float m_fFrameStart;
    float m_fFrameEnd;
    float m_fBirthRate;
    float m_fBounceCoefficient;
    float m_fCombineTime;
    float m_fDrag;
    float m_fFramesPerSecond;
    float m_fMass;
    float m_fGravity;
    float m_fLifeTime;
    float m_fPointToPointBezier2;
    float m_fPointToPointBezier3;
    float m_fParticleRotation;
    float m_fVelocityRandom;
    float m_fSpread;
    float m_fThreshold;
    float m_fVelocity;
    float m_fXSize;
    float m_fYSize;
    float m_fBlurLength;
    float m_fLightningDelay;
    float m_fLightningRadius;
    float m_fLightningScale;
    float m_fLightningSubDivisions;
    float m_fLightningZigZag;
    float m_fBirthRateRandom;
    float m_fTargetSize;
    float m_fNumControlPoints;
    float m_fControlPointRadius;
    float m_fControlPointDelay;
    float m_fTangentSpread;
    float m_fTangentLength;
    bool m_bDetonate;
    List<Vector> m_lstBatchPositions;

    struct EmitterFlags
    {
        unsigned long m_bPointToPoint : 1;
        unsigned long m_bPointToPointSel : 1;
        unsigned long m_bAffectedByWind : 1;
        unsigned long m_bTinted : 1;
        unsigned long m_bBouncing : 1;
        unsigned long m_bRandom : 1;
        unsigned long m_bInheriting : 1;
        unsigned long m_bInheritingVelocity : 1;
        unsigned long m_bInheritingLocal : 1;
        unsigned long m_bSplat : 1;
        unsigned long m_bInheritingPart : 1;
        unsigned long m_bDepthTexture : 1;
        unsigned long m_bRandomOrder : 1;
        unsigned long m_bDistortion : 1;
        unsigned long m_bAlwaysAnimating : 1;
        unsigned long m_bSortedAsRenderable : 1;
        unsigned long m_bSortedAsParticle : 1;
        unsigned long m_nFlagsUnused : 15;
    } m_EmitterFlags;
};

class ISortedRenderable
{
public:
    virtual ~ISortedRenderable() {}
    virtual void ISRDoPreRendering(Scene* pScene, float fDistance) = 0;
    virtual bool ISRShouldTestVisibility() = 0;
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum) = 0;
    virtual void ISRRender(Scene* pScene) = 0;
    virtual void ISRDoPostRendering() = 0;
    virtual bool ISRIsEffect() = 0;
    virtual bool ISRIsTransparent() = 0;
    virtual float ISRGetDistance() = 0;
    virtual bool ISRIsGob() { return false; }
};

class RenderParticle : public ISortedRenderable
{
public:
    RenderParticle();
    virtual ~RenderParticle() {}
    virtual void ISRDoPreRendering(Scene* pScene, float fDistance);
    virtual bool ISRShouldTestVisibility() { return false; }
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void ISRRender(Scene* pScene);
    virtual void ISRDoPostRendering() {}
    virtual bool ISRIsEffect() { return false; }
    virtual bool ISRIsTransparent() { return true; }
    virtual float ISRGetDistance();
    void GetSphere(Vector& vCenter, float& fRadius) const;

    PartEmitter* m_pEmitter;
    RenderVertexVTC m_aVertices[4];
    bool m_bBoundsValid;
    Vector m_vMinimum;
    Vector m_vMaximum;
    float m_fDistance;
    int m_nReserved88;
};

class Particle
{
public:
    Particle(PartEmitter* pEmitter, float fTime);
    virtual ~Particle();
    virtual Particle* AsChunkyParticle() { return 0; }
    virtual void initialize(PartEmitter* pEmitter, float fTime, float fScale);
    void SetRandomDirection();
    void SetRandomPosition(float fWidth, float fHeight);
    void inheritVelocity(float fTime);

    PartEmitter* m_pEmitter;
    Vector m_vPosition;
    Vector m_vOrigin;
    float m_fRotation;
    float m_fSpeed;
    Vector m_vDrift;
    Quaternion m_qOrientation;
    Vector m_vHeading;
    int m_nFrame;
    float m_fFrameStartAge;
    float m_fFrameAge;
    Vector m_vVelocity;
    bool m_bSettled;
    float m_fAge;
};

class ChunkyParticle : public Particle
{
public:
    ChunkyParticle(PartEmitter* pEmitter, float fTime);
    virtual ~ChunkyParticle();
    virtual Particle* AsChunkyParticle() { return this; }
    virtual void initialize(PartEmitter* pEmitter, float fTime, float fScale);

    Gob* m_pGob;
};

class PartEmitter : public Part, public ISortedRenderable
{
public:
    PartEmitter(MdlNode* pNode);
    virtual ~PartEmitter();
    virtual PartEmitter* AsPartEmitter() { return this; }
    virtual bool IsRenderable() { return true; }
    virtual void OnGobCreated();
    virtual void OnStaticPartCreated();
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType);
    virtual void ResetDefaultValues();
    virtual void Initialize();
    virtual void Update(float fTimeStep) = 0;
    virtual void CalculateRadius();
    virtual LightningEmitter* AsLightningEmitter() { return 0; }

    void AnimateParticles(float fTimeStep);
    void DoPreRendering(Scene* pScene, float fTimeStep);
    void DoPostRendering();
    void RenderFunc();
    void RenderStandard();
    void RenderLinked();
    void RenderMotionBlurred();
    void AddDeadParticle(Particle* pParticle);
    void moveParticleInherit(Particle* pParticle);
    void moveParticleInheritPart(Particle* pParticle);
    void moveParticleInheritNone(Particle* pParticle) {}
    void moveParticleBounce(Particle* pParticle, const Vector& vStart, float fTimeStep, bool& bHidden);
    void InterpolateRenderedVariables(Particle* pParticle, int nIndex, float fObjectScale, Vector& vColor,
                                      float& fAlpha, float& fXSize, float& fYSize, bool bSplat);
    int GetNextParticleFrame(int nFrame);
    int GetPreviousParticleFrame(int nFrame);
    void chkRandom(Particle* pParticle);
    void AgeParticles(float fTimeStep);
    void updateParticleFrame(float fTimeStep);
    void moveParticleWind(Particle* pParticle, int& nCounter, Vector& vWind, float fTimeStep, bool& bChanged);
    Particle* GetNewParticle(float fTime, float fObjectScale);
    void UpdateParticleOldPositions(float fTimeStep);
    void GetRenderTypeNormal(Vector& vNormal, Quaternion& qOrientation, Vector& vUp);
    void GetParticleAxes(Vector& vXAxis, Vector& vYAxis, const Particle* pParticle, const Vector& vUp,
                         const Vector& vNormal, const Quaternion& qOrientation);
    float GetLinkedParticleAxes(Vector& vXAxis, Vector& vYAxis, const Vector& vPosition, const Vector& vNext,
                                const Vector& vCameraX, const Vector& vCameraY, const Vector& vCameraZ, float fNearClip,
                                const Vector& vCameraPosition);
    float GetMotionBlurredParticleAxes(Vector& vXAxis, Vector& vYAxis, const Vector& vTravel,
                                       const Vector& vCameraX, const Vector& vCameraY);
    bool IsTwoSided(MdlNodeEmitter* pNode);
    void SetupRenderProperties(bool* pbRestore);
    void RestoreRenderProperties(bool bRestore);
    static int GetRenderType(const char* sRender);
    static void StartEmitterLayer();
    static void StopEmitterLayer();
    static void ClearDeadPool();
    static void CleanDeadParticles();

    virtual void ISRDoPreRendering(Scene* pScene, float fDistance);
    virtual bool ISRShouldTestVisibility() { return false; }
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void ISRRender(Scene* pScene);
    virtual void ISRDoPostRendering() {}
    // PC 0x00632AB0
    virtual bool ISRIsEffect();
    virtual bool ISRIsTransparent() { return true; }
    // PC 0x00632AC0
    virtual float ISRGetDistance();
    float GetGobAlpha();
    bool IsInheritingLocal();
    void MoveFunc(float fTimeStep);
    void RenderBoundingSphere();
    void chkParticleLife(float fTimeStep);
    void moveParticleInheritLocal(Particle*);
    void moveParticlesP2PBezier(float, List<int>&);
    void moveParticlesP2PGrav(float, List<int>&);
    void moveParticlesStandard(float, List<int>&);

    enum BlendMode
    {
        BLEND_NORMAL = 0,
        BLEND_PUNCH_THROUGH = 1,
        BLEND_OTHER = 2
    };
    enum RenderMode
    {
        NORMAL = 0,
        LocalZ = 1,
        WorldZ = 2,
        Linked = 3,
        Aligned = 4,
        AlignedToParticleDir = 5,
        MotionBlurred = 6,
        InvalidRenderMode = 7
    };
    enum UpdateMode
    {
        UPDATE_FOUNTAIN = 0,
        UPDATE_EXPLOSION = 1,
        UPDATE_SINGLE = 2,
        UPDATE_LIGHTNING = 3
    };

    float m_fAlphaStart;
    float m_fAlphaMid;
    float m_fAlphaEnd;
    float m_fXSizeStart;
    float m_fXSizeMid;
    float m_fXSizeEnd;
    float m_fYSizeStart;
    float m_fYSizeMid;
    float m_fYSizeEnd;
    float m_fPercentStart;
    float m_fPercentMid;
    float m_fPercentEnd;
    Vector m_vColorStart;
    Vector m_vColorEnd;
    Vector m_vColorMid;
    float m_fFrameStart;
    float m_fFrameEnd;
    float m_fBirthRate;
    float m_fBounceCoefficient;
    float m_fCombineTime;
    float m_fDrag;
    float m_fFramesPerSecond;
    float m_fMass;
    float m_fGravity;
    float m_fLifeTime;
    float m_fPointToPointBezier2;
    float m_fPointToPointBezier3;
    float m_fParticleRotation;
    float m_fVelocityRandom;
    float m_fSpread;
    float m_fThreshold;
    float m_fVelocity;
    float m_fXSize;
    float m_fYSize;
    float m_fBlurLength;
    float m_fLightningDelay;
    float m_fLightningRadius;
    float m_fLightningScale;
    float m_fLightningSubDivisions;
    float m_fLightningZigZag;
    float m_fBirthRateRandom;
    float m_fTargetSize;
    float m_fNumControlPoints;
    float m_fControlPointRadius;
    float m_fControlPointDelay;
    float m_fTangentSpread;
    float m_fTangentLength;
    bool m_bDetonated;
    float m_fBirthElapsed;
    float m_fRadius;
    float m_fLightningElapsed;
    float m_fControlPointElapsed;
    int m_nRenderMode;
    int m_nUpdateMode;
    int m_nBlendMode;
    Vector m_vXAxis;
    Vector m_vYAxis;
    Vector m_vDirection;
    Vector m_vSpawnRemainder;
    Vector m_vInheritPosition;
    Vector m_vLastInheritPosition;
    Vector m_vOrigin;
    Vector m_vLastOrigin;
    Quaternion m_qOrientation;
    Quaternion m_qLastOrientation;
    SafePointer<WindManager> m_pWindManager;
    List<Particle*> m_lstActive;
    CBaseMaterial m_EmitterMaterial;
    SafePointer<CAurObject> m_pTarget;
    CHitInfo* m_pHitInfo;
    IDCallBack* m_pEmitterTargetCallback;
    bool m_bStarted;
    List<RenderParticle> m_lstRenderParticles;
protected:
    static void* cm_pvParticlePoolBuffer;
    static unsigned int cm_nPoolSize;
    static List<Particle*> cm_lstDeadParticles;
    static List<Particle*> cm_lstToBeDeletedParticles;
};

class FountainEmitter : public PartEmitter
{
public:
    FountainEmitter(MdlNode* pNode)
        : PartEmitter(pNode)
    {
        m_nUpdateMode = UPDATE_FOUNTAIN;
    }
    virtual void Update(float fTimeStep);
};

class ExplosionEmitter : public PartEmitter
{
public:
    ExplosionEmitter(MdlNode* pNode);
    virtual void Update(float fTimeStep);
};

class SingleEmitter : public PartEmitter
{
public:
    SingleEmitter(MdlNode* pNode);
    virtual void Update(float fTimeStep);
};

class LightningEmitter : public PartEmitter
{
public:
    LightningEmitter(MdlNode* pNode);
    virtual ~LightningEmitter();
    virtual void Initialize();
    virtual void Update(float fTimeStep);
    virtual void CalculateRadius();
    virtual LightningEmitter* AsLightningEmitter() { return this; }
    void InitializeBranch();
    void UpdateBranches();
    void UpdateEndControlPoints();
    void UpdateControlPoints();
    void UpdateParticlePositions(float fBlend, float fTimeStep);

    Vector m_vTargetDirection;
    Vector m_vStart;
    List<Vector> m_lstControlPoints;
    List<Vector> m_lstPreviousPoints;
    List<Vector> m_lstTangents;
    List<Vector> m_lstPreviousTangents;
    List<LightningEmitter*> m_lstBranches;
    List<int> m_lstBranchIndices;
    int m_nBranches;
    char m_bBranch;
};

// One slot of the shared particle pool.
struct ParticlePoolSlot
{
    ParticlePoolSlot() {}

    void* m_apReserved[6];
};

extern int totalemitters;
extern int countfaces;
extern int enableemitters;
extern const int enablerender;
extern CHitInfo g_EmitterHitInfo;

void Detonate(CAurObject* pObject, char* sEvent, void* pData, void* pUserData);
void SetEmitterTarget(CAurObject* pObject, AuroraEvent nEvent, void* pData, void* pUserData);

#endif
