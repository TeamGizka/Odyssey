//
//
//
//
//

#include "cresitem.h"

BOOL CResItem::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}
