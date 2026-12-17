#ifndef CDGEOMETRY_H
#define CDGEOMETRY_H

#include "../Math3D/math3d.h"

class CCdParallelogram
{
public:
    CCdParallelogram() {}
    CCdParallelogram(Vector& vCorner, Vector& vSide1, Vector& vSide2);

    void Init(Vector& vCorner, Vector& vSide1, Vector& vSide2);
    int PointInside(const Vector& vPoint) const;
    float GetDistanceSqr(const Vector& vPoint, bool* pbInside, float* pfDistance,
                         Vector* pClosest) const;
    const Vector& GetVertex(int nIndex) const;
    void GetClosestEdge(const Vector& vPoint, int* pnStart, int* pnEnd) const;

    Vector m_vVertices[4];
};

float DistPointSeg(const Vector& vPoint, const Vector& vStart, const Vector& vEnd,
                   Vector* pClosest);
float DistSegSeg(const Vector& vStart1, const Vector& vEnd1, const Vector& vStart2,
                 const Vector& vEnd2, Vector* pClosest1, Vector* pClosest2);
float DistPointParallelogram(const Vector& vPoint, const CCdParallelogram& cParallelogram,
                             const Vector& vNormal, Vector* pClosest);
float DistSegParallelogram(const Vector& vStart, const Vector& vEnd,
                           const CCdParallelogram& cParallelogram, const Vector& vNormal,
                           Vector* pClosest1, Vector* pClosest2);

#endif
