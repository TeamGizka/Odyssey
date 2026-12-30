#ifndef PARTCOLLISION_H
#define PARTCOLLISION_H

#include "auremitter.h"
#include "aurmodel.h"
#include "cdgeometry.h"

//
//
//
//
//
//

#define COLLISION_PUSH_OUT_SCALE 1.001f

class MdlNodeCollision : public MdlNode
{
public:
    MdlNodeCollision(char* sName);
    void InternalParseField(char* szField) {}
    MdlNodeBinarySize InternalGetBinarySize();
    Vector m_vPointA;
    float m_fRadius;
    float m_fClothRadius;
    bool m_bCollideWithRoomsOnly;
    bool m_bBlockLensFlares;
};

class MdlNodeCollisionSphere : public MdlNodeCollision
{
public:
    MdlNodeCollisionSphere(char* sName);
    void InternalParseField(char* sField);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);
};

class MdlNodeCollisionCapsule : public MdlNodeCollision
{
public:
    MdlNodeCollisionCapsule(char* sName);
    void InternalParseField(char* sField);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    Vector m_vPointB;
};

class MdlNodeCollisionLozenge : public MdlNodeCollision
{
public:
    MdlNodeCollisionLozenge(char* sName);
    void InternalParseField(char* sField);
    Part* InternalCreateInstance();
    MdlNodeBinarySize InternalGetBinarySize();
    static void InternalParseControl(char* sField, List<GenericController>& lstControllers, TightList<unsigned short>& lstControllerKeys, TightList<float>& lstControllerData);

    Vector m_vPointB;
    Vector m_vPointC;
};

extern const int rendercollisionvolumes;

class PartCollision : public Part
{
public:
    enum CollisionState
    {
        COLLISION_STATE_NONE = 0,
        COLLISION_STATE_CHARACTER = 1,
        COLLISION_STATE_CLOTH = 2,
        COLLISION_STATE_ALL = 3
    };

    PartCollision(MdlNode* pNode);
    virtual ~PartCollision() {}

    virtual PartCollision* AsPartCollision() { return this; }
    virtual bool IsRenderable();
    virtual int GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum,
                                   float& fRadius, AuroraBoundsType nType) { return 0; }
    virtual int GetBoundsReferenceFrame();

    virtual Vector GetCenter() const = 0;
    virtual const Vector& GetMovementDirection() const { return m_vMovementDirection; }
    virtual void GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const = 0;
    virtual bool CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const = 0;
    virtual bool CollidePoint(Vector& vPoint, Vector& vPushOut) const = 0;
    virtual bool CollideSphere(const Vector& vCenter, float fRadius) const;
    virtual bool CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const = 0;
    virtual float DistanceToPoint(const Vector& vPoint, float fRadius) const = 0;
    virtual Vector NormalAtPoint(const Vector& vPoint) const = 0;
    virtual void UpdatePos() = 0;

    float GetObjectScale() const
    {
        return m_pAurObject ? m_pAurObject->m_fScale : 1.0f;
    }
    float GetRadius() const;
    float GetClothRadius() const;
    int SetState(char nState);
    int AddState(char nState);
    BOOL Intersect(PartCollision* pOther, float fRadius, float fOtherRadius);

    Vector CalculateMedialToMedialIntersectionWithEdge(const Vector& vFrom,
                                                             const Vector& vTo,
                                                             float fRadius);

    Vector m_vCenter;
    Vector m_vMovementDirection;
    char m_nState;
    Vector m_vIntersectionPoint;
};

class PartCollisionSphere : public PartCollision
{
public:
    PartCollisionSphere(MdlNode* pNode);

    virtual PartCollisionSphere* AsPartCollisionSphere() { return this; }
    virtual void ResetDefaultValues();
    virtual Vector GetCenter() const { return m_vCenter; }
    virtual void GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const;
    virtual bool CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const;
    virtual bool CollidePoint(Vector& vPoint, Vector& vPushOut) const;
    virtual bool CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const;
    virtual float DistanceToPoint(const Vector& vPoint, float fRadius) const;
    virtual Vector NormalAtPoint(const Vector& vPoint) const;
    virtual void UpdatePos();

    static int IntersectSphereSphere(PartCollisionSphere* pSphere1, float fRadius1,
                                      PartCollisionSphere* pSphere2, float fRadius2);
};

class PartCollisionCapsule : public PartCollision
{
public:
    PartCollisionCapsule(MdlNode* pNode);
    virtual ~PartCollisionCapsule() {}

    virtual PartCollisionCapsule* AsPartCollisionCapsule() { return this; }
    virtual void ResetDefaultValues();
    virtual Vector GetCenter() const;
    virtual void GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const;
    virtual bool CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const;
    virtual bool CollidePoint(Vector& vPoint, Vector& vPushOut) const;
    virtual bool CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const;
    virtual float DistanceToPoint(const Vector& vPoint, float fRadius) const;
    virtual Vector NormalAtPoint(const Vector& vPoint) const;
    virtual void UpdatePos();

    Vector* GetEnd2();

    static int IntersectCapsuleCapsule(PartCollisionCapsule* pCapsule1, float fRadius1,
                                        PartCollisionCapsule* pCapsule2, float fRadius2);
    static int IntersectSphereCapsule(PartCollisionSphere* pSphere, float fSphereRadius,
                                       PartCollisionCapsule* pCapsule, float fCapsuleRadius);

    Vector m_vEnd2;
};

class PartCollisionLozenge : public PartCollision
{
public:
    PartCollisionLozenge(MdlNode* pNode);

    virtual PartCollisionLozenge* AsPartCollisionLozenge() { return this; }
    virtual void ResetDefaultValues();
    virtual Vector GetCenter() const;
    virtual void GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const;
    virtual bool CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const;
    virtual bool CollidePoint(Vector& vPoint, Vector& vPushOut) const;
    virtual bool CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const;
    virtual float DistanceToPoint(const Vector& vPoint, float fRadius) const;
    virtual Vector NormalAtPoint(const Vector& vPoint) const;
    virtual void UpdatePos();

    const CCdParallelogram* GetParallelogram() const;
    const Vector* GetNormal() const;

    static int IntersectCapsuleLozenge(PartCollisionCapsule* pCapsule, float fCapsuleRadius,
                                        PartCollisionLozenge* pLozenge, float fLozengeRadius);
    static int IntersectSphereLozenge(PartCollisionSphere* pSphere, float fSphereRadius,
                                       PartCollisionLozenge* pLozenge, float fLozengeRadius);

    CCdParallelogram m_Parallelogram;
    Vector m_vNormal;
};

#endif
