//
//
//
//
//

#include "creswaypoint.h"

// PC 0x004A7100
BOOL CResWaypoint::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}


