#ifndef _CANIMATIONSYSTEM_H_
#define _CANIMATIONSYSTEM_H_

#include "exobase.h"
#include "cobjectid.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CAnimation
//
//  One animation request of an object.
///////////////////////////////////////////////////////////////////////////////

enum eAnimationMode
{
    ANIMATION_MODE_CONVERSATION = 3
};

#define ANIMATION_PROGRAMMERDEFAULTSPEAK    330

#define ANIMATION_FLAG_LOOPING              0x40

// What CAnimationSystem::PlayAnimation returns
#define ANIMATION_RESULT_FAILED             0
#define ANIMATION_RESULT_PLAYED             1

class CAnimation
{
public:
    CAnimation(unsigned long nAnimation, CObjectId oidTarget, eAnimationMode nMode);
    ~CAnimation();

    int m_nReserved0;                       // +0, not named yet
    unsigned long m_nAnimation;             // +4
    float m_fSpeed;                         // +8
    int m_bLoop;                            // +12
    float m_fBlend;                         // +16
    int m_nReserved20;                      // +20, not named yet
    int m_nReserved24;                      // +24, not named yet
    unsigned long m_nFlags;                 // +28
    int m_nReserved32;                      // +32, not named yet
    int m_nReserved36;                      // +36, not named yet
    int m_nReserved40;                      // +40, not named yet
    unsigned long m_nDefaultAnimation;      // +44
};

///////////////////////////////////////////////////////////////////////////////
//  CAnimationSystem
//
//  The animations of the objects of the game.
///////////////////////////////////////////////////////////////////////////////

class CAnimationSystem
{
public:
    int PlayAnimation(CAnimation& cAnimation);
    CAnimation* GetCurrentAnimation(CGameObject* pObject);
    float CalculateAnimationLength(CAnimation& cAnimation);
};

#endif
