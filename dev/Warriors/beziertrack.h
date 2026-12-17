#ifndef _BEZIERTRACK_H_
#define _BEZIERTRACK_H_

class Vector;

///////////////////////////////////////////////////////////////////////////////
//  CBezierTrack
//
//  A camera track of bezier curves: the declaration the interface needs.
///////////////////////////////////////////////////////////////////////////////

class CBezierTrack
{
public:
    void BezierGetPointOnCurve(int nCurve, float fPosition, Vector* pPoint);
};

#endif
