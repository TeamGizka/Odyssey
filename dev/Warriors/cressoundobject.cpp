//
//
//
//
//

#include "cressoundobject.h"

// PC 0x004A7100
BOOL CResSoundObject::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}
