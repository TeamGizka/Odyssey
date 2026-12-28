///////////////////////////////////////////////////////////////////////////////
//  crescontainer.cpp
//
//  The template resource of a container.
///////////////////////////////////////////////////////////////////////////////

#include "crescontainer.h"
#include "resartplaceable.h"

BOOL CResContainer::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    CResStruct cScripts;
    BOOL bSuccess = TRUE;

    if (!m_bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    m_nAppearance = ReadFieldDWORD(&cTopLevel, "AppearType", bSuccess, 0);
    m_nKeyItemId = ReadFieldINT(&cTopLevel, "KeyName", bSuccess, 0);
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_DAMAGED, this, &cScripts, "OnDamaged");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_DEATH, this, &cScripts, "OnDeath");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_DISARM, this, &cScripts, "OnDisarm");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_HEARTBEAT, this, &cScripts, "OnDisarm");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_USER_DEFINED, this, &cScripts, "OnDisarm");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_CLICKED, this, &cScripts, "OnClicked");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_OPEN, this, &cScripts, "OnOpen");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_TRAP_TRIGGERED, this, &cScripts, "OnTrapTriggered");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_UNLOCK, this, &cScripts, "OnUnlock");
    bSuccess = m_aScripts.SetScript(SCRIPT_PLACEABLE_ON_FAIL_TO_OPEN, this, &cScripts, "OnFailToOpen");
    return TRUE;
}
