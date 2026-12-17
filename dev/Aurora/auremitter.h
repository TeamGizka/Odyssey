#ifndef AUREMITTER_H
#define AUREMITTER_H

#include "../Math3D/math3d.h"
#include "aurlist.h"
#include "aurpointer.h"
#include "aurmaterial.h"

class Gob;
class MaxTree;
class MdlNodeTriMesh;
class Scene;
class CallBack;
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
extern float birth;
extern int totalrenderedparticles;
extern int totalanimatedparticles;
extern int totaldeferedparticles;

enum AuroraBoundsType
{
    AURORA_BOUNDS_ALL = 0,
    AURORA_BOUNDS_RENDERABLE = 1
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
};

class Part : public CAurPart
{
public:
    Part(MdlNode* pNode);
    virtual ~Part();
    virtual char* Name();
    virtual void GetLocal(Vector& vPosition, Quaternion& qOrientation);
    virtual void GetWorld(Vector& vPosition, Quaternion& qOrientation);
    virtual Part** GetChildren();
    virtual int GetNumChildren();
    virtual Part* GetParent();
    virtual CAurObject* GetAurObject();
    virtual CAurPart* HitCheck(Vector vStart, Vector vEnd, Vector* pHit,
                               CHitInfo* pInfo, float fRadius);
    virtual bool CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials);
    virtual bool SetLocalMaterial(CBaseMaterial* pMaterial);
    virtual void SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials,
                                            List<CNodeMaterial*>& lstNodeMaterials,
                                            Vector& vMultiplier);
    virtual void SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    Vector& vAmbient);
    virtual void SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials,
                                    List<CNodeMaterial*>& lstNodeMaterials,
                                    float fFresnel);
    virtual void SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials,
                                           List<CNodeMaterial*>& lstNodeMaterials,
                                           float fMultiplier);
    virtual void SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials,
                                                List<CNodeMaterial*>& lstNodeMaterials,
                                                float fMultiplier);
    virtual int HitCheckGeom(const Vector& vStart, Vector& vEnd,
                             Vector* pHit, CHitInfo* pHitInfo, float fRadius);
    virtual void OnGobCreated();
    virtual void OnStaticPartCreated();
    virtual PartLight* AsPartLight();
    virtual PartCamera* AsPartCamera();
    virtual PartTriMesh* AsPartTriMesh();
    virtual PartWeaponTrail* AsPartWeaponTrail();
    virtual PartEmitter* AsPartEmitter();
    virtual PartReference* AsPartReference();
    virtual PartAABB* AsPartAABB();
    virtual PartCloth* AsPartCloth();
    virtual PartSkin* AsPartSkin();
    virtual PartTrigger* AsPartTrigger();
    virtual PartGob* AsPartGob();
    virtual PartDanglyBone* AsPartDanglyBone();
    virtual PartCollision* AsPartCollision();
    virtual PartCollisionSphere* AsPartCollisionSphere();
    virtual PartCollisionCapsule* AsPartCollisionCapsule();
    virtual PartCollisionLozenge* AsPartCollisionLozenge();
    virtual int IsRenderable();
    virtual void Project(const Vector& vPoint, float fDistance,
                         const Plane& cPlane, CAurShadowData* pShadowData);
    virtual void TransformModelviewMatrix();
    virtual void Mat();
    virtual void UnMat();
    virtual void Draw(bool bRenderChildren);
    virtual void Animate(float fTimeStep);
    virtual void PostProcess(Part* pPart);
    virtual void GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum,
                                       float fScale);
    virtual void GetMinimumSphere(Vector& vPosition, float& fRadius);
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType);
    virtual Part* GetBoundsReferenceFrame();
    virtual void ResetDefaultValues();

    MdlNode* m_pNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    float m_fScale;
    char m_bIncludeChildBounds;
    TightList<Part*> m_lstChildren;
    Part* m_pParent;
    Gob* m_pAurObject;
    int m_nInstanceState;
    Material* m_pMaterial;
};

class MdlNodeEmitter;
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
    void InternalPostProcess(int nPass, MdlNode* pRoot);
    void ParseFieldDispatch(char* szField);
    void InternalParseField(char* szField);
    void InternalDestructor();
    void DestructorDispatch();
    void AddToFreeList(MdlNode* pNode);
    void AddToFreeTokenList(unsigned long nPool);
    void ReorderChildren();

    unsigned int m_nNodeType;
    short m_nNodeID;
    short m_nIndex;
    MaxTree* m_pModel;
    MdlNode* m_pParentNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    TightList<MdlNode*> m_lChildren;
    float m_fScale;
    float m_fReserved38;
};

class MdlNodeEmitter : public MdlNode
{
public:
    void InternalParseField(char* szField);
    void InternalPostProcess(int nPass, MdlNode* pRoot);
};

class ISortedRenderable
{
public:
    virtual ~ISortedRenderable() {}
    virtual void ISRDoPreRendering(Scene* pScene, float fDistance) = 0;
    virtual int ISRShouldTestVisibility() = 0;
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum) = 0;
    virtual void ISRRender(Scene* pScene) = 0;
    virtual void ISRDoPostRendering() = 0;
    virtual int ISRIsEffect() = 0;
    virtual int ISRIsTransparent() = 0;
    virtual float ISRGetDistance() = 0;
    virtual int ISRIsGob() { return 0; }
};

class Particle
{
public:
    Particle(PartEmitter* pEmitter, float fTime);
    virtual ~Particle();
    virtual Particle* AsChunkyParticle() { return 0; }
    virtual void initialize(PartEmitter* pEmitter, float fTime, float fScale);

    PartEmitter* m_pEmitter;
    Vector m_vPosition;
    float m_fRotation;
    float m_fSpeed;
    Vector m_vVelocity;
    float m_fSize;
    Quaternion m_qOrientation;
    int m_nFrame;
    float m_fFrameStartAge;
    float m_fFrameAge;
    Vector m_vHeading;
    Vector m_vDrift;
    Vector m_vOrigin;
    char m_bSettled;
    float m_fAge;
};

class PartEmitter : public Part, public ISortedRenderable
{
public:
    PartEmitter(MdlNode* pNode);
    virtual ~PartEmitter();
    virtual PartEmitter* AsPartEmitter() { return this; }
    virtual int IsRenderable();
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

    virtual void ISRDoPreRendering(Scene* pScene, float fDistance);
    virtual int ISRShouldTestVisibility();
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void ISRRender(Scene* pScene);
    virtual void ISRDoPostRendering();
    virtual int ISRIsEffect();
    virtual int ISRIsTransparent();
    virtual float ISRGetDistance();

    enum BlendMode
    {
        BLEND_NORMAL = 0,
        BLEND_PUNCH_THROUGH = 1,
        BLEND_OTHER = 2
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
    char m_bDetonated;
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
    CallBack* m_pEmitterTargetCallback;
    char m_bStarted;
    List<RenderParticle> m_lstRenderParticles;

    static void* cm_pvParticlePoolBuffer;
    static int cm_nPoolSize;
};

extern int totalemitters;

#endif
