#ifndef _CCAMERAWAYPOINT_H_
#define _CCAMERAWAYPOINT_H_

#include "cgameobject.h"
#include "cgameobject_positional.h"

///////////////////////////////////////////////////////////////////////////////
//  CCameraWaypoint
//
//  A camera waypoint (112 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CCameraWaypoint : public CGameObject
{
public:
    CCameraWaypoint();

    virtual void Clean();
    virtual void Init();
    // PC 0x004B5DD0
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CCameraWaypoint* AsCCameraWaypoint() { return this; }
    virtual void CreateStaticCResObject() {}

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    float m_fFieldOfView;                   // +64
    float m_fMicDistance;                   // +68
    CGameObject_Positional m_cPositional;   // +72
};

#endif
