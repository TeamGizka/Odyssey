#include "aurwindmanager.h"
#include "auremitter.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define WIND_TWO_PI 6.2831855f

extern const int oldwind = 0;
// INFERRED: the executable keeps an unread 5.0 here; the wave of the wind divides by it (0.2 and 0.04).
// DEBT: the name.
const float WIND_WAVE_LENGTH = 5.0f;

static float windPeriodAdjustment = 1.0f;
static float windWaveModulator = 1.0f;

static float gustWave(float fSine)
{
    double fWave = (fSine + 1.0f) * 0.5f;
    return (float)fWave;
}

// PC 0x005F3EF0
WindManager::WindManager() : m_lstWindyEmitters(0)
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
WindManager::WindManager(const Vector& vWind, float fMaximumDeviation, float fVariation, float fNoiseInterval) : m_lstWindyEmitters(0)
{
    m_vGlobalWind = vWind;
    Vector vFlat(vWind.m_fX, vWind.m_fY, 0.0f);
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
    Vector vFlat(vWind.m_fX, vWind.m_fY, 0.0f);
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
    if (pGlobalWind->m_fX == 0.0f && pGlobalWind->m_fY == 0.0f &&
        pGlobalWind->m_fZ == 0.0f)
    {
        return *pGlobalWind;
    }

    static Vector vWind(0.0f, 0.0f, 0.0f);

    float fDistance = m_vWindDirection * vPosition;
    bool bCalm = false;
    float fPhase;
    if (bFlat && pGlobalWind->m_fX * pGlobalWind->m_fX < 1.0f &&
        m_vGlobalWind.m_fY * m_vGlobalWind.m_fY < 1.0f)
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

    float fSine = sineLUT((fPhase - (int)fPhase - m_fGustInterpolation) * WIND_TWO_PI);
    float fWave = gustWave(fSine);

    vWind = *pGlobalWind;
    vWind.m_fZ *= (0.25f + gustWave(fSine));
    vWind.m_fX *= gustWave(fSine) * windWaveModulator + 0.25f;
    vWind.m_fY *= gustWave(fSine) * windWaveModulator + 0.25f;

    if (bFlat)
    {
        vWind.m_fZ = 0.0f;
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
    float fX = vWind.m_fX * fCos - vWind.m_fY * fSin;
    float fY = vWind.m_fX * fSin + vWind.m_fY * fCos;
    vWind.m_fY = fY;
    vWind.m_fX = fX;
    return vWind;
}

// PC 0x005F3D70
Vector WindManager::GetGlobalPointWind(const Vector& vPosition, float)
{
    return pointSourceWindVector(vPosition);
}

// PC 0x005F3860
Vector WindManager::pointSourceWindVector(const Vector& vPosition)
{
    float fDistance;
    Vector vResult(0.0f, 0.0f, 0.0f);
    Vector vOffset(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < m_lstPointSourceWinds.m_nCount; i++)
    {
        vOffset = vPosition - m_lstPointSourceWinds[i].m_vPosition;
        fDistance = AbsoluteValue(vOffset.m_fX);

        if (AbsoluteValue(vOffset.m_fY) > fDistance)
        {
            fDistance = AbsoluteValue(vOffset.m_fY);
        }

        if (AbsoluteValue(vOffset.m_fZ) > fDistance)
        {
            fDistance = AbsoluteValue(vOffset.m_fZ);
        }

        if (fDistance < m_lstPointSourceWinds[i].m_fParameter0)
        {
            vResult += ((m_lstPointSourceWinds[i].m_fParameter0 - fDistance) /
                        m_lstPointSourceWinds[i].m_fParameter0 *
                        m_lstPointSourceWinds[i].m_fParameter2) *
                       normalize(vOffset);
        }
    }

    return vResult;
}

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
void WindManager::AddPointSourceWind(const Vector& vPosition, float fParameter0,
                                    float fParameter1, float fParameter2)
{
    m_lstPointSourceWinds.Add(PointSourceWind(vPosition, fParameter0, fParameter1, fParameter2));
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
