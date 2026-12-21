///////////////////////////////////////////////////////////////////////////////
//  cresstore.cpp
//
//  The template of a store.
///////////////////////////////////////////////////////////////////////////////

#include "cresstore.h"
#include "resartplaceable.h"

// PC 0x004A73A0
BOOL CResStore::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    CResStruct cScripts;
    if (!m_bLoaded)
        return FALSE;
    if (!GetTopLevelStruct(&cTopLevel))
        return FALSE;
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
        return FALSE;
    m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_OPEN, this, &cScripts, "OnOpen");
    m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_CLICKED, this, &cScripts, "OnClicked");
    m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_CLOSE, this, &cScripts, "OnClose");
    return TRUE;
}
