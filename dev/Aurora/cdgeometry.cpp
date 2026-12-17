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
    Vector vAxis2(fInverse2 * vEdge2.m_fX, fInverse2 * vEdge2.m_fY, fInverse2 * vEdge2.m_fZ);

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
// PC 0x005D6290
const Vector& CCdParallelogram::GetVertex(int nIndex) const
{
    return m_vVertices[nIndex];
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

    Vector vSegment = vEnd - vStart;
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
