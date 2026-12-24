#ifndef _CANIMBASE_H_
#define _CANIMBASE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CAurScene;
class CResGFF;
class CResStruct;

class CReplayAnimState;
class Gob;

///////////////////////////////////////////////////////////////////////////////
//  CAnimBase
//
//  The animated model set of an object (88 bytes): the declaration the
//  creature needs, virtual functions in table order.
///////////////////////////////////////////////////////////////////////////////

// What the models of an object are of
#define ANIMATION_TYPE_DOOR             1
#define ANIMATION_TYPE_VISUALEFFECT     2
#define ANIMATION_TYPE_PLACEABLE        4
#define ANIMATION_TYPE_PROJECTILE       5
#define ANIMATION_TYPE_TRIGGER          6
#define ANIMATION_TYPE_CREATURE_HEAD    8
#define ANIMATION_TYPE_POWERUP          9

struct CAnimBaseEnvMap
{
    CAnimBaseEnvMap() { m_nEnvMap = 0; }

    CResRef m_cTexture;                     // +0
    int m_nEnvMap;                          // +16
};

class CAnimBase
{
public:
    CAnimBase();

    virtual int SetAnimationVisemes(float* pfWeights, unsigned char* pnVisemes, float* pfTimes, int nCount, float fLength, BOOL bLoop);
    // PC 0x004F5E10
    virtual ~CAnimBase() { UnloadModel(255); }
    virtual void AttachToScene(CAurScene* pScene);
    virtual Gob* GetModel(unsigned char nSlot);
    virtual void SaveModelAnimState(CResGFF* pRes, CResStruct* pStruct);
    virtual void LoadModelAnimState(CReplayAnimState* pState);
    virtual int LoadModel(CResRef cResRef, unsigned char nType);
    virtual int ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel);
    virtual int RestoreTexture();
    virtual float GetAnimationLength(unsigned short nAnimation);
    virtual char* GetAnimationName(unsigned short nAnimation);
    virtual BOOL SetAnimation(unsigned short nAnimation, float fSpeed, BOOL bLoop, float fBlend);
    virtual int SetAnimation(unsigned short nAnimation, float fSpeed, BOOL bLoop, unsigned char nBlend);
    virtual int SetOrientationFar(Vector vOrientation);
    virtual int SetOrientation(Vector vOrientation);
    virtual int SetPosition(Vector vPosition, BOOL bHeightCheck);
    virtual int SetPositionFar(Vector& vPosition);
    virtual Vector GetPosition();
    virtual Vector GetOrientation();
    virtual void UnloadModel(unsigned char nSlot);
    virtual int Hilite(Vector vColor, BOOL bLock);
    virtual int UnHilite(BOOL bLock);
    virtual int SetAlpha(float fAlpha);
    virtual void LockHilite();
    virtual void UnlockHilite();
    virtual int SetEnvMap(int nMap, BOOL bAll, CResRef cResRef, unsigned char nModel);
    virtual int RestoreEnvMap();
    virtual int EnableBumpedOutShell(const CResRef& cShell, float fScale);
    virtual int DisableBumpedOutShell();
    virtual void EnableDistortion();
    virtual void DisableDistortion();
    virtual void FadeAlpha(float fAlpha, float fTime);

    int SetOrientation(const Quaternion& qOrientation);
    void SetDecalTint(const Vector& vTint);
    BOOL IsAnimationPlaying(unsigned short nAnimation);
    CObjectId GetOwner() { return m_oidOwner; }

    CResRef m_cResRef;                      // +4
    CAnimBaseEnvMap m_cEnvMap;              // +20
    Vector m_vLockedHilite;                 // +40
    Vector m_vHilite;                       // +52
    Gob* m_pModel;                          // +64
    float m_fAlpha;                         // +68
    BOOL m_bHiliteLocked;                   // +72
    BOOL m_bHiliteBlocked;                  // +76
    unsigned char m_nAnimationType;         // +80
    CObjectId m_oidOwner;                   // +84
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseCreature
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseCreature : public CAnimBase
{
public:
    virtual int ReplaceTexture(CResRef cOld, CResRef cNew, BOOL bAll, unsigned char nModel);
    virtual int Wield(const CObjectId* pOid, CExoString sNode, unsigned char nSlot);
    virtual int SetSpeedOrAccel(int nType, float fValue);

    float m_fReserved88;                    // +88, not named yet
    float m_fReserved92;                    // +92, not named yet
    float m_fReserved96;                    // +96, not named yet
    float m_fReserved100;                   // +100, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseVisualEffect
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseProjectile : public CAnimBase
{
public:
    CAnimBaseProjectile() { m_nAnimationType = ANIMATION_TYPE_PROJECTILE; }
    virtual ~CAnimBaseProjectile() {}
};

class CAnimBaseVisualEffect : public CAnimBase
{
public:
    CAnimBaseVisualEffect();
    virtual ~CAnimBaseVisualEffect();

    virtual int LoadModel(CResRef cResRef, unsigned char nType);
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimBasePowerUp
///////////////////////////////////////////////////////////////////////////////

class CAnimBasePowerUp : public CAnimBase
{
public:
    CAnimBasePowerUp() { m_nAnimationType = ANIMATION_TYPE_POWERUP; }
};

#define ANIMBASE_MODEL_HEAD     254
#define ANIMBASE_MODEL_BODY     255

// The animation modifier flags of a creature
#define ANIMMOD_FLAG_IDLE       0x0004
#define ANIMMOD_FLAG_RUN_TRANSITION 0x0008
#define ANIMMOD_FLAG_INJURED    0x0100
#define ANIMMOD_FLAG_DRUNK      0x0800

#endif
