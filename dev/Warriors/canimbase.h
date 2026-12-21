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

class CAnimBase
{
public:
    CAnimBase();

    virtual int SetAnimationVisemes(float* pfWeights, unsigned char* pnVisemes, float* pfTimes, int nCount, float fLength, int bLoop);
    virtual ~CAnimBase() { UnloadModel(255); }
    virtual int AttachToScene(CAurScene* pScene);
    virtual Gob* GetModel(unsigned char nSlot);
    virtual void SaveModelAnimState(CResGFF* pRes, CResStruct* pStruct);
    virtual void LoadModelAnimState(CReplayAnimState* pState);
    virtual int LoadModel(CResRef cResRef, unsigned char nType);
    virtual int ReplaceTexture(CResRef cOld, CResRef cNew, int bAll, unsigned char nModel);
    virtual int RestoreTexture();
    virtual float GetAnimationLength(unsigned short nAnimation);
    virtual int GetAnimationName(unsigned short nAnimation);
    virtual int SetAnimation(unsigned short nAnimation, float fSpeed, int bLoop, unsigned char nBlend);
    virtual BOOL SetAnimation(unsigned short nAnimation, float fSpeed, int bLoop, float fBlend);
    virtual int SetOrientationFar(Vector vOrientation);
    virtual int SetOrientation(Vector vOrientation);
    virtual int SetPosition(Vector vPosition, int bHeightCheck);
    virtual int SetPositionFar(Vector& vPosition);
    virtual Vector* GetPosition();
    virtual float* GetOrientation();
    virtual int UnloadModel(unsigned char nSlot);
    virtual int Hilite(Vector vColor, int bLock);
    virtual int UnHilite(int bLock);
    virtual int SetAlpha(float fAlpha);
    virtual void LockHilite();
    virtual void UnlockHilite();
    virtual int SetEnvMap(int nMap, int bAll, CResRef cResRef, unsigned char nModel);
    virtual int RestoreEnvMap();
    virtual int EnableBumpedOutShell(const CResRef& cShell, float fScale);
    virtual int DisableBumpedOutShell();
    virtual int EnableDistortion();
    virtual int DisableDistortion();
    virtual void FadeAlpha(float fAlpha, float fTime);

    int SetOrientation(const Quaternion& qOrientation);
    int SetDecalTint(const Vector& vTint);
    BOOL IsAnimationPlaying(unsigned short nAnimation);

    CResRef m_cResRef;                      // +4
    unsigned char m_pReserved20[44];        // +20, not named yet
    Gob* m_pModel;                          // +64
    unsigned char m_pReserved68[12];        // +68, not named yet
    unsigned char m_nAnimationType;         // +80
    CObjectId m_oidOwner;                   // +84
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseCreature
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseCreature : public CAnimBase
{
public:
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

#define ANIMATION_TYPE_VISUALEFFECT     2

class CAnimBaseVisualEffect : public CAnimBase
{
public:
    CAnimBaseVisualEffect();
    virtual ~CAnimBaseVisualEffect();

    virtual int LoadModel(CResRef cResRef, unsigned char nType);
};

#define ANIMBASE_MODEL_HEAD     254
#define ANIMBASE_MODEL_BODY     255

// The animation modifier flags of a creature
#define ANIMMOD_FLAG_IDLE       0x0004
#define ANIMMOD_FLAG_RUN_TRANSITION 0x0008
#define ANIMMOD_FLAG_INJURED    0x0100
#define ANIMMOD_FLAG_DRUNK      0x0800

#endif
