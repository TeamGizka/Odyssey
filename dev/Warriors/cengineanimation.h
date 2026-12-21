#ifndef _CENGINEANIMATION_H_
#define _CENGINEANIMATION_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CEngineAnimation
//
//  Blends one scene value (fog, ocean, wind, flare ...) of the current area
//  from its present value to a new one over a game time.
///////////////////////////////////////////////////////////////////////////////

// the value an animation blends
#define ENGINEANIMATION_TYPE_ACCUMULATION_RATIO     0
#define ENGINEANIMATION_TYPE_FOG_NEAR               1
#define ENGINEANIMATION_TYPE_FOG_FAR                2
#define ENGINEANIMATION_TYPE_OCEAN_FRESNEL          3
#define ENGINEANIMATION_TYPE_OCEAN_HEIGHT           4
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1    5
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2    6
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3    7
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4    8
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1    9
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2    10
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3    11
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4    12
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1      13
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2      14
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3      15
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4      16
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1     17
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2     18
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3     19
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4     20
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1     21
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2     22
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3     23
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4     24
#define ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE  25
#define ENGINEANIMATION_TYPE_FOG_COLOUR             100
#define ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP        101
#define ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD  102
#define ENGINEANIMATION_TYPE_WIND_DIRECTION         103
#define ENGINEANIMATION_TYPE_WIND_VARIATION         104

// how the value moves over the time
#define ENGINEANIMATION_BLEND_LINEAR        0
#define ENGINEANIMATION_BLEND_SQUARE        1
#define ENGINEANIMATION_BLEND_SQUARE_ROOT   2
#define ENGINEANIMATION_BLEND_SINE          3

class CEngineAnimation
{
public:
    CEngineAnimation(int nBlendType, float fTime);
    ~CEngineAnimation() {}

    virtual void Update() = 0;

    void AddToCurrentArea();

    unsigned char m_nBlendType;             // +4
    unsigned long m_nStartCalendarDay;      // +8
    unsigned long m_nStartTimeOfDay;        // +12
    unsigned long m_nEndCalendarDay;        // +16
    unsigned long m_nEndTimeOfDay;          // +20
    unsigned short m_nType;                 // +24
    int m_bFinished;                        // +28
};

class CAnimateFloat : public CEngineAnimation
{
public:
    CAnimateFloat(unsigned short nType, float fNewValue, float fTime, int nBlendType);

    virtual void Update();

    float GetTheFloat();
    void SetTheFloat(float fValue);
    float DoInterpolation();
    float GetStartValue() { return m_fStartValue; }
    float GetEndValue() { return m_fEndValue; }

    float m_fStartValue;                    // +32
    float m_fCurrentValue;                  // +36
    float m_fEndValue;                      // +40
};

class CAnimateVector : public CEngineAnimation
{
public:
    CAnimateVector(unsigned short nType, Vector& vNewValue, float fTime, int nBlendType);

    virtual void Update();

    Vector GetTheVector();
    void SetTheVector(Vector& vValue);
    Vector DoInterpolation();
    Vector GetStartValue() { return m_vStartValue; }
    Vector GetEndValue() { return m_vEndValue; }

    Vector m_vStartValue;                   // +32
    Vector m_vCurrentValue;                 // +44
    Vector m_vEndValue;                     // +56
};

#endif
