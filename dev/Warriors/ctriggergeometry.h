#ifndef _CTRIGGERGEOMETRY_H_
#define _CTRIGGERGEOMETRY_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CResGFF;
class CResStruct;
class CAurScene;
class PartTrigger;

///////////////////////////////////////////////////////////////////////////////
//  CTriggerGeometry
//
//  The outline of a trigger, tested in the plane and drawn as a part.
///////////////////////////////////////////////////////////////////////////////

class CTriggerGeometry
{
public:
    CTriggerGeometry();
    ~CTriggerGeometry();

    BOOL InTrigger(const Vector& vPosition);
    BOOL IntersectTrigger(const Vector& vStart, const Vector& vEnd, Vector* pvIntersection, Vector* pvNormal);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    void AddToRender(CAurScene* pScene, float fRed, float fGreen, float fBlue, float fAlpha);
    void RemoveFromRender();
    BOOL CalculateNearestPoint(Vector vPoint, Vector* pvNearest);
    void UpdateTriggerColor(BOOL bHilited, BOOL bDetectable, BOOL bTrap, BOOL bAreaTransition);
    void Clean();
    void ReverseOrder();

    static const Vector COLOR_TRAP;
    static const Vector COLOR_AREATRANSITION;
    static const Vector COLOR_GENERIC;
    static const Vector COLOR_SELECT;
    static const float COLOR_ALPHA;
    static const float PULSE_FREQUENCY;
    static const float COLOR_UNDETECTABLE;

    PartTrigger* m_pPartTrigger;            // +0
    Vector* m_pVertices;                    // +4
    int m_nVertices;                        // +8
    float m_fMinX;                          // +12, the bounding box of the outline
    float m_fMaxX;                          // +16
    float m_fMinY;                          // +20
    float m_fMaxY;                          // +24
    CAurScene* m_pScene;                    // +28
};

#endif
