///////////////////////////////////////////////////////////////////////////////
//  crescrowd.cpp
//  The template resource of a crowd.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "crescrowd.h"

// PC 0x004A7000
BOOL CResCrowdObject::ParseFile(void* pData)
{
    BOOL bSuccess = FALSE;
    CResStruct cTopLevelStruct;

    if (!m_bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevelStruct))
    {
        return FALSE;
    }

    m_nAppearance = ReadFieldINT(&cTopLevelStruct, "Appearance", bSuccess, 0);
    m_nActionNone = ReadFieldINT(&cTopLevelStruct, "ActionNone", bSuccess, 0);
    m_nActionTalk = ReadFieldINT(&cTopLevelStruct, "ActionTalk", bSuccess, 0);
    m_nActionScratch = ReadFieldINT(&cTopLevelStruct, "ActionScratch", bSuccess, 0);
    m_nActionBrowse = ReadFieldINT(&cTopLevelStruct, "ActionBrowse", bSuccess, 0);
    m_nActionWalk = ReadFieldINT(&cTopLevelStruct, "ActionWalk", bSuccess, 0);
    return TRUE;
}
