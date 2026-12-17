///////////////////////////////////////////////////////////////////////////////
//  creswaypoint.cpp
//
//  The template resource of a waypoint.
///////////////////////////////////////////////////////////////////////////////

#include "creswaypoint.h"

// The image folds this body with the other template resources' ParseFile.
BOOL CResWaypoint::ParseFile(void* pData)
{
    CResStruct cStruct;
    if (m_pResource)
    {
        return GetTopLevelStruct(&cStruct) != 0;
    }
    return FALSE;
}
