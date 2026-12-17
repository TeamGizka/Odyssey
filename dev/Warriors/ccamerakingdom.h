#ifndef _CCAMERAKINGDOM_H_
#define _CCAMERAKINGDOM_H_

///////////////////////////////////////////////////////////////////////////////
//  CCameraKingdom
//
//  The exploration camera: the declaration the options panels need.
///////////////////////////////////////////////////////////////////////////////

class CCameraKingdom
{
public:
    float GetDesiredCameraHeight(Vector vPosition, int bForce);

    unsigned char m_pReserved0[168];        // +0, not named yet
    float m_fFollowDelay;                   // +168
};

#endif
