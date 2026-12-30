#include <math.h>
#include "AnimationWeight.h"
#include "../Shared/Logging.h"

namespace Animation
{

static float s_fCurveTolerance = 1.0f / 30.0f;

// PC 0x008150F0
AnimationWeight::AnimationWeight()
{
    m_fWeight = 0.0f;
    m_eWeightType = WEIGHT_TYPE_CONSTANT;
}

// PC 0x00815100
void AnimationWeight::SetWeight(float a_fWeight)
{
    m_eWeightType = WEIGHT_TYPE_CONSTANT;
    m_fWeight = a_fWeight;
}

// PC 0x00815110
void AnimationWeight::SetWeightCurve(const BlendWeightCurvePoint* a_pCurve, bool a_bInverted)
{
    m_fTime = 0.0f;
    m_fCurveStart = 0.0f;
    m_eWeightType = WEIGHT_TYPE_CURVE;
    m_pCurve = a_pCurve;
    m_bInverted = a_bInverted;
}

// PC 0x00815130
void AnimationWeight::SetWeightLinear(float a_fWeight, float a_fRate)
{
    if (a_fWeight == m_fWeight)
    {
        SetWeight(a_fWeight);
    }
    else
    {
        m_eWeightType = WEIGHT_TYPE_LINEAR;
        m_fTime = 0.0f;
        m_fStartWeight = m_fWeight;
        m_fEndWeight = a_fWeight;
        m_fRate = a_fRate / fabsf(m_fEndWeight - m_fStartWeight);
    }
}

// PC 0x00815190
void AnimationWeight::SetWeightSmooth(float a_fWeight, float a_fRate)
{
    if (a_fWeight != m_fWeight)
    {
        m_eWeightType = WEIGHT_TYPE_SMOOTH;
        m_fTime = 0.0f;
        m_fStartWeight = m_fWeight;
        m_fEndWeight = a_fWeight;
        m_fRate = a_fRate / fabsf(m_fEndWeight - m_fStartWeight);
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x008151F0
float AnimationWeight::Update(float a_fDeltaTime)
{
    if (m_eWeightType == WEIGHT_TYPE_CONSTANT)
    {
        return m_fWeight;
    }
    m_fTime += a_fDeltaTime;
    if (m_eWeightType == WEIGHT_TYPE_LINEAR || m_eWeightType == WEIGHT_TYPE_SMOOTH)
    {
        float fProgress = m_fTime * m_fRate;
        if (fProgress <= 0.0f)
        {
            return m_fWeight;
        }
        if (fProgress >= 1.0f)
        {
            SetWeight(m_fEndWeight);
        }
        else
        {
            if (m_eWeightType == WEIGHT_TYPE_SMOOTH)
            {
                fProgress = fProgress * fProgress * (3.0 - 2.0 * fProgress);
            }
            m_fWeight = fProgress * m_fEndWeight + (1.0f - fProgress) * m_fStartWeight;
        }
    }
    else if (m_eWeightType == WEIGHT_TYPE_CURVE)
    {
        if (m_fTime > 0.0f)
        {
            const BlendWeightCurvePoint& kEnd = m_pCurve[CURVE_POINT_COUNT - 1];
            if (kEnd.m_fTime <= m_fTime)
            {
                if (m_bInverted)
                {
                    SetWeight(1.0f - kEnd.m_fWeight);
                }
                else
                {
                    SetWeight(kEnd.m_fWeight);
                }
                return m_fWeight;
            }
            float fT = m_fCurveStart;
            float fLowT = fT;
            float fHighT = 1.0f;
            float fLowTime = m_fTime - a_fDeltaTime;
            float fHighTime = kEnd.m_fTime;
            float fError = a_fDeltaTime;
            while (fabsf(fError) > s_fCurveTolerance)
            {
                float fFraction = (m_fTime - fLowTime) / (fHighTime - fLowTime);
                fT = fFraction * fHighT + (1.0f - fFraction) * fLowT;
                float fCurveTime = (1.0f - fT) * (1.0f - fT) * (1.0f - fT) * m_pCurve[0].m_fTime
                    + 3.0 * fT * (1.0f - fT) * (1.0f - fT) * m_pCurve[1].m_fTime
                    + 3.0 * fT * fT * (1.0f - fT) * m_pCurve[2].m_fTime
                    + fT * fT * fT * m_pCurve[3].m_fTime;
                fError = m_fTime - fCurveTime;
                if (fError > 0.0f)
                {
                    fLowT = fT;
                    fLowTime = fCurveTime;
                }
                else
                {
                    fHighT = fT;
                    fHighTime = fCurveTime;
                }
            }
            m_fWeight = (1.0f - fT) * (1.0f - fT) * (1.0f - fT) * m_pCurve[0].m_fWeight
                + 3.0 * fT * (1.0f - fT) * (1.0f - fT) * m_pCurve[1].m_fWeight
                + 3.0 * fT * fT * (1.0f - fT) * m_pCurve[2].m_fWeight
                + fT * fT * fT * m_pCurve[3].m_fWeight;
            if (m_bInverted)
            {
                m_fWeight = 1.0f - m_fWeight;
            }
        }
    }
    else
    {
        EC_LOG(EC::LogType_Error, L"Unknown blend weight type: %d ", m_eWeightType);
    }
    return m_fWeight;
}

}
