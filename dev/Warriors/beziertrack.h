#ifndef _BEZIERTRACK_H_
#define _BEZIERTRACK_H_

#include "../Math3D/math3d.h"

#define BEZIERTRACK_MAX_CURVES      8

// The points of a curve
#define BEZIERCURVE_START           0
#define BEZIERCURVE_START_CONTROL   1
#define BEZIERCURVE_END_CONTROL     2
#define BEZIERCURVE_END             3
#define BEZIERCURVE_NUM_POINTS      4

///////////////////////////////////////////////////////////////////////////////
//  CBezierTrack
//
//  A camera track of bezier curves (452 bytes).
///////////////////////////////////////////////////////////////////////////////

class CBezierTrack
{
public:
    CBezierTrack();

    void AddCurve(Vector& vStart, Vector& vStartControl, Vector& vEndControl, Vector& vEnd);
    void SetCurrentCurve(int nCurve);
    void BezierGetPointOnCurve(int nCurve, float fPosition, Vector* pPoint);
    void ProjectPointToTrackLine(Vector& vPoint, Vector& vProjected);
    void ProjectPointToCurve(Vector& vPoint, Vector& vProjected, BOOL bSearchCurves);
    void ComputeTrackDirection();
    void Clean();

    Vector m_vCurves[BEZIERTRACK_MAX_CURVES][BEZIERCURVE_NUM_POINTS];   // +0
    BOOL m_bStationary;                     // +384, not named yet
    int m_nTargetType;                     // +388, not named yet
    Vector m_vTrackDirection;               // +392, from the first point to the last
    Vector m_vCurveDirection;               // +404, of the current curve
    int m_nNumCurves;                       // +416
    int m_nCurrentCurve;                    // +420
    float m_fCurveLength;                   // +424
    float m_fCurvePosition;                 // +428
    float m_fTargetDistance;                   // +432, not named yet
    float m_fTargetDistanceMin;                   // +436, not named yet
    Vector m_vPathOffset;                  // +440, not named yet
};

#endif
