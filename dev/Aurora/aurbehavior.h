#ifndef __AURBEHAVIOR_H__
#define __AURBEHAVIOR_H__

#include "../Math3D/math3d.h"
#include "aurpointer.h"
#include "aurora.h"

class CAurObject;
class CAurPart;
class Gob;
class IDCallBack;
class CAurBehaviorAttach;
class CAurBehaviorCameraFollow;
class CAurBehaviorNavigate;

class CAurBehavior
{
public:
    enum BehaviorType
    {
        TYPE_ATTACH = 1001,
        TYPE_ATTACH_TRANSLATE = 1002,
        TYPE_ATTACH_ROTATE = 1003,
        TYPE_NAVIGATE = 1004,
        TYPE_CAMERA_FOLLOW = 1005,
        TYPE_CAMERA_LOOSE_FOLLOW = 1006,
        TYPE_CAMERA_ON_A_STICK = 1007,
        TYPE_ATTACH_NO_ORIENTATION = 1008
    };

    CAurBehavior(CAurObject* pObject);
    virtual ~CAurBehavior();

    virtual void SetScene(int nFlags) {}
    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType() { return 0; }
    virtual CAurBehaviorAttach* AsBehaviorAttach()
    {
        return NULL;
    }
    virtual CAurBehaviorNavigate* AsBehaviorNavigate()
    {
        return NULL;
    }
    virtual CAurBehaviorCameraFollow* AsBehaviorCameraFollow()
    {
        return NULL;
    }

    void AddDependency(CAurObject* pObject);
    void RemoveDependency(CAurObject* pObject);

    List<SafePointer<CAurObject>*> m_lstDependencies;
    CAurObject* m_pObject;
};

class CAurBehaviorAttach : public CAurBehavior
{
public:
    enum
    {
        PROPAGATE_ANIMATION_SPEED = 0x01,
        PROPAGATE_MOD_ALPHA = 0x02
    };

    CAurBehaviorAttach(CAurObject* pObject, CAurObject* pParent,
                       CAurPart* pPart, int nPropagateFlags);
    virtual ~CAurBehaviorAttach();

    virtual void SetScene(int nFlags);
    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    // PC 0x005DECB0
    virtual int GetType()
    {
        return TYPE_ATTACH;
    }
    virtual CAurBehaviorAttach* AsBehaviorAttach()
    {
        return this;
    }
    virtual void UpdateGobPosition();

    static void AttachCallback(CAurObject* pObject, AuroraEvent nEvent,
                               void* pData, void* pContext);

    SafePointer<CAurObject> m_pParent;
    CAurPart* m_pPart;
    int m_nReserved1C;
    int m_nDieWithoutParent;
    IDCallBack* m_pCallBack;
    int m_nPropagateFlags;
};

class CAurBehaviorAttachTranslate : public CAurBehaviorAttach
{
public:
    CAurBehaviorAttachTranslate(CAurObject* pObject, CAurObject* pParent,
                                CAurPart* pPart, int nPropagateFlags);

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    // PC 0x005DEDB0
    virtual int GetType()
    {
        return TYPE_ATTACH_TRANSLATE;
    }

    Vector m_vTranslation;
    int m_nWorldSpace;
};

class CAurBehaviorAttachRotate : public CAurBehaviorAttach
{
public:
    CAurBehaviorAttachRotate(CAurObject* pObject, CAurObject* pParent,
                             CAurPart* pPart, int nPropagateFlags);

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    // PC 0x005DEE00
    virtual int GetType()
    {
        return TYPE_ATTACH_ROTATE;
    }

    Vector m_vRotation;
};

class CAurBehaviorAttachNoOrientation : public CAurBehaviorAttach
{
public:
    CAurBehaviorAttachNoOrientation(CAurObject* pObject, CAurObject* pParent,
                                    CAurPart* pPart, int nPropagateFlags);

    virtual int Control(float fTimeStep);
    // PC 0x005DEE40
    virtual int GetType()
    {
        return TYPE_ATTACH_NO_ORIENTATION;
    }
};

class CAurBehaviorNavigate : public CAurBehavior
{
public:
    CAurBehaviorNavigate(CAurObject* pObject);
    CAurBehaviorNavigate(CAurObject* pObject, Vector& vForward, Vector& vUp);

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType()
    {
        return TYPE_NAVIGATE;
    }
    virtual CAurBehaviorNavigate* AsBehaviorNavigate()
    {
        return this;
    }

    float m_fTurn;
    float m_fTilt;
    float m_fSpeed;
    float m_fRaise;
    float m_fStrafe;
    Vector m_vForward;
    Vector m_vUp;
};

class CAurBehaviorCameraOnAStick : public CAurBehavior
{
public:
    CAurBehaviorCameraOnAStick(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CAurBehaviorCameraOnAStick();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType()
    {
        return TYPE_CAMERA_ON_A_STICK;
    }

    SafePointer<CAurObject> m_pTarget;
    Vector m_vPosition;
    float m_fYaw;
    float m_fDist;
    float m_fSpeed;
    float m_fReserved52;                    // not named yet
    float m_fPitch;
    float m_fHeight;
    int m_bOrientWithTarget;
    Vector m_vDir;
};

class CAurBehaviorCameraLooseFollow : public CAurBehavior
{
public:
    CAurBehaviorCameraLooseFollow(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CAurBehaviorCameraLooseFollow();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType()
    {
        return TYPE_CAMERA_LOOSE_FOLLOW;
    }

    void CenterOnTarget();

    SafePointer<CAurObject> m_pTarget;
    CAurCamera* m_pCamera;
    Vector m_vPosition;
    Vector m_vTargetPosition;
    Vector m_vOffset;
    float m_fDistance;
    float m_fSpeed;
    float m_fSpring;
    float m_fYaw;
    float m_fTurn;
    float m_fPitch;
    float m_fTilt;
    float m_fClampYaw;
    float m_fMinYaw;
    float m_fMaxYaw;
    float m_fClampPitch;
    float m_fMinPitch;
    float m_fMaxPitch;
    float m_fClampDistance;
    float m_fMinDistance;
    float m_fMaxDistance;
    float m_fViewBorder;
    float m_fReserved168;                   // 4.0, not named yet
    float m_fReserved172;                   // 1.0, not named yet
    BOOL m_bCenterOnTarget;
    BOOL m_bCentering;
    BOOL m_bTargetChanged;
};

class CAurBehaviorCameraFollow : public CAurBehavior
{
public:
    CAurBehaviorCameraFollow(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CAurBehaviorCameraFollow();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    // PC 0x005DEF60
    virtual int GetType()
    {
        return TYPE_CAMERA_FOLLOW;
    }
    virtual CAurBehaviorCameraFollow* AsBehaviorCameraFollow()
    {
        return this;
    }

    Vector GetTargetWorldPosition();

    SafePointer<CAurObject> m_pTarget;
    Vector m_vPosition;
    Vector m_vOffset;
    float m_fDistance;
    float m_fSpeed;
    float m_fSpring;
    float m_fYaw;
    float m_fTurn;
    float m_fPitch;
    float m_fTilt;
    float m_fClampYaw;
    float m_fMinYaw;
    float m_fMaxYaw;
    float m_fClampPitch;
    float m_fMinPitch;
    float m_fMaxPitch;
    float m_fClampDistance;
    float m_fMinDistance;
    float m_fMaxDistance;
};

#endif
