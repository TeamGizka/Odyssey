#ifndef _CANIMATIONSYSTEM_H_
#define _CANIMATIONSYSTEM_H_

#include <string.h>
#include "exobase.h"
#include "cobjectid.h"

class C2DA;
class CAurObject;
class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CAnimation
//
//  One animation request of an object.
///////////////////////////////////////////////////////////////////////////////

enum eAnimationMode
{
    ANIMATION_MODE_NORMAL = 0,
    ANIMATION_MODE_CONVERSATION = 3
};

#define ANIMATION_PROGRAMMERDEFAULTSPEAK    330

// The animation 0 to 999 of animations.2da
#define ANIMATION_MAX                       1000

// CAnimation::m_nFlags
#define ANIMATION_FLAG_FORCE                0x01        // plays over what blocks it
#define ANIMATION_FLAG_NO_TRANSITION        0x02
#define ANIMATION_FLAG_NO_ALTERNATE         0x04
#define ANIMATION_FLAG_NO_STORE             0x08
#define ANIMATION_FLAG_NO_SYNC              0x10
#define ANIMATION_FLAG_SYNC                 0x20
#define ANIMATION_FLAG_LOOPING              0x40
#define ANIMATION_FLAG_NO_DEFAULT           0x80        // the default animation does not follow
#define ANIMATION_FLAG_PURGE                0x10000
#define ANIMATION_FLAG_ACTIVE               0x20000     // in the list of the active animations
#define ANIMATION_FLAG_LENGTH               0x40000
#define ANIMATION_FLAG_LENGTH_ONLY          0x80000
#define ANIMATION_FLAG_TRANSITION           0x100000
#define ANIMATION_FLAG_NO_CLEANUP           0x200000
#define ANIMATION_FLAG_CURRENT              0x400000
#define ANIMATION_FLAG_STORED               0x800000
#define ANIMATION_FLAG_TWITCH               0x1000000

// CAnimation::m_nPlayFlags, what the model gets
#define ANIMATION_PLAY_ONCE                 0x01
#define ANIMATION_PLAY_OVERLAY              0x02
#define ANIMATION_PLAY_QUEUED               0x20
#define ANIMATION_PLAY_RESTART              0x40
#define ANIMATION_PLAY_REPLACE              0x1000

// What CAnimationSystem::PlayAnimation returns
#define ANIMATION_RESULT_FAILED             0
#define ANIMATION_RESULT_PLAYED             1
#define ANIMATION_RESULT_BLOCKED            2

class CAnimation
{
public:
    CAnimation();
    CAnimation(unsigned long nAnimation, CObjectId oidObject, eAnimationMode nMode);
    ~CAnimation();

    // The copy is in no list yet
    CAnimation& operator=(const CAnimation& cAnimation)
    {
        memcpy(this, &cAnimation, sizeof(CAnimation));
        m_nFlags &= ~ANIMATION_FLAG_ACTIVE;
        return *this;
    }

    int Update(float fFrameTime);
    void RemoveFromActiveAnims();
    void Initialize();

    CObjectId GetObjectId() { return m_oidObject; }

    CObjectId m_oidObject;                  // +0
    unsigned long m_nAnimation;             // +4
    float m_fSpeed;                         // +8
    int m_nPlayFlags;                       // +12
    float m_fStart;                         // +16
    float m_fBlend;                         // +20
    eAnimationMode m_nMode;                 // +24
    unsigned long m_nFlags;                 // +28
    float m_fRepeatDelay;                   // +32
    int m_nType;                            // +36
    int m_nBlockedBy;                       // +40
    unsigned long m_nDefaultAnimation;      // +44
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimationList
//
//  What one object plays.
///////////////////////////////////////////////////////////////////////////////

class CAnimationList
{
public:
    CAnimationList() : m_oidObject(CObjectId::INVALID_OID), m_nReserved4(0) {}

    CObjectId m_oidObject;                  // +0
    int m_nReserved4;                       // +4, not named yet
    CExoArrayList<CAnimation*> m_lAnimations; // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimationSystem
//
//  The animations of the objects of the game.
///////////////////////////////////////////////////////////////////////////////

class CAnimationSystem
{
public:
    class CPostponedCleanupData
    {
    public:
        CGameObject* m_pObject;                     // +0
        CExoArrayList<CAnimation*>* m_plAnimations; // +4
    };

    CAnimationSystem();
    virtual ~CAnimationSystem();

    void Update(float fFrameTime);
    int PlayAnimation(CAnimation& cAnimation);
    CAnimation* GetCurrentAnimation(CGameObject* pObject);
    float CalculateAnimationLength(CAnimation& cAnimation);
    CExoString GetAnimationName(unsigned long nAnimation, eAnimationMode nMode);
    int GetAnimationEntry(CAnimation& cAnimation, int nColumn);
    BOOL LoadAnimation(CAnimation& cAnimation);
    void RemoveAllQueuedAnims(CAurObject* pModel);
    void Create2daArray();
    int BinarySearchForID(CObjectId oidObject, int nFirst, int nLast);
    int GetIndexOfID(CObjectId oidObject);
    BOOL GetTransitionAnim(CAnimation& cFrom, CAnimation& cTo, CAnimation* pTransition);
    BOOL GetShouldSync(CAnimation& cFrom, CAnimation& cTo);
    BOOL FindAlternateAnimation(CAnimation& cAnimation, int nModFlags);
    BOOL FindRandomTwitchAnimation(CAnimation& cAnimation, int nGroupsBlocked);
    int CleanAnimList(CGameObject* pObject, CExoArrayList<CAnimation*>& lAnimations);
    CAnimation* StoreAnimation(CAnimation& cAnimation);
    void CleanOutObject(CObjectId oidObject);
    int Get2DAInt(CAnimation&, int);
    CGameObject* GetObject(CObjectId oidObject);
    int InsertObjectID(CObjectId oidObject);

    static CExoArrayList<CAnimationList*> m_lAnimationLists;
    static CExoArrayList<C2DA*> m_2daArray;

    BOOL m_bUpdating;                        // +4
    float m_fLength;                        // +8
    CExoArrayList<int> m_lTypes;            // +12
    CExoArrayList<int> m_lBlockedBy;        // +24
    CExoArrayList<CAnimation*> m_lActiveAnimations; // +36
    CExoArrayList<CPostponedCleanupData> m_lPostponedCleanup; // +48
};

#endif
