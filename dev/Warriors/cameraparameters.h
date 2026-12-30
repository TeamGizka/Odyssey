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
        m_fTransitionTime = 0.0f;
        m_fTargetHeight = 0.0f;
        m_nBlendType = 0;
        m_nBlendOutType = 0;
        m_bGroundFollow = TRUE;
        m_bAllowFirstPerson = TRUE;
        m_fViewAngle = 60.0f;
        m_fHeight = 2.0f;
        m_fDistance = 4.0f;
        m_fMaxHeight = 3.0f;
    }

    // The angle keeps between 10 and 160 degrees.
    void SetViewAngle(float fViewAngle) { m_fViewAngle = fViewAngle > 160.0f ? 160.0f : (fViewAngle < 10.0f ? 10.0f : fViewAngle); }

    CBezierTrack* m_pBezierTrack;           // +0
    float m_fViewAngle;                  // +4, degrees
    float m_fDistance;                  // +8, not named yet
    float m_fHeight;                 // +12, not named yet
    float m_fTargetHeight;               // +16
    float m_fTransitionTime;             // +20, seconds
    float m_fMaxHeight;                 // +24, not named yet
    int m_nBlendType;                    // +28, CAMERA_BLEND_
    int m_nBlendOutType;                   // +32, not named yet
    BOOL m_bGroundFollow;                   // +36, not named yet
    BOOL m_bAllowFirstPerson;                   // +40, not named yet
};

#endif
