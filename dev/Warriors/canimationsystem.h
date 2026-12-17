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

class CAnimation
{
public:
    CAnimation(unsigned long nAnimation, CObjectId oidTarget, eAnimationMode nMode);
    ~CAnimation();

    unsigned char m_pReserved0[4];          // +0, not named yet
    unsigned long m_nAnimation;             // +4
    unsigned char m_pReserved8[20];         // +8, not named yet
    unsigned long m_nFlags;                 // +28
    unsigned char m_pReserved32[12];        // +32, not named yet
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
    CAnimation* GetCurrentAnimation(CGameObject* pObject);
    float CalculateAnimationLength(CAnimation& cAnimation);
};

#endif
