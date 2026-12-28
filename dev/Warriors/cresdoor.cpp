///////////////////////////////////////////////////////////////////////////////
//  cresdoor.cpp
//
//  The template resource of a door.
///////////////////////////////////////////////////////////////////////////////

#include "cresdoor.h"

// The scripts of the template
#define SCRIPT_DOOR_ON_HEARTBEAT                0
#define SCRIPT_DOOR_ON_USER_DEFINED             3
#define SCRIPT_DOOR_ON_DAMAGED                  4
#define SCRIPT_DOOR_ON_DEATH                    5
#define SCRIPT_DOOR_ON_DISARM                   6
#define SCRIPT_DOOR_ON_CLICKED                  7
#define SCRIPT_DOOR_ON_TRAP_TRIGGERED           8
#define SCRIPT_DOOR_ON_OPEN                     9
#define SCRIPT_DOOR_ON_CLOSE                    10
#define SCRIPT_DOOR_ON_UNLOCK                   11
#define SCRIPT_DOOR_ON_FAIL_TO_OPEN             12
#define SCRIPT_DOOR_ON_CONVERSATION             13

BOOL CResDoor::ParseFile(void* pData)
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
    m_nAppearance = ReadFieldINT(&cTopLevel, "AppearType", bSuccess, 0);
    m_nGenericType = ReadFieldINT(&cTopLevel, "GenericType", bSuccess, 0);
    m_nKeyItemId = ReadFieldINT(&cTopLevel, "KeyName", bSuccess, 0);
    m_nLinkedToFlags = ReadFieldBYTE(&cTopLevel, "LinkedToFlags", bSuccess, 0);
    m_sLinkedToTag = ReadFieldCExoString(&cTopLevel, "LinkedToTag", bSuccess, "");
    m_sLinkedToArea = ReadFieldCExoString(&cTopLevel, "LinkedToArea", bSuccess, "");
    m_nLoadScreen = ReadFieldWORD(&cTopLevel, "LoadScreen", bSuccess, 0);
    m_bInvulnerable = ReadFieldBYTE(&cTopLevel, "Invunerable", bSuccess, 0);
    m_bAreaTransition = ReadFieldBYTE(&cTopLevel, "IsAreaTrans", bSuccess, 0);
    m_cConversation = ReadFieldCResRef(&cTopLevel, "Conversation", bSuccess, "");
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    m_aScripts.SetScript(SCRIPT_DOOR_ON_DAMAGED, this, &cScripts, "OnDamaged");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_DEATH, this, &cScripts, "OnDeath");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_DISARM, this, &cScripts, "OnDisarm");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_HEARTBEAT, this, &cScripts, "OnHeartBeat");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_USER_DEFINED, this, &cScripts, "OnUserDefined");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_CLICKED, this, &cScripts, "OnClicked");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_OPEN, this, &cScripts, "OnOpen");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_TRAP_TRIGGERED, this, &cScripts, "OnTrapTriggered");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_UNLOCK, this, &cScripts, "OnUnlock");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_FAIL_TO_OPEN, this, &cScripts, "OnFailToOpen");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_CONVERSATION, this, &cScripts, "OnConversation");
    m_aScripts.SetScript(SCRIPT_DOOR_ON_CLOSE, this, &cScripts, "OnClose");
    return TRUE;
}
