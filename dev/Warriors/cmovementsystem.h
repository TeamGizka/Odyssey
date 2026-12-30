#ifndef _CMOVEMENTSYSTEM_H_
#define _CMOVEMENTSYSTEM_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CMoveData;

//
//
//
//
//
//

class CMovementSystem
{
public:
    CMovementSystem() { m_nNumMoving = 0; }
    // PC 0x00458190
    virtual ~CMovementSystem() {}

    void ApplyAcceleration_Standard(const Vector& vAcceleration, const Vector& vVelocity, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime);
    void ApplyAcceleration_RK4(const Vector& vAcceleration, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime);
    float GetDegreesBetweenVectors(const Vector& vFirst, const Vector& vSecond);
    Vector ApplySpinRate(const Vector& vCurrent, const Vector& vDesired, float fDegrees);
    BOOL IsStandingStill(CMoveData& cMoveData);
    Vector FindClosestPosition(CMoveData& cMoveData, const Vector& vDesired, BOOL& bReached);
    Vector ModifyOrientation(CMoveData& cMoveData);
    Vector ModifyVelocity(CMoveData& cMoveData);
    BOOL MoveExplore(CMoveData& cMoveData);
    BOOL Move(CMoveData& cMoveData);
    void GetResultingPositionAndVelocity(CMoveData& cMoveData, const Vector& vAcceleration, const Vector& vVelocity, Vector* pvPosition, Vector* pvVelocity);
    BOOL IsValidMove(CMoveData& cMoveData);
    BOOL ShouldNotMoveYet(CMoveData& cMoveData);

    int m_nNumMoving;                       // +4
};

#endif
