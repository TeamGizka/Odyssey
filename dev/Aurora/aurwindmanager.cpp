#include "aurwindmanager.h"
#include "auremitter.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

//

extern const int oldwind = 0;
//
//
const float WIND_WAVE_LENGTH = 5.0f;

static float windPeriodAdjustment = 1.0f;
static float windWaveModulator = 1.0f;

static float gustWave(float fSine)
{
    double fWave = (fSine + 1.0f) * 0.5f;
    return (float)fWave;
}

// PC 0x005F3EF0
WindManager::WindManager()
{
    m_vGlobalWind = m_vWindVelocity = Vector();

    m_fWindStrength = 0.0f;
    m_fMaximumDeviation = 0.0f;
    m_fMaximumDeviationVariation = 0.0f;
    m_fGustTimer = 0.0f;
    m_fNoiseTimer = 0.0f;
    m_fNoiseInterval = 3.0f;

    fillNoiseField(m_fNoiseFields[0]);
    fillNoiseField(m_fNoiseFields[1]);
    m_fGustInterpolation = 0.0f;
    m_fNoiseInterpolation = 0.0f;
    m_pCurrentNoiseField = m_fNoiseFields[0];
    m_pNextNoiseField = m_fNoiseFields[1];
    m_fGustInterval = 2.0f;
}
WindManager::WindManager(const Vector& vWind, float fMaximumDeviation, float fVariation, float fNoiseInterval)
{
    m_vGlobalWind = vWind;
    Vector vFlat(vWind.x, vWind.y, 0.0f);
    m_vWindDirection = normalize(vFlat);
    m_fWindStrength = magnitude(vFlat);

    m_fMaximumDeviation = fMaximumDeviation;
    m_fMaximumDeviationVariation = fVariation;
    m_fGustTimer = 0.0f;
    m_fNoiseTimer = 0.0f;
    m_fNoiseInterval = fNoiseInterval;

    fillNoiseField(m_fNoiseFields[0]);
    fillNoiseField(m_fNoiseFields[1]);
    m_fGustInterpolation = 0.0f;
    m_fNoiseInterpolation = 0.0f;
    m_pCurrentNoiseField = m_fNoiseFields[0];
    m_pNextNoiseField = m_fNoiseFields[1];
    m_fGustInterval = 2.0f;
}
// PC 0x005F4000
WindManager::~WindManager()
{
}

// PC 0x005F3480
void WindManager::SetGlobalWind(const Vector& vWind)
{
    m_vGlobalWind = vWind;
    Vector vFlat(vWind.x, vWind.y, 0.0f);
    m_vWindDirection = normalize(vFlat);
    m_fWindStrength = magnitude(vFlat);

    for (int i = 0; i < m_lstWindyEmitters.m_nCount; i++)
    {
        m_lstWindyEmitters[i]->CalculateRadius();
    }
}

// PC 0x005F3130
void WindManager::SetMaximumDeviation(float fMaximumDeviation, float fVariation)
{
    m_fMaximumDeviation = fMaximumDeviation;
    m_fMaximumDeviationVariation = fVariation;
}

// PC 0x005F3C70
Vector WindManager::GetGlobalWind(const Vector& vPosition, float fScale)
{
    Vector vPointWind = pointSourceWindVector(vPosition);
    if (m_vGlobalWind.IsZero() && vPointWind.IsZero())
    {
        return m_vGlobalWind;
    }
    Vector vWind = GetGlobalWindNoPoint(vPosition, fScale, false);
    vWind += vPointWind;
    return vWind;
}

// PC 0x005F3520
Vector WindManager::GetGlobalWindNoPoint(const Vector& vPosition, float fScale, bool bFlat)
{
    Vector* pGlobalWind = &m_vGlobalWind;
    if (pGlobalWind->x == 0.0f && pGlobalWind->y == 0.0f &&
        pGlobalWind->z == 0.0f)
    {
        return *pGlobalWind;
    }

    static Vector vWind(0.0f, 0.0f, 0.0f);

    float fDistance = m_vWindDirection * vPosition;
    bool bCalm = false;
    float fPhase;
    if (bFlat && pGlobalWind->x * pGlobalWind->x < 1.0f &&
        m_vGlobalWind.y * m_vGlobalWind.y < 1.0f)
    {
        bCalm = true;
        vWind = m_vWindDirection;
        vWind *= fDistance;
        fPhase = (vWind * vWind) / (WIND_WAVE_LENGTH * WIND_WAVE_LENGTH);
    }
    else
    {
        fPhase = fDistance / WIND_WAVE_LENGTH;
    }

    float fSine = sineLUT((fPhase - (int)fPhase - m_fGustInterpolation) * TWO_PI);
    float fWave = gustWave(fSine);

    vWind = *pGlobalWind;
    vWind.z *= 0.25f + gustWave(fSine);
    vWind.x *= gustWave(fSine) * windWaveModulator + 0.25f;
    vWind.y *= gustWave(fSine) * windWaveModulator + 0.25f;

    if (bFlat)
    {
        vWind.z = 0.0f;
        if (bCalm)
        {
            return vWind;
        }
    }
    if (m_fMaximumDeviation <= 0.001f)
    {
        return vWind;
    }

    float fAngle = (fWave - 0.5f) * m_fMaximumDeviation;
    float fCos = cosineLUT(fAngle);
    float fSin = sineLUT(fAngle);
    float fX = vWind.x * fCos - vWind.y * fSin;
    float fY = vWind.x * fSin + vWind.y * fCos;
    vWind.y = fY;
    vWind.x = fX;
    return vWind;
}

// PC 0x005F3D70
Vector WindManager::GetGlobalPointWind(const Vector& vPosition, float fTime)
{
    return pointSourceWindVector(vPosition);
}

// PC 0x005F3860
Vector WindManager::pointSourceWindVector(const Vector& vPosition)
{
    Vector vResult(0.0f, 0.0f, 0.0f);
    Vector vOffset(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < m_lstPointSourceWinds.m_nCount; i++)
    {
        vOffset = vPosition - m_lstPointSourceWinds[i].m_vPosition;
        float fDistance = AbsoluteValue(vOffset.x);

        if (AbsoluteValue(vOffset.y) > fDistance)
        {
            fDistance = AbsoluteValue(vOffset.y);
        }

        if (AbsoluteValue(vOffset.z) > fDistance)
        {
            fDistance = AbsoluteValue(vOffset.z);
        }

        if (fDistance < m_lstPointSourceWinds[i].m_fRadius)
        {
            vResult += ((m_lstPointSourceWinds[i].m_fRadius - fDistance) /
                        m_lstPointSourceWinds[i].m_fRadius *
                        m_lstPointSourceWinds[i].m_fStrength) *
                       normalize(vOffset);
        }
    }

    return vResult;
}
//

// PC 0x005F3150
void WindManager::fillNoiseField(float fField[16][16])
{
    memset(fField, 0, sizeof(float) * 16 * 16);
    for (int nBlockSize = 16; nBlockSize >= 1; nBlockSize /= 2)
    {
        for (int y = 0, yEnd = nBlockSize; yEnd <= 16;
             y = yEnd, yEnd += nBlockSize)
        {
            for (int x = 0, xEnd = nBlockSize; xEnd <= 16;
                 x = xEnd, xEnd += nBlockSize)
            {
                float fNoise = (rand() % (500 / (16 / nBlockSize))) / 1000.0f;
                for (int yy = y; yy < yEnd; yy++)
                {
                    for (int xx = x; xx < xEnd; xx++)
                    {
                        fField[yy][xx] += fNoise;
                    }
                }
            }
        }
    }
}

// PC 0x005F3A50
void WindManager::updateTimer(float fTime)
{
    m_fNoiseTimer += fTime;
    m_fGustTimer += fTime;
    if (m_fNoiseTimer > m_fNoiseInterval)
    {
        m_fNoiseTimer -= m_fNoiseInterval;
    }

    float fNoiseInterval = m_fNoiseInterval;
    float fGustInterval = fNoiseInterval / windPeriodAdjustment;
    if (m_fGustTimer > fGustInterval)
    {
        m_fGustTimer -= fGustInterval;
        if (rand() * (1.0f / 32768.0f) > 0.5)
        {
            windPeriodAdjustment = rand() * (1.0f / 32768.0f) + 0.5f;
            windWaveModulator = rand() * (1.0f / 32768.0f) + 1.0f;
        }
    }

    m_fNoiseInterpolation = m_fNoiseTimer / m_fNoiseInterval;
    m_fGustInterpolation = m_fGustTimer / (m_fNoiseInterval / windPeriodAdjustment);

    m_vWindVelocity = fTime * m_vGlobalWind;

    for (int i = 0; i < m_lstPointSourceWinds.m_nCount; i++)
    {
        m_lstPointSourceWinds[i].m_fTimeRemaining -= fTime;
        if (m_lstPointSourceWinds[i].m_fTimeRemaining < 0.0f)
        {
            m_lstPointSourceWinds.DelIndex(i);
            i--;
        }
    }
}

// PC 0x005F3D90
void WindManager::AddPointSourceWind(const Vector& vPosition, float fRadius,
                                    float fDuration, float fStrength)
{
    m_lstPointSourceWinds.Add(PointSourceWind(vPosition, fRadius, fDuration, fStrength));
}

void WindManager::RegisterWindyEmitter(PartEmitter* pEmitter)
{
    m_lstWindyEmitters.AddUnique(pEmitter);
}
// PC 0x005F3DE0
void WindManager::DeregisterWindyEmitter(PartEmitter* pEmitter)
{
    if (m_lstWindyEmitters.Contains(pEmitter))
    {
        m_lstWindyEmitters.Remove(pEmitter);
    }
}
