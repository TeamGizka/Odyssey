#ifndef ANIMBASE_H
#define ANIMBASE_H

#include "../Shared/Math/Vector.h"
#include "../Shared/BaseClasses/ECString.h"

class CCArea;
class CCRoom;

namespace Graphics
{
class IModel;
}

class AnimBaseModelHolder
{
public:
    void*            m_pOwner;
    Graphics::IModel* m_pModel;
};

class MotionController
{
public:
    bool Update(Math::Vector3f& vPosition, Math::Vector3f& vOrientation, int nMilliseconds);
    void ResetPosition(const Math::Vector3f& vPosition, const Math::Vector3f& vOrientation);
    void StopMotion();

    unsigned char m_aState[60];
};

class AnimBase
{
public:
    virtual ~AnimBase();
    virtual void SetOwner(void* pOwner);
    virtual void Reset();
    virtual int GetType() const;
    virtual void Update(float fDeltaTime);
    virtual void Show();
    virtual void Hide();
    virtual bool IsVisible() const;
    virtual bool SetAnimationSpeed(float fSpeed, bool bPaused);
    virtual void SetPosition(const Math::Vector3f& vPosition);
    virtual void SetOrientation(const Math::Quaternionf& qOrientation);
    virtual void SetScale(float fScale);
    virtual void SetTint(int nTint);
    virtual void SetHighlight(int nHighlight);
    virtual void SetAlpha(float fAlpha);
    virtual void SetRoom(CCRoom* pRoom);
    virtual int GetLevelOfDetail() const;
    virtual bool SetLevelOfDetail(int nLevelOfDetail, bool bForce);
    virtual void SetFacing(float fFacing);
    virtual void SetArea(CCArea* pArea);
    virtual void ClearAnimations();
    virtual void EnableWeaponTrail(bool bEnable) {}
    virtual void PlayAnimation(int nAnimation, float fSpeed, float fBlendIn, float fWeight, float fLoops, int nFlags, bool bOverlay);
    virtual void PauseAnimation(int nAnimation);
    virtual void StopAnimation(int nAnimation);

    bool HasSkeleton() const;
    void ClearMotionTargets()
    {
        m_bHasTargetPosition = false;
        m_bHasTargetFacing = false;
        m_bMoving = false;
    }
    static AnimBase* Create(int nAnimBaseType);
    static void ReleaseObject(void* pObject);
    static bool IsLoopingAnimation(int nAnimation);
    static int GetNextAnimation(int nAnimation);

    int GetAnimationLength(int nAnimation) const;
    bool HasAnimation(int nAnimation) const;
    int IsAnimationLooping(int nAnimation) const;
    int GetAnimationBlendType(int nAnimation) const;
    float GetAnimationTime(int nAnimation, int nTrack) const;
    void SetAnimationBlend(int nAnimation, float fBlendTime, float fWeight, int nFlags);
    void SetWeaponState(int nState, bool bImmediate);
    void SetWeaponSet(int nWeaponSet);
    int GetWeaponState() const;
    int GetWeaponSet() const;
    int GetVisualState() const;
    bool StartAnimation(int nAnimation, float fSpeed, float fBlendIn, float fWeight, ECBase::ECString sBlendTree, ECBase::ECString sOverlay, bool bAttach);
    void SetPosition(const Math::Vector3f& vPosition, const Math::Vector3f& vOrientation);
    void SetEffectsVisible(bool bVisible);
    bool IsLooping(int nAnimation) const;
    void SetGroundNormal(const Math::Vector3f& vPosition);
    void SetFacingSmooth(const Math::Vector3f& vOrientation, bool bSmooth);
    void SetFadeAlpha(float fAlpha);
    void* GetLighting() const;
    Math::Quaternionf GetOrientation() const;

    unsigned char        m_nAnimBaseFlags;
    void*                m_pSkeleton;
    AnimBaseModelHolder* m_pModelHolder;
    unsigned char        m_aAnimationState[100];
    MotionController     m_MotionController;
    int                  m_nCurrentAnimation;
    void*                m_pAnimationTree;
    Math::Vector3f       m_vTargetPosition;
    float                m_fTargetFacing;
    int                  m_nMotionType;
    bool                 m_bHasTargetPosition;
    bool                 m_bHasTargetFacing;
    bool                 m_bMoving;
    float                m_fFadeAlpha;
    unsigned char        m_aOverlayState[76];
    int                  m_nIdleAnimation;
    int                  m_nLoopingAnimation;
    unsigned char        m_aRoomState[12];
    int                  m_nLevelOfDetail;
    // +0x154..+0x230: the members the constructor (0x00A60B50) builds after the level of detail:
    // three ECStrings at +0x1B4, +0x1D0, +0x1EC; written with that constructor
    unsigned char        m_aModelState[220];
};

class AnimationTable
{
public:
    static int GetLooping(int nAnimation, bool bDefault);
    static bool IsCombatAnimation(int nAnimation);
    static int GetAnimationOfType(int nType);
    static int GetNextAnimation(int nAnimation);
    static int GetAnimationGroup(int nAnimation);
};

#endif // ANIMBASE_H
