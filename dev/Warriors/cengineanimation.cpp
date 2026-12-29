///////////////////////////////////////////////////////////////////////////////
//  cengineanimation.cpp
//
//  Blends of a value of the current area's scene over a game time.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "worldtimer.h"
#include "cengineanimation.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"

// PC 0x00454310
CEngineAnimation::CEngineAnimation(int nBlendType, float fTime)
{
    m_nBlendType = nBlendType;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&m_nStartCalendarDay, &m_nStartTimeOfDay);
    unsigned long nCalendarDay = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(fTime);
    unsigned long nTimeOfDay = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(fTime);
    g_pAppBase->GetWorldTimer()->AddWorldTimes(m_nStartCalendarDay, m_nStartTimeOfDay, nCalendarDay, nTimeOfDay,
                                             &m_nEndCalendarDay, &m_nEndTimeOfDay);
    m_bFinished = FALSE;
}

// PC 0x004543A0
CEngineAnimation::~CEngineAnimation()
{
}

// PC 0x00455CE0
void CEngineAnimation::AddToCurrentArea()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();

    for (int i = 0; i < pArea->m_lEngineAnimations.num; i++)
    {
        CEngineAnimation* pAnimation = pArea->m_lEngineAnimations[i];
        if (pAnimation->m_nType == m_nType)
        {
            pArea->m_lEngineAnimations.DelIndex(i);
            delete pAnimation;
        }
    }
    pArea->m_lEngineAnimations.Add(this);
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

// PC 0x004543B0
float CAnimateFloat::GetTheFloat()
{
    float fValue1;
    float fValue2;
    float fValue3;
    float fValue4;

    switch (m_nType)
    {
    case ENGINEANIMATION_TYPE_ACCUMULATION_RATIO:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetAccumulationRatio();
    case ENGINEANIMATION_TYPE_FOG_NEAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue1, fValue2);
        return fValue1;
    case ENGINEANIMATION_TYPE_FOG_FAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue1, fValue2);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_FRESNEL:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanFresnel();
    case ENGINEANIMATION_TYPE_OCEAN_HEIGHT:
        return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanPlaneHeight();
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        return fValue4;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        return fValue4;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        return fValue4;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        return fValue4;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        return fValue1;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        return fValue2;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        return fValue3;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        return fValue4;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&fValue1, &fValue2, &fValue3, &fValue4);
        return fValue4;
    default:
        EXOWARNING(FALSE, "Possible invalid Float Identifier in CAnimateFloat!");
        return 0.0f;
    }
}

// PC 0x00455BB0
CAnimateFloat::CAnimateFloat(unsigned short nType, float fNewValue, float fTime, int nBlendType)
    : CEngineAnimation(nBlendType, fTime)
{
    m_nType = nType;
    m_fCurrentValue = m_fStartValue = GetTheFloat();
    m_fEndValue = fNewValue;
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

// PC 0x004549F0
void CAnimateFloat::SetTheFloat(float fValue)
{
    float fValue1;
    float fValue2;
    float fValue3;
    float fValue4;

    switch (m_nType)
    {
    case ENGINEANIMATION_TYPE_ACCUMULATION_RATIO:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetAccumulationRatio(fValue);
        break;
    case ENGINEANIMATION_TYPE_FOG_NEAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue1, fValue2);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogRange(fValue, fValue2);
        break;
    case ENGINEANIMATION_TYPE_FOG_FAR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fValue1, fValue2);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogRange(fValue1, fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_FRESNEL:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanFresnel(fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_HEIGHT:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanPlaneHeight(fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveHeights(fValue, fValue2, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveHeights(fValue1, fValue, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveHeights(fValue1, fValue2, fValue, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveHeights(fValue1, fValue2, fValue3, fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveOffsets(fValue, fValue2, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveOffsets(fValue1, fValue, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveOffsets(fValue1, fValue2, fValue, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveOffsets(fValue1, fValue2, fValue3, fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveFreqs(fValue, fValue2, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveFreqs(fValue1, fValue, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveFreqs(fValue1, fValue2, fValue, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveFreqs(fValue1, fValue2, fValue3, fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirX(fValue, fValue2, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirX(fValue1, fValue, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirX(fValue1, fValue2, fValue, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirX(fValue1, fValue2, fValue3, fValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirY(fValue, fValue2, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirY(fValue1, fValue, fValue3, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirY(fValue1, fValue2, fValue, fValue4);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fValue1, fValue2, fValue3, fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirY(fValue1, fValue2, fValue3, fValue);
        break;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&fValue1, &fValue2, &fValue3, &fValue4);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetPixelFlareThreshhold(fValue1, fValue2, fValue3, fValue);
        break;
    default:
        EXOWARNING(m_nType <= ENGINEANIMATION_TYPE_OCEAN_HEIGHT, "Possible invalid Float Identifier in CAnimateFloat!");
        break;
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

// PC 0x004554B0
float CAnimateFloat::DoInterpolation()
{
    float fStart = GetStartValue();
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nTotalCalendarDay;
    unsigned long nTotalTimeOfDay;
    unsigned long nPassedCalendarDay;
    unsigned long nPassedTimeOfDay;
    float fRatio;

    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nStartCalendarDay, m_nStartTimeOfDay,
                                                  &nPassedCalendarDay, &nPassedTimeOfDay);
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(m_nEndCalendarDay, m_nEndTimeOfDay, m_nStartCalendarDay, m_nStartTimeOfDay,
                                                  &nTotalCalendarDay, &nTotalTimeOfDay);
    unsigned long nTotalTime = nTotalCalendarDay * g_pAppBase->GetWorldTimer()->m_nMillisecondsPerDay + nTotalTimeOfDay;
    if (nTotalTime == 0 ||
        (fRatio = (float)(nPassedCalendarDay * g_pAppBase->GetWorldTimer()->m_nMillisecondsPerDay + nPassedTimeOfDay) / (float)nTotalTime) >= 1.0f)
    {
        fRatio = 1.0f;
        m_bFinished = TRUE;
    }
    switch (m_nBlendType)
    {
    case ENGINEANIMATION_BLEND_LINEAR:
        break;
    case ENGINEANIMATION_BLEND_SQUARE:
        fRatio = fRatio * fRatio;
        break;
    case ENGINEANIMATION_BLEND_SQUARE_ROOT:
        fRatio = sqrtf(fRatio);
        break;
    case ENGINEANIMATION_BLEND_SINE:
        fRatio = (sinf(fRatio * PI - PI / 2.0f) + 1.0f) * 0.5f;
        break;
    default:
        EXOWARNING(m_nBlendType <= ENGINEANIMATION_BLEND_SINE, "Invalid Blendtype in DoInterpolation()");
        break;
    }
    float fValue = fStart + (GetEndValue() - GetStartValue()) * fRatio;
    m_fCurrentValue = fValue;
    SetTheFloat(fValue);
    return m_fCurrentValue;
}

// PC 0x00455640
void CAnimateFloat::Update()
{
    DoInterpolation();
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

// PC 0x00455650
Vector CAnimateVector::GetTheVector()
{
    Vector vValue(0.0f, 0.0f, 0.0f);
    float fMaxScale;

    switch (m_nType)
    {
    case ENGINEANIMATION_TYPE_FOG_COLOUR:
        vValue = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogColor();
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanClip(vValue.m_fX, vValue.m_fY);
        break;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vValue.m_fX, &vValue.m_fY, &vValue.m_fZ, &fMaxScale);
        break;
    case ENGINEANIMATION_TYPE_WIND_DIRECTION:
        vValue = AurGetGlobalWind();
        break;
    case ENGINEANIMATION_TYPE_WIND_VARIATION:
        vValue = AurGetGlobalWindVariation();
        break;
    default:
        EXOWARNING(FALSE, "Possible invalid Float Identifier in CAnimateVector!");
        break;
    }
    return vValue;
}

// PC 0x00455C20
CAnimateVector::CAnimateVector(unsigned short nType, Vector& vNewValue, float fTime, int nBlendType)
    : CEngineAnimation(nBlendType, fTime)
{
    m_nType = nType;
    m_vCurrentValue = m_vStartValue = GetTheVector();
    m_vEndValue = vNewValue;
}

//
//
//
//

// PC 0x004557B0
void CAnimateVector::SetTheVector(Vector& vValue)
{
    Vector vCurrent(0.0f, 0.0f, 0.0f);
    float fMaxScale;

    switch (m_nType)
    {
    case ENGINEANIMATION_TYPE_FOG_COLOUR:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogColor(vValue);
        break;
    case ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanClip(vValue.m_fX, vValue.m_fY);
        break;
    case ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD:
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vCurrent.m_fX, &vCurrent.m_fY, &vCurrent.m_fZ, &fMaxScale);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetPixelFlareThreshhold(vValue.m_fX, vValue.m_fY, vValue.m_fZ, fMaxScale);
        break;
    case ENGINEANIMATION_TYPE_WIND_DIRECTION:
        AurSetGlobalWind(vValue);
        break;
    case ENGINEANIMATION_TYPE_WIND_VARIATION:
        AurSetGlobalWindVariation(vValue.m_fX, vValue.m_fY);
        break;
    default:
        EXOWARNING(FALSE, "Possible invalid Float Identifier in CAnimateVector!");
        break;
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

// PC 0x00455930
Vector CAnimateVector::DoInterpolation()
{
    Vector vValue = GetStartValue();
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nTotalCalendarDay;
    unsigned long nTotalTimeOfDay;
    unsigned long nPassedCalendarDay;
    unsigned long nPassedTimeOfDay;
    float fRatio;

    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nStartCalendarDay, m_nStartTimeOfDay,
                                                  &nPassedCalendarDay, &nPassedTimeOfDay);
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(m_nEndCalendarDay, m_nEndTimeOfDay, m_nStartCalendarDay, m_nStartTimeOfDay,
                                                  &nTotalCalendarDay, &nTotalTimeOfDay);
    unsigned long nTotalTime = nTotalCalendarDay * g_pAppBase->GetWorldTimer()->m_nMillisecondsPerDay + nTotalTimeOfDay;
    if (nTotalTime == 0 ||
        (fRatio = (float)(nPassedCalendarDay * g_pAppBase->GetWorldTimer()->m_nMillisecondsPerDay + nPassedTimeOfDay) / (float)nTotalTime) >= 1.0f)
    {
        fRatio = 1.0f;
        m_bFinished = TRUE;
    }
    switch (m_nBlendType)
    {
    case ENGINEANIMATION_BLEND_LINEAR:
        break;
    case ENGINEANIMATION_BLEND_SQUARE:
        fRatio = fRatio * fRatio;
        break;
    case ENGINEANIMATION_BLEND_SQUARE_ROOT:
        fRatio = sqrtf(fRatio);
        break;
    case ENGINEANIMATION_BLEND_SINE:
        fRatio = (sinf(fRatio * PI - PI / 2.0f) + 1.0f) * 0.5f;
        break;
    default:
        EXOWARNING(m_nBlendType <= ENGINEANIMATION_BLEND_SINE, "Invalid Blendtype in DoInterpolation()");
        break;
    }
    vValue.m_fX += (GetEndValue().m_fX - GetStartValue().m_fX) * fRatio;
    vValue.m_fY += (GetEndValue().m_fY - GetStartValue().m_fY) * fRatio;
    vValue.m_fZ += (GetEndValue().m_fZ - GetStartValue().m_fZ) * fRatio;
    m_vCurrentValue = vValue;
    SetTheVector(m_vCurrentValue);
    return m_vCurrentValue;
}

// PC 0x00455BA0
void CAnimateVector::Update()
{
    DoInterpolation();
}

char* AnimateVector(char* sArguments)
{
    static bool bFogStarted = false;
    int nType;
    Vector vNewValue(0.0f, 0.0f, 0.0f);
    float fTime;
    int nBlendType;

    if (!bFogStarted)
    {
        bFogStarted = true;
        Vector vFogColor(0.2f, 0.2f, 0.2f);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogColor(vFogColor);
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFog(TRUE);
    }

    int nCount = sscanf(sArguments, "%d %f %f %f %f %d", &nType, &vNewValue.m_fX, &vNewValue.m_fY, &vNewValue.m_fZ, &fTime, &nBlendType);
    if (nCount != 5 && nCount != 6)
    {
        return "Usage: AnimateVector <whichone> <x> <y> <z> <time> [blendtype]";
    }
    if (nCount == 5)
    {
        nBlendType = ENGINEANIMATION_BLEND_LINEAR;
    }
    CAnimateVector* pAnimation = new CAnimateVector(nType, vNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return "ok";
}

char* AnimateFloat(char* sArguments)
{
    int nType;
    float fNewValue;
    float fTime;
    int nBlendType;

    int nCount = sscanf(sArguments, "%d %f %f %d", &nType, &fNewValue, &fTime, &nBlendType);
    if (nCount != 3 && nCount != 4)
    {
        return "Usage: AnimateFloat <whichone> <x> <time> [blendtype]";
    }
    if (nCount == 3)
    {
        nBlendType = ENGINEANIMATION_BLEND_LINEAR;
    }
    CAnimateFloat* pAnimation = new CAnimateFloat(nType, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return "ok";
}
