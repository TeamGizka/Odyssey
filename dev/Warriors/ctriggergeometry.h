#ifndef _CTRIGGERGEOMETRY_H_
#define _CTRIGGERGEOMETRY_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CTriggerGeometry
//
//  The outline of a trigger: the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CTriggerGeometry
{
public:
    CTriggerGeometry();
    ~CTriggerGeometry();

    BOOL InTrigger(const Vector& vPosition);

    unsigned char m_pReserved0[32];         // +0, not named yet
};

#endif
