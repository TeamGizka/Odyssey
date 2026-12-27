#ifndef _CONTROLLERRUMBLE_H_
#define _CONTROLLERRUMBLE_H_

#include "exobase.h"

class C2DA;
class Vector;

///////////////////////////////////////////////////////////////////////////////
//  CRumbleMotorData
//
//  The magnitude of one motor of the controller over time: sample points
//  that are interpolated between (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRumbleMotorData
{
public:
    CRumbleMotorData()
    {
        m_pMagnitudes = NULL;
        m_pTimes = NULL;
        m_nNumSamplePoints = 0;
        m_nCurrentSample = 0;
    }

    void SetNumSamplePoints(int nNumSamplePoints);
    int GetNumSamplePoints() { return m_nNumSamplePoints; }
    float GetMagnitude(float fTime, BOOL bLooping);

    void SetSamplePoint(int nSample, float fMagnitude, float fTime)
    {
        if (nSample >= 0 && nSample < m_nNumSamplePoints && m_pTimes && m_pMagnitudes)
        {
            m_pMagnitudes[nSample] = fMagnitude;
            m_pTimes[nSample] = fTime;
        }
    }
    float GetSampleTime(int nSample)
    {
        if (nSample < 0 || nSample >= m_nNumSamplePoints)
        {
            return 0.0f;
        }
        return m_pTimes[nSample];
    }

    float* m_pMagnitudes;                   // +0
    float* m_pTimes;                        // +4
    int m_nNumSamplePoints;                 // +8
    int m_nCurrentSample;                   // +12, where the last search ended
};

///////////////////////////////////////////////////////////////////////////////
//  CRumblePattern
//
//  A row of rumble.2da or movierumble.2da: the two motors (48 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRumblePattern
{
public:
    CRumblePattern() { m_bLooping = FALSE; }
    ~CRumblePattern()
    {
        m_cLeftMotor.SetNumSamplePoints(0);
        m_cRightMotor.SetNumSamplePoints(0);
    }

    void LoadPattern(int nRow, C2DA* p2DA);
    BOOL GetMagnitudes(float fTime, float& fLeft, float& fRight);

    CRumbleMotorData m_cLeftMotor;          // +0
    CRumbleMotorData m_cRightMotor;         // +16
    BOOL m_bLooping;                         // +32
    CExoString m_sMovie;                    // +36
};

///////////////////////////////////////////////////////////////////////////////
//  CRumbleInstance
//
//  A rumble pattern playing (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRumbleInstance
{
public:
    int m_nPattern;                         // +0
    float m_fTime;                          // +4
    BOOL m_bJustStarted;                     // +8, the first update does not advance the time
    BOOL m_bRealTime;                        // +12, advances with the real frame time
};

///////////////////////////////////////////////////////////////////////////////
//  CControllerRumble
//
//  Plays the rumble patterns on the controller (36 bytes).
///////////////////////////////////////////////////////////////////////////////

class CControllerRumble
{
public:
    CControllerRumble();
    ~CControllerRumble();

    BOOL PlayRumblePattern(int nPattern, BOOL bRealTime, BOOL bForce);
    BOOL StopRumblePattern(int nPattern);
    void UpdateRumble(float fFrameTime, float fRealFrameTime);
    void Disable(bool bKeepRumble);
    void PlayMovieRumblePatterns(CExoString sMovie);
    void StopMovieRumblePatterns();
    void PerformRumbleWithCutOff(int, float, const Vector&, int);

    CExoArrayList<CRumblePattern> m_lPatterns;      // +0
    CExoArrayList<CRumbleInstance> m_lInstances;    // +12
    BOOL m_bEnabled;                         // +24
    BOOL m_bMovieRumble;                     // +28, the movie patterns play, the game ones stop
    int m_nNumGamePatterns;                 // +32, the rows of rumble.2da; movierumble.2da follows
};

#endif
