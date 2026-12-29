#ifndef _CPROJECTILE_H_
#define _CPROJECTILE_H_

#include "cdtree.h"
#include "cgameobject.h"

class CAnimBase;
class CAurObject;
class CProjectile;

// The behaviours a projectile resolves from projectilebehaviors.2da
#define PROJECTILE_BEHAVIOR_STAT_BATTERY 7

// What a behaviour is: the Type column of projectilebehaviors.2da
#define PROJECTILE_BEHAVIOR_TYPE_BOLT       1
#define PROJECTILE_BEHAVIOR_TYPE_HOMING     2
#define PROJECTILE_BEHAVIOR_TYPE_HOMING_ZOT 3
#define PROJECTILE_BEHAVIOR_TYPE_BOLT_BEAM  4
#define PROJECTILE_BEHAVIOR_TYPE_BEAM       5

///////////////////////////////////////////////////////////////////////////////
//  CProjectileBehavior
//
//  What moves a projectile. A projectile runs its behaviours one after the
//  other: a bolt flies straight, a homing one follows its target.
///////////////////////////////////////////////////////////////////////////////

class CProjectileBehavior
{
public:
    CProjectileBehavior() : m_vPosition(0.0f, 0.0f, 0.0f)
    {
        m_pNext = NULL;
        m_fSpeed = 0.0f;
        m_fEndSpeed = 0.0f;
        m_bHit = FALSE;
    }

    // PC 0x004F5500
    virtual ~CProjectileBehavior()
    {
        delete m_pNext;
        m_pNext = NULL;
    }
    virtual BOOL Update(float fFrameTime) = 0;
    virtual void SetCurrentPosition(const Vector& vPosition) { m_vPosition = vPosition; }  // PC 0x004F5450
    virtual const Vector& GetImpactPoint() { return m_vPosition; }
    virtual const CObjectId& GetImpactTarget() { return CObjectId::INVALID_OID; }

    float GetCurrentSpeed(float fFrameTime);

    CProjectileBehavior* m_pNext;           // +4
    Vector m_vPosition;                     // +8
    float m_fSpeed;                         // +20
    float m_fEndSpeed;                      // +24
    CProjectile* m_pProjectile;             // +28
    BOOL m_bHit;                             // +32
    CObjectId m_oidOwner;                   // +36
};

// Flies straight ahead and hits what stands in its way (76 bytes)
class CProjectileBehaviorBolt : public CProjectileBehavior
{
public:
    // PC 0x004F5520
    CProjectileBehaviorBolt() : m_vDirection(0.0f, 0.0f, 0.0f), m_vImpactPoint(0.0f, 0.0f, 0.0f)
    {
        m_fDistance = 0.0f;
        m_pProjectile = NULL;
        m_pCollisionTree = NULL;
    }

    // PC 0x004F55A0
    virtual ~CProjectileBehaviorBolt()
    {
        m_pProjectile = NULL;
        delete m_pCollisionTree;
        m_pCollisionTree = NULL;
    }
    virtual BOOL Update(float fFrameTime);
    virtual const Vector& GetImpactPoint() { return m_vImpactPoint; }
    virtual const CObjectId& GetImpactTarget() { return m_oidImpactTarget; }
    virtual CObjectId CheckCollisions(unsigned int& nParts);
    float GetDistance() { return m_fDistance; }

    CCdTree* m_pCollisionTree;              // +40
    Vector m_vDirection;                    // +44
    float m_fDistance;                      // +56, flown so far
    CObjectId m_oidImpactTarget;            // +60
    Vector m_vImpactPoint;                  // +64
};

// A bolt that draws a beam from its owner
class CProjectileBehaviorChain : public CProjectileBehaviorBolt
{
public:
    // PC 0x004F5790
    CProjectileBehaviorChain() {}
    // PC 0x004F57F0
    virtual ~CProjectileBehaviorChain() {}

    virtual BOOL Update(float fFrameTime);
};

class CProjectileBehaviorHoming : public CProjectileBehavior
{
public:
    CProjectileBehaviorHoming() { m_fImpactDistance = 0.5f; }

    virtual ~CProjectileBehaviorHoming() {}
    virtual BOOL Update(float fFrameTime);
    virtual const CObjectId& GetImpactTarget() { return m_oidTarget; }  // PC 0x004F5650
    virtual BOOL IsAtTarget(Vector& vTarget);
    virtual void UpdatePosition(Vector& vTarget, float fFrameTime);

    void SetTarget(CObjectId oidTarget) { m_oidTarget = oidTarget; }
    BOOL GetTargetPosition(Vector* pvPosition);

    CObjectId m_oidTarget;                  // +40
    int m_nTargetHook;                      // +44, a row of creaturehooks.2da
    float m_fImpactDistance;                // +48
};

// Circles the line to its target, wider and wider, then at random
class CProjectileBehaviorHomingZot : public CProjectileBehaviorHoming
{
public:
    CProjectileBehaviorHomingZot();

    virtual ~CProjectileBehaviorHomingZot() {}
    // PC 0x004F6740
    virtual void SetCurrentPosition(const Vector& vPosition)
    {
        m_vPosition = vPosition;
        m_vLinePosition = vPosition;
    }
    virtual BOOL IsAtTarget(Vector& vTarget);
    virtual void UpdatePosition(Vector& vTarget, float fFrameTime);

    void UpdatePosition_Simple(Vector& vTarget);
    float UpdatePosition_Freaky(Vector& vTarget);

    Vector m_vLinePosition;                 // +52
    BOOL m_bFreaky;                          // +64
    float m_fAngle;                         // +68
    float m_fRadius;                        // +72
    int m_nAngleDrift;                      // +76
    int m_nRadiusDrift;                     // +80
    BOOL m_bExpanding;                       // +84
    Vector m_vDirection;                    // +88
    float m_fRadiusStep;                    // +100
};

///////////////////////////////////////////////////////////////////////////////
//  CProjectile
//
//  A projectile in flight (944 bytes).
///////////////////////////////////////////////////////////////////////////////

class CProjectile : public CGameObject
{
public:
    CProjectile();
    virtual ~CProjectile();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual BOOL AIUpdate() { return TRUE; }
    virtual CProjectile* AsCProjectile() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_AI* GetCGameObject_AI() { return &m_cAI; }  // PC 0x004F6910
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return &m_cSoundSource; }  // PC 0x004F6920
    virtual void CreateStaticCResObject() {}
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();
    virtual void Deactivate(BOOL bKeepActive);

    void SetPositionFar(const Vector& vPosition);
    void SetOrientation(const Vector& vOrientation);
    void LoadAnimBase(const CResRef& cModel, unsigned char nType);
    void EndCurrentBehavior();
    CProjectileBehavior* GetCurrentBehavior();
    float GetTimeFactor() { return m_fTimeFactor; }
    int GetBehavior() { return m_nBehavior; }
    // PC 0x004F6A10
    void AddBehavior(CProjectileBehavior* pBehavior) { m_lstBehaviors.Add(pBehavior); }
    BOOL ResolveBehaviors(int nBehavior, const CObjectId& oidOwner, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed);
    int ResolveBehaviorsNonCreatureOwner(int nBehavior, const CObjectId& oidOwner, Vector vStart, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed);
    void SetPosition(const Vector&);

    CGameObject_Positional m_cPositional;   // +64
    CGameObject_AI m_cAI;                   // +104
    CGameObject_SoundSource m_cSoundSource; // +392
    BOOL m_bInFlight;                        // +744
    int m_nSpellId;                         // +748, a row of spells.2da
    Vector m_vDesiredPosition;              // +752
    CObjectId m_oidTarget;                  // +764
    CAnimBase* m_pAnimBase;                 // +768
    int m_nBehavior;                        // +772, a row of projectilebehaviors.2da
    int m_nBehaviorType;                    // +776
    CSoundCue m_cSoundCue;                  // +780
    CExoArrayList<CProjectileBehavior*> m_lstBehaviors; // +872
    CObjectId m_oidCreator;                 // +884
    int m_nStyle;                           // +888
    int m_nMove;                            // +892
    BOOL m_bFakeResource;                    // +896
    int m_nReserved900;                     // +900, not named yet
    CGameEffect* m_pImpactEffect;           // +904
    CExoString m_sSound;                    // +908
    BOOL m_bExpired;                         // +920
    CAurObject* m_pBeamModel;               // +924
    BOOL m_bOwnerInChiMode;                  // +928
    float m_fTimeFactor;                    // +932
    int m_n2DAEffect;                       // +936
    int m_n2DAEffectRow;                    // +940
};

#endif
