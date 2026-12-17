#ifndef _CSCRIPTLOCATION_H_
#define _CSCRIPTLOCATION_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CScriptLocation
//
//  A location of the script language (28 bytes): a position, a facing and
//  the area that holds them.
///////////////////////////////////////////////////////////////////////////////

class CScriptLocation
{
public:
    CScriptLocation();
    ~CScriptLocation();
    void CopyScriptLocation(CScriptLocation* pLocation);
    BOOL LoadLocation(CResGFF* pRes, CResStruct* pStruct);
    BOOL SaveLocation(CResGFF* pRes, CResStruct* pStruct);
    BOOL Equals(CScriptLocation* pLocation)
    {
        return equal(m_vPosition, pLocation->m_vPosition) != 0 &&
               equal(m_vOrientation, pLocation->m_vOrientation) != 0 &&
               m_oidArea == pLocation->m_oidArea;
    }

    Vector m_vPosition;                     // +0
    Vector m_vOrientation;                  // +12
    unsigned long m_oidArea;                // +24
};

#endif
