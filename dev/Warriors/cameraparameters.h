#ifndef _CAMERAPARAMETERS_H_
#define _CAMERAPARAMETERS_H_

class CBezierTrack;

///////////////////////////////////////////////////////////////////////////////
//  CCameraParameters
//
//  The camera settings of a room or a behaviour (44 bytes): the declaration
//  the rooms need.
///////////////////////////////////////////////////////////////////////////////

class CCameraParameters
{
public:
    CCameraParameters();
    ~CCameraParameters();

    void SetBezierTrack(CBezierTrack* pTrack);
    void Reset();

    CBezierTrack* m_pBezierTrack;           // +0
    unsigned char m_pReserved4[40];         // +4, not named yet
};

#endif
