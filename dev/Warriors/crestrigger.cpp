///////////////////////////////////////////////////////////////////////////////
//  crestrigger.cpp
//
//  The template resource of a trigger.
///////////////////////////////////////////////////////////////////////////////

#include "crestrigger.h"

// The scripts of the template
#define SCRIPT_TRIGGER_ON_HEARTBEAT             0
#define SCRIPT_TRIGGER_ON_ENTER                 1
#define SCRIPT_TRIGGER_ON_EXIT                  2
#define SCRIPT_TRIGGER_ON_USER_DEFINED          3
#define SCRIPT_TRIGGER_ON_DISARM                6
#define SCRIPT_TRIGGER_ON_CLICKED               7
#define SCRIPT_TRIGGER_ON_TRAP_TRIGGERED        8
#define SCRIPT_TRIGGER_ON_COMBAT_END            19
#define SCRIPT_TRIGGER_ON_SUB_COMBAT_START      28
#define SCRIPT_TRIGGER_ON_SUB_COMBAT_END        29

// PC 0x004A7440
CResTrigger::~CResTrigger()
{
}

// PC 0x004A74D0
BOOL CResTrigger::ParseFile(void* pData)
{
    BOOL bSuccess;
    CResStruct cTopLevel;
    CResStruct cScripts;
    BOOL bLoaded = m_bLoaded;
    if (!bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    m_bOneShot = ReadFieldBYTE(&cTopLevel, "IsOneShot", bSuccess, 0);
    m_bTrap = ReadFieldBYTE(&cTopLevel, "IsTrap", bSuccess, 0);
    m_bAreaTransition = ReadFieldBYTE(&cTopLevel, "IsAreaTrans", bSuccess, 0);
    m_bDetectable = ReadFieldBYTE(&cTopLevel, "IsDetectable", bSuccess, 0);
    m_bDisarmable = ReadFieldBYTE(&cTopLevel, "IsDisarmable", bSuccess, 0);
    m_bFlagged = ReadFieldBYTE(&cTopLevel, "IsFlagged", bSuccess, 0);
    m_bAutoRemoveKey = ReadFieldBYTE(&cTopLevel, "AutoRemoveKey", bSuccess, 0);
    m_nLoadScreen = ReadFieldWORD(&cTopLevel, "LoadScreen", bSuccess, 0);
    m_bHenchmanData = ReadFieldBYTE(&cTopLevel, "IsHenchmanData", bSuccess, 0);
    m_nLinkedToFlags = ReadFieldBYTE(&cTopLevel, "LinkedToFlags", bSuccess, 0);
    m_sLinkedToTag = ReadFieldCExoString(&cTopLevel, "LinkedToTag", bSuccess, "");
    m_sLinkedToArea = ReadFieldCExoString(&cTopLevel, "LinkedToArea", bSuccess, "");
    m_lsTransitionText = ReadFieldCExoLocString(&cTopLevel, "TransitionText", bSuccess, CExoLocString());
    m_lsTransitionText.m_nTlkFlags = TRUE;
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_ENTER, this, &cScripts, "OnEnter");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_EXIT, this, &cScripts, "OnExit");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_USER_DEFINED, this, &cScripts, "OnUserDefined");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_TRAP_TRIGGERED, this, &cScripts, "OnTrapTriggered");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_DISARM, this, &cScripts, "OnDisarm");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_CLICKED, this, &cScripts, "OnClicked");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_HEARTBEAT, this, &cScripts, "OnHeartBeat");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_COMBAT_END, this, &cScripts, "OnCombatEnd");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_SUB_COMBAT_START, this, &cScripts, "OnSubCombatStart");
    bSuccess = m_aScripts.SetScript(SCRIPT_TRIGGER_ON_SUB_COMBAT_END, this, &cScripts, "OnSubCombatEnd");
    return TRUE;
}

// PC 0x004A78F0
CResTrigger::CResTrigger()
{
}
