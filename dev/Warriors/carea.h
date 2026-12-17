#ifndef _CAREA_H_
#define _CAREA_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CArea
//
//  An area of the campaign (600 bytes): the declaration the script commands
//  need.  The second base class (IRoomSettingsReader at +80) is not declared
//  yet.
///////////////////////////////////////////////////////////////////////////////

class CArea : public CGameObject
{
public:
    CArea();

    virtual void CreateStaticCResObject();

    void SetAllFOWExplored();
    int GetAllInRange(const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, int bSelectable);
    BOOL ClearLineOfSight(const Vector& vStart, const Vector& vEnd, Vector* pvHit);
    BOOL InSubAreas(Vector vPosition, CExoArrayList<CObjectId>* plSubAreas, int bAll);
    BOOL ResolveSubAreaTransitions(const Vector& vPosition, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);
    BOOL ResolveSubAreaTransitionsIntersect(const Vector& vFrom, const Vector& vTo, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);
    Vector ComputeAwayVector(Vector vStart, Vector vAwayFrom, float fRange, float fPersonalSpace, unsigned long oidMover);

    unsigned char m_pReserved64[536];       // +64, not named yet
};

#endif
