#ifndef _CROOM_H_
#define _CROOM_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CRoom
//
//  A room of an area (436 bytes): the render settings the script commands
//  restore.
///////////////////////////////////////////////////////////////////////////////

class CRoom
{
public:
    CRoom();
    virtual ~CRoom();

    int FakePreDestruct();
    BOOL IsLoaded();
    BOOL IsLoading();

    unsigned char m_pReserved4[92];         // +4, not named yet
    float m_fFogNear;                       // +96
    float m_fFogFar;                        // +100
    Vector m_vFogColour;                    // +104
    unsigned char m_pReserved116[4];        // +116, not named yet
    Vector m_vWindDirection;                // +120
    float m_fPixelFlareThresholdAlpha;      // +132
    Vector m_vPixelFlareThreshold;          // +136
    unsigned char m_pReserved148[4];        // +148, not named yet
    float m_fOceanHeight;                   // +152
    float m_fOceanClipNear;                 // +156
    float m_fOceanClipFar;                  // +160
    CResRef m_cOceanCubeMap;                // +164
    CResRef m_cOceanBumpMap;                // +180
    Vector m_vOceanAmbient;                 // +196
    Vector m_vOceanDiffuse;                 // +208
    float m_fOceanTiling;                   // +220
    float m_fOceanFresnel;                  // +224
    float m_afOceanWaveDirX[4];             // +228
    float m_afOceanWaveDirY[4];             // +244
    float m_afOceanWaveFreq[4];             // +260
    float m_afOceanWaveHeight[4];           // +276
    float m_afOceanWaveOffset[4];           // +292
    float m_fOceanUVDirX;                   // +308
    float m_fOceanUVDirY;                   // +312
    float m_fOceanUVSpeed;                  // +316
    Vector m_vOceanMinimum;                 // +320
    Vector m_vOceanMaximum;                 // +332
    float m_fWindMaximumDeviation;          // +344
    float m_fWindVariation;                 // +348
    unsigned char m_pReserved352[84];       // +352, not named yet
};

#endif
