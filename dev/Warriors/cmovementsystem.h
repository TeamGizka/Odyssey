#ifndef _CMOVEMENTSYSTEM_H_
#define _CMOVEMENTSYSTEM_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CMoveData;

///////////////////////////////////////////////////////////////////////////////
//  CMovementSystem
//
//  Moves the objects of an area: the turn and speed limits of an object and
//  the walls and creatures in its way.
///////////////////////////////////////////////////////////////////////////////

class CMovementSystem
{
public:
    CMovementSystem() { m_nReserved4 = 0; }
    // PC 0x00458190
    virtual ~CMovementSystem() {}

    void GetResultingPositionAndVelocity(const Vector& vAcceleration, const Vector& vVelocity, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime);
    void ApplyAcceleration_RK4(const Vector& vAcceleration, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime);
    float GetDegreesBetweenVectors(const Vector& vFirst, const Vector& vSecond);
    Vector ApplySpinRate(const Vector& vCurrent, const Vector& vDesired, float fDegrees);
    BOOL IsStandingStill(CMoveData& cMoveData);
    Vector FindClosestPosition(CMoveData& cMoveData, const Vector& vDesired, int& bReached);
    Vector ModifyOrientation(CMoveData& cMoveData);
    Vector ModifyVelocity(CMoveData& cMoveData);
    int MoveExplore(CMoveData& cMoveData);
    int Move(CMoveData& cMoveData);
    void ApplyAcceleration_Standard(const Vector&, const Vector&, Vector*, Vector*, float, float);
    void GetResultingPositionAndVelocity(CMoveData&, const Vector&, const Vector&, Vector*, Vector*);
    BOOL IsValidMove(CMoveData&);
    BOOL ShouldNotMoveYet(CMoveData&);

    int m_nReserved4;                       // +4, not named yet
};

#endif
