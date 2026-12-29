///////////////////////////////////////////////////////////////////////////////
//  creswaypoint.cpp
//
//  The template resource of a waypoint.
///////////////////////////////////////////////////////////////////////////////

#include "creswaypoint.h"

// The image folds this body with the other template resources' ParseFile.
BOOL CResWaypoint::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}


