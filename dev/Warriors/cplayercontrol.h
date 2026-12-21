#ifndef _CPLAYERCONTROL_H_
#define _CPLAYERCONTROL_H_

#include "exobase.h"

class CPlayerControlCamRelative;

///////////////////////////////////////////////////////////////////////////////
//  CPlayerControl
//
//  Moves the player with the stick: the declaration the combat needs.
///////////////////////////////////////////////////////////////////////////////

class CPlayerControl
{
public:
    virtual ~CPlayerControl();
    virtual int Control(float fTime) = 0;
    virtual CPlayerControlCamRelative* AsCPlayerControlCamRelative() { return NULL; }
    virtual void UpDown(float fValue) = 0;
    virtual void LeftRight(float fValue) = 0;
    void SetEnabled(int bEnabled);
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerControlCamRelative
//
//  Moves the player relative to the camera.
///////////////////////////////////////////////////////////////////////////////

class CPlayerControlCamRelative : public CPlayerControl
{
public:
    unsigned char m_pReserved4[20];         // +4, not named yet
    int m_nReserved24;                      // +24, not named yet
};

#endif
