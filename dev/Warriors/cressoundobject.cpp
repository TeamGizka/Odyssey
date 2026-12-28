///////////////////////////////////////////////////////////////////////////////
//  cressoundobject.cpp
//
//  The template resource of a sound object.
///////////////////////////////////////////////////////////////////////////////

#include "cressoundobject.h"

// The image folds this body with CResStaticFile::ParseFile.
BOOL CResSoundObject::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}
