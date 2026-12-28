///////////////////////////////////////////////////////////////////////////////
//  cresminigame.cpp
//
//  The template resource of a minigame.
///////////////////////////////////////////////////////////////////////////////

#include "cresminigame.h"

BOOL CResMiniGame::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}
