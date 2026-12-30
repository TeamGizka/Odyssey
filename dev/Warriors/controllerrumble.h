#ifndef _CONTROLLERRUMBLE_H_
#define _CONTROLLERRUMBLE_H_

#include "exobase.h"

class C2DA;
class Vector;

//
//
//
//
//
//

class CRumbleMotorData
{
public:
    CRumbleMotorData();

    void SetNumSamplePoints(int nSamples);
    int GetNumSamplePoints() { return m_nNumSamplePoints; }
    float GetMagnitude(float fTime, BOOL bLooping);

    void SetSamplePoint(int nSample, float fMagnitude, float fTime);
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
    int m_nCurrentSample;                   // +12
};

//
//
//
//
//

class CRumblePattern
{
public:
    CRumblePattern();
    ~CRumblePattern();

    void LoadPattern(int nRow, C2DA* p2DA);
    BOOL GetMagnitudes(float fTime, float& fLeft, float& fRight);

    CRumbleMotorData m_cLeftMotor;          // +0
    CRumbleMotorData m_cRightMotor;         // +16
    BOOL m_bLooping;                        // +32
    CExoString m_sMovie;                    // +36
};

//
//
//
//
//

class CRumbleInstance
{
public:
    int m_nPattern;                          // +0
    float m_fTime;                           // +4
    BOOL m_bJustStarted;                     // +8
    BOOL m_bRealTime;                        // +12
};

//
//
//
//
//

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
    void PerformRumbleWithCutOff(int nPattern, float fCutOff, const Vector& vPosition, BOOL bRealTime);

    CExoArrayList<CRumblePattern> m_lPatterns;      // +0
    CExoArrayList<CRumbleInstance> m_lInstances;    // +12
    BOOL m_bEnabled;                                // +24
    BOOL m_bMovieRumble;                            // +28
    int m_nNumGamePatterns;                         // +32
};

#endif
