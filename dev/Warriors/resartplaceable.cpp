///////////////////////////////////////////////////////////////////////////////
//  resartplaceable.cpp
//
//  The template resource of a placeable.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resartplaceable.h"

// PC 0x004A79A0
BOOL CResArtPlaceable::ParseFile(void* pData)
{
    CExoString sReserved;
    BOOL bSuccess = TRUE;
    CResStruct cTopLevel;
    CResStruct cScripts;

    if (!m_bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    m_nAppearance = ReadFieldDWORD(&cTopLevel, "AppearanceType", bSuccess, -1);
    m_cConversation = ReadFieldCResRef(&cTopLevel, "Conversation", bSuccess, "");
    m_cSoundAppType = ReadFieldCResRef(&cTopLevel, "SoundAppType", bSuccess, "");
    m_nHitPoints = ReadFieldINT(&cTopLevel, "HitPoints", bSuccess, 0);
    m_sSoundCue = ReadFieldCExoString(&cTopLevel, "SoundCue", bSuccess, "");
    m_bIndestructible = ReadFieldBYTE(&cTopLevel, "Indestructible", bSuccess, 0);
    m_bDisableAutoUse = ReadFieldBYTE(&cTopLevel, "DisableAutoUse", bSuccess, 0);
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_DAMAGED, this, &cScripts, "OnDamaged");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_DEATH, this, &cScripts, "OnDeath");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_DISARM, this, &cScripts, "OnDisarm");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_HEARTBEAT, this, &cScripts, "OnHeartBeat");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_USER_DEFINED, this, &cScripts, "OnUserDefined");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_CLICKED, this, &cScripts, "OnClicked");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_ACTIVATE, this, &cScripts, "OnActivate");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_OPEN, this, &cScripts, "OnOpen");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_CLOSE, this, &cScripts, "OnClose");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_USE, this, &cScripts, "OnUse");
    bSuccess = m_cScripts.SetScript(SCRIPT_PLACEABLE_ON_STATE_CHANGE, this, &cScripts, "OnStateChange");
    return TRUE;
}

// PC 0x004A7CD0
CResArtPlaceable::CResArtPlaceable()
{
    m_nHitPoints = 1;
    m_bIndestructible = FALSE;
    m_nAppearance = -1;
    m_bDisableAutoUse = FALSE;
}
