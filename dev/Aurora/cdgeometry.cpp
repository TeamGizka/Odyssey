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
        float fDistance = (vPoint - vEnd) * (vPoint - vEnd);
        if (pClosest != 0)
        {
            *pClosest = vEnd;
        }
        return fDistance;
    }

    fProjection /= fLength;
    Vector vClosest = vStart + vSegment * fProjection;
    float fDistance = (vPoint - vClosest) * (vPoint - vClosest);
    if (pClosest != 0)
    {
        *pClosest = vClosest;
    }
    return fDistance;
}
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
    const Vector& vCorner = m_vVertices[0];
    Vector vEdge1 = m_vVertices[1] - vCorner;
    float fLength1 = (float)sqrt(vEdge1 * vEdge1);
    Vector vAxis1;
    vAxis1.m_fX = vEdge1.m_fX / fLength1;
    vAxis1.m_fY = vEdge1.m_fY / fLength1;
    vAxis1.m_fZ = vEdge1.m_fZ / fLength1;
    Vector vSide = m_vVertices[3] - vCorner;
    float fDot = vSide * vAxis1;
    Vector vEdge2;
    vEdge2.m_fX = vSide.m_fX - fDot * vAxis1.m_fX;
    vEdge2.m_fY = vSide.m_fY - fDot * vAxis1.m_fY;
    vEdge2.m_fZ = vSide.m_fZ - fDot * vAxis1.m_fZ;
    float fInverse2 = 1.0f / (float)sqrt(vEdge2 * vEdge2);
    Vector vAxis2(vEdge2.m_fX * fInverse2, vEdge2.m_fY * fInverse2, vEdge2.m_fZ * fInverse2);
    float afU[4];
    float afV[4];
    afU[0] = 0.0f;
    afV[0] = 0.0f;
    float fU = (vPoint.m_fX - vCorner.m_fX) * vAxis1.m_fX + (vPoint.m_fY - vCorner.m_fY) * vAxis1.m_fY + (vPoint.m_fZ - vCorner.m_fZ) * vAxis1.m_fZ;
    float fV = (vPoint.m_fX - vCorner.m_fX) * vAxis2.m_fX + (vPoint.m_fY - vCorner.m_fY) * vAxis2.m_fY + (vPoint.m_fZ - vCorner.m_fZ) * vAxis2.m_fZ;
    for (int nVertex = 1; nVertex < 4; nVertex++)
    {
        afU[nVertex] = (m_vVertices[nVertex].m_fX - vCorner.m_fX) * vAxis1.m_fX + (m_vVertices[nVertex].m_fY - vCorner.m_fY) * vAxis1.m_fY + (m_vVertices[nVertex].m_fZ - vCorner.m_fZ) * vAxis1.m_fZ;
        afV[nVertex] = (m_vVertices[nVertex].m_fX - vCorner.m_fX) * vAxis2.m_fX + (m_vVertices[nVertex].m_fY - vCorner.m_fY) * vAxis2.m_fY + (m_vVertices[nVertex].m_fZ - vCorner.m_fZ) * vAxis2.m_fZ;
    }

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
    Vector vClosest;
    Vector vDelta;
    Vector vNext;
    Vector vPrevious;
    Vector vNormal;
    Vector vOrigin;
    float afDistances[4];

    int i;
    for (i = 0; i < 4; i++)
    {
        vDelta = vPoint - m_vVertices[i];
        afDistances[i] = vDelta * vDelta;
    }

    int nNearest = 0;
    for (i = 1; i < 4; i++)
    {
        if (afDistances[i] < afDistances[nNearest])
        {
            nNearest = i;
        }
    }

    const Vector& vCorner = m_vVertices[nNearest];
    vNext = m_vVertices[(nNearest + 1) & 3] - vCorner;
    vPrevious = m_vVertices[(nNearest - 1) & 3] - vCorner;
    vDelta = vPoint - vCorner;
    vNormal = cross(vNext, vPrevious);
    vDelta -= vDelta * vNormal / (vNormal * vNormal) * vNormal;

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
        vNextOffset = vDelta - vNext * vDelta / (vNext * vNext) * vNext;
        float fNextDistance = vNextOffset * vNextOffset;
        vPreviousOffset = vDelta - vPrevious * vDelta / (vPrevious * vPrevious) * vPrevious;
        float fPreviousDistance = vPreviousOffset * vPreviousOffset;
        if (fNextDistance < fPreviousDistance)
        {
            if (pfDistance != 0)
            {
                *pfDistance = fNextDistance;
            }
            if (pClosest != 0)
            {
                vClosest = vDelta + vCorner - vNextOffset;
                *pClosest = vClosest;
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
                vClosest = vDelta + vCorner - vPreviousOffset;
                *pClosest = vClosest;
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
                vClosest = vDelta + vCorner - vNextOffset;
                *pClosest = vClosest;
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
                vClosest = vDelta + vCorner - vPreviousOffset;
                *pClosest = vClosest;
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
                vClosest = vDelta + vCorner - vNextOffset;
                *pClosest = vClosest;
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
                vClosest = vDelta + vCorner - vPreviousOffset;
                *pClosest = vClosest;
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
    Vector vDifference;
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
    Vector vSegment;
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

    vSegment = vEnd - vStart;
    float fDenominator = vSegment * vNormal;
    if (fDenominator != 0.0f)
    {
        float fPlane = (vStart - cParallelogram.m_vVertices[0]) * vNormal;
        float fT = fPlane * (-1.0f / fDenominator);
        if (0.0f <= fT && fT <= 1.0f)
        {
            Vector vPoint;
            vPoint = vStart + vSegment * fT;
            if (cParallelogram.PointInside(vPoint))
            {
                if (pClosest1 != 0)
                {
                    *pClosest1 = vPoint;
                }
                if (pClosest2 != 0)
                {
                    *pClosest2 = vPoint;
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
