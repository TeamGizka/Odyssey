#ifndef _CPROJECTILE_H_
#define _CPROJECTILE_H_

#include "cgameobject.h"

class CAnimBase;
class CAurObject;
class CProjectile;

// The behaviours a projectile resolves from projectilebehaviors.2da
#define PROJECTILE_BEHAVIOR_STAT_BATTERY 7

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
        m_nReserved4 = 0;
        m_fSpeed = 0.0f;
        m_fEndSpeed = 0.0f;
        m_bHit = FALSE;
    }

    virtual ~CProjectileBehavior() {}
    virtual BOOL Update(float fFrameTime) = 0;
    virtual void SetCurrentPosition(const Vector& vPosition);
    virtual const Vector& GetImpactPoint() { return m_vPosition; }
    virtual const CObjectId& GetImpactTarget() { return m_oidOwner; }

    float GetCurrentSpeed(float fFrameTime);

    int m_nReserved4;                       // +4, not named yet
    Vector m_vPosition;                     // +8
    float m_fSpeed;                         // +20
    float m_fEndSpeed;                      // +24
    CProjectile* m_pProjectile;             // +28
    int m_bHit;                             // +32
    CObjectId m_oidOwner;                   // +36
};

class CProjectileBehaviorHoming : public CProjectileBehavior
{
public:
    CProjectileBehaviorHoming() { m_fImpactDistance = 0.5f; }

    virtual ~CProjectileBehaviorHoming() {}
    virtual BOOL Update(float fFrameTime);
    virtual const CObjectId& GetImpactTarget();
    virtual BOOL IsAtTarget(Vector& vTarget);
    virtual void UpdatePosition(Vector& vTarget, float fFrameTime);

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
    virtual void SetCurrentPosition(const Vector& vPosition);
    virtual BOOL IsAtTarget(Vector& vTarget);
    virtual void UpdatePosition(Vector& vTarget, float fFrameTime);

    void UpdatePosition_Simple(Vector& vTarget);
    float UpdatePosition_Freaky(Vector& vTarget);

    Vector m_vLinePosition;                 // +52
    int m_bFreaky;                          // +64
    float m_fAngle;                         // +68
    float m_fRadius;                        // +72
    int m_nAngleDrift;                      // +76
    int m_nRadiusDrift;                     // +80
    int m_bExpanding;                       // +84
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
    virtual CGameObject_AI* GetCGameObject_AI();
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource();
    virtual void CreateStaticCResObject() {}
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();
    virtual void Deactivate(int bKeepActive);

    void SetPositionFar(const Vector& vPosition);
    void SetOrientation(const Vector& vOrientation);
    void LoadAnimBase(const CResRef& cModel, unsigned char nType);
    void EndCurrentBehavior();
    int ResolveBehaviors(int nBehavior, const CObjectId& oidOwner, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed);
    int ResolveBehaviorsNonCreatureOwner(int nBehavior, const CObjectId& oidOwner, Vector vStart, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed);

    CGameObject_Positional m_cPositional;   // +64
    CGameObject_AI m_cAI;                   // +104
    CGameObject_SoundSource m_cSoundSource; // +392
    int m_bInFlight;                        // +744
    int m_nSpellId;                         // +748, a row of spells.2da
    Vector m_vDesiredPosition;              // +752
    CObjectId m_oidTarget;                  // +764
    CAnimBase* m_pAnimBase;                 // +768
    int m_nBehavior;                        // +772, a row of projectilebehaviors.2da
    int m_nReserved776;                     // +776, not named yet
    CSoundCue m_cSoundCue;                  // +780
    CExoArrayList<CProjectileBehavior*> m_lstBehaviors; // +872
    CObjectId m_oidCreator;                 // +884
    int m_nStyle;                           // +888
    int m_nMove;                            // +892
    int m_bFakeResource;                    // +896
    int m_nReserved900;                     // +900, not named yet
    CGameEffect* m_pImpactEffect;           // +904
    CExoString m_sSound;                    // +908
    int m_bExpired;                         // +920
    CAurObject* m_pBeamModel;               // +924
    int m_nReserved928;                     // +928, not named yet
    float m_fTimeFactor;                    // +932
    int m_n2DAEffect;                       // +936
    int m_n2DAEffectRow;                    // +940
};

#endif
