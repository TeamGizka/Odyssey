#include <math.h>

#include "cdgeometry.h"
// PC 0x005D5260
float DistPointSeg(const Vector& vPoint, const Vector& vStart, const Vector& vEnd,
                   Vector* pClosest)
{
    Vector vSegment = vEnd - vStart;
    Vector vOffset = vPoint - vStart;
    float fProjection = vOffset * vSegment;
    if (fProjection <= 0.0f)
    {
        float fDistance = vOffset * vOffset;
        if (pClosest != 0)
        {
            *pClosest = vStart;
        }
        return fDistance;
    }

    float fLength = vSegment * vSegment;
    if (fProjection >= fLength)
    {
        Vector vEndOffset = vPoint - vEnd;
        float fDistance = vEndOffset * vEndOffset;
        if (pClosest != 0)
        {
            *pClosest = vEnd;
        }
        return fDistance;
    }

    Vector vClosest = vStart + vSegment * (fProjection / fLength);
    float fDistance = (vPoint - vClosest) * (vPoint - vClosest);
    if (pClosest != 0)
    {
        *pClosest = vClosest;
    }
    return fDistance;
}
//
// PC 0x005D5430
void CCdParallelogram::Init(Vector& vCorner, Vector& vSide1, Vector& vSide2)
{
    m_vVertices[0] = vCorner;
    m_vVertices[1] = vSide1;
    m_vVertices[2] = vSide2;
    m_vVertices[3] = vCorner - vSide1 + vSide2;
}
// PC 0x005D54D0
int CCdParallelogram::PointInside(const Vector& vPoint) const
{
    Vector vEdge1 = m_vVertices[1] - m_vVertices[0];
    float fInverse1 = 1.0f / (float)sqrt(vEdge1 * vEdge1);
    Vector vAxis1(fInverse1 * vEdge1.m_fX, fInverse1 * vEdge1.m_fY, fInverse1 * vEdge1.m_fZ);
    Vector vSide = m_vVertices[3] - m_vVertices[0];
    Vector vEdge2 = vSide - vAxis1 * (vSide * vAxis1);
    float fInverse2 = 1.0f / (float)sqrt(vEdge2 * vEdge2);
    Vector vAxis2;
    vAxis2 = Vector(fInverse2 * vEdge2.m_fX, fInverse2 * vEdge2.m_fY, fInverse2 * vEdge2.m_fZ);

    Vector vOffset = vPoint - m_vVertices[0];
    float afU[4];
    float afV[4];
    afU[0] = 0.0f;
    afV[0] = 0.0f;
    float fU = vOffset * vAxis1;
    float fV = vOffset * vAxis2;
    afU[1] = (m_vVertices[1] - m_vVertices[0]) * vAxis1;
    afV[1] = (m_vVertices[1] - m_vVertices[0]) * vAxis2;
    afU[2] = (m_vVertices[2] - m_vVertices[0]) * vAxis1;
    afV[2] = (m_vVertices[2] - m_vVertices[0]) * vAxis2;
    afU[3] = (m_vVertices[3] - m_vVertices[0]) * vAxis1;
    afV[3] = (m_vVertices[3] - m_vVertices[0]) * vAxis2;

    int nSign = 0;
    for (int i = 0; i < 4; i++)
    {
        int j = (i + 1) % 4;
        float fCross = (afU[j] - afU[i]) * (fV - afV[i]) - (afV[j] - afV[i]) * (fU - afU[i]);
        if (fCross != 0.0f)
        {
            int nCurrent = fCross > 0.0f ? 1 : -1;
            if (nSign != 0 && nSign != nCurrent)
            {
                return 0;
            }
            nSign = nCurrent;
        }
    }
    return 1;
}
// PC 0x005D5760
void CCdParallelogram::GetDistanceSqr(const Vector& vPoint, bool* pbInside, float* pfDistance,
                                      Vector* pClosest) const
{
    Vector vOrigin;
    Vector vDelta;
    Vector vNext;
    Vector vNormal;
    Vector vPrevious;
    float afDistances[4];

    vDelta = vPoint - m_vVertices[0];
    afDistances[0] = vDelta * vDelta;
    vDelta = vPoint - m_vVertices[1];
    afDistances[1] = vDelta * vDelta;
    vDelta = vPoint - m_vVertices[2];
    afDistances[2] = vDelta * vDelta;
    vDelta = vPoint - m_vVertices[3];
    afDistances[3] = vDelta * vDelta;

    int nNearest = 0;
    if (afDistances[1] < afDistances[0])
    {
        nNearest = 1;
    }
    if (afDistances[2] < afDistances[nNearest])
    {
        nNearest = 2;
    }
    if (afDistances[3] < afDistances[nNearest])
    {
        nNearest = 3;
    }

    const Vector& vCorner = m_vVertices[nNearest];
    vNext = m_vVertices[(nNearest + 1) & 3] - vCorner;
    vPrevious = m_vVertices[(nNearest - 1) & 3] - vCorner;
    vDelta = vPoint - vCorner;
    vNormal = cross(vNext, vPrevious);
    vDelta -= vNormal * ((vDelta * vNormal) / (vNormal * vNormal));

    bool bInsideNext = IsCounterClockwise(vOrigin, vNext, vDelta, vNormal) >= 0;
    bool bInsidePrevious = IsCounterClockwise(vOrigin, vPrevious, vDelta, vNormal) <= 0;
    Vector vNextOffset;
    Vector vPreviousOffset;
    if (bInsideNext && bInsidePrevious)
    {
        if (pbInside != 0)
        {
            *pbInside = true;
        }
        if (pfDistance == 0 && pClosest == 0)
        {
            return;
        }
        vNextOffset = vDelta - vNext * ((vNext * vDelta) / (vNext * vNext));
        float fNextDistance = vNextOffset * vNextOffset;
        vPreviousOffset = vDelta - vPrevious * ((vPrevious * vDelta) / (vPrevious * vPrevious));
        float fPreviousDistance = vPreviousOffset * vPreviousOffset;
        if (fNextDistance < fPreviousDistance)
        {
            if (pfDistance != 0)
            {
                *pfDistance = fNextDistance;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vNextOffset;
            }
        }
        else
        {
            if (pfDistance != 0)
            {
                *pfDistance = fPreviousDistance;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vPreviousOffset;
            }
        }
        return;
    }

    if (pbInside != 0)
    {
        *pbInside = false;
    }
    if (pfDistance == 0 && pClosest == 0)
    {
        return;
    }
    if (bInsidePrevious)
    {
        float fNext = (vNext * vDelta) / (vNext * vNext);
        if (fNext > 0.0f)
        {
            vNextOffset = vDelta - vNext * fNext;
            if (pfDistance != 0)
            {
                *pfDistance = vNextOffset * vNextOffset;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vNextOffset;
            }
        }
        else
        {
            if (pfDistance != 0)
            {
                *pfDistance = vDelta * vDelta;
            }
            if (pClosest != 0)
            {
                *pClosest = vCorner;
            }
        }
    }
    else if (bInsideNext)
    {
        float fPrevious = (vPrevious * vDelta) / (vPrevious * vPrevious);
        if (fPrevious > 0.0f)
        {
            vPreviousOffset = vDelta - vPrevious * fPrevious;
            if (pfDistance != 0)
            {
                *pfDistance = vPreviousOffset * vPreviousOffset;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vPreviousOffset;
            }
        }
        else
        {
            if (pfDistance != 0)
            {
                *pfDistance = vDelta * vDelta;
            }
            if (pClosest != 0)
            {
                *pClosest = vCorner;
            }
        }
    }
    else
    {
        float fNext = (vNext * vDelta) / (vNext * vNext);
        float fPrevious = (vPrevious * vDelta) / (vPrevious * vPrevious);
        if (fNext > 0.0f)
        {
            vNextOffset = vDelta - vNext * fNext;
            if (pfDistance != 0)
            {
                *pfDistance = vNextOffset * vNextOffset;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vNextOffset;
            }
        }
        else if (fPrevious > 0.0f)
        {
            vPreviousOffset = vDelta - vPrevious * fPrevious;
            if (pfDistance != 0)
            {
                *pfDistance = vPreviousOffset * vPreviousOffset;
            }
            if (pClosest != 0)
            {
                *pClosest = vDelta + vCorner - vPreviousOffset;
            }
        }
        else
        {
            if (pfDistance != 0)
            {
                *pfDistance = vDelta * vDelta;
            }
            if (pClosest != 0)
            {
                *pClosest = vCorner;
            }
        }
    }
}

// PC 0x005D6290
const Vector& CCdParallelogram::GetVertex(int nIndex) const
{
    return m_vVertices[nIndex];
}

// PC 0x005D62A0
float DistSegSeg(const Vector& vStart1, const Vector& vEnd1, const Vector& vStart2,
                 const Vector& vEnd2, Vector* pClosest1, Vector* pClosest2)
{
    Vector vSegment1 = vEnd1 - vStart1;
    Vector vSegment2 = vEnd2 - vStart2;

    if (vSegment2.m_fX == 0.0f && vSegment2.m_fY == 0.0f && vSegment2.m_fZ == 0.0f)
    {
        float fDistance = DistPointSeg(vStart2, vStart1, vEnd1, pClosest1);
        if (pClosest2 != 0)
        {
            *pClosest2 = vStart2;
        }
        return fDistance;
    }
    if (vSegment1.m_fX == 0.0f && vSegment1.m_fY == 0.0f && vSegment1.m_fZ == 0.0f)
    {
        float fDistance = DistPointSeg(vStart1, vStart2, vEnd2, pClosest2);
        if (pClosest1 != 0)
        {
            *pClosest1 = vStart1;
        }
        return fDistance;
    }

    Vector vOffset = vStart1 - vStart2;
    float fA = vSegment1 * vSegment1;
    float fB = vSegment1 * vSegment2;
    float fC = vSegment2 * vSegment2;
    float fD = vSegment1 * vOffset;
    float fE = vSegment2 * vOffset;
    float fDeterminant = fA * fC - fB * fB;
    float fNumerator1;
    float fNumerator2;
    float fDenominator1 = fDeterminant;
    float fDenominator2 = fDeterminant;

    if (fDeterminant == 0.0f)
    {
        fNumerator1 = 0.0f;
        fNumerator2 = fE;
        fDenominator2 = fC;
    }
    else
    {
        fNumerator1 = fB * fE - fC * fD;
        fNumerator2 = fA * fE - fB * fD;
        if (fNumerator1 < 0.0f)
        {
            fNumerator1 = 0.0f;
            fNumerator2 = fE;
            fDenominator2 = fC;
        }
        else if (fNumerator1 > fDenominator1)
        {
            fNumerator1 = fDenominator1;
            fNumerator2 = fE + fB;
            fDenominator2 = fC;
        }
    }

    if (fNumerator2 < 0.0f)
    {
        fNumerator2 = 0.0f;
        fNumerator1 = -fD;
        if (fNumerator1 < 0.0f)
        {
            fNumerator1 = 0.0f;
        }
        else if (fNumerator1 > fA)
        {
            fNumerator1 = fDenominator1;
        }
        else
        {
            fDenominator1 = fA;
        }
    }
    else if (fNumerator2 > fDenominator2)
    {
        fNumerator2 = fDenominator2;
        fNumerator1 = fB - fD;
        if (fNumerator1 < 0.0f)
        {
            fNumerator1 = 0.0f;
        }
        else if (fNumerator1 > fA)
        {
            fNumerator1 = fDenominator1;
        }
        else
        {
            fDenominator1 = fA;
        }
    }

    float fPosition1 = fNumerator1 / fDenominator1;
    float fPosition2 = fNumerator2 / fDenominator2;
    Vector vDifference;
    vDifference = vOffset + fPosition1 * vSegment1 - fPosition2 * vSegment2;
    float fDistance = vDifference * vDifference;
    if (pClosest1 != 0 && pClosest2 != 0)
    {
        *pClosest1 = vStart1 + fPosition1 * vSegment1;
        *pClosest2 = vStart2 + fPosition2 * vSegment2;
    }
    return fDistance;
}
// PC 0x005D6740
float DistPointParallelogram(const Vector& vPoint, const CCdParallelogram& cParallelogram,
                             const Vector& vNormal, Vector* pClosest)
{
    float fPlane = (vPoint - cParallelogram.m_vVertices[0]) * vNormal;
    float fPlaneSqr = fPlane * fPlane / (vNormal * vNormal);
    bool bInside;
    float fDistance;

    cParallelogram.GetDistanceSqr(vPoint, &bInside, &fDistance, pClosest);
    if (bInside)
    {
        fDistance = 0.0f;
    }
    return fPlaneSqr + fDistance;
}
// PC 0x005D67D0
float DistSegParallelogram(const Vector& vStart, const Vector& vEnd,
                           const CCdParallelogram& cParallelogram, const Vector& vNormal,
                           Vector* pClosest1, Vector* pClosest2)
{
    Vector vSegClosest(0.0f, 0.0f, 0.0f);
    Vector vParClosest(0.0f, 0.0f, 0.0f);
    Vector* pSegClosest = 0;
    Vector* pParClosest = 0;

    if (pClosest1 != 0)
    {
        pSegClosest = &vParClosest;
    }
    if (pClosest2 != 0)
    {
        pParClosest = &vSegClosest;
    }

    Vector vSegment;
    vSegment = vEnd - vStart;
    float fDenominator = vSegment * vNormal;
    if (fDenominator != 0.0f)
    {
        float fT = (vStart - cParallelogram.m_vVertices[0]) * vNormal * (-1.0f / fDenominator);
        if (fT >= 0.0f && fT <= 1.0f)
        {
            vSegment = vStart + vSegment * fT;
            if (cParallelogram.PointInside(vSegment))
            {
                if (pClosest1 != 0)
                {
                    *pClosest1 = vSegment;
                }
                if (pClosest2 != 0)
                {
                    *pClosest2 = vSegment;
                }
                return 0.0f;
            }
        }
    }

    float fBest = DistPointParallelogram(vStart, cParallelogram, vNormal, pParClosest);
    Vector vBest1 = vStart;
    Vector vBest2 = vSegClosest;
    float fDistance = DistPointParallelogram(vEnd, cParallelogram, vNormal, pParClosest);
    if (fDistance < fBest)
    {
        fBest = fDistance;
        vBest1 = vEnd;
        vBest2 = vSegClosest;
    }
    for (int i = 0; i < 4; i++)
    {
        fDistance = DistSegSeg(vStart, vEnd, cParallelogram.m_vVertices[i],
                               cParallelogram.m_vVertices[(i + 1) & 3], pSegClosest, pParClosest);
        if (fDistance < fBest)
        {
            fBest = fDistance;
            vBest1 = vParClosest;
            vBest2 = vSegClosest;
        }
    }
    if (pClosest1 != 0)
    {
        *pClosest1 = vBest1;
    }
    if (pClosest2 != 0)
    {
        *pClosest2 = vBest2;
    }
    return fBest;
}
