///////////////////////////////////////////////////////////////////////////////
//  beziertrack.cpp
//
//  A track of bezier curves a camera follows.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "beziertrack.h"
#include "../Aurora/cdgeometry.h"

// PC 0x00404860
void CBezierTrack::ComputeTrackDirection()
{
    m_vTrackDirection = normalize(m_vCurves[m_nNumCurves - 1][BEZIERCURVE_END] - m_vCurves[0][BEZIERCURVE_START]);
}

// PC 0x00404D30
CBezierTrack::CBezierTrack()
{
    m_fCurvePosition = 0.0f;
    m_fCurveLength = 0.0f;
    m_nNumCurves = 0;
    m_nCurrentCurve = 0;
    m_bStationary = TRUE;
    m_nTargetType = 0;
    m_fTargetDistance = 4.0f;
    m_fTargetDistanceMin = 0.5f;
}

void CBezierTrack::Clean()
{
    m_fCurvePosition = 0.0f;
    m_fCurveLength = 0.0f;
    m_nNumCurves = 0;
    m_nCurrentCurve = 0;
    m_bStationary = TRUE;
    m_nTargetType = 0;
    m_fTargetDistance = 4.0f;
    m_fTargetDistanceMin = 0.5f;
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

// PC 0x004048C0
void CBezierTrack::AddCurve(Vector& vStart, Vector& vStartControl, Vector& vEndControl, Vector& vEnd)
{
    if (m_nNumCurves >= BEZIERTRACK_MAX_CURVES)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CBezierTrack::AddCurve() - No Curves Left.");
        return;
    }
    m_vCurves[m_nNumCurves][BEZIERCURVE_START] = vStart;
    m_vCurves[m_nNumCurves][BEZIERCURVE_START_CONTROL] = vStartControl;
    m_vCurves[m_nNumCurves][BEZIERCURVE_END_CONTROL] = vEndControl;
    m_vCurves[m_nNumCurves][BEZIERCURVE_END] = vEnd;
    m_nNumCurves++;
    ComputeTrackDirection();
}

// PC 0x00404980
void CBezierTrack::SetCurrentCurve(int nCurve)
{
    if (nCurve >= 0 && nCurve < m_nNumCurves)
    {
        m_nCurrentCurve = nCurve;
        m_fCurvePosition = 0.0f;
        m_vCurveDirection = m_vCurves[nCurve][BEZIERCURVE_END] - m_vCurves[nCurve][BEZIERCURVE_START];
        m_fCurveLength = magnitude(m_vCurveDirection);
        m_vCurveDirection /= m_fCurveLength;
    }
}

// PC 0x00404A10
void CBezierTrack::BezierGetPointOnCurve(int nCurve, float fPosition, Vector* pPoint)
{
    float fT = fPosition > 1.0f ? 1.0f : fPosition;
    float fS = 1.0f - fT;
    float fStart = fS * fS * fS;
    float fStartControl = 3.0f * fT * fS * fS;
    float fEndControl = 3.0f * fT * fT * fS;
    float fEnd = fT * fT * fT;
    Vector* pCurve = m_vCurves[nCurve];
    pPoint->m_fX = fStart * pCurve[BEZIERCURVE_START].m_fX + fStartControl * pCurve[BEZIERCURVE_START_CONTROL].m_fX + fEndControl * pCurve[BEZIERCURVE_END_CONTROL].m_fX + fEnd * pCurve[BEZIERCURVE_END].m_fX;
    pPoint->m_fY = fStart * pCurve[BEZIERCURVE_START].m_fY + fStartControl * pCurve[BEZIERCURVE_START_CONTROL].m_fY + fEndControl * pCurve[BEZIERCURVE_END_CONTROL].m_fY + fEnd * pCurve[BEZIERCURVE_END].m_fY;
    pPoint->m_fZ = fStart * pCurve[BEZIERCURVE_START].m_fZ + fStartControl * pCurve[BEZIERCURVE_START_CONTROL].m_fZ + fEndControl * pCurve[BEZIERCURVE_END_CONTROL].m_fZ + fEnd * pCurve[BEZIERCURVE_END].m_fZ;
}

// PC 0x00404AD0
void CBezierTrack::ProjectPointToTrackLine(Vector& vPoint, Vector& vProjected)
{
    DistPointSeg(vPoint, m_vCurves[0][BEZIERCURVE_START], m_vCurves[m_nNumCurves - 1][BEZIERCURVE_END], &vProjected);
}

// PC 0x00404B00
void CBezierTrack::ProjectPointToCurve(Vector& vPoint, Vector& vProjected, BOOL bSearchCurves)
{
    Vector vDelta;
    Vector vOnCurve;
    Vector vStart;
    Vector vEnd;
    BOOL bDone = FALSE;

    while (!bDone)
    {
        vStart = m_vCurves[m_nCurrentCurve][BEZIERCURVE_START];
        vEnd = m_vCurves[m_nCurrentCurve][BEZIERCURVE_END];
        DistPointSeg(vPoint, vStart, vEnd, &vProjected);
        if (equal(vProjected, vStart))
        {
            if (m_nCurrentCurve > 0)
            {
                m_nCurrentCurve--;
                bDone = !bSearchCurves;
            }
            else
            {
                bDone = TRUE;
            }
        }
        else if (equal(vProjected, vEnd))
        {
            if (m_nCurrentCurve < m_nNumCurves - 1)
            {
                m_nCurrentCurve++;
                bDone = !bSearchCurves;
            }
            else
            {
                bDone = TRUE;
            }
        }
        else
        {
            bDone = TRUE;
        }
    }

    SetCurrentCurve(m_nCurrentCurve);
    vStart = m_vCurves[m_nCurrentCurve][BEZIERCURVE_START];
    vEnd = m_vCurves[m_nCurrentCurve][BEZIERCURVE_END];
    DistPointSeg(vPoint, vStart, vEnd, &vOnCurve);
    vDelta = vOnCurve - vStart;
    if (m_fCurveLength <= 0.0f)
    {
        m_fCurvePosition = 0.0f;
    }
    else
    {
        m_fCurvePosition = magnitude(vDelta) / m_fCurveLength;
    }
    BezierGetPointOnCurve(m_nCurrentCurve, m_fCurvePosition, &vProjected);
}
