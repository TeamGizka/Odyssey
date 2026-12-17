#ifndef AUREMITTER_H
#define AUREMITTER_H

#include "../Math3D/math3d.h"
#include "aurlist.h"
#include "aurpointer.h"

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

extern int totalparticles;
extern Scene* currentscene;
extern float birth;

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
    virtual void CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials);
    virtual void SetLocalMaterial(CBaseMaterial* pMaterial);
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
    virtual void GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType);
    virtual Part* GetBoundsReferenceFrame();
    virtual void ResetDefaultValues();

    MdlNode* m_pNode;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    float m_fScale;
    char m_bIncludeChildBounds;
    Part** m_pChildren;
    int m_nNumChildren;
    Part* m_pParent;
    Gob* m_pAurObject;
    Material* m_pMaterial;
    int m_nInstanceState;
};

class MdlNodeEmitter;
class MdlNodeLight;
class MdlNodeReference;
class MdlNodeSkin;
class MdlNodeAABB;
class MdlNodeTrigger;
class MdlNodeGob;
class MdlNodeCollision;
class MdlNodeCollisionSphere;
class MdlNodeCollisionCapsule;
class MdlNodeCollisionLozenge;

class MdlNode
{
public:
    MdlNode(char* sName);
    ~MdlNode();

    MdlNodeEmitter* AsMdlNodeEmitter();
    MdlNodeLight* AsMdlNodeLight();
    MdlNodeReference* AsMdlNodeReference();
    MdlNodeSkin* AsMdlNodeSkin();
    MdlNodeTriMesh* AsMdlNodeTriMesh();
    MdlNodeAABB* AsMdlNodeAABB();
    MdlNodeTrigger* AsMdlNodeTrigger();
    MdlNodeGob* AsMdlNodeGob();
    MdlNodeCollision* AsMdlNodeCollision();
    MdlNodeCollisionSphere* AsMdlNodeCollisionSphere();
    MdlNodeCollisionCapsule* AsMdlNodeCollisionCapsule();
    MdlNodeCollisionLozenge* AsMdlNodeCollisionLozenge();
    char* TranslateNodeName();

    int m_nNodeType;
    short m_nNodeID;
    short m_nReserved6;
    int m_nIndex;
    MaxTree* m_pModel;
    MdlNode* m_pParentNode;
    int m_nReserved14;
    int m_nReserved18;
    int m_nReserved1C;
    int m_nReserved20;
    int m_nReserved24;
    int m_nReserved28;
    int m_nReserved2C;
    int m_nReserved30;
    float m_fReserved34;
    float m_fReserved38;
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
    virtual void GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType);
    virtual void ResetDefaultValues();
    virtual void Initialize();
    virtual void Update(float fTimeStep) = 0;
    virtual void CalculateRadius();
    virtual LightningEmitter* AsLightningEmitter() { return 0; }

    virtual void ISRDoPreRendering(Scene* pScene, float fDistance);
    virtual int ISRShouldTestVisibility();
    virtual void ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum);
    virtual void ISRRender(Scene* pScene);
    virtual void ISRDoPostRendering();
    virtual int ISRIsEffect();
    virtual int ISRIsTransparent();
    virtual float ISRGetDistance();
};

#endif
