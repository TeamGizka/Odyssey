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
    void Reset()
    {
        SetBezierTrack(NULL);
        m_nReserved20 = 0;
        m_nReserved16 = 0;
        m_nReserved28 = 0;
        m_nReserved32 = 0;
        m_nReserved36 = 1;
        m_nReserved40 = 1;
        m_fReserved4 = 60.0f;
        m_fReserved12 = 2.0f;
        m_fReserved8 = 4.0f;
        m_fReserved24 = 3.0f;
    }

    CBezierTrack* m_pBezierTrack;           // +0
    float m_fReserved4;                  // +4, not named yet
    float m_fReserved8;                  // +8, not named yet
    float m_fReserved12;                 // +12, not named yet
    int m_nReserved16;                   // +16, not named yet
    int m_nReserved20;                   // +20, not named yet
    float m_fReserved24;                 // +24, not named yet
    int m_nReserved28;                   // +28, not named yet
    int m_nReserved32;                   // +32, not named yet
    int m_nReserved36;                   // +36, not named yet
    int m_nReserved40;                   // +40, not named yet
};

#endif
