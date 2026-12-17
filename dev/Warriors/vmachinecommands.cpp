///////////////////////////////////////////////////////////////////////////////
//  vmachinecommands.cpp
//
//  The script commands of the game: the command table and one handler per
//  nwscript command.  A handler pops its parameters from the stack of the
//  virtual machine, finds the objects they name, calls the game and pushes
//  its result.
///////////////////////////////////////////////////////////////////////////////

#include "vmachinecommands.h"

#include <stdlib.h>
#include <math.h>

#include "exobase.h"
#include "resgff.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cgameeffect.h"
#include "cscriptevent.h"
#include "cscriptlocation.h"
#include "carea.h"
#include "cartplaceable.h"
#include "ccombatanimation.h"
#include "canimbase.h"
#include "cgameobject_inventory.h"
#include "cgroundpile.h"
#include "ampeffect.h"
#include "ccrusteffect.h"
#include "aimaster.h"
#include "worldtimer.h"
#include "ccombat.h"
#include "cguimanager.h"
#include "cjournal.h"
#include "crules.h"
#include "ctrigger.h"
#include "ccombatai.h"
#include "ccreatureappearance.h"
#include "resartplaceable.h"
#include "cfloatymanager.h"
#include "cgameobject_soundsource.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../exosound/exosound.h"

// PC 0x0047A480
CVirtualMachineCommands::~CVirtualMachineCommands()
{
    delete[] m_pCommands;
    m_pCommands = NULL;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0047A4E0
int CVirtualMachineCommands::ExecuteCommand(int nCommandId, int nParameters)
{
    if (nCommandId >= 0 && nCommandId < COMMAND_COUNT)
    {
        EXOWARNING(m_pCommands[nCommandId] != NULL, (CExoString("This nwscript command is not mapped to a function #") + CExoString(nCommandId)).CStr());
        if (m_pCommands[nCommandId] != NULL)
        {
            return (this->*m_pCommands[nCommandId])(nCommandId, nParameters);
        }
    }
    return VM_ERROR_INVALID_COMMAND;
}

// PC 0x0047A5F0
void* CVirtualMachineCommands::CopyGameDefinedStructure(int nEngineStructure, void* pStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        CGameEffect* pEffect = new CGameEffect(FALSE);
        pEffect->CopyEffect((CGameEffect*)pStructure, FALSE);
        return pEffect;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        pLocation->CopyScriptLocation((CScriptLocation*)pStructure);
        return pLocation;
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->CopyScriptEvent((CScriptEvent*)pStructure);
        return pEvent;
    }
    return NULL;
}

// PC 0x0047A720
int CVirtualMachineCommands::SaveGameDefinedStructure(int nEngineStructure, void* pStructure, CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cStruct;
    pRes->AddStructToStruct(&cStruct, pStruct, "GameDefinedStrct", nEngineStructure);
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        ((CGameEffect*)pStructure)->SaveGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return ((CScriptLocation*)pStructure)->SaveLocation(pRes, &cStruct);
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return ((CScriptEvent*)pStructure)->SaveEvent(pRes, &cStruct);
    }
    return FALSE;
}

// PC 0x0047A7B0
int CVirtualMachineCommands::LoadGameDefinedStructure(int nEngineStructure, void** ppStructure, CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cStruct;
    pRes->GetStructFromStruct(&cStruct, pStruct, "GameDefinedStrct");
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        CGameEffect* pEffect = new CGameEffect(TRUE);
        *ppStructure = pEffect;
        pEffect->LoadGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        *ppStructure = pLocation;
        return pLocation->LoadLocation(pRes, &cStruct);
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        *ppStructure = pEvent;
        return pEvent->LoadEvent(pRes, &cStruct);
    }
    return FALSE;
}

// PC 0x0047A910
int CVirtualMachineCommands::GetEqualGameDefinedStructure(int nEngineStructure, void* pStructure1, void* pStructure2)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        if (((CGameEffect*)pStructure1)->m_nID == ((CGameEffect*)pStructure2)->m_nID)
        {
            return TRUE;
        }
    }
    else
    {
        if (nEngineStructure == STRUCTURE_LOCATION)
        {
            return ((CScriptLocation*)pStructure1)->Equals((CScriptLocation*)pStructure2);
        }
        if (nEngineStructure == STRUCTURE_EVENT)
        {
            return *(CScriptEvent*)pStructure1 == *(CScriptEvent*)pStructure2;
        }
    }
    return FALSE;
}

// PC 0x0047A970
CExoString CVirtualMachineCommands::GetGameDefinedStructureName(int nEngineStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        return CExoString("effect");
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return CExoString("event");
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return CExoString("location");
    }
    return CExoString("");
}

// PC 0x0047A9F0
void* CVirtualMachineCommands::CreateGameDefinedStructure(int nEngineStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        return new CGameEffect(FALSE);
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return new CScriptLocation;
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return new CScriptEvent;
    }
    return NULL;
}

// PC 0x0047AAD0
void CVirtualMachineCommands::GetEngineStructureWatchView(int nEngineStructure, void* pStructure, int* pnEntries, CExoString** ppNames, CExoString** ppValues)
{
    if (pStructure == NULL)
    {
        *pnEntries = 0;
        return;
    }
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        *pnEntries = 1;
        CExoString* pName = new CExoString;
        CExoString* pValue = new CExoString;
        pName->Format("Game Effect!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    }
    else if (nEngineStructure == STRUCTURE_EVENT)
    {
        *pnEntries = 1;
        CExoString* pName = new CExoString;
        CExoString* pValue = new CExoString;
        pName->Format("Script Event!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    }
    else if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = (CScriptLocation*)pStructure;
        *pnEntries = 2;
        CExoString* pAreaName = new CExoString;
        CExoString* pAreaValue = new CExoString;
        pAreaName->Format("Area");
        pAreaValue->Format("%x", pLocation->m_oidArea);
        ppNames[0] = pAreaName;
        ppValues[0] = pAreaValue;
        CExoString* pPositionName = new CExoString;
        CExoString* pPositionValue = new CExoString;
        pPositionName->Format("Position");
        pPositionValue->Format("{%f,%f,%f}", pLocation->m_vPosition.m_fX, pLocation->m_vPosition.m_fY, pLocation->m_vPosition.m_fZ);
        ppNames[1] = pPositionName;
        ppValues[1] = pPositionValue;
    }
}

// PC 0x0047AD90
void CVirtualMachineCommands::GetObjectWatchView(unsigned int oidObject, int* pnEntries, CExoString** ppNames, CExoString** ppValues)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        *pnEntries = 0;
        return;
    }
    CExoString* pTypeName = new CExoString;
    CExoString* pTypeValue = new CExoString;
    CExoString* pTagName = new CExoString;
    CExoString* pTagValue = new CExoString;
    *pTypeName = "Type";
    *pTagName = "Tag";
    *pTagValue = pObject->m_sTag;
    *pnEntries = 2;
    if (pObject->AsCArea() != NULL)
    {
        *pTypeValue = "Area";
    }
    else if (pObject->AsCCreature() != NULL)
    {
        *pTypeValue = "Creature";
    }
    else if (pObject->AsCWaypoint() != NULL)
    {
        *pTypeValue = "Waypoint";
    }
    else if (pObject->AsCTrigger() != NULL)
    {
        *pTypeValue = "Trigger";
    }
    else if (pObject->AsCArtPlaceable() != NULL)
    {
        *pTypeValue = "Placeable";
    }
    else if (pObject->AsCDoor() != NULL)
    {
        *pTypeValue = "Door";
    }
    else if (pObject->AsCSoundObject() != NULL)
    {
        *pTypeValue = "SoundObject";
    }
    else
    {
        *pTypeValue = "Invalid";
    }
    ppNames[0] = pTypeName;
    ppValues[0] = pTypeValue;
    ppNames[1] = pTagName;
    ppValues[1] = pTagValue;
}

// PC 0x0047AF80
int CVirtualMachineCommands::ExecuteCommandAcquireHenchmanStore(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetPlayerCreature()->AcquireHenchmanStore();
    return 0;
}

// PC 0x0047AFA0
int CVirtualMachineCommands::ExecuteCommandActionCastSpell(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    int nSpell;
    int nCastType;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nCastType))
    {
        return VM_ERROR_STACK_POP;
    }

    switch (nCastType)
    {
        case 0:
            nCastType = 0;
            break;
        case 1:
            nCastType = 1;
            break;
        case 2:
            nCastType = 2;
            break;
        case 3:
            nCastType = 3;
            break;
        case 4:
            nCastType = 5;
            break;
        default:
            return 0;
    }

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (m_bValidObjectRunScript == TRUE && pObject != NULL)
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget) == NULL)
        {
            VM_DEBUG_PRINTF("CastSpell has a bad target object.");
            return 0;
        }
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature != NULL)
        {
            if (!pCreature->GetAIActive())
            {
                return 0;
            }
            pCreature->AddCastSpellActions(nSpell, oidTarget, (unsigned char)nCastType);
            VM_DEBUG_PRINTF("CastSpell successful.");
        }
    }
    VM_DEBUG_PRINTF("CastSpell failed.");
    return 0;
}

// PC 0x0047B120
int CVirtualMachineCommands::ExecuteCommandActionCloseDoor(int nCommandId, int nParameters)
{
    unsigned int oidDoor;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidDoor))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->GetArea() != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_CLOSEDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor);
        }
    }
    return 0;
}

// PC 0x0047B1F0
int CVirtualMachineCommands::ExecuteCommandActionDoCommand(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    void* pScript = NULL;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject == NULL)
    {
        delete pScript;
        return 0;
    }
    if (!pVirtualMachine->StackPopCommand(&pScript))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pObject->GetAIActive())
    {
        pVirtualMachine->DeleteScriptSituation(pScript);
        return 0;
    }
    pObject->AddAction(ACTION_DOCOMMAND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_SCRIPT, pScript);
    return 0;
}

// PC 0x0047B2F0
int CVirtualMachineCommands::ExecuteCommandActionFollowCreature(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidFollow;
    int bRun = TRUE;
    float fFollowDistance = 0.0f;
    int nUnknown = 0;

    if (!pVirtualMachine->StackPopObject(&oidFollow))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopFloat(&fFollowDistance))
        {
            return VM_ERROR_STACK_POP;
        }
        if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&nUnknown))
        {
            return VM_ERROR_STACK_POP;
        }
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript)->AsCCreature();
    if (pCreature != NULL && pCreature->GetAIActive())
    {
        pCreature->AddAction(ACTION_FOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFollow, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fFollowDistance, ACTION_PARAMETER_TYPE_INT, &nUnknown);
        pCreature->AddAction(ACTION_CHECKFOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFollow, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fFollowDistance, ACTION_PARAMETER_TYPE_INT, &nUnknown);
    }
    return 0;
}

// PC 0x0047B470
int CVirtualMachineCommands::ExecuteCommandActionExchangeItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    CExoString sItem;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopString(&sItem))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_GIVE_ITEM)
        {
            pObject->AddAction(ACTION_GIVEITEM, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sItem, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
        else
        {
            pObject->AddAction(ACTION_TAKEITEM, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sItem, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
    }
    return 0;
}

// PC 0x0047B5C0
int CVirtualMachineCommands::ExecuteCommandActionJumpToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidJumpTo;
    int bWalkStraightLineToPoint = TRUE;

    if (!pVirtualMachine->StackPopObject(&oidJumpTo))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_JUMP_TO_OBJECT)
        {
            pObject->AsCCreature()->AddAction(ACTION_JUMPTOOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidJumpTo, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        }
        else
        {
            pObject->AsCCreature()->AddActionToFront(ACTION_JUMPTOOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidJumpTo, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        }
    }
    return 0;
}

// PC 0x0047B6C0
int CVirtualMachineCommands::ExecuteCommandActionJumpToPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vPosition(-1.0f, -1.0f, -1.0f);
    unsigned int oidArea;
    int bWalkStraightLineToPoint = FALSE;
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_POP;
    }
    vPosition = pLocation->m_vPosition;
    oidArea = pLocation->m_oidArea;
    vOrientation = pLocation->m_vOrientation;
    delete pLocation;
    if (!pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
        {
            CGameObject* pArea;
            if (g_pAppBase->GetCampaign()->GetGameObject(oidArea, &pArea) != CObjectStorage::RC_SUCCESS)
            {
                pArea = (CGameObject*)pObject->GetArea();
            }
            if (pArea != NULL && pArea->m_oidSelf.GetObjectType() == OBJECT_TYPE_AREA)
            {
                float fRange = 20.0f;
                if (nCommandId == COMMAND_ACTION_JUMP_TO_LOCATION)
                {
                    pObject->AddAction(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fY);
                    return 0;
                }
                pObject->AddActionToFront(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fY);
            }
        }
    }
    return 0;
}

// PC 0x0047B910
int CVirtualMachineCommands::ExecuteCommandActionLockActions(int nCommandId, int nParameters)
{
    int bLock = TRUE;
    unsigned int oidTarget;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_UNLOCK_OBJECT)
        {
            pObject->AddAction(ACTION_OPENLOCK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bLock);
            return 0;
        }
        if (nCommandId == COMMAND_ACTION_LOCK_OBJECT)
        {
            pObject->AddAction(ACTION_LOCK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bLock);
        }
    }
    return 0;
}

// PC 0x0047BA40
int CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;
    int nRunType = 0;
    float fMoveAwayRange;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType) ||
        !pVirtualMachine->StackPopFloat(&fMoveAwayRange) ||
        (nParameters > 3 && !pVirtualMachine->StackPopInteger(&nMoveAnim)))
    {
        delete pLocation;
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL && pObject->GetAIActive() == TRUE)
        {
            Vector vMoveAwayFrom = pLocation->m_vPosition;
            CGameObject* pArea = g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea);
            CResRef cResRef;
            if (pArea != NULL && pArea->AsCArea() != NULL && pArea == pObject->GetArea())
            {
                if (magnitude(pObject->GetPosition() - vMoveAwayFrom) <= fMoveAwayRange)
                {
                    Vector vDestination = ((CArea*)pArea)->ComputeAwayVector(pObject->GetPosition(), vMoveAwayFrom, fMoveAwayRange, pObject->AsCCreature()->GetPersonalSpace(), m_oidObjectRunScript);
                    if (vDestination != pObject->GetPosition())
                    {
                        pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, vDestination, CObjectId::INVALID_ID, nRunType, 0.0f, 0.0f, nMoveAnim, -1);
                    }
                    int nTimeout = 10;
                    pObject->AddAction(ACTION_CHECKMOVEAWAYFROMLOCATION, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fZ, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
                }
            }
        }
    }
    delete pLocation;
    return 0;
}

// PC 0x0047BD30
int CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidFleeFrom;
    int nRunType = 0;
    float fMoveAwayRange;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopObject(&oidFleeFrom) ||
        !pVirtualMachine->StackPopInteger(&nRunType) ||
        !pVirtualMachine->StackPopFloat(&fMoveAwayRange) ||
        (nParameters > 3 && !pVirtualMachine->StackPopInteger(&nMoveAnim)))
    {
        return VM_ERROR_STACK_POP;
    }
    VM_DEBUG_PRINTF("ActionMoveAwayFromObject %x", oidFleeFrom);
    CGameObject* pObject;
    CGameObject* pFleeFrom;
    if (m_bValidObjectRunScript == TRUE &&
        g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
        pObject->AsCCreature() != NULL && pObject->GetAIActive() &&
        g_pAppBase->GetCampaign()->GetGameObject(oidFleeFrom, &pFleeFrom) == CObjectStorage::RC_SUCCESS)
    {
        int nTimeout = 10;
        pObject->AddAction(ACTION_CHECKMOVEAWAYFROMOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFleeFrom, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
        VM_DEBUG_PRINTF("ActionMoveAwayFromObject successful.\n");
        return 0;
    }
    VM_DEBUG_PRINTF("ActionMoveAwayFromObject failed.\n");
    return 0;
}

// PC 0x0047BF00
int CVirtualMachineCommands::ExecuteCommandActionMoveToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidMoveTo;
    int nRunType = 0;
    float fUseRange = 0.5f;
    float fRange = 1.0f;
    float fTimeout = 0.0f;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopObject(&oidMoveTo))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopFloat(&fRange))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_OBJECT && !pVirtualMachine->StackPopFloat(&fTimeout))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nParameters > (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_OBJECT) + 3 && !pVirtualMachine->StackPopInteger(&nMoveAnim))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            CGameObject* pMoveTo;
            if (g_pAppBase->GetCampaign()->GetGameObject(oidMoveTo, &pMoveTo) == CObjectStorage::RC_SUCCESS &&
                pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
            {
                Vector vUsePoint;
                pObject->AsCCreature()->GetUseRange(oidMoveTo, vUsePoint, fUseRange);
                if (fRange <= fUseRange)
                {
                    fRange = fUseRange;
                }
                Vector vPosition = pMoveTo->GetPosition();
                CArea* pArea = pMoveTo->GetArea();
                CResRef cResRef;
                if (pArea != NULL)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, vPosition, oidMoveTo, nRunType, fRange, fTimeout, nMoveAnim, -1);
                    if (nCommandId != COMMAND_ACTION_FORCE_MOVE_TO_OBJECT)
                    {
                        int bRecheck = TRUE;
                        int nZero = 0;
                        int nTimeout = 5;
                        if (pObject->AsCPlayerCreature() == NULL ||
                            (pObject->AsCPlayerCreature() != NULL && g_pAppBase->GetCampaign()->m_nHexGridSize != 0))
                        {
                            pObject->AddAction(ACTION_CHECKMOVETOOBJECTRADIUS, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_DWORD, &oidMoveTo, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bRecheck, ACTION_PARAMETER_TYPE_INT, &nZero, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// PC 0x0047C1E0
int CVirtualMachineCommands::ExecuteCommandActionMoveToPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;
    int nRunType = 0;
    float fTimeout = 30.0f;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType) ||
        (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION && !pVirtualMachine->StackPopFloat(&fTimeout)) ||
        (nParameters > (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION) + 2 && !pVirtualMachine->StackPopInteger(&nMoveAnim)))
    {
        delete pLocation;
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL)
        {
            VM_DEBUG_PRINTF("Script Command: MoveToPoint %s (%f,%f,%f)\n", pObject->m_sTag.CStr(), pLocation->m_vPosition.m_fX, pLocation->m_vPosition.m_fY, pLocation->m_vPosition.m_fZ);
            CGameObject* pArea;
            if (g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea, &pArea) != CObjectStorage::RC_SUCCESS)
            {
                pArea = (CGameObject*)pObject->GetArea();
            }
            if (pArea != NULL && pObject->m_oidSelf.GetObjectType() == OBJECT_TYPE_CREATURE)
            {
                if (nCommandId == COMMAND_ACTION_MOVE_TO_LOCATION)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, pLocation->m_vPosition, CObjectId::INVALID_ID, nRunType, 0.0f, 0.0f, nMoveAnim, -1);
                }
                else if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, pLocation->m_vPosition, CObjectId::INVALID_ID, nRunType, 0.0f, fTimeout, nMoveAnim, -1);
                }
                delete pLocation;
                return 0;
            }
        }
    }
    delete pLocation;
    if (nCommandId == COMMAND_ACTION_MOVE_TO_LOCATION)
    {
        VM_DEBUG_PRINTF("ActionMoveToLocation failed.\n");
    }
    else if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
    {
        VM_DEBUG_PRINTF("ActionForceMoveToLocation failed.\n");
    }
    return 0;
}

// PC 0x0047C470
int CVirtualMachineCommands::ExecuteCommandActionOpenDoor(int nCommandId, int nParameters)
{
    int bOpen = TRUE;
    unsigned int oidDoor;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidDoor))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->GetArea() != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor, ACTION_PARAMETER_TYPE_INT, &bOpen);
        }
    }
    return 0;
}

// PC 0x0047C540
int CVirtualMachineCommands::ExecuteCommandActionPauseConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidOwner = m_oidObjectRunScript;
    int nResumeCountRequired;

    if (!pVirtualMachine->StackPopInteger(&nResumeCountRequired))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopObject(&oidOwner))
        {
            return VM_ERROR_STACK_POP;
        }
        if (oidOwner == OBJECT_INVALID)
        {
            oidOwner = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetConversationOwner();
        }
    }
    if (oidOwner == OBJECT_INVALID)
    {
        return 0;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pObject != NULL)
    {
        if (nCommandId == COMMAND_PAUSE_CONVERSATION)
        {
            pObject->SetConversationResumeCount(nResumeCountRequired);
            return 0;
        }
        if (pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PAUSECONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nResumeCountRequired);
        }
    }
    return 0;
}

// PC 0x0047C650
int CVirtualMachineCommands::ExecuteCommandPauseSound(int nCommandId, int nParameters)
{
    int bPause;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bPause))
    {
        return VM_ERROR_STACK_POP;
    }
    if (bPause)
    {
        g_pExoSound->Pause(TRUE);
    }
    else
    {
        g_pExoSound->Resume();
    }
    return 0;
}

// PC 0x0047C6A0
int CVirtualMachineCommands::ExecuteCommandPlaceableCastProjectile(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;
    unsigned int oidTarget;
    int nSpellId;
    Vector vSourcePosition;
    int nEffect;
    int nEffectParameter;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable) ||
        !pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopVector(&vSourcePosition) ||
        !pVirtualMachine->StackPopInteger(&nSpellId) ||
        !pVirtualMachine->StackPopInteger(&nEffect) ||
        !pVirtualMachine->StackPopInteger(&nEffectParameter))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        pObject->AsCArtPlaceable()->CastSpell(nSpellId, vSourcePosition, oidTarget, nEffect, nEffectParameter);
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047C7E0
int CVirtualMachineCommands::ExecuteCommandActionPlayAnimation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nFlagsType = 0;
    int nStartTimeType = 0;
    float* pStartTime = NULL;
    float fStartTime = 0.0f;
    int* pFlags = NULL;
    int nFlags = 0;
    int nAnimation;
    float fSpeed;
    float fDurationSeconds;

    if (!pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopFloat(&fSpeed))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopFloat(&fDurationSeconds))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nCommandId == COMMAND_PLAY_ANIMATION_ADVANCED)
    {
        if (!pVirtualMachine->StackPopFloat(&fStartTime))
        {
            return VM_ERROR_STACK_POP;
        }
        nStartTimeType = ACTION_PARAMETER_TYPE_FLOAT;
        pStartTime = &fStartTime;
        if (nParameters >= 5)
        {
            if (!pVirtualMachine->StackPopInteger(&nFlags))
            {
                return VM_ERROR_STACK_POP;
            }
            nFlagsType = ACTION_PARAMETER_TYPE_INT;
            pFlags = &nFlags;
        }
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive() && !pObject->GetDead())
        {
            if (pObject->AsCCreature() == NULL || !pObject->AsCCreature()->GetIsStunnedOrKnockedDown())
            {
                int bScripted = TRUE;
                if (nCommandId != COMMAND_PLAY_ANIMATION && nCommandId != COMMAND_PLAY_ANIMATION_ADVANCED)
                {
                    pObject->AddAction(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDurationSeconds, ACTION_PARAMETER_TYPE_INT, &bScripted, nStartTimeType, pStartTime, nFlagsType, pFlags);
                    return 0;
                }
                pObject->AddActionToFront(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDurationSeconds, ACTION_PARAMETER_TYPE_INT, &bScripted, nStartTimeType, pStartTime, nFlagsType, pFlags);
            }
        }
    }
    return 0;
}

// PC 0x0047C9E0
int CVirtualMachineCommands::ExecuteCommandActionPlayerCombat(int nCommandId, int nParameters)
{
    if (m_bValidObjectRunScript != TRUE)
    {
        return 0;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) != CObjectStorage::RC_SUCCESS)
    {
        return 0;
    }
    if (pObject->GetAIActive())
    {
        pObject->AddAction(ACTION_PLAYERCOMBAT, ACTION_GROUP_NEW);
    }
    return 0;
}

// PC 0x0047CAA0
int CVirtualMachineCommands::ExecuteCommandActionPlaySound2D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetSoundSource() && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue);
        }
    }
    return 0;
}

// PC 0x0047CBC0
int CVirtualMachineCommands::ExecuteCommandActionPlaySound3D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetSoundSource() && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue, ACTION_PARAMETER_TYPE_INT, &m_oidObjectRunScript);
        }
    }
    return 0;
}

// PC 0x0047CCE0
int CVirtualMachineCommands::ExecuteCommandActionPlaySoundAtPosition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sSoundCue;
    Vector vPosition;

    if (!pVirtualMachine->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetSoundSource() && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ);
        }
    }
    return 0;
}

// PC 0x0047CE30
int CVirtualMachineCommands::ExecuteCommandActionRandomWalk(int nCommandId, int nParameters)
{
    VM_DEBUG_PRINTF("ActionRandomWalk");
    int nRange = 7;
    if (nParameters > 0 && !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nRange))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            Vector vPosition = pObject->GetPosition();
            CArea* pArea = pObject->GetArea();
            CResRef cResRef;
            if (pArea != NULL)
            {
                if (!pObject->GetAIActive())
                {
                    return 0;
                }
                unsigned long oidArea = pArea->m_oidSelf.m_nId;
                pObject->AddAction(ACTION_RANDOMWALK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nRange);
            }
            VM_DEBUG_PRINTF("ActionRandomWalk successful.");
            return 0;
        }
    }
    VM_DEBUG_PRINTF("ActionRandomWalk failed.");
    return 0;
}

// PC 0x0047CFD0
int CVirtualMachineCommands::ExecuteCommandActionResumeConversation(int nCommandId, int nParameters)
{
    int nResumeCount;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nResumeCount))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_RESUMECONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nResumeCount);
        }
    }
    return 0;
}

// PC 0x0047D090
int CVirtualMachineCommands::ExecuteCommandActionSetFacing(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int bInstant = TRUE;
    unsigned int oidTarget;
    int nDirection;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nDirection))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_SETFACING, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nDirection, ACTION_PARAMETER_TYPE_INT, &bInstant);
        }
    }
    return 0;
}

// PC 0x0047D160
int CVirtualMachineCommands::ExecuteCommandActionSpeakStrRef(int nCommandId, int nParameters)
{
    int nStrRef;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_SPEAKSTRREF, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nStrRef);
        }
    }
    return 0;
}

// PC 0x0047D220
int CVirtualMachineCommands::ExecuteCommandActionStartConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sDialogResRef("");
    int nConversationDelay = 0;
    int nIgnoreLineOfSight = 0;
    int bWidescreen = FALSE;
    int nResetZoom = 0;
    int nUnknown = 1;
    unsigned int oidConverseWith;
    int nRange;

    if (!pVirtualMachine->StackPopObject(&oidConverseWith))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopString(&sDialogResRef))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nRange))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nConversationDelay))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nIgnoreLineOfSight))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&bWidescreen))
    {
        return VM_ERROR_STACK_POP;
    }
    bWidescreen = !bWidescreen;
    if (!pVirtualMachine->StackPopInteger(&nResetZoom) ||
        (nParameters > 7 && !pVirtualMachine->StackPopInteger(&nUnknown)))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nRange < 0)
    {
        nRange = 0;
    }
    if (nConversationDelay < 0)
    {
        nConversationDelay = 0;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            if (pObject->GetAILevel() == 0)
            {
                g_pAppBase->m_pAIMaster->SetAILevel(pObject, 1);
            }
            pObject->AddAction(ACTION_STARTCONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidConverseWith, ACTION_PARAMETER_TYPE_STRING, &sDialogResRef, ACTION_PARAMETER_TYPE_INT, &nRange, ACTION_PARAMETER_TYPE_INT, &nConversationDelay, ACTION_PARAMETER_TYPE_INT, &nIgnoreLineOfSight, ACTION_PARAMETER_TYPE_INT, &bWidescreen, ACTION_PARAMETER_TYPE_INT, &nResetZoom, ACTION_PARAMETER_TYPE_INT, &nUnknown);
        }
    }
    return 0;
}

// PC 0x0047D420
int CVirtualMachineCommands::ExecuteCommandActionWait(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nSemaphoreCount = 0x7FFFFFFF;
    float fSeconds;

    if (!pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopInteger(&nSemaphoreCount))
        {
            return VM_ERROR_STACK_POP;
        }
        if (nSemaphoreCount <= 0)
        {
            nSemaphoreCount = 0x7FFFFFFF;
        }
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_WAIT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &fSeconds, ACTION_PARAMETER_TYPE_INT, &nSemaphoreCount);
        }
    }
    return 0;
}

// PC 0x0047D520
int CVirtualMachineCommands::ExecuteCommandAddCombatStylePoints(int nCommandId, int nParameters)
{
    unsigned int oidTarget = OBJECT_INVALID;
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        nResult = VM_ERROR_STACK_POP;
    }
    int nPoints = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nPoints))
    {
        nResult = VM_ERROR_STACK_POP;
    }
    if (oidTarget == OBJECT_INVALID)
    {
        return nResult;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        pObject->AsCPlayerCreature()->m_nCombatStylePoints += nPoints;
    }
    return nResult;
}

// PC 0x0047D5D0
int CVirtualMachineCommands::ExecuteCommandApplyEffectInRadius(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pCenter;
    int nDurationType;
    void* pStructure;
    float fDuration;
    float fRadius;
    int bIgnoreCreator;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pCenter))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nDurationType))
    {
        return VM_ERROR_STACK_POP;
    }
    int nObject = 0;
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pStructure) ||
        !pVirtualMachine->StackPopFloat(&fDuration) ||
        !pVirtualMachine->StackPopFloat(&fRadius) ||
        !pVirtualMachine->StackPopInteger(&bIgnoreCreator))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = (CGameEffect*)pStructure;
    pEffect->SetDurationType((unsigned short)nDurationType);
    pEffect->m_fDuration = fDuration;
    CObjectId oidTarget;
    CObjectId* pTargets = NULL;
    int nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pCenter->m_vPosition, OBJECT_TYPE_CREATURE, fRadius, &pTargets, TRUE);
    for (; nObject < nTargets; nObject++)
    {
        oidTarget = pTargets[nObject];
        CGameObject* pTarget;
        if ((!bIgnoreCreator || oidTarget.m_nId != m_oidObjectRunScript) && (pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)) != NULL)
        {
            CGameEffect* pCopy = new CGameEffect(pEffect, TRUE);
            if (pEffect->m_nType == 1)
            {
                pTarget->Effects_SetUpdatingEffects(TRUE);
            }
            pTarget->Effects_ApplyEffect(pCopy, FALSE, TRUE);
            pTarget->Effects_SetUpdatingEffects(FALSE);
        }
    }
    delete pEffect;
    return 0;
}

// PC 0x0047D7C0
int CVirtualMachineCommands::ExecuteCommandApplyEffectToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    int nDurationType;
    void* pStructure;
    float fDuration;

    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&nDurationType) ||
        !pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pStructure) ||
        !pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = (CGameEffect*)pStructure;
    if (pEffect->m_nType != EFFECT_TYPE_DYING && pEffect->m_nType != EFFECT_TYPE_DEATH)
    {
        pEffect->SetDurationType((unsigned short)nDurationType);
    }
    pEffect->m_fDuration = fDuration;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pCreature != NULL)
    {
        pCreature->ApplyEffect(pEffect, FALSE, FALSE);
    }
    else
    {
        delete pEffect;
    }
    return 0;
}

// PC 0x0047D8B0
int CVirtualMachineCommands::ExecuteCommandApplyVisualEffectAtPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nParam = 0;
    void* pStructure;
    int nVisualEffectId;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, &pStructure) ||
        !pVirtualMachine->StackPopInteger(&nVisualEffectId) ||
        (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nParam)))
    {
        return VM_ERROR_STACK_POP;
    }
    CScriptLocation* pLocation = (CScriptLocation*)pStructure;
    CGameObject* pArea = g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea);
    if (pArea != NULL && pArea->AsCArea() != NULL)
    {
        pArea->VisualEffect_CreateInArea((unsigned short)nVisualEffectId, TRUE, EFFECT_LOD_NEVER, pLocation->m_vPosition, 0, nParam);
    }
    delete pLocation;
    return 0;
}

// PC 0x0047D980
int CVirtualMachineCommands::ExecuteCommandApplyVisualEffectToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHeading = 0;
    unsigned int oidTarget;
    int nVisualEffectId;

    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&nVisualEffectId) ||
        (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nHeading)))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->GetCGameObject_VisualEffects() != NULL)
    {
        pObject->VisualEffect_Create((unsigned short)nVisualEffectId, TRUE, EFFECT_LOD_NEVER, 0, nHeading, OBJECT_INVALID, CExoString("Root"), CExoString("Root"), Vector(0.0f, 0.0f, 0.0f));
    }
    return 0;
}

// PC 0x0047DAD0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableCanUse(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;
    CExoString sUse;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) != CObjectStorage::RC_SUCCESS || pObject->AsCArtPlaceable() == NULL)
    {
        return 0;
    }
    if (!pVirtualMachine->StackPopString(&sUse))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPushInteger(pObject->AsCArtPlaceable()->CanUse(sUse.CStr())))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047DBC0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;
    CExoString sState;
    int nResult = 0;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        nResult = VM_ERROR_STACK_POP;
    }
    else
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) != CObjectStorage::RC_SUCCESS || pObject->AsCArtPlaceable() == NULL)
        {
            if (!pVirtualMachine->StackPushString(CExoString()))
            {
                nResult = VM_ERROR_STACK_PUSH;
            }
        }
        else
        {
            nResult = pVirtualMachine->StackPushString(pObject->AsCArtPlaceable()->GetState()) ? 0 : VM_ERROR_STACK_PUSH;
        }
    }
    return nResult;
}

// PC 0x0047DCD0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetPreviousState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;
    CExoString sState;
    int nResult = 0;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        nResult = VM_ERROR_STACK_POP;
    }
    else
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) != CObjectStorage::RC_SUCCESS || pObject->AsCArtPlaceable() == NULL)
        {
            if (!pVirtualMachine->StackPushString(CExoString()))
            {
                nResult = VM_ERROR_STACK_PUSH;
            }
        }
        else
        {
            nResult = pVirtualMachine->StackPushString(pObject->AsCArtPlaceable()->GetPreviousState()) ? 0 : VM_ERROR_STACK_PUSH;
        }
    }
    return nResult;
}

// PC 0x0047DDA0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse(int nCommandId, int nParameters)
{
    CExoString sUse;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) != CObjectStorage::RC_SUCCESS || pObject->AsCArtPlaceable() == NULL)
    {
        return 0;
    }
    if (nCommandId == COMMAND_GET_FIRST_USE)
    {
        sUse = pObject->AsCArtPlaceable()->GetUse(TRUE);
    }
    else if (nCommandId == COMMAND_GET_NEXT_USE)
    {
        sUse = pObject->AsCArtPlaceable()->GetUse(FALSE);
    }
    else
    {
        sUse = "";
    }
    if (!pVirtualMachine->StackPushString(sUse))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047DEB0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableUse(int nCommandId, int nParameters)
{
    CExoString sUse;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidPlaceable;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    unsigned int oidUser;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCArtPlaceable() != NULL)
    {
        if (!pVirtualMachine->StackPopString(&sUse))
        {
            return VM_ERROR_STACK_POP;
        }
        oidUser = CObjectId::INVALID_ID;
        if (nParameters >= 3)
        {
            pVirtualMachine->StackPopObject(&oidUser);
        }
        if (!pVirtualMachine->StackPushInteger(pObject->AsCArtPlaceable()->Use(sUse.CStr(), oidUser, FALSE) == TRUE))
        {
            return VM_ERROR_STACK_PUSH;
        }
        return 0;
    }
    if (!pVirtualMachine->StackPopString(&sUse) || !pVirtualMachine->StackPopObject(&oidUser))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047E060
int CVirtualMachineCommands::ExecuteCommandAurPostString(int nCommandId, int nParameters)
{
    CExoString sString;
    int nX;
    int nY;
    float fLife;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sString) ||
        !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nX) ||
        !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nY) ||
        !g_pAppBase->GetVirtualMachine()->StackPopFloat(&fLife))
    {
        return VM_ERROR_STACK_POP;
    }
    AurPostString(sString.CStr(), nX, nY, fLife);
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0047E160
int CVirtualMachineCommands::ExecuteCommandAttachObjectToObject(int nCommandId, int nParameters)
{
    CExoString sPartName;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidObjectA;
    unsigned int oidObjectB;
    BOOL bAttached = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidObjectA))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopObject(&oidObjectB))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopString(&sPartName))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObjectA = g_pAppBase->GetCampaign()->GetGameObject(oidObjectA);
    CGameObject* pObjectB = g_pAppBase->GetCampaign()->GetGameObject(oidObjectB);
    if (pObjectA != NULL && pObjectA->GetAnimBase() != NULL && pObjectB != NULL && pObjectB->GetAnimBase() != NULL)
    {
        Gob* pModelA = pObjectA->GetAnimBase()->GetModel(0xFF);
        Gob* pModelB = pObjectB->GetAnimBase()->GetModel(0xFF);
        Part* pPart = pModelB->GetPart(sPartName.CStr());
        EXOWARNING(pPart != NULL, "Not a valid partname!");
        if (pModelA != NULL && pPart != NULL)
        {
            pModelA->AttachToPart(pModelB, pPart, 0, 3);
            bAttached = TRUE;
        }
    }
    if (!pVirtualMachine->StackPushInteger(bAttached))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047E350
int CVirtualMachineCommands::ExecuteCommandBarkString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoLocString sText;
    unsigned int oidCreature;
    int nStrRef;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_POP;
    }
    sText.m_dwStringRef = nStrRef;
    sText.m_sString = "";
    sText.m_nTlkFlags = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject == NULL)
    {
        pObject = (CGameObject*)g_pAppBase->GetCampaign()->GetActiveArea();
    }
    else if (pObject->GetCGameObject_AI() == NULL)
    {
        pObject = (CGameObject*)pObject->GetArea();
    }
    if (pObject != NULL)
    {
        float fDuration;
        unsigned long oidPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf.m_nId;
        pObject->DisplayFloatingText(sText, oidPlayer, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender(), CExoString(""), FALSE, fDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
    }
    return 0;
}

// PC 0x0047E530
int CVirtualMachineCommands::ExecuteCommandBarkStringPlaying(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPlaying = TRUE;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        bPlaying = pObject->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    }
    if (!pVirtualMachine->StackPushInteger(bPlaying))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0047E5C0
int CVirtualMachineCommands::ExecuteCommandBeginConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidObjectToDialog = OBJECT_INVALID;
    CGameObject* pTarget = NULL;
    BOOL bStarted = FALSE;
    CExoString sResRef;
    CResRef cDialog;

    if (!pVirtualMachine->StackPopObject(&oidObjectToDialog) ||
        !pVirtualMachine->StackPopString(&sResRef))
    {
        return VM_ERROR_STACK_POP;
    }
    EXOASSERTMSG(sResRef.CStr() == NULL || sResRef.CStr()[0] == '\0', "You can no longer pass a nonblank resref in the script command BeginConversation()");
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL)
        {
            if (pObject->AsCPlayerCreature() == NULL || !pObject->AsCPlayerCreature()->GetIsStunnedOrKnockedDown())
            {
                if (oidObjectToDialog == OBJECT_INVALID)
                {
                    oidObjectToDialog = pObject->GetDelayedConversation();
                }
                pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidObjectToDialog);
                if (pTarget != NULL &&
                    (pTarget->AsCPlayerCreature() == NULL || !pTarget->AsCPlayerCreature()->GetIsStunnedOrKnockedDown()))
                {
                    pObject->ClearAllActions();
                    pTarget->ClearAllActions();
                    if (g_pAppBase->IsPlayerInCombatState())
                    {
                        g_pAppBase->DeactivatePlayerCombatAreas();
                        g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pCombatAnimation->ResetExcludingMeta(TRUE, FALSE);
                    }
                    CResRef cScriptDialog;
                    cScriptDialog = sResRef;
                    if (!cDialog.IsValid())
                    {
                        cDialog = pObject->GetConversationResRef();
                    }
                    if (pTarget->AsCPlayerCreature() != NULL)
                    {
                        bStarted = pObject->StartConversation(oidObjectToDialog, cDialog, FALSE, pObject->GetConversationOneLiner());
                    }
                    else
                    {
                        bStarted = pObject->StartConversation(m_oidObjectRunScript, cDialog, FALSE, pObject->GetConversationOneLiner());
                    }
                }
            }
            if (!bStarted)
            {
                pObject->SetLockOrientationToObject(OBJECT_INVALID);
                if (pTarget != NULL)
                {
                    pTarget->SetLockOrientationToObject(OBJECT_INVALID);
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bStarted))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x0047E880
int CVirtualMachineCommands::ExecuteCommandChangeFaction(int nCommandId, int nParameters)
{
    unsigned int oidObjectToChangeFaction;
    int nFaction = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidMemberOfFactionToJoin;
    int nStandardFaction;
    CGameObject* pObject;

    if (!pVirtualMachine->StackPopObject(&oidObjectToChangeFaction))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nCommandId == COMMAND_CHANGE_FACTION)
    {
        if (!pVirtualMachine->StackPopObject(&oidMemberOfFactionToJoin))
        {
            return VM_ERROR_STACK_POP;
        }
        if (g_pAppBase->GetCampaign()->GetGameObject(oidMemberOfFactionToJoin, &pObject) != CObjectStorage::RC_SUCCESS || pObject->GetCGameObject_AI() == NULL)
        {
            return 0;
        }
        nFaction = pObject->GetCGameObject_AI()->m_nFaction;
    }
    else if (nCommandId == COMMAND_CHANGE_TO_STANDARD_FACTION)
    {
        if (!pVirtualMachine->StackPopInteger(&nStandardFaction))
        {
            return VM_ERROR_STACK_POP;
        }
        if (nStandardFaction <= 0 || nStandardFaction > 8)
        {
            return 0;
        }
        nFaction = (unsigned short)nStandardFaction;
    }
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObjectToChangeFaction, &pObject) == CObjectStorage::RC_SUCCESS &&
        pObject->AsCPlayerCreature() == NULL &&
        pObject->GetCGameObject_AI() != NULL)
    {
        pObject->GetCGameObject_AI()->SetFaction(nFaction);
    }
    return 0;
}

// PC 0x0047E9B0
int CVirtualMachineCommands::ExecuteCommandCreateDestroyItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidOwner;
    int nItemType;
    int nCount;

    if (!pVirtualMachine->StackPopObject(&oidOwner))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nItemType))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pObject == NULL || pObject->GetCGameObject_Inventory() == NULL)
    {
        return 0;
    }
    if (nCommandId == COMMAND_CREATE_ITEM)
    {
        if (pObject->AsCCreature() != NULL)
        {
            pObject->AsCCreature()->AcquireItem((unsigned short)nItemType, (unsigned char)nCount, FALSE);
        }
        else
        {
            pObject->GetCGameObject_Inventory()->AddItem(nItemType, nCount, 0);
        }
    }
    else if (nCommandId == COMMAND_DESTROY_ITEM)
    {
        pObject->GetCGameObject_Inventory()->RemoveItem(nItemType, nCount);
    }
    return 0;
}

// PC 0x0047EAC0
int CVirtualMachineCommands::ExecuteCommandCreateGroundPile(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nItem;
    void* pStructure;

    if (!pVirtualMachine->StackPopInteger(&nItem))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, &pStructure))
    {
        return VM_ERROR_STACK_POP;
    }
    CScriptLocation* pLocation = (CScriptLocation*)pStructure;
    CGroundPile* pGroundPile = new CGroundPile();
    pGroundPile->Init(nItem, 1, pLocation->m_vPosition, pLocation->m_vOrientation, 0, 0xFFFFFFFF);
    pGroundPile->Activate();
    delete pLocation;
    return 0;
}

// PC 0x0047EBA0
int CVirtualMachineCommands::ExecuteCommandTransferItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidFrom;
    unsigned int oidTo;
    int nItemType;
    int nCount;

    if (!pVirtualMachine->StackPopObject(&oidFrom) ||
        !pVirtualMachine->StackPopObject(&oidTo) ||
        !pVirtualMachine->StackPopInteger(&nItemType) ||
        pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pFrom = g_pAppBase->GetCampaign()->GetGameObject(oidFrom);
    CGameObject* pTo = g_pAppBase->GetCampaign()->GetGameObject(oidTo);
    if (pFrom != NULL && pFrom->GetCGameObject_Inventory() != NULL && pTo != NULL && pTo->GetCGameObject_Inventory() != NULL)
    {
        pFrom->GetCGameObject_Inventory()->MoveItemTo(pTo->GetCGameObject_Inventory(), nItemType, nCount);
    }
    return 0;
}

// PC 0x0047ECA0
int CVirtualMachineCommands::ExecuteCommandClearAllActions(int nCommandId, int nParameters)
{
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            pObject->ClearAllActions();
            pObject->SetLockOrientationToObject(CObjectId::INVALID_ID);
        }
    }
    return 0;
}

// PC 0x0047ED30
int CVirtualMachineCommands::ExecuteCommandClearAMPSettings(int nCommandId, int nParameters)
{
    CAmpEffect::RemoveTop();
    return 0;
}

// PC 0x0047ED40
int CVirtualMachineCommands::ExecuteCommandEffectDamage(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    int n2DAEffect = 0;
    switch (nCommandId)
    {
    case COMMAND_EFFECT_DAMAGE_HEALTH:
        n2DAEffect = EFFECT_2DA_DAMAGE_HEALTH;
        break;
    case COMMAND_EFFECT_DAMAGE_CHI:
        n2DAEffect = EFFECT_2DA_DAMAGE_CHI;
        break;
    case COMMAND_EFFECT_DAMAGE_FOCUS:
        n2DAEffect = EFFECT_2DA_DAMAGE_FOCUS;
        break;
    case COMMAND_EFFECT_DAMAGE_DRUNK:
        n2DAEffect = EFFECT_2DA_DAMAGE_DRUNK;
        break;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, 0);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047EE20
int CVirtualMachineCommands::ExecuteCommandDeleteVarLocal(int nCommandId, int nParameters)
{
    CExoString sUnused;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    unsigned int oidObject;
    int nVarNum;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nVarNum))
    {
        return VM_ERROR_STACK_POP;
    }
    switch (nCommandId)
    {
    case COMMAND_DELETE_LOCAL_INT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyInt(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_FLOAT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyFloat(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_STRING:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyString(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_OBJECT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyObject(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_LOCATION:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyLocation(oidObject, nVarNum);
        }
        break;
    }
    return 0;
}

// PC 0x0047EF70
int CVirtualMachineCommands::ExecuteCommandDestroyCrustEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidCreature;
    int nEffectID;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_POP;
    }
    CCrustEffect::Finish(CObjectId(oidCreature), nEffectID, TRUE);
    return 0;
}

// PC 0x0047EFD0
int CVirtualMachineCommands::ExecuteCommandDestroyObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidDestroy;
    float fDelay;

    if (!pVirtualMachine->StackPopObject(&oidDestroy))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopFloat(&fDelay))
    {
        return VM_ERROR_STACK_POP;
    }
    unsigned long nCalendarDay = g_pAppBase->m_pWorldTimer->GetCalendarDayFromSeconds(fDelay);
    unsigned long nTimeOfDay = g_pAppBase->m_pWorldTimer->GetTimeOfDayFromSeconds(fDelay);
    g_pAppBase->m_pAIMaster->AddEventDeltaTime(nCalendarDay, nTimeOfDay, CObjectId(m_oidObjectRunScript), CObjectId(oidDestroy), EVENT_DESTROY_OBJECT, CAIVariantData());
    return 0;
}

// PC 0x0047F0D0
int CVirtualMachineCommands::ExecuteCommandDetachObject(int nCommandId, int nParameters)
{
    unsigned int oidObject;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetAnimBase() != NULL)
    {
        Gob* pModel = pObject->GetAnimBase()->GetModel(0xFF);
        if (pModel != NULL)
        {
            pModel->AttachToObject(NULL, NULL, 0, 3);
        }
    }
    return 0;
}

// PC 0x0047F160
int CVirtualMachineCommands::ExecuteCommandDisableCombatAI(int nCommandId, int nParameters)
{
    int bDisable = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_POP;
    }
    g_pAppBase->m_pCombat->DisableCombatAI(bDisable);
    return 0;
}

// PC 0x0047F1B0
int CVirtualMachineCommands::ExecuteCommandDisableCreatureCombatAI(int nCommandId, int nParameters)
{
    int bDisable = FALSE;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_POP;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->DisableCreatureCombatAIFromScripting(bDisable);
    }
    return 0;
}

// PC 0x0047F230
int CVirtualMachineCommands::ExecuteCommandDisableHexgrid(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidCreature;
    int bDisable;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_POP;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_bHexGridValid = !bDisable;
    }
    return 0;
}

// PC 0x0047F2B0
int CVirtualMachineCommands::ExecuteCommandDisableMusicStateChanges(int nCommandId, int nParameters)
{
    int bDisable;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_POP;
    }
    g_pExoSound->m_bDisableMusicStateChanges = bDisable;
    return 0;
}

// PC 0x0047F2F0
int CVirtualMachineCommands::ExecuteCommandDisableSoundSet(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMask;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopInteger(&nMask))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (oidCreature == OBJECT_INVALID)
    {
        for (unsigned long nCreature = 0;
             nCreature < (unsigned long)(g_pAppBase->GetCampaign()->GetListSize(g_pAppBase->GetCampaign()->m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, TRUE) +
                                         g_pAppBase->GetCampaign()->GetListSize(g_pAppBase->GetCampaign()->m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, FALSE));
             nCreature++)
        {
            CCreature* pCreature = g_pAppBase->GetCampaign()->GetTotalCreature(nCreature);
            if (pCreature != NULL)
            {
                pCreature->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
            }
        }
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
    }
    else
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            pCreature->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
        }
    }
    return 0;
}

// PC 0x0047F470
int CVirtualMachineCommands::ExecuteCommandDisplayFloatyFeedback(int nCommandId, int nParameters)
{
    CExoString sUnused1;
    CExoString sUnused2;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidObject;
    int nStrRef;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        CFloatyManager cFloatyManager;
        cFloatyManager.CreateFloatyTextFireAndForget(pObject, FLOATY_TYPE_ACQUIRE, (unsigned long)nStrRef);
    }
    return 0;
}

// PC 0x0047F5A0
int CVirtualMachineCommands::ExecuteCommandDistanceConversions(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fResult = 0.0f;
    float fDistance;

    if (!pVirtualMachine->StackPopFloat(&fDistance))
    {
        return VM_ERROR_STACK_POP;
    }
    switch (nCommandId)
    {
    case COMMAND_FEET_TO_METERS:
        fResult = fDistance * 0.3048f;
        break;
    case COMMAND_YARDS_TO_METERS:
        fResult = fDistance * 0.9144f;
        break;
    }
    return pVirtualMachine->StackPushFloat(fResult) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x0047F620
int CVirtualMachineCommands::ExecuteCommandDoDoorAction(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    int bOpen = TRUE;
    unsigned int oidTarget;
    int nAction;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nAction))
    {
        return VM_ERROR_STACK_POP;
    }
    CArtPlaceable* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)->AsCArtPlaceable();
    if (pObject != NULL && pTarget != NULL && nAction == 0)
    {
        if (nCommandId == COMMAND_DO_DOOR_ACTION)
        {
            pObject->AddActionToFront(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bOpen);
        }
        else
        {
            pObject->AddActionToFront(ACTION_INTERACTOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
    }
    return 0;
}

// PC 0x0047F730
int CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sPlotPointName;
    CExoString sImage;
    CExoLocString lsName;
    int nStrRef;

    if (nCommandId == COMMAND_DO_AUTO_SAVE_PLOT_POINT)
    {
        if (nParameters == 3)
        {
            if (!pVirtualMachine->StackPopString(&sPlotPointName))
            {
                return VM_ERROR_STACK_POP;
            }
            if (!pVirtualMachine->StackPopString(&sImage))
            {
                return VM_ERROR_STACK_POP;
            }
        }
        else if (!pVirtualMachine->StackPopString(&sImage))
        {
            return VM_ERROR_STACK_POP;
        }
        if (nParameters > 2)
        {
            if (!pVirtualMachine->StackPopInteger(&nStrRef))
            {
                return VM_ERROR_STACK_POP;
            }
            lsName.m_dwStringRef = nStrRef;
            lsName.m_sString = "";
        }
        else
        {
            lsName.m_dwStringRef = STRREF_INVALID;
            lsName.m_sString = sPlotPointName;
        }
        g_pAppBase->GetCampaign()->m_bAutoSavePlotPoint = TRUE;
        g_pAppBase->GetCampaign()->m_lsAutoSavePlotPointName = lsName;
        g_pAppBase->GetCampaign()->m_cAutoSaveImage = sImage;
    }
    else
    {
        g_pAppBase->GetCampaign()->m_bAutoSave = TRUE;
    }
    return 0;
}

// PC 0x0047F910
int CVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAbility;
    int nModifyBy;

    if (!pVirtualMachine->StackPopInteger(&nAbility))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = new CGameEffect(TRUE);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->m_nType = EFFECT_TYPE_ABILITY_DECREASE;
    pEffect->SetInteger(0, nAbility);
    pEffect->SetInteger(1, nModifyBy);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FA40
int CVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAbilityToIncrease;
    int nModifyBy;

    if (!pVirtualMachine->StackPopInteger(&nAbilityToIncrease))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = new CGameEffect(TRUE);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->m_nType = EFFECT_TYPE_ABILITY_INCREASE;
    pEffect->SetInteger(0, nAbilityToIncrease);
    pEffect->SetInteger(1, nModifyBy);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FB70
int CVirtualMachineCommands::ExecuteCommandEffectLinkEffects(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    void* pChildEffect;
    void* pParentEffect;

    CGameEffect* pEffect = new CGameEffect(TRUE);
    pEffect->m_nType = EFFECT_TYPE_LINK;
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pChildEffect))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pParentEffect))
    {
        return VM_ERROR_STACK_POP;
    }
    pEffect->SetLinked((CGameEffect*)pChildEffect, (CGameEffect*)pParentEffect);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    pEffect->UpdateLinked();
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FC80
int CVirtualMachineCommands::ExecuteCommandEffectModChi(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_CHI, 0);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FD30
int CVirtualMachineCommands::ExecuteCommandEffectModChiBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_CHI_BASE, nModifyBy);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FDD0
int CVirtualMachineCommands::ExecuteCommandEffectModHealth(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nModifyBy = 0;

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_HEALTH, 0);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FE60
int CVirtualMachineCommands::ExecuteCommandEffectModHealthBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_HEALTH_BASE, nModifyBy);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FF00
int CVirtualMachineCommands::ExecuteCommandEffectModSecondSight(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_FOCUS, 0);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FFB0
int CVirtualMachineCommands::ExecuteCommandEffectModSecondSightBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_FOCUS_BASE, nModifyBy);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480050
int CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nParameters != 1)
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nParameters))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = new CGameEffect(TRUE);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->m_nType = EFFECT_TYPE_MOVEMENT_SPEED_INCREASE;
    pEffect->SetInteger(0, nParameters);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480170
int CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nParameters != 1)
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nParameters))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = new CGameEffect(TRUE);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->m_nType = EFFECT_TYPE_MOVEMENT_SPEED_DECREASE;
    pEffect->SetInteger(0, nParameters);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480290
int CVirtualMachineCommands::ExecuteCommandEffectResurrection(int nCommandId, int nParameters)
{
    int nAddToCombatAreas = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nAddToCombatAreas))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RESURRECTION, 0);
    pEffect->SetCreator(CObjectId(m_oidObjectRunScript));
    pEffect->SetInteger(0, nAddToCombatAreas);
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_PUSH;
    }
    delete pEffect;
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00480340
int CVirtualMachineCommands::ExecuteCommandEventConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptEvent cEvent;

    EXOASSERTMSG(FALSE, "Who are you and what you using EventConversation() for?  Tell DanM");
    VM_DEBUG_PRINTF("AMF: EXECUTING COMMAND FOR CONVERSATION\n");
    cEvent.m_nType = SCRIPTEVENT_TYPE_CONVERSATION;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00480410
int CVirtualMachineCommands::ExecuteCommandEventSpellCastAt(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int bHarmful = TRUE;
    int nSpell;
    unsigned int oidCaster;

    if (!pVirtualMachine->StackPopObject(&oidCaster) ||
        !pVirtualMachine->StackPopInteger(&nSpell) ||
        (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bHarmful)))
    {
        return VM_ERROR_STACK_POP;
    }
    CScriptEvent cEvent;
    cEvent.m_nType = SCRIPTEVENT_TYPE_SPELLCASTAT;
    cEvent.SetInteger(0, nSpell);
    cEvent.SetInteger(1, bHarmful);
    cEvent.SetObjectID(0, oidCaster);
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00480530
int CVirtualMachineCommands::ExecuteCommandEventUserDefined(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nUserDefinedEventNumber;

    if (!pVirtualMachine->StackPopInteger(&nUserDefinedEventNumber))
    {
        return VM_ERROR_STACK_POP;
    }
    CScriptEvent cEvent;
    cEvent.m_nType = SCRIPTEVENT_TYPE_USERDEFINED;
    cEvent.SetInteger(0, nUserDefinedEventNumber);
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00480600
int CVirtualMachineCommands::ExecuteCommandExecuteScript(int nCommandId, int nParameters)
{
    CExoString sScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopString(&sScript))
    {
        return VM_ERROR_STACK_POP;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        pVirtualMachine->RunScript(&sScript, oidTarget, TRUE);
    }
    else
    {
        pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
    }
    return 0;
}

// PC 0x004806D0
int CVirtualMachineCommands::ExecuteCommandExploreArea(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetActiveArea()->SetAllFOWExplored();
    return 0;
}

// PC 0x004806F0
int CVirtualMachineCommands::ExecuteCommandExitPlaceableInput(int nCommandId, int nParameters)
{
    CArtPlaceable::RelinquishInput();
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00480700
int CVirtualMachineCommands::ExecuteCommandFadeObjectAlpha(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidObject;
    float fAlpha;
    float fTime;

    if (!pVirtualMachine->StackPopObject(&oidObject) ||
        !pVirtualMachine->StackPopFloat(&fAlpha) ||
        !pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (fAlpha < 0.0f || fAlpha > 1.0f)
        {
            float fClamped;
            if (fAlpha < 0.0f)
            {
                fClamped = 0.0f;
            }
            else if (fAlpha > 1.0f)
            {
                fClamped = 1.0f;
            }
            else
            {
                fClamped = fAlpha;
            }
            char szBuffer[256];
            sprintf(szBuffer, "Script %s is trying to fade alpha on creature %s to invalid value %f.  Clamping value to %f.",
                    pVirtualMachine->m_aScripts[pVirtualMachine->m_nCurrentScript].m_sName.CStr(), pObject->m_sTag.CStr(), fAlpha, fClamped);
            fAlpha = fClamped;
            EXOWARNING(FALSE, szBuffer);
        }
        if (pObject->AsCArtPlaceable() != NULL)
        {
            if (pObject->AsCArtPlaceable()->GetAnimBase() != NULL)
            {
                pObject->AsCArtPlaceable()->GetAnimBase()->FadeAlpha(fAlpha, fTime);
            }
        }
        else if (pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAnimBase() != NULL)
        {
            pObject->AsCCreature()->m_nReserved1864 = 1;
            pObject->AsCCreature()->GetAnimBase()->FadeAlpha(fAlpha, fTime);
            pObject->AsCCreature()->m_fReserved1936 = fAlpha;
        }
    }
    return pVirtualMachine->StackPushInteger(0) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00480950
int CVirtualMachineCommands::ExecuteCommandFadeScreen(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int bFadeIn;
    float fFadeDelay;
    float fFadeLength;
    Vector vFadeColor;

    if (!pVirtualMachine->StackPopInteger(&bFadeIn) ||
        !pVirtualMachine->StackPopFloat(&fFadeDelay) ||
        !pVirtualMachine->StackPopFloat(&fFadeLength) ||
        !pVirtualMachine->StackPopVector(&vFadeColor))
    {
        return VM_ERROR_STACK_POP;
    }
    if (g_pAppBase->m_pGuiManager == NULL)
    {
        return -1;
    }
    g_pAppBase->m_pGuiManager->SetFade(bFadeIn, fFadeDelay, fFadeLength, vFadeColor);
    return 0;
}

// PC 0x00480A20
int CVirtualMachineCommands::ExecuteCommandFailQuest(int nCommandId, int nParameters)
{
    CExoString sQuest;
    CResRef cQuest;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_POP;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pJournal != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pJournal->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            pQuest->FailQuest();
        }
    }
    return 0;
}

// PC 0x00480B10
int CVirtualMachineCommands::ExecuteCommandFindSubString(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sSubString;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sString) || !pVirtualMachine->StackPopString(&sSubString))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPushInteger(sString.Find(sSubString)))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00480C30
int CVirtualMachineCommands::ExecuteCommandFinishCrustEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidCreature;
    int nEffectID;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_POP;
    }
    CCrustEffect::Finish(CObjectId(oidCreature), nEffectID, FALSE);
    return 0;
}

// PC 0x00480C90
int CVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFloat;

    if (!pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_ERROR_STACK_POP;
    }
    int nResult = (int)fFloat;
    return pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00480D00
int CVirtualMachineCommands::ExecuteCommandFloatToString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFloat;
    int nWidth;
    int nDecimals;

    if (!pVirtualMachine->StackPopFloat(&fFloat) || !pVirtualMachine->StackPopInteger(&nWidth))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nWidth >= 18)
    {
        nWidth = 18;
    }
    else if (nWidth < 0)
    {
        nWidth = 0;
    }
    if (!pVirtualMachine->StackPopInteger(&nDecimals))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nDecimals >= 10)
    {
        nDecimals = 9;
    }
    else if (nDecimals < 0)
    {
        nDecimals = 0;
    }
    CExoString sFormat;
    if (nWidth < 10)
    {
        sFormat.Format("%%%1d.%02df", nWidth, nDecimals);
    }
    else
    {
        sFormat.Format("%%%2d.%02df", nWidth, nDecimals);
    }
    CExoString sResult;
    sResult.Format(sFormat.CStr(), fFloat);
    if (!pVirtualMachine->StackPushString(CExoString(sResult.CStr())))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00480EB0
int CVirtualMachineCommands::ExecuteCommandGet2DAEntry(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = 0;
    int n2DA;
    int nRow;
    int nColumn;

    if (!pVirtualMachine->StackPopInteger(&n2DA) ||
        !pVirtualMachine->StackPopInteger(&nRow) ||
        !pVirtualMachine->StackPopInteger(&nColumn))
    {
        return VM_ERROR_STACK_POP;
    }
    if (g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST) == NULL)
    {
        EXOWARNING(FALSE, "Missing scriptlist.2da");
        return VM_ERROR_STACK_PUSH;
    }
    int nTable;
    g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST)->GetINTEntry(n2DA, CExoString("2DA"), &nTable);
    C2DA* p2DA = g_pRules->m_p2DArrays->Get2DA(nTable);
    if (nCommandId == COMMAND_GET_2DA_ENTRY_STRING)
    {
        CExoString sEntry;
        if (p2DA != NULL)
        {
            p2DA->GetCExoStringEntry(nRow, nColumn, &sEntry);
        }
        if (!pVirtualMachine->StackPushString(sEntry))
        {
            nResult = VM_ERROR_STACK_PUSH;
        }
    }
    else if (nCommandId == COMMAND_GET_2DA_ENTRY_FLOAT)
    {
        float fEntry = 0.0f;
        if (p2DA != NULL)
        {
            p2DA->GetFLOATEntry(nRow, nColumn, &fEntry);
        }
        if (!pVirtualMachine->StackPushFloat(fEntry))
        {
            return VM_ERROR_STACK_PUSH;
        }
    }
    else if (nCommandId == COMMAND_GET_2DA_ENTRY_INT)
    {
        int nEntry = 0;
        if (p2DA != NULL)
        {
            p2DA->GetINTEntry(nRow, nColumn, &nEntry);
        }
        if (!pVirtualMachine->StackPushInteger(nEntry))
        {
            return VM_ERROR_STACK_PUSH;
        }
    }
    return nResult;
}

// PC 0x00481110
int CVirtualMachineCommands::ExecuteCommandGet2DASize(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = 0;
    int n2DA;

    if (!pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_POP;
    }
    if (g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST) != NULL)
    {
        int nTable = 0;
        g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST)->GetINTEntry(n2DA, CExoString("2DA"), &nTable);
        C2DA* p2DA = g_pRules->m_p2DArrays->Get2DA(nTable);
        int nSize = 0;
        if (p2DA != NULL)
        {
            if (nCommandId == COMMAND_GET_2DA_NUM_ROWS)
            {
                nSize = p2DA->GetNumRows();
            }
            else if (nCommandId == COMMAND_GET_2DA_NUM_COLUMN)
            {
                nSize = p2DA->GetNumColumns();
            }
        }
        if (!pVirtualMachine->StackPushInteger(nSize))
        {
            return VM_ERROR_STACK_PUSH;
        }
    }
    return nResult;
}

// PC 0x00481230
int CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString(int nCommandId, int nParameters)
{
    CExoString sColumn;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int n2DA;
    int nRow;

    if (!pVirtualMachine->StackPopInteger(&n2DA) ||
        !pVirtualMachine->StackPopInteger(&nRow) ||
        !pVirtualMachine->StackPopString(&sColumn))
    {
        return VM_ERROR_STACK_POP;
    }
    int nResult = 0;
    if (g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST) != NULL)
    {
        int nTable = 0;
        g_pRules->m_p2DArrays->Get2DA(TWODA_SCRIPTLIST)->GetINTEntry(n2DA, CExoString("2DA"), &nTable);
        C2DA* p2DA = g_pRules->m_p2DArrays->Get2DA(nTable);
        switch (nCommandId)
        {
        case COMMAND_GET_2DA_ENTRY_STRING_BY_STRING:
            {
                CExoString sEntry;
                if (p2DA != NULL)
                {
                    p2DA->GetCExoStringEntry(nRow, sColumn, &sEntry);
                }
                if (!pVirtualMachine->StackPushString(sEntry))
                {
                    nResult = VM_ERROR_STACK_PUSH;
                }
            }
            break;
        case COMMAND_GET_2DA_ENTRY_FLOAT_BY_STRING:
            {
                float fEntry = 0.0f;
                if (p2DA != NULL)
                {
                    p2DA->GetFLOATEntry(nRow, sColumn, &fEntry);
                }
                if (!pVirtualMachine->StackPushFloat(fEntry))
                {
                    nResult = VM_ERROR_STACK_PUSH;
                }
            }
            break;
        case COMMAND_GET_2DA_ENTRY_INT_BY_STRING:
            {
                int nEntry = 0;
                if (p2DA != NULL)
                {
                    p2DA->GetINTEntry(nRow, sColumn, &nEntry);
                }
                if (!pVirtualMachine->StackPushInteger(nEntry))
                {
                    nResult = VM_ERROR_STACK_PUSH;
                }
            }
            break;
        }
    }
    return nResult;
}

// PC 0x00481430
int CVirtualMachineCommands::ExecuteCommandGetE3Num(int nCommandId, int nParameters)
{
    return g_pAppBase->GetVirtualMachine()->StackPushInteger(g_nE3Num) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481460
int CVirtualMachineCommands::ExecuteCommandGetAbilityScore(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nScore;
    unsigned int oidCreature;
    int nAbilityType;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nAbilityType))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        if (nAbilityType == ABILITY_BODY)
        {
            nScore = pObject->AsCPlayerCreature()->GetBody();
        }
        else if (nAbilityType == ABILITY_MIND)
        {
            nScore = pObject->AsCPlayerCreature()->GetMind();
        }
        else if (nAbilityType == ABILITY_SPIRIT)
        {
            nScore = pObject->AsCPlayerCreature()->GetSpirit();
        }
    }
    return pVirtualMachine->StackPushInteger(nScore) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481530
int CVirtualMachineCommands::ExecuteCommandGetAggressivenessValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAggressiveness = 0;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nAggressiveness = pObject->AsCCreature()->m_nAggressiveness;
    }
    return pVirtualMachine->StackPushInteger(nAggressiveness) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x004815C0
int CVirtualMachineCommands::ExecuteCommandGetAILevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAILevel = -1;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nAILevel = pObject->GetAILevel();
    }
    return pVirtualMachine->StackPushInteger(nAILevel) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481650
int CVirtualMachineCommands::ExecuteCommandGetAppearance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAppearance = -1;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            nAppearance = pObject->AsCCreature()->GetAppearanceType();
        }
        else if (pObject->AsCArtPlaceable() != NULL)
        {
            nAppearance = ((CResArtPlaceable*)pObject->AsCArtPlaceable()->m_pStaticCResObject)->m_nAppearance;
        }
    }
    return pVirtualMachine->StackPushInteger(nAppearance) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481700
int CVirtualMachineCommands::ExecuteCommandGetAreaState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAreaTag;

    if (!pVirtualMachine->StackPopString(&sAreaTag))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->GetAreaStateByTag(sAreaTag)))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x004817E0
int CVirtualMachineCommands::ExecuteCommandGetArea(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sUnused;
    unsigned int oidArea;
    unsigned int oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        if (pObject->GetIsObjectValid() == TRUE)
        {
            CArea* pArea = pObject->GetArea();
            if (pArea != NULL)
            {
                oidArea = pArea->m_oidSelf.m_nId;
            }
        }
        else if (pObject->AsCArea() != NULL)
        {
            oidArea = pObject->m_oidSelf.m_nId;
        }
    }
    if (!pVirtualMachine->StackPushObject(oidArea))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00481910
int CVirtualMachineCommands::ExecuteCommandGetArtPlaceableTransparent(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bTransparent = FALSE;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        bTransparent = pObject->AsCArtPlaceable()->m_bTransparent;
    }
    return pVirtualMachine->StackPushInteger(bTransparent) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x004819A0
int CVirtualMachineCommands::ExecuteCommandGetAttackPattern(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAttackPattern = -1;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        nAttackPattern = pCreature->m_pCombatAI->m_nAttackPattern;
    }
    return pVirtualMachine->StackPushInteger(nAttackPattern) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481A20
int CVirtualMachineCommands::ExecuteCommandGetAutoBalance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAutoBalance = 0;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature != NULL)
    {
        nAutoBalance = pCreature->GetAutoBalance();
    }
    return pVirtualMachine->StackPushInteger(nAutoBalance) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481AA0
int CVirtualMachineCommands::ExecuteCommandGetAvoidCombatState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int bAvoid;
    unsigned int oidCreature;
    int nState;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (!pVirtualMachine->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_POP;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        bAvoid = pCreature->m_pCombatAI->GetAvoidCombatState(nState);
    }
    return pVirtualMachine->StackPushInteger(bAvoid) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481B30
int CVirtualMachineCommands::ExecuteCommandGetBlockingDoor(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidDoor;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        oidDoor = pObject->AsCCreature()->m_oidBlockingDoor.m_nId;
    }
    return pVirtualMachine->StackPushObject(oidDoor) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481BA0
int CVirtualMachineCommands::ExecuteCommandGetBuildNumber(int nCommandId, int nParameters)
{
    return g_pAppBase->GetVirtualMachine()->StackPushInteger(g_pAppBase->m_nBuildNumber) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481BC0
int CVirtualMachineCommands::ExecuteCommandGetBuildType(int nCommandId, int nParameters)
{
    if (g_bPreOrder)
    {
        return g_pAppBase->GetVirtualMachine()->StackPushInteger(BUILDTYPE_PREORDER) ? 0 : VM_ERROR_STACK_PUSH;
    }
    if (g_bCoverMount)
    {
        return g_pAppBase->GetVirtualMachine()->StackPushInteger(BUILDTYPE_COVERMOUNT) ? 0 : VM_ERROR_STACK_PUSH;
    }
    if (g_bKiosk)
    {
        return g_pAppBase->GetVirtualMachine()->StackPushInteger(BUILDTYPE_KIOSK) ? 0 : VM_ERROR_STACK_PUSH;
    }
    return g_pAppBase->GetVirtualMachine()->StackPushInteger(g_nE3Num != 0) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481C50
int CVirtualMachineCommands::ExecuteCommandGetCameraTag(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sTag("");

    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        if (nCommandId == COMMAND_GET_CAMERA_TAG_ENTRY)
        {
            sTag = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript)->GetCameraTagEntry();
        }
        else if (nCommandId == COMMAND_GET_CAMERA_TAG_REPLIES)
        {
            sTag = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript)->GetCameraTagReplies();
        }
    }
    if (!pVirtualMachine->StackPushString(sTag))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00481D50
int CVirtualMachineCommands::ExecuteCommandGetCharm(int nCommandId, int nParameters)
{
    int nCharm;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCharm = pObject->AsCCreature()->GetCharm();
    }
    return pVirtualMachine->StackPushInteger(nCharm) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481DE0
int CVirtualMachineCommands::ExecuteCommandGetChapter(int nCommandId, int nParameters)
{
    return g_pAppBase->GetVirtualMachine()->StackPushInteger(g_pAppBase->GetCampaign()->m_nReserved416) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481E10
int CVirtualMachineCommands::ExecuteCommandSetCharm(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->m_nCharm = nValue;
    }
    return 0;
}

// PC 0x00481EA0
int CVirtualMachineCommands::ExecuteCommandSetChapter(int nCommandId, int nParameters)
{
    int nChapter;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nChapter))
    {
        return VM_ERROR_STACK_POP;
    }
    g_pAppBase->GetCampaign()->m_nReserved416 = nChapter;
    return 0;
}

// PC 0x00481EE0
int CVirtualMachineCommands::ExecuteCommandGetIntimidate(int nCommandId, int nParameters)
{
    int nIntimidate;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nIntimidate = pObject->AsCCreature()->GetIntimidate();
    }
    return pVirtualMachine->StackPushInteger(nIntimidate) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00481F70
int CVirtualMachineCommands::ExecuteCommandSetInitialCombatCameraAngle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bSet;
    float fCameraAngle = -45.0f;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject) || !pVirtualMachine->StackPopFloat(&fCameraAngle))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCTrigger() != NULL)
    {
        pObject->AsCTrigger()->m_pCombatAreaInfo->m_fInitialCameraAngle = fCameraAngle;
        bSet = TRUE;
    }
    return pVirtualMachine->StackPushInteger(bSet) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482020
int CVirtualMachineCommands::ExecuteCommandSetIntimidate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->m_nIntimidate = nValue;
    }
    return 0;
}

// PC 0x004820B0
int CVirtualMachineCommands::ExecuteCommandGetIntuition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nIntuition = 0;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nIntuition = pObject->AsCCreature()->GetIntuition();
    }
    return pVirtualMachine->StackPushInteger(nIntuition) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482140
int CVirtualMachineCommands::ExecuteCommandSetIntuition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->m_nIntuition = nValue;
    }
    return 0;
}

// PC 0x004821D0
int CVirtualMachineCommands::ExecuteCommandGetClassInformation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        if (nCommandId == COMMAND_GET_CLASS)
        {
            nResult = pObject->AsCPlayerCreature()->m_nClass;
        }
        else if (nCommandId == COMMAND_GET_LEVEL)
        {
            nResult = pObject->AsCPlayerCreature()->m_nLevel;
        }
    }
    return pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482280
int CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nState;
    int nEmotion = 0;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    if (nCommandId == COMMAND_SET_CREATURE_EMOTIONAL_STATE && !pVirtualMachine->StackPopInteger(&nEmotion))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (nCommandId == COMMAND_GET_CREATURE_EMOTIONAL_STATE)
        {
            nState = pObject->AsCCreature()->m_nReserved1840;
        }
        else if (nCommandId == COMMAND_SET_CREATURE_EMOTIONAL_STATE)
        {
            pObject->AsCCreature()->SetEmotion((ECreatureEmotions)nEmotion, TRUE, 0.0f);
            return 0;
        }
    }
    if (nCommandId != COMMAND_GET_CREATURE_EMOTIONAL_STATE)
    {
        return 0;
    }
    if (!pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_PUSH;
    }
    return 0;
}

// PC 0x00482380
int CVirtualMachineCommands::ExecuteCommandSetDialogShotConstraint(int nCommandId, int nParameters)
{
    int nConstraint;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nConstraint))
    {
        return VM_ERROR_STACK_POP;
    }
    g_pAppBase->GetCampaign()->m_nDialogShotConstraint = nConstraint;
    return 0;
}

// PC 0x00482420
int CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fProbability = 0.0f;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_GET_COMBAT_PROB_ATTACK:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_ATTACK);
            break;
        case COMMAND_GET_COMBAT_PROB_BLOCK:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_BLOCK);
            break;
        case COMMAND_GET_COMBAT_PROB_HEAL:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_HEAL);
            break;
        case COMMAND_GET_COMBAT_PROB_MOVE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_MOVE);
            break;
        case COMMAND_GET_COMBAT_PROB_SWITCH_STYLE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_SWITCH);
            break;
        case COMMAND_GET_COMBAT_PROB_IDLE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_IDLE);
            break;
        }
    }
    return pVirtualMachine->StackPushFloat(fProbability) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482510
int CVirtualMachineCommands::ExecuteCommandGetCombatTeam(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCombatTeam = 0;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCombatTeam = pObject->AsCCreature()->m_nCombatTeam;
    }
    return pVirtualMachine->StackPushInteger(nCombatTeam) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x004825A0
int CVirtualMachineCommands::ExecuteCommandGetCombatTemplate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCombatTemplate = 0;
    unsigned int oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCombatTemplate = pObject->AsCCreature()->m_nCombatTemplate;
    }
    return pVirtualMachine->StackPushInteger(nCombatTemplate) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482720
int CVirtualMachineCommands::ExecuteCommandGetCommandable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    unsigned int oidTarget = m_oidObjectRunScript;
    BOOL bCommandable = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        bCommandable = pObject->GetAIActive();
    }
    return pVirtualMachine->StackPushInteger(bCommandable) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482860
int CVirtualMachineCommands::ExecuteCommandGetPlayerConversationOwner(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    return pVirtualMachine->StackPushObject(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetConversationOwner()) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482A70
int CVirtualMachineCommands::ExecuteCommandGetCreatureRank(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nRank = 0;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nRank = pObject->AsCCreature()->GetRank();
    }
    return pVirtualMachine->StackPushInteger(nRank) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482B00
int CVirtualMachineCommands::ExecuteCommandGetCreatureSize(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fHeight = 0.0f;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        fHeight = pObject->AsCCreature()->m_pAppearance->GetHeight();
    }
    return pVirtualMachine->StackPushFloat(fHeight) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x00482C60
int CVirtualMachineCommands::ExecuteCommandGetCurrentStyle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyle = 0;
    unsigned int oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_POP;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nStyle = pObject->AsCCreature()->GetCurrentStyle();
    }
    return pVirtualMachine->StackPushInteger(nStyle) ? 0 : VM_ERROR_STACK_PUSH;
}

// PC 0x004A0E50
void CVirtualMachineCommands::InitializeCommands()
{
    m_pCommands = new CommandFunction[COMMAND_COUNT];
    for (int nCommand = 0; nCommand < COMMAND_COUNT; nCommand++)
    {
        m_pCommands[nCommand] = NULL;
    }

    m_pCommands[COMMAND_ABS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACOS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACQUIRE_HENCHMAN_STORE] = &CVirtualMachineCommands::ExecuteCommandAcquireHenchmanStore;
    m_pCommands[COMMAND_ACTION_CAST_SPELL] = &CVirtualMachineCommands::ExecuteCommandActionCastSpell;
    m_pCommands[COMMAND_ACTION_CLOSE_DOOR] = &CVirtualMachineCommands::ExecuteCommandActionCloseDoor;
    m_pCommands[COMMAND_ACTION_DO_COMMAND] = &CVirtualMachineCommands::ExecuteCommandActionDoCommand;
    m_pCommands[COMMAND_ACTION_FOLLOW_CREATURE] = &CVirtualMachineCommands::ExecuteCommandActionFollowCreature;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveToPoint;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveToObject;
    m_pCommands[COMMAND_ACTION_GIVE_ITEM] = &CVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_JUMP_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_ACTION_JUMP_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_ACTION_LOCK_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject;
    m_pCommands[COMMAND_ACTION_MOVE_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveToPoint;
    m_pCommands[COMMAND_ACTION_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveToObject;
    m_pCommands[COMMAND_ACTION_OPEN_DOOR] = &CVirtualMachineCommands::ExecuteCommandActionOpenDoor;
    m_pCommands[COMMAND_ACTION_PAUSE_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionPauseConversation;
    m_pCommands[COMMAND_ACTION_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_ACTION_PLAYER_COMBAT] = &CVirtualMachineCommands::ExecuteCommandActionPlayerCombat;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_2D] = &CVirtualMachineCommands::ExecuteCommandActionPlaySound2D;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_3D] = &CVirtualMachineCommands::ExecuteCommandActionPlaySound3D;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_AT_POSITION] = &CVirtualMachineCommands::ExecuteCommandActionPlaySoundAtPosition;
    m_pCommands[COMMAND_ACTION_RANDOM_WALK] = &CVirtualMachineCommands::ExecuteCommandActionRandomWalk;
    m_pCommands[COMMAND_ACTION_RESUME_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionResumeConversation;
    m_pCommands[COMMAND_ACTION_SET_FACING] = &CVirtualMachineCommands::ExecuteCommandActionSetFacing;
    m_pCommands[COMMAND_ACTION_SPEAK_STRING_BY_STR_REF] = &CVirtualMachineCommands::ExecuteCommandActionSpeakStrRef;
    m_pCommands[COMMAND_ACTION_START_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionStartConversation;
    m_pCommands[COMMAND_ACTION_TAKE_ITEM] = &CVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_UNLOCK_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_WAIT] = &CVirtualMachineCommands::ExecuteCommandActionWait;
    m_pCommands[COMMAND_ACTIVATE_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandActivateHenchman;
    m_pCommands[COMMAND_ADD_COMBAT_STYLE] = &CVirtualMachineCommands::ExecuteCommandAddCombatStyle;
    m_pCommands[COMMAND_ADD_COMBAT_AREA_PARTICIPANT] = &CVirtualMachineCommands::ExecuteCommandAddCombatAreaParticipant;
    m_pCommands[COMMAND_ADD_COMBAT_AREA_TEAM] = &CVirtualMachineCommands::ExecuteCommandAddCombatAreaTeam;
    m_pCommands[COMMAND_ADD_COMBAT_STYLE_POINTS] = &CVirtualMachineCommands::ExecuteCommandAddCombatStylePoints;
    m_pCommands[COMMAND_ADD_KNOWN_RECIPE] = &CVirtualMachineCommands::ExecuteCommandAddKnownRecipe;
    m_pCommands[COMMAND_ALLOW_QUICK_TRAVEL] = &CVirtualMachineCommands::ExecuteCommandAllowQuickTravel;
    m_pCommands[COMMAND_ANGLE_TO_VECTOR] = &CVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_ANIMATE_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandAnimateAccumulationRatio;
    m_pCommands[COMMAND_ANIMATE_BRIGHTENING] = &CVirtualMachineCommands::ExecuteCommandAnimateBrightening;
    m_pCommands[COMMAND_ANIMATE_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogColour;
    m_pCommands[COMMAND_ANIMATE_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogNear;
    m_pCommands[COMMAND_ANIMATE_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogFar;
    m_pCommands[COMMAND_ANIMATE_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandAnimateForceDistortion;
    m_pCommands[COMMAND_ANIMATE_NOISE] = &CVirtualMachineCommands::ExecuteCommandAnimateNoise;
    m_pCommands[COMMAND_ANIMATE_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanFresnel;
    m_pCommands[COMMAND_ANIMATE_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanHeight;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveClip;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_HEIGHTS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveHeight;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_OFFSETS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveOffset;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_FREQS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveFreq;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirX;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirY;
    m_pCommands[COMMAND_ANIMATE_PIXEL_FLARE_THRESHOLD] = &CVirtualMachineCommands::ExecuteCommandAnimatePixelFlareThreshold;
    m_pCommands[COMMAND_ANIMATE_RESTORE_ROOM_DEFAULTS] = &CVirtualMachineCommands::ExecuteCommandAnimateRestoreRoomDefaults;
    m_pCommands[COMMAND_ANIMATE_SATURATION] = &CVirtualMachineCommands::ExecuteCommandAnimateSaturation;
    m_pCommands[COMMAND_ANIMATE_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandAnimateWindDirection;
    m_pCommands[COMMAND_ANIMATE_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandAnimateWindVariation;
    m_pCommands[COMMAND_APPLY_EFFECT_IN_RADIUS] = &CVirtualMachineCommands::ExecuteCommandApplyEffectInRadius;
    m_pCommands[COMMAND_APPLY_EFFECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandApplyEffectToObject;
    m_pCommands[COMMAND_APPLY_STYLE_ADVANCE_LINE] = &CVirtualMachineCommands::ExecuteCommandApplyStyleAdvanceLine;
    m_pCommands[COMMAND_APPLY_VISUAL_EFFECT_AT_LOCATION] = &CVirtualMachineCommands::ExecuteCommandApplyVisualEffectAtPoint;
    m_pCommands[COMMAND_APPLY_VISUAL_EFFECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandApplyVisualEffectToObject;
    m_pCommands[COMMAND_ASIN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ASSIGN_COMMAND] = &CVirtualMachineCommands::ExecuteCommandAssignCommand;
    m_pCommands[COMMAND_ATTACH_OBJECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandAttachObjectToObject;
    m_pCommands[COMMAND_ATAN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_AUR_POST_STRING] = &CVirtualMachineCommands::ExecuteCommandAurPostString;
    m_pCommands[COMMAND_BARK_STRING] = &CVirtualMachineCommands::ExecuteCommandBarkString;
    m_pCommands[COMMAND_BARK_STRING_PLAYING] = &CVirtualMachineCommands::ExecuteCommandBarkStringPlaying;
    m_pCommands[COMMAND_BEGIN_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandBeginConversation;
    m_pCommands[COMMAND_CAN_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableCanUse;
    m_pCommands[COMMAND_CHANGE_COMBAT_BUTTON_STATE] = &CVirtualMachineCommands::ExecuteCommandChangeCombatButtonState;
    m_pCommands[COMMAND_CHANGE_FACTION] = &CVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CHANGE_TO_STANDARD_FACTION] = &CVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CLEAN_CUTSCENE_MOVE_QUEUE] = &CVirtualMachineCommands::ExecuteCommandCleanCutsceneMoveQueue;
    m_pCommands[COMMAND_CLEAR_ALL_ACTIONS] = &CVirtualMachineCommands::ExecuteCommandClearAllActions;
    m_pCommands[COMMAND_CLEAR_ALL_EFFECTS] = &CVirtualMachineCommands::ExecuteCommandClearAllEffects;
    m_pCommands[COMMAND_CLEAR_COMBAT_ANIMATIONS] = &CVirtualMachineCommands::ExecuteCommandClearCombatAnimations;
    m_pCommands[COMMAND_CLEAR_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandClearScoreBoard;
    m_pCommands[COMMAND_CLEAR_AMP_SETTINGS] = &CVirtualMachineCommands::ExecuteCommandClearAMPSettings;
    m_pCommands[COMMAND_CLEAR_DELAY_COMMANDS] = &CVirtualMachineCommands::ExecuteCommandClearDelayCommands;
    m_pCommands[COMMAND_COMBAT_MOVE_CREATURE] = &CVirtualMachineCommands::ExecuteCommandCombatMoveCreature;
    m_pCommands[COMMAND_CONSOLE_COMMAND] = &CVirtualMachineCommands::ExecuteCommandConsoleCommand;
    m_pCommands[COMMAND_CREATE_2DA_EFFECT] = &CVirtualMachineCommands::ExecuteCommandCreate2DAEffect;
    m_pCommands[COMMAND_CREATE_2DA_EFFECT_BY_LABEL] = &CVirtualMachineCommands::ExecuteCommandCreate2DAEffectByLabel;
    m_pCommands[COMMAND_CREATE_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandCreateCrustEffect;
    m_pCommands[COMMAND_CREATE_GROUND_PILE] = &CVirtualMachineCommands::ExecuteCommandCreateGroundPile;
    m_pCommands[COMMAND_CREATE_ITEM] = &CVirtualMachineCommands::ExecuteCommandCreateDestroyItem;
    m_pCommands[COMMAND_CREATE_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCreateObject;
    m_pCommands[COMMAND_CREATE_RANDOM_REWARD] = &CVirtualMachineCommands::ExecuteCommandCreateRandomReward;
    m_pCommands[COMMAND_CREATE_RANDOM_REWARD_TAG] = &CVirtualMachineCommands::ExecuteCommandCreateRandomReward;
    m_pCommands[COMMAND_DESTROY_ITEM] = &CVirtualMachineCommands::ExecuteCommandCreateDestroyItem;
    m_pCommands[COMMAND_TRANSFER_ITEM] = &CVirtualMachineCommands::ExecuteCommandTransferItem;
    m_pCommands[COMMAND_ZZ_CUT_COMPLETE_QUEST] = &CVirtualMachineCommands::ExecuteCommandCompleteQuest;
    m_pCommands[COMMAND_COS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_CUTSCENE_SET_ANIM_SCALE] = &CVirtualMachineCommands::ExecuteCommandCutsceneAnimScale;
    m_pCommands[COMMAND_CUTSCENE_BOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneBoom;
    m_pCommands[COMMAND_CUTSCENE_CLEAR_TARGET] = &CVirtualMachineCommands::ExecuteCommandCutsceneClearTarget;
    m_pCommands[COMMAND_CUTSCENE_CAMERA_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneCameraAnimation;
    m_pCommands[COMMAND_CUTSCENE_DOLLY] = &CVirtualMachineCommands::ExecuteCommandCutsceneDolly;
    m_pCommands[COMMAND_CUTSCENE_ENABLE_ALL_TRIGGERS] = &CVirtualMachineCommands::ExecuteCommandCutsceneEnableAllTriggers;
    m_pCommands[COMMAND_CUTSCENE_FORCE_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneForceAnimation;
    m_pCommands[COMMAND_CUTSCENE_GET_DIALOG_SIDE] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetDialogSide;
    m_pCommands[COMMAND_CUTSCENE_GET_LISTENER] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetSpeakerListener;
    m_pCommands[COMMAND_CUTSCENE_GET_OBJECT_ANIM] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectAnim;
    m_pCommands[COMMAND_CUTSCENE_GET_OBJECT_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectHeight;
    m_pCommands[COMMAND_CUTSCENE_GET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetPositionOrientation;
    m_pCommands[COMMAND_CUTSCENE_GET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetPositionOrientation;
    m_pCommands[COMMAND_CUTSCENE_GET_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetSpeakerListener;
    m_pCommands[COMMAND_CUTSCENE_LOAD_CAMERA] = &CVirtualMachineCommands::ExecuteCommandCutsceneLoadWaypoint;
    m_pCommands[COMMAND_CUTSCENE_LOAD_RIM] = &CVirtualMachineCommands::ExecuteCommandConsoleCommand;
    m_pCommands[COMMAND_CUTSCENE_UNLOAD_RIM] = &CVirtualMachineCommands::ExecuteCommandConsoleCommand;
    m_pCommands[COMMAND_CUTSCENE_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneMoveToObject;
    m_pCommands[COMMAND_CUTSCENE_MOVE_TO_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneMoveToPosition;
    m_pCommands[COMMAND_CUTSCENE_ORBIT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneOrbitObject;
    m_pCommands[COMMAND_CUTSCENE_ORBIT_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneOrbitPosition;
    m_pCommands[COMMAND_CUTSCENE_PAN] = &CVirtualMachineCommands::ExecuteCommandCutscenePan;
    m_pCommands[COMMAND_CUTSCENE_WAIT_ON_SOUND_READY] = &CVirtualMachineCommands::ExecuteCommandCutsceneWaitOnSoundReady;
    m_pCommands[COMMAND_CUTSCENE_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePlayAnimation;
    m_pCommands[COMMAND_CUTSCENE_PROP_ATTACH] = &CVirtualMachineCommands::ExecuteCommandCutscenePropAttach;
    m_pCommands[COMMAND_CUTSCENE_PROP_DETACH] = &CVirtualMachineCommands::ExecuteCommandCutscenePropDetach;
    m_pCommands[COMMAND_CUTSCENE_PROP_LOAD] = &CVirtualMachineCommands::ExecuteCommandCutscenePropLoad;
    m_pCommands[COMMAND_CUTSCENE_PROP_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropPlayAnimation;
    m_pCommands[COMMAND_CUTSCENE_PROP_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropSetPosition;
    m_pCommands[COMMAND_CUTSCENE_PROP_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropSetOrientation;
    m_pCommands[COMMAND_CUTSCENE_PROP_UNLOAD] = &CVirtualMachineCommands::ExecuteCommandCutscenePropUnload;
    m_pCommands[COMMAND_ZZ_CUT_GET_AREA_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneResetZoomOnConversation;
    m_pCommands[COMMAND_CUTSCENE_ROLL] = &CVirtualMachineCommands::ExecuteCommandCutsceneRoll;
    m_pCommands[COMMAND_CUTSCENE_SET_ZOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetZoom;
    m_pCommands[COMMAND_CUTSCENE_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetOrientation;
    m_pCommands[COMMAND_CUTSCENE_STOP_ORBIT] = &CVirtualMachineCommands::ExecuteCommandCutsceneStopOrbit;
    m_pCommands[COMMAND_CUTSCENE_STOP] = &CVirtualMachineCommands::ExecuteCommandCutsceneStop;
    m_pCommands[COMMAND_CUTSCENE_STUNT_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneStuntAnimation;
    m_pCommands[COMMAND_CUTSCENE_STUNT_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntPosition;
    m_pCommands[COMMAND_CUTSCENE_STUNT_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntOrientation;
    m_pCommands[COMMAND_CUTSCENE_DIALOG_SHOT] = &CVirtualMachineCommands::ExecuteCommandCutsceneDialogShot;
    m_pCommands[COMMAND_CUTSCENE_DIALOG_SHOT_VERIFIED] = &CVirtualMachineCommands::ExecuteCommandCutsceneDialogShot;
    m_pCommands[COMMAND_CUTSCENE_TARGET_MIDPOINT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetMidpoint;
    m_pCommands[COMMAND_CUTSCENE_TARGET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetPosition;
    m_pCommands[COMMAND_CUTSCENE_TARGET_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetObject;
    m_pCommands[COMMAND_CUTSCENE_TILT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTilt;
    m_pCommands[COMMAND_CUTSCENE_TRUCK] = &CVirtualMachineCommands::ExecuteCommandCutsceneTruck;
    m_pCommands[COMMAND_CUTSCENE_GET_WAYPOINT_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneWaypointOrientation;
    m_pCommands[COMMAND_CUTSCENE_ZOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneZoom;
    m_pCommands[COMMAND_D_10] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_100] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_12] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_2] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_20] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_3] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_4] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_6] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_8] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_DEACTIVATE_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandDeactivateHenchman;
    m_pCommands[COMMAND_DELAY_COMMAND] = &CVirtualMachineCommands::ExecuteCommandDelayCommand;
    m_pCommands[COMMAND_DELETE_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DESIGNER_ASSERT] = &CVirtualMachineCommands::ExecuteCommandDesignerAssert;
    m_pCommands[COMMAND_DESTROY_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandDestroyCrustEffect;
    m_pCommands[COMMAND_DESTROY_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDestroyObject;
    m_pCommands[COMMAND_DETACH_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDetachObject;
    m_pCommands[COMMAND_SHOW_DIALOG_BOX] = &CVirtualMachineCommands::ExecuteCommandDialogBox;
    m_pCommands[COMMAND_DISABLE_ALL_COMBAT_BUTTONS] = &CVirtualMachineCommands::ExecuteCommandDisableAllCombatButtons;
    m_pCommands[COMMAND_SET_DISABLE_COMBAT_AI] = &CVirtualMachineCommands::ExecuteCommandDisableCombatAI;
    m_pCommands[COMMAND_DISABLE_EVADE] = &CVirtualMachineCommands::ExecuteCommandDisableEvade;
    m_pCommands[COMMAND_SET_DISABLE_CREATURE_COMBAT_AI] = &CVirtualMachineCommands::ExecuteCommandDisableCreatureCombatAI;
    m_pCommands[COMMAND_DISABLE_HEXGRID] = &CVirtualMachineCommands::ExecuteCommandDisableHexgrid;
    m_pCommands[COMMAND_DISABLE_MUSIC_STATE_CHANGES] = &CVirtualMachineCommands::ExecuteCommandDisableMusicStateChanges;
    m_pCommands[COMMAND_DISABLE_SOUND_SET] = &CVirtualMachineCommands::ExecuteCommandDisableSoundSet;
    m_pCommands[COMMAND_DISPLAY_FLOATY_FEEDBACK] = &CVirtualMachineCommands::ExecuteCommandDisplayFloatyFeedback;
    m_pCommands[COMMAND_DO_DOOR_ACTION] = &CVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_DO_AUTO_SAVE_PLOT_POINT] = &CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint;
    m_pCommands[COMMAND_DO_AUTO_SAVE] = &CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint;
    m_pCommands[COMMAND_DO_PLACEABLE_OBJECT_ACTION] = &CVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_EFFECT_ABILITY_INCREASE] = &CVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease;
    m_pCommands[COMMAND_EFFECT_ABILITY_DECREASE] = &CVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease;
    m_pCommands[COMMAND_EFFECT_LINK_EFFECTS] = &CVirtualMachineCommands::ExecuteCommandEffectLinkEffects;
    m_pCommands[COMMAND_EFFECT_DAMAGE_CHI] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_DRUNK] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_FOCUS] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_HEALTH] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAZED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_DEATH] = &CVirtualMachineCommands::ExecuteCommandEffectDeath;
    m_pCommands[COMMAND_EFFECT_EVADE] = &CVirtualMachineCommands::ExecuteCommandEffectEvade;
    m_pCommands[COMMAND_EFFECT_MODIFY_CHI] = &CVirtualMachineCommands::ExecuteCommandEffectModChi;
    m_pCommands[COMMAND_EFFECT_MODIFY_CHI_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModChiBase;
    m_pCommands[COMMAND_EFFECT_MODIFY_HEALTH] = &CVirtualMachineCommands::ExecuteCommandEffectModHealth;
    m_pCommands[COMMAND_EFFECT_MODIFY_HEALTH_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModHealthBase;
    m_pCommands[COMMAND_EFFECT_MODIFY_FOCUS] = &CVirtualMachineCommands::ExecuteCommandEffectModSecondSight;
    m_pCommands[COMMAND_EFFECT_MODIFY_FOCUS_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModSecondSightBase;
    m_pCommands[COMMAND_EFFECT_PARALYZED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_RESURRECTION] = &CVirtualMachineCommands::ExecuteCommandEffectResurrection;
    m_pCommands[COMMAND_EFFECT_SLOWED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_INCREASE] = &CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_DECREASE] = &CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease;
    m_pCommands[COMMAND_EFFECT_POISON] = &CVirtualMachineCommands::ExecuteCommandEffectPoison;
    m_pCommands[COMMAND_ENABLE_ALL_COMBAT_BUTTONS] = &CVirtualMachineCommands::ExecuteCommandEnableAllCombatButtons;
    m_pCommands[COMMAND_ENABLE_DEPTH_OF_FIELD] = &CVirtualMachineCommands::ExecuteCommandEnableDepthOfField;
    m_pCommands[COMMAND_ENABLE_ORIENTATION_CHANGES] = &CVirtualMachineCommands::ExecuteCommandEnableOrientationChanges;
    m_pCommands[COMMAND_CUTSCENE_END] = &CVirtualMachineCommands::ExecuteCommandEndCutscene;
    m_pCommands[COMMAND_END_GAME] = &CVirtualMachineCommands::ExecuteCommandEndGame;
    m_pCommands[COMMAND_END_SPEED_BLUR] = &CVirtualMachineCommands::ExecuteCommandSpeedBlur;
    m_pCommands[COMMAND_EVENT_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandEventConversation;
    m_pCommands[COMMAND_EVENT_SPELL_CAST_AT] = &CVirtualMachineCommands::ExecuteCommandEventSpellCastAt;
    m_pCommands[COMMAND_EVENT_USER_DEFINED] = &CVirtualMachineCommands::ExecuteCommandEventUserDefined;
    m_pCommands[COMMAND_EXECUTE_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandExecuteScript;
    m_pCommands[COMMAND_ZZ_CUT_GET_ALIGNMENT_GOOD_EVIL] = &CVirtualMachineCommands::ExecuteCommandExitPlaceableInput;
    m_pCommands[COMMAND_EXPLORE_AREA] = &CVirtualMachineCommands::ExecuteCommandExploreArea;
    m_pCommands[COMMAND_FABS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_FADE_OBJECT_ALPHA] = &CVirtualMachineCommands::ExecuteCommandFadeObjectAlpha;
    m_pCommands[COMMAND_FADE_SCREEN] = &CVirtualMachineCommands::ExecuteCommandFadeScreen;
    m_pCommands[COMMAND_FAIL_QUEST] = &CVirtualMachineCommands::ExecuteCommandFailQuest;
    m_pCommands[COMMAND_FEET_TO_METERS] = &CVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_FIND_SUB_STRING] = &CVirtualMachineCommands::ExecuteCommandFindSubString;
    m_pCommands[COMMAND_FINISH_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandFinishCrustEffect;
    m_pCommands[COMMAND_FLOAT_TO_INT] = &CVirtualMachineCommands::ExecuteCommandFloatToInt;
    m_pCommands[COMMAND_FLOAT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandFloatToString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_INT] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_INT_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_FLOAT_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_STRING_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_NUM_ROWS] = &CVirtualMachineCommands::ExecuteCommandGet2DASize;
    m_pCommands[COMMAND_GET_2DA_NUM_COLUMN] = &CVirtualMachineCommands::ExecuteCommandGet2DASize;
    m_pCommands[COMMAND_GET_E3_NUM] = &CVirtualMachineCommands::ExecuteCommandGetE3Num;
    m_pCommands[COMMAND_GET_ABILITY_SCORE] = &CVirtualMachineCommands::ExecuteCommandGetAbilityScore;
    m_pCommands[COMMAND_GET_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandGetAccumulationRatio;
    m_pCommands[COMMAND_GET_AGGRESSIVENESS_VALUE] = &CVirtualMachineCommands::ExecuteCommandGetAggressivenessValue;
    m_pCommands[COMMAND_GET_AI_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetAILevel;
    m_pCommands[COMMAND_GET_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandGetAppearance;
    m_pCommands[COMMAND_GET_AREA] = &CVirtualMachineCommands::ExecuteCommandGetArea;
    m_pCommands[COMMAND_GET_AREA_STATE] = &CVirtualMachineCommands::ExecuteCommandGetAreaState;
    m_pCommands[COMMAND_GET_ART_PLACEABLE_TRANSPARENT] = &CVirtualMachineCommands::ExecuteCommandGetArtPlaceableTransparent;
    m_pCommands[COMMAND_GET_ATTACK_PATTERN] = &CVirtualMachineCommands::ExecuteCommandGetAttackPattern;
    m_pCommands[COMMAND_GET_AUTO_BALANCE] = &CVirtualMachineCommands::ExecuteCommandGetAutoBalance;
    m_pCommands[COMMAND_GET_AVOID_COMBAT_STATE] = &CVirtualMachineCommands::ExecuteCommandGetAvoidCombatState;
    m_pCommands[COMMAND_GET_BLOCKING_DOOR] = &CVirtualMachineCommands::ExecuteCommandGetBlockingDoor;
    m_pCommands[COMMAND_GET_BUILD_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetBuildNumber;
    m_pCommands[COMMAND_GET_BUILD_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetBuildType;
    m_pCommands[COMMAND_GET_CAMERA_TAG_ENTRY] = &CVirtualMachineCommands::ExecuteCommandGetCameraTag;
    m_pCommands[COMMAND_GET_CAMERA_TAG_REPLIES] = &CVirtualMachineCommands::ExecuteCommandGetCameraTag;
    m_pCommands[COMMAND_GET_CHAPTER] = &CVirtualMachineCommands::ExecuteCommandGetChapter;
    m_pCommands[COMMAND_GET_CHARM] = &CVirtualMachineCommands::ExecuteCommandGetCharm;
    m_pCommands[COMMAND_GET_CHI] = &CVirtualMachineCommands::ExecuteCommandGetChi;
    m_pCommands[COMMAND_GET_CLASS] = &CVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_COMBAT_AREA_PARTICIPANT_BY_INDEX] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByIndex;
    m_pCommands[COMMAND_GET_COMBAT_AREA_PARTICIPANT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByTag;
    m_pCommands[COMMAND_GET_COMBAT_AREA_TOTAL_PARTICIPANTS] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaTotalParticipants;
    m_pCommands[COMMAND_GET_COMBAT_COUNTER] = &CVirtualMachineCommands::ExecuteCommandGetCombatCounter;
    m_pCommands[COMMAND_GET_COMBAT_NEUTRAL_BEHAVIOR] = &CVirtualMachineCommands::ExecuteCommandGetCombatNeutralBehavior;
    m_pCommands[COMMAND_GET_COMBAT_PROB_ATTACK] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_BLOCK] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_HEAL] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_MOVE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_SWITCH_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_IDLE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_STYLE_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetCombatStyleLevel;
    m_pCommands[COMMAND_GET_COMBAT_TEAM] = &CVirtualMachineCommands::ExecuteCommandGetCombatTeam;
    m_pCommands[COMMAND_GET_COMBAT_TEMPLATE] = &CVirtualMachineCommands::ExecuteCommandGetCombatTemplate;
    m_pCommands[COMMAND_GET_COMBAT_TIMER_CURRENT] = &CVirtualMachineCommands::ExecuteCommandGetCombatTimerCurrent;
    m_pCommands[COMMAND_GET_COMBAT_TIMER_ON] = &CVirtualMachineCommands::ExecuteCommandGetCombatTimerOn;
    m_pCommands[COMMAND_GET_COMMANDABLE] = &CVirtualMachineCommands::ExecuteCommandGetCommandable;
    m_pCommands[COMMAND_GET_CONVERSATION_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetConversationNumber;
    m_pCommands[COMMAND_GET_CONVERSATION_OWNER_FOR_CAMERA] = &CVirtualMachineCommands::ExecuteCommandGetConversationOwnerForCamera;
    m_pCommands[COMMAND_GET_CONVERSATION_RESREF] = &CVirtualMachineCommands::ExecuteCommandGetConversationResref;
    m_pCommands[COMMAND_GET_CREATURE_RANK] = &CVirtualMachineCommands::ExecuteCommandGetCreatureRank;
    m_pCommands[COMMAND_GET_CREATURE_SIZE] = &CVirtualMachineCommands::ExecuteCommandGetCreatureSize;
    m_pCommands[COMMAND_GET_CURRENT_ACTION] = &CVirtualMachineCommands::ExecuteCommandGetCurrentAction;
    m_pCommands[COMMAND_GET_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetCurrentStyle;
    m_pCommands[COMMAND_GET_CURRENT_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetCurrentCombatArea;
    m_pCommands[COMMAND_GET_CUTSCENE_FROM_SCRIPT_COMMAND] = &CVirtualMachineCommands::ExecuteCommandGetCutsceneFromScriptCommand;
    m_pCommands[COMMAND_GET_DAMAGE_DEALT_BY_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetDamageDealtByType;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN] = &CVirtualMachineCommands::ExecuteCommandGetDistanceBetween;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN_LOCATIONS] = &CVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations;
    m_pCommands[COMMAND_GET_DISTANCE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetDistanceToObject;
    m_pCommands[COMMAND_GET_CREATURE_EMOTIONAL_STATE] = &CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState;
    m_pCommands[COMMAND_GET_EFFECT_CREATOR] = &CVirtualMachineCommands::ExecuteCommandGetEffectCreator;
    m_pCommands[COMMAND_GET_EFFECT_DURATION_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectDurationType;
    m_pCommands[COMMAND_GET_EFFECT_SPELL_ID] = &CVirtualMachineCommands::ExecuteCommandGetEffectSpellId;
    m_pCommands[COMMAND_GET_EFFECT_SUB_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectSubType;
    m_pCommands[COMMAND_GET_EFFECT_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectType;
    m_pCommands[COMMAND_GET_ENTERING_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetEnteringObject;
    m_pCommands[COMMAND_GET_EXITING_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetExitingObject;
    m_pCommands[COMMAND_GET_FACING_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_FACING] = &CVirtualMachineCommands::ExecuteCommandGetFacing;
    m_pCommands[COMMAND_GET_FACTION] = &CVirtualMachineCommands::ExecuteCommandGetFaction;
    m_pCommands[COMMAND_GET_FAVORED_MOVE] = &CVirtualMachineCommands::ExecuteCommandGetFavoredMove;
    m_pCommands[COMMAND_GET_FILE_EXISTS] = &CVirtualMachineCommands::ExecuteCommandGetFileExists;
    m_pCommands[COMMAND_GET_FIRST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_FIRST_IN_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetInObject;
    m_pCommands[COMMAND_GET_FIRST_ITEM_IN_INVENTORY] = &CVirtualMachineCommands::ExecuteCommandGetItem;
    m_pCommands[COMMAND_GET_FIRST_OBJECT_IN_SHAPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_FIRST_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse;
    m_pCommands[COMMAND_GET_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetFocus;
    m_pCommands[COMMAND_GET_FOCUS_TIME] = &CVirtualMachineCommands::ExecuteCommandGetFocusTime;
    m_pCommands[COMMAND_GET_FOCUS_PACKETS] = &CVirtualMachineCommands::ExecuteCommandGetFocusPackets;
    m_pCommands[COMMAND_GET_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandGetFogColour;
    m_pCommands[COMMAND_GET_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandGetFogFar;
    m_pCommands[COMMAND_GET_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandGetFogNear;
    m_pCommands[COMMAND_GET_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandGetForceDistortion;
    m_pCommands[COMMAND_GET_GAME_DIFFICULTY] = &CVirtualMachineCommands::ExecuteCommandGetGameDifficulty;
    m_pCommands[COMMAND_GET_GEM_IN_AMULET] = &CVirtualMachineCommands::ExecuteCommandGetGemInAmulet;
    m_pCommands[COMMAND_GET_GENDER] = &CVirtualMachineCommands::ExecuteCommandGetGender;
    m_pCommands[COMMAND_GET_GLOBAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_INT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_GLOBAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_GLOBAL_STRING] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GOLD] = &CVirtualMachineCommands::ExecuteCommandGetGold;
    m_pCommands[COMMAND_GET_GOOD_EVIL_VALUE] = &CVirtualMachineCommands::ExecuteCommandGetGoodEvilValue;
    m_pCommands[COMMAND_GET_GORE_SETTING] = &CVirtualMachineCommands::ExecuteCommandGetGoreSetting;
    m_pCommands[COMMAND_GET_HAS_SPELL_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetHasSpellEffect;
    m_pCommands[COMMAND_GET_HAS_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetHasStyle;
    m_pCommands[COMMAND_GET_HEAD_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetHeadType;
    m_pCommands[COMMAND_GET_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetHealth;
    m_pCommands[COMMAND_GET_HENCHMAN_AVAILABLE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanAvailable;
    m_pCommands[COMMAND_GET_HENCHMAN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanCombatMode;
    m_pCommands[COMMAND_GET_HENCHMAN_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanLevel;
    m_pCommands[COMMAND_GET_HENCHMAN_STATE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanState;
    m_pCommands[COMMAND_GET_IN_CUTSCENE_MODE] = &CVirtualMachineCommands::ExecuteCommandGetInCutsceneMode;
    m_pCommands[COMMAND_GET_INITIAL_COMBAT_CAMERA_ANGLE] = &CVirtualMachineCommands::ExecuteCommandGetInitialCombatCameraAngle;
    m_pCommands[COMMAND_GET_INTIMIDATE] = &CVirtualMachineCommands::ExecuteCommandGetIntimidate;
    m_pCommands[COMMAND_GET_INTUITION] = &CVirtualMachineCommands::ExecuteCommandGetIntuition;
    m_pCommands[COMMAND_GET_COMBAT_AREA_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetIsCombatAreaActive;
    m_pCommands[COMMAND_GET_IS_DEAD] = &CVirtualMachineCommands::ExecuteCommandGetIsDead;
    m_pCommands[COMMAND_GET_IS_DOOR_ACTION_POSSIBLE] = &CVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_ENEMY] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_DAY] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_DAWN] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_DUSK] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_ENCOUNTER_CREATURE] = &CVirtualMachineCommands::ExecuteCommandGetMovementRate;
    m_pCommands[COMMAND_GET_IS_FRIEND] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_IN_COMBAT] = &CVirtualMachineCommands::ExecuteCommandGetIsInCombat;
    m_pCommands[COMMAND_GET_IS_IN_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandGetIsInConversation;
    m_pCommands[COMMAND_GET_IS_LAST_PARTICIPANT_IN_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetIsLastParticipantInCombatArea;
    m_pCommands[COMMAND_GET_IS_LIVE_CONTENT_AVAILABLE] = &CVirtualMachineCommands::ExecuteCommandGetIsLiveContentAvailable;
    m_pCommands[COMMAND_GET_IS_NEUTRAL] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_NIGHT] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_OBJECT_IN_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatArea;
    m_pCommands[COMMAND_GET_IS_OBJECT_IN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatMode;
    m_pCommands[COMMAND_GET_IS_OBJECT_VALID] = &CVirtualMachineCommands::ExecuteCommandGetObjectValid;
    m_pCommands[COMMAND_GET_IS_OPEN] = &CVirtualMachineCommands::ExecuteCommandGetIsOpen;
    m_pCommands[COMMAND_GET_IS_PLACEABLE_OBJECT_ACTION_POSSIBLE] = &CVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_PC] = &CVirtualMachineCommands::ExecuteCommandGetIsPC;
    m_pCommands[COMMAND_GET_IS_SPEED_LOAD_MODE] = &CVirtualMachineCommands::ExecuteCommandGetIsSpeedLoadMode;
    m_pCommands[COMMAND_GET_ITEM_COUNT] = &CVirtualMachineCommands::ExecuteCommandGetItemCount;
    m_pCommands[COMMAND_GET_ITEM_BUY_PRICE] = &CVirtualMachineCommands::ExecuteCommandGetItemPrice;
    m_pCommands[COMMAND_GET_ITEM_SELL_PRICE] = &CVirtualMachineCommands::ExecuteCommandGetItemPrice;
    m_pCommands[COMMAND_GET_JOURNAL_QUEST_EXPERIENCE] = &CVirtualMachineCommands::ExecuteCommandGetJournalQuestExperience;
    m_pCommands[COMMAND_GET_LAST_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandGetLastConversation;
    m_pCommands[COMMAND_GET_LAST_DAMAGER] = &CVirtualMachineCommands::ExecuteCommandGetLastDamager;
    m_pCommands[COMMAND_GET_LAST_DAMAGER_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetLastDamagerStyle;
    m_pCommands[COMMAND_GET_LAST_DISARMED] = &CVirtualMachineCommands::ExecuteCommandGetLastDisarmed;
    m_pCommands[COMMAND_GET_LAST_HOSTILE_ATTACKER] = &CVirtualMachineCommands::ExecuteCommandGetLastHostileAttacker;
    m_pCommands[COMMAND_GET_LAST_KILLER] = &CVirtualMachineCommands::ExecuteCommandGetLastKiller;
    m_pCommands[COMMAND_GET_LAST_LOCKED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastLockedBy;
    m_pCommands[COMMAND_GET_LAST_OPENED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastOpenedBy;
    m_pCommands[COMMAND_GET_ITEM_AQUIRED] = &CVirtualMachineCommands::ExecuteCommandGetItemAquired;
    m_pCommands[COMMAND_GET_LAST_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandGetLastSpeaker;
    m_pCommands[COMMAND_GET_LAST_UNLOCKED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastUnLockedBy;
    m_pCommands[COMMAND_GET_LAST_USED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastUsedBy;
    m_pCommands[COMMAND_GET_LAST_WORLD_MAP_DESTINATION] = &CVirtualMachineCommands::ExecuteCommandGetLastWorldMapDestination;
    m_pCommands[COMMAND_GET_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_LOADED_FROM_AREA_TRANSITION] = &CVirtualMachineCommands::ExecuteCommandGetLoadedFromAreaTransition;
    m_pCommands[COMMAND_GET_LOCAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetLocation;
    m_pCommands[COMMAND_GET_LOCKED] = &CVirtualMachineCommands::ExecuteCommandGetLocked;
    m_pCommands[COMMAND_GET_LOCK_KEY_REQUIRED] = &CVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_KEY_ITEM] = &CVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_MAX_CHI] = &CVirtualMachineCommands::ExecuteCommandGetMaxChi;
    m_pCommands[COMMAND_GET_MAX_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocus;
    m_pCommands[COMMAND_GET_MAX_FOCUS_TIME] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocusTime;
    m_pCommands[COMMAND_GET_MAX_FOCUS_PACKETS] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocusPackets;
    m_pCommands[COMMAND_GET_MAX_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetMaxHealth;
    m_pCommands[COMMAND_GET_MG_STATS] = &CVirtualMachineCommands::ExecuteCommandGetMGStats;
    m_pCommands[COMMAND_GET_MINIMUM_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetMinHealth;
    m_pCommands[COMMAND_GET_MOVEMENT_RATE] = &CVirtualMachineCommands::ExecuteCommandGetMovementRate;
    m_pCommands[COMMAND_GET_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandGetMusicState;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEXT_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_NEXT_IN_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetInObject;
    m_pCommands[COMMAND_GET_NEXT_ITEM_IN_INVENTORY] = &CVirtualMachineCommands::ExecuteCommandGetItem;
    m_pCommands[COMMAND_GET_NEXT_OBJECT_IN_SHAPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_NEXT_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse;
    m_pCommands[COMMAND_GET_NOISE] = &CVirtualMachineCommands::ExecuteCommandGetNoise;
    m_pCommands[COMMAND_GET_NUMBER_OF_STYLES] = &CVirtualMachineCommands::ExecuteCommandGetNumberOfStyles;
    m_pCommands[COMMAND_GET_OBJECT_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetObjectActive;
    m_pCommands[COMMAND_GET_OBJECT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetObjectByTag;
    m_pCommands[COMMAND_GET_OBJECT_CONVERSATION_RESREF] = &CVirtualMachineCommands::ExecuteCommandGetObjectConversationResref;
    m_pCommands[COMMAND_GET_OBJECT_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandGetObjectScript;
    m_pCommands[COMMAND_GET_OBJECT_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectType;
    m_pCommands[COMMAND_GET_OBTAIN_POWER_UP] = &CVirtualMachineCommands::ExecuteCommandGetObtainPowerUp;
    m_pCommands[COMMAND_GET_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandGetOceanFresnel;
    m_pCommands[COMMAND_GET_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetOceanHeight;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveClip;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirX;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirY;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_FREQ] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveFreq;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveHeight;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_OFFSET] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveOffset;
    m_pCommands[COMMAND_GET_ONE_LINER_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandGetOneLinerSpeaker;
    m_pCommands[COMMAND_GET_OVERRIDE_COMBAT_STANCE] = &CVirtualMachineCommands::ExecuteCommandGetOverrideCombatStance;
    m_pCommands[COMMAND_GET_OWNER] = &CVirtualMachineCommands::ExecuteCommandGetOwner;
    m_pCommands[COMMAND_ZZ_GET_PLAYER_CREATURE_ALIGNMENT] = &CVirtualMachineCommands::ExecuteCommandGetPCAlignment;
    m_pCommands[COMMAND_GET_PIXEL_FLARE_THRESHOLD_COLOUR] = &CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdColour;
    m_pCommands[COMMAND_GET_PIXEL_FLARE_THRESHOLD_MAX_SCALE] = &CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdMaxScale;
    m_pCommands[COMMAND_GET_PLACEABLE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandGetPlaceableIllumination;
    m_pCommands[COMMAND_GET_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGetPlayer;
    m_pCommands[COMMAND_GET_PLAYER_CONVERSATION_OWNER] = &CVirtualMachineCommands::ExecuteCommandGetPlayerConversationOwner;
    m_pCommands[COMMAND_GET_PLAYER_CREATURE_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandGetPlayerCreatureCombatTarget;
    m_pCommands[COMMAND_GET_PLAYER_SEEN_BY_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetPlayerSeenByObject;
    m_pCommands[COMMAND_GET_PLOT_FLAG] = &CVirtualMachineCommands::ExecuteCommandGetPlotFlag;
    m_pCommands[COMMAND_GET_PLOT_GIVER] = &CVirtualMachineCommands::ExecuteCommandGetPlotGiver;
    m_pCommands[COMMAND_GET_POSITION_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_POSITION] = &CVirtualMachineCommands::ExecuteCommandGetPosition;
    m_pCommands[COMMAND_GET_PRIOR_ACTIVATION] = &CVirtualMachineCommands::ExecuteCommandGetPriorActivation;
    m_pCommands[COMMAND_GET_QUEST_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetQuestActive;
    m_pCommands[COMMAND_GET_QUEST_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetQuestComplete;
    m_pCommands[COMMAND_GET_QUEST_FAILED] = &CVirtualMachineCommands::ExecuteCommandGetQuestFailed;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_XP] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_SILVER] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_TREASURE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_MAX_ITEM] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_POWER_UP_CLASS] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_POWER_UP_CHANCE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_WEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_REFRESH_ON_ACTIVATE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_WEIGHT_OVERLOAD] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RECOVERY_TIME] = &CVirtualMachineCommands::ExecuteCommandGetRecoveryTime;
    m_pCommands[COMMAND_GET_ROOM] = &CVirtualMachineCommands::ExecuteCommandGetRoom;
    m_pCommands[COMMAND_GET_RUNNING_REGISTERED_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandGetRunningRegisteredScript;
    m_pCommands[COMMAND_GET_RUN_SCRIPT_VAR] = &CVirtualMachineCommands::ExecuteCommandGetRunScriptVar;
    m_pCommands[COMMAND_GET_SATURATION] = &CVirtualMachineCommands::ExecuteCommandGetSaturation;
    m_pCommands[COMMAND_GET_SCORE_BOARD_POSITION] = &CVirtualMachineCommands::ExecuteCommandGetScoreBoardPosition;
    m_pCommands[COMMAND_GET_SELECTED_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandGetSelectedHenchman;
    m_pCommands[COMMAND_GET_SELECTED_HENCHMAN_SUBTYPE] = &CVirtualMachineCommands::ExecuteCommandGetSelectedHenchmanSubtype;
    m_pCommands[COMMAND_GET_SPELL_ID] = &CVirtualMachineCommands::ExecuteCommandGetSpellId;
    m_pCommands[COMMAND_GET_SPELL_TARGET_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetSpellTargetLoc;
    m_pCommands[COMMAND_GET_STANDARD_FACTION] = &CVirtualMachineCommands::ExecuteCommandGetFaction;
    m_pCommands[COMMAND_GET_STATE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetState;
    m_pCommands[COMMAND_ART_PLACEABLE_GET_PREVIOUS_STATE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetPreviousState;
    m_pCommands[COMMAND_GET_STRING_BY_STR_REF] = &CVirtualMachineCommands::ExecuteCommandGetStrByStrRef;
    m_pCommands[COMMAND_GET_STRING_LEFT] = &CVirtualMachineCommands::ExecuteCommandGetStringLeft;
    m_pCommands[COMMAND_GET_STRING_LENGTH] = &CVirtualMachineCommands::ExecuteCommandGetStringLength;
    m_pCommands[COMMAND_GET_STRING_LOWER_CASE] = &CVirtualMachineCommands::ExecuteCommandGetStringLowerCase;
    m_pCommands[COMMAND_GET_STRING_RIGHT] = &CVirtualMachineCommands::ExecuteCommandGetStringRight;
    m_pCommands[COMMAND_GET_STRING_UPPER_CASE] = &CVirtualMachineCommands::ExecuteCommandGetStringUpperCase;
    m_pCommands[COMMAND_GET_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetStyle;
    m_pCommands[COMMAND_GET_STYLE_OF_HARMONIC_COMBO] = &CVirtualMachineCommands::ExecuteCommandGetStyleOfHarmonicCombo;
    m_pCommands[COMMAND_GET_STYLE_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetStyleType;
    m_pCommands[COMMAND_GET_SUB_STRING] = &CVirtualMachineCommands::ExecuteCommandGetSubString;
    m_pCommands[COMMAND_GET_SYSTEM_TIME] = &CVirtualMachineCommands::ExecuteCommandGetSystemTime;
    m_pCommands[COMMAND_GET_TAG] = &CVirtualMachineCommands::ExecuteCommandGetTag;
    m_pCommands[COMMAND_GET_TAG_OF_AREA_FROM] = &CVirtualMachineCommands::ExecuteCommandGetTagOfAreaFrom;
    m_pCommands[COMMAND_GET_TASK_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetTaskComplete;
    m_pCommands[COMMAND_GET_TASK_GROUP_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetTaskGroupActive;
    m_pCommands[COMMAND_GET_TASK_GROUP_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetTaskGroupComplete;
    m_pCommands[COMMAND_GET_TIME_HOUR] = &CVirtualMachineCommands::ExecuteCommandGetTimeHour;
    m_pCommands[COMMAND_GET_TIME_MILLISECOND] = &CVirtualMachineCommands::ExecuteCommandGetTimeMillisecond;
    m_pCommands[COMMAND_GET_TIME_MINUTE] = &CVirtualMachineCommands::ExecuteCommandGetTimeMinute;
    m_pCommands[COMMAND_GET_TIME_PLAYED] = &CVirtualMachineCommands::ExecuteCommandGetTimePlayed;
    m_pCommands[COMMAND_GET_TIME_SECOND] = &CVirtualMachineCommands::ExecuteCommandGetTimeSecond;
    m_pCommands[COMMAND_GET_TOTAL_DAMAGE_DEALT] = &CVirtualMachineCommands::ExecuteCommandGetTotalDamageDealt;
    m_pCommands[COMMAND_GET_TRANSITION_TARGET] = &CVirtualMachineCommands::ExecuteCommandGetWaypointByTrigger;
    m_pCommands[COMMAND_GET_TUTORIAL_MODE] = &CVirtualMachineCommands::ExecuteCommandGetTutorialMode;
    m_pCommands[COMMAND_GET_UNSPENT_STYLE_POINTS] = &CVirtualMachineCommands::ExecuteCommandGetUnspentPoints;
    m_pCommands[COMMAND_GET_UNSPENT_ATTRIBUTE_POINTS] = &CVirtualMachineCommands::ExecuteCommandGetUnspentPoints;
    m_pCommands[COMMAND_GET_USE_DEFAULT_DEATH_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetUseDefaultDeathType;
    m_pCommands[COMMAND_GET_USE_DEFAULT_STYLE_AI] = &CVirtualMachineCommands::ExecuteCommandGetUseDefaultStyleAI;
    m_pCommands[COMMAND_GET_USER_DEFINED_EVENT_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetUserDefinedEventNumber;
    m_pCommands[COMMAND_GET_WAYPOINT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetWaypointByTag;
    m_pCommands[COMMAND_GET_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandGetWindDirection;
    m_pCommands[COMMAND_GET_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandGetWindVariation;
    m_pCommands[COMMAND_GET_XP] = &CVirtualMachineCommands::ExecuteCommandGetXP;
    m_pCommands[COMMAND_GIVE_GOLD_TO_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGiveGoldToPlayer;
    m_pCommands[COMMAND_GIVE_XP_TO_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGiveXPToPlayer;
    m_pCommands[COMMAND_GET_IS_IN_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetIsInFocus;
    m_pCommands[COMMAND_HAVE_SAVE_GAMES] = &CVirtualMachineCommands::ExecuteCommandHaveSaveGames;
    m_pCommands[COMMAND_SHOW_HINT] = &CVirtualMachineCommands::ExecuteCommandHint;
    m_pCommands[COMMAND_HOURS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_INSERT_STRING] = &CVirtualMachineCommands::ExecuteCommandInsertString;
    m_pCommands[COMMAND_INT_TO_FLOAT] = &CVirtualMachineCommands::ExecuteCommandIntToFloat;
    m_pCommands[COMMAND_INT_TO_HEX_STRING] = &CVirtualMachineCommands::ExecuteCommandIntToHexString;
    m_pCommands[COMMAND_INT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandIntToString;
    m_pCommands[COMMAND_GET_IS_EFFECT_VALID] = &CVirtualMachineCommands::ExecuteCommandIsEffectValid;
    m_pCommands[COMMAND_GET_IS_ITEM_POSSESSED_BY] = &CVirtualMachineCommands::ExecuteCommandIsItemPossessedBy;
    m_pCommands[COMMAND_IS_CREATURE_IN_VIEW_VOLUME] = &CVirtualMachineCommands::ExecuteCommandIsCreatureInViewVolume;
    m_pCommands[COMMAND_JUMP_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_JUMP_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_LOAD_AMP_FILE] = &CVirtualMachineCommands::ExecuteCommandLoadAMPFile;
    m_pCommands[COMMAND_LOAD_TASK_GROUP] = &CVirtualMachineCommands::ExecuteCommandLoadTaskGroup;
    m_pCommands[COMMAND_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocation;
    m_pCommands[COMMAND_LOCK_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandLockCombatTarget;
    m_pCommands[COMMAND_LOCK_CURRENT_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandLockCurrentHenchman;
    m_pCommands[COMMAND_LOCK_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandLockCurrentStyle;
    m_pCommands[COMMAND_LOG] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_LOG_MEMORY] = &CVirtualMachineCommands::ExecuteCommandLogMemory;
    m_pCommands[COMMAND_MAP_STYLE_TO_QUICK_SLOT] = &CVirtualMachineCommands::ExecuteCommandMapStyleToQuickBar;
    m_pCommands[COMMAND_PAUSE_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMoviePause;
    m_pCommands[COMMAND_PLAY_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMoviePlay;
    m_pCommands[COMMAND_PLAY_MOVIE_BLOCKING] = &CVirtualMachineCommands::ExecuteCommandMoviePlay;
    m_pCommands[COMMAND_STOP_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMovieStop;
    m_pCommands[COMMAND_OBJECT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandObjectToString;
    m_pCommands[COMMAND_OCEAN_ENABLE] = &CVirtualMachineCommands::ExecuteCommandOceanEnable;
    m_pCommands[COMMAND_OPEN_STORE] = &CVirtualMachineCommands::ExecuteCommandOpenStore;
    m_pCommands[COMMAND_OVERRIDE_BODY_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandOverrideBodyMaterial;
    m_pCommands[COMMAND_OVERRIDE_HEAD_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandOverrideHeadMaterial;
    m_pCommands[COMMAND_PAUSE_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionPauseConversation;
    m_pCommands[COMMAND_PAUSE_SOUND] = &CVirtualMachineCommands::ExecuteCommandPauseSound;
    m_pCommands[COMMAND_PERFORM_STYLE_MOVE] = &CVirtualMachineCommands::ExecuteCommandPerformStyleMove;
    m_pCommands[COMMAND_PERFORM_STYLE_MOVE_NO_QUEUE] = &CVirtualMachineCommands::ExecuteCommandPerformStyleMoveNoQueue;
    m_pCommands[COMMAND_PLACEABLE_CAST_SPELL] = &CVirtualMachineCommands::ExecuteCommandPlaceableCastProjectile;
    m_pCommands[COMMAND_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_PLAY_ANIMATION_ADVANCED] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_PLAY_COMBAT_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandPlayCombatAnimation;
    m_pCommands[COMMAND_PLAY_SOUND_2D] = &CVirtualMachineCommands::ExecuteCommandPlaySound2D;
    m_pCommands[COMMAND_PLAY_SOUND_3D] = &CVirtualMachineCommands::ExecuteCommandPlaySound3D;
    m_pCommands[COMMAND_PLAY_SOUND_AT_POSITION] = &CVirtualMachineCommands::ExecuteCommandPlaySoundAtPosition;
    m_pCommands[COMMAND_PLAY_SOUND_SET] = &CVirtualMachineCommands::ExecuteCommandPlaySoundSet;
    m_pCommands[COMMAND_POLYMORPH_PLAYER_TO_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandPolymorphPlayerToHenchman;
    m_pCommands[COMMAND_POW] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_PRELOAD_ROOM] = &CVirtualMachineCommands::ExecuteCommandPreloadRoom;
    m_pCommands[COMMAND_PRINT_FLOAT] = &CVirtualMachineCommands::ExecuteCommandPrintFloat;
    m_pCommands[COMMAND_PRINT_INTEGER] = &CVirtualMachineCommands::ExecuteCommandPrintInteger;
    m_pCommands[COMMAND_WRITE_TIMESTAMPED_LOG_ENTRY] = &CVirtualMachineCommands::ExecuteCommandPrintLogEntry;
    m_pCommands[COMMAND_PRINT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandPrintObject;
    m_pCommands[COMMAND_PRINT_STRING] = &CVirtualMachineCommands::ExecuteCommandPrintString;
    m_pCommands[COMMAND_PRINT_VECTOR] = &CVirtualMachineCommands::ExecuteCommandPrintVector;
    m_pCommands[COMMAND_RANDOM] = &CVirtualMachineCommands::ExecuteCommandRandom;
    m_pCommands[COMMAND_RANDOM_NAME] = &CVirtualMachineCommands::ExecuteCommandRandomName;
    m_pCommands[COMMAND_REMOVE_COMBAT_AREA_PARTICIPANT] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaParticipant;
    m_pCommands[COMMAND_REMOVE_COMBAT_AREA_TEAM] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaTeam;
    m_pCommands[COMMAND_REMOVE_COMBAT_STYLE] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatStyle;
    m_pCommands[COMMAND_REMOVE_EFFECT] = &CVirtualMachineCommands::ExecuteCommandRemoveEffect;
    m_pCommands[COMMAND_REMOVE_FOG_OF_WAR_FROM_CURRENT_AREA] = &CVirtualMachineCommands::ExecuteCommandRemoveFogOfWarFromArea;
    m_pCommands[COMMAND_REMOVE_FROM_ALL_COMBAT_AREAS] = &CVirtualMachineCommands::ExecuteCommandRemoveFromAllCombatAreas;
    m_pCommands[COMMAND_REMOVE_QUEST] = &CVirtualMachineCommands::ExecuteCommandRemoveQuest;
    m_pCommands[COMMAND_REMOVE_SCRIPTED_PROGRESS_STRING] = &CVirtualMachineCommands::ExecuteCommandRemoveScriptedProgressEntry;
    m_pCommands[COMMAND_RESET_CAMERA] = &CVirtualMachineCommands::ExecuteCommandResetCamera;
    m_pCommands[COMMAND_RESET_COMBAT_INPUT] = &CVirtualMachineCommands::ExecuteCommandResetCombatInput;
    m_pCommands[COMMAND_RESET_TASK_GROUP] = &CVirtualMachineCommands::ExecuteCommandLoadTaskGroup;
    m_pCommands[COMMAND_RESTORE_CREATURE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandRestoreCreatureIllumination;
    m_pCommands[COMMAND_RESTORE_CREATURE_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandRestoreCreatureMaterial;
    m_pCommands[COMMAND_RESTORE_FX_STATES] = &CVirtualMachineCommands::ExecuteCommandRestoreFXStates;
    m_pCommands[COMMAND_RESTORE_VISIBILTY_GRAPH] = &CVirtualMachineCommands::ExecuteCommandRestoreVisibilityGraph;
    m_pCommands[COMMAND_ROUNDS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_SAVE_COMBAT_RETRY] = &CVirtualMachineCommands::ExecuteCommandSaveCombatRetry;
    m_pCommands[COMMAND_SAVE_VISIBILITY_GRAPH] = &CVirtualMachineCommands::ExecuteCommandSaveVisibilityGraph;
    m_pCommands[COMMAND_SET_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandSetAccumulationRatio;
    m_pCommands[COMMAND_SET_AGGRESSIVENESS_VALUE] = &CVirtualMachineCommands::ExecuteCommandSetAggressivenessValue;
    m_pCommands[COMMAND_SET_AI_LEVEL] = &CVirtualMachineCommands::ExecuteCommandSetAILevel;
    m_pCommands[COMMAND_SET_ALL_CREATURES_HALF_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetAllCreaturesHalfShadow;
    m_pCommands[COMMAND_SET_AMULET_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAmuletState;
    m_pCommands[COMMAND_SET_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandSetAppearance;
    m_pCommands[COMMAND_SET_AREA_FOG_COLOR] = &CVirtualMachineCommands::ExecuteCommandSetAreaFogColor;
    m_pCommands[COMMAND_SET_AREA_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAreaMusicState;
    m_pCommands[COMMAND_SET_AREA_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAreaState;
    m_pCommands[COMMAND_SET_AREA_TRANSITION_MOVIE] = &CVirtualMachineCommands::ExecuteCommandSetAreaTransitionMovie;
    m_pCommands[COMMAND_SET_ART_PLACEABLE_TRANSPARENT] = &CVirtualMachineCommands::ExecuteCommandSetArtPlaceableTransparent;
    m_pCommands[COMMAND_SET_ATTACK_PATTERN] = &CVirtualMachineCommands::ExecuteCommandSetAttackPattern;
    m_pCommands[COMMAND_SET_AVOID_COMBAT_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAvoidCombatState;
    m_pCommands[COMMAND_SET_CALENDAR] = &CVirtualMachineCommands::ExecuteCommandSetCalendar;
    m_pCommands[COMMAND_SET_CAMERA_FACING] = &CVirtualMachineCommands::ExecuteCommandSetCameraLocation;
    m_pCommands[COMMAND_SET_CHAPTER] = &CVirtualMachineCommands::ExecuteCommandSetChapter;
    m_pCommands[COMMAND_SET_CHARM] = &CVirtualMachineCommands::ExecuteCommandSetCharm;
    m_pCommands[COMMAND_SET_CHI] = &CVirtualMachineCommands::ExecuteCommandSetChi;
    m_pCommands[COMMAND_SET_COMBAT_COUNTER] = &CVirtualMachineCommands::ExecuteCommandSetCombatCounter;
    m_pCommands[COMMAND_SET_COMBAT_AREA_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaActive;
    m_pCommands[COMMAND_SET_COMBAT_AREA_COMBAT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaCombatOverride;
    m_pCommands[COMMAND_SET_COMBAT_AREA_CUTSCENE_MODE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaCutsceneMode;
    m_pCommands[COMMAND_SET_COMBAT_AREA_ENTERABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaEnterable;
    m_pCommands[COMMAND_SET_COMBAT_AREA_EXITABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaExitable;
    m_pCommands[COMMAND_SET_COMBAT_AREA_INVULNERABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaInvulnerable;
    m_pCommands[COMMAND_SET_COMBAT_COLLISION] = &CVirtualMachineCommands::ExecuteCommandSetCombatCollision;
    m_pCommands[COMMAND_SET_COMBAT_COUNTER_ON] = &CVirtualMachineCommands::ExecuteCommandSetCombatCounterOn;
    m_pCommands[COMMAND_SET_COMBAT_PROBABILITIES] = &CVirtualMachineCommands::ExecuteCommandSetCombatProbabilities;
    m_pCommands[COMMAND_SET_COMBAT_TEAM] = &CVirtualMachineCommands::ExecuteCommandSetCombatTeam;
    m_pCommands[COMMAND_SET_COMBAT_TEMPLATE] = &CVirtualMachineCommands::ExecuteCommandSetCombatTemplate;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_CURRENT] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerCurrent;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_FINISH] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerFinish;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_ON] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerOn;
    m_pCommands[COMMAND_SET_COMBAT_VFX_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatVFXOverride;
    m_pCommands[COMMAND_SET_COMMANDABLE] = &CVirtualMachineCommands::ExecuteCommandSetCommandable;
    m_pCommands[COMMAND_SET_CONVERSATION_AUTO_FACE] = &CVirtualMachineCommands::ExecuteCommandSetConversationAutoFace;
    m_pCommands[COMMAND_SET_CONVERSATION_OWNER_FOR_CAMERA] = &CVirtualMachineCommands::ExecuteCommandSetConversationOwnerForCamera;
    m_pCommands[COMMAND_SET_CREATURE_FULL_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetCreatureFullShadow;
    m_pCommands[COMMAND_SET_CREATURE_HALF_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetCreatureHalfShadow;
    m_pCommands[COMMAND_SET_CREATURE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandSetCreatureIllumination;
    m_pCommands[COMMAND_SET_CREATURE_SPEED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureSpeed;
    m_pCommands[COMMAND_SET_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandSetCurrentStyle;
    m_pCommands[COMMAND_SET_CUT_SCENE_CAMERA_MODE] = &CVirtualMachineCommands::ExecuteCommandSetCutSceneCameraMode;
    m_pCommands[COMMAND_SET_CUSTOM_TOKEN] = &CVirtualMachineCommands::ExecuteCommandSetCustomToken;
    m_pCommands[COMMAND_SET_DECAL_TINT] = &CVirtualMachineCommands::ExecuteCommandSetDecalTint;
    m_pCommands[COMMAND_SET_DEPTH_OF_FIELD] = &CVirtualMachineCommands::ExecuteCommandSetDepthOfField;
    m_pCommands[COMMAND_SET_DO_NOT_ENTER_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandSetDoNotEnterCombatAreas;
    m_pCommands[COMMAND_CUTSCENE_SET_DIALOG_SHOT_CONSTRAINT] = &CVirtualMachineCommands::ExecuteCommandSetDialogShotConstraint;
    m_pCommands[COMMAND_SET_CREATURE_EMOTIONAL_STATE] = &CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState;
    m_pCommands[COMMAND_SET_FACING] = &CVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_FACING_POINT] = &CVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_FACTION_REPUTATION] = &CVirtualMachineCommands::ExecuteCommandSetFactionReputation;
    m_pCommands[COMMAND_SET_FAVORED_MOVE] = &CVirtualMachineCommands::ExecuteCommandSetFavoredMove;
    m_pCommands[COMMAND_SET_FLOATING_TEXT_ALPHA] = &CVirtualMachineCommands::ExecuteCommandSetFloatingTextAlpha;
    m_pCommands[COMMAND_SET_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandSetFogColour;
    m_pCommands[COMMAND_SET_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandSetFogFar;
    m_pCommands[COMMAND_SET_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandSetFogNear;
    m_pCommands[COMMAND_SET_FOG_OF_WAR_EXPLORED] = &CVirtualMachineCommands::ExecuteCommandSetFogOfWarExplored;
    m_pCommands[COMMAND_SET_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandSetForceDistortion;
    m_pCommands[COMMAND_SET_GAME_SPEED] = &CVirtualMachineCommands::ExecuteCommandSetGameSpeed;
    m_pCommands[COMMAND_SET_GLOBAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_INT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_GLOBAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_GLOBAL_STRING] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GOOD_EVIL_VALUE] = &CVirtualMachineCommands::ExecuteCommandSetGoodEvilValue;
    m_pCommands[COMMAND_SET_HEALTH] = &CVirtualMachineCommands::ExecuteCommandSetHealth;
    m_pCommands[COMMAND_SET_HENCHMAN_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanAppearance;
    m_pCommands[COMMAND_SET_HENCHMAN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanCombatMode;
    m_pCommands[COMMAND_SET_HENCHMAN_FOLLOW_PLAYER_IN_COMBAT] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanFollowPlayer;
    m_pCommands[COMMAND_SET_HENCHMAN_LEVEL] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanLevel;
    m_pCommands[COMMAND_SET_HENCHMAN_LOCK_STR_REF] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanLockStrRef;
    m_pCommands[COMMAND_SET_HENCHMAN_PORTRAIT_TYPE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanPortraitType;
    m_pCommands[COMMAND_SET_HENCHMAN_STATE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanState;
    m_pCommands[COMMAND_IGNORE_COMBAT_END_TRANSITION] = &CVirtualMachineCommands::ExecuteCommandSetIgnoreCombatEndTransition;
    m_pCommands[COMMAND_SET_INITIAL_COMBAT_CAMERA_ANGLE] = &CVirtualMachineCommands::ExecuteCommandSetInitialCombatCameraAngle;
    m_pCommands[COMMAND_SET_INTIMIDATE] = &CVirtualMachineCommands::ExecuteCommandSetIntimidate;
    m_pCommands[COMMAND_SET_INTUITION] = &CVirtualMachineCommands::ExecuteCommandSetIntuition;
    m_pCommands[COMMAND_SET_INVULNERABLE] = &CVirtualMachineCommands::ExecuteCommandSetInvulnerable;
    m_pCommands[COMMAND_SET_IS_IN_POP_BATTLE_2] = &CVirtualMachineCommands::ExecuteCommandSetIsInPOPBattle2;
    m_pCommands[COMMAND_SET_ITEM_BUY_PRICE] = &CVirtualMachineCommands::ExecuteCommandSetItemPrice;
    m_pCommands[COMMAND_SET_ITEM_SELL_PRICE] = &CVirtualMachineCommands::ExecuteCommandSetItemPrice;
    m_pCommands[COMMAND_SET_LOAD_HINT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetLoadHintOverride;
    m_pCommands[COMMAND_SET_LOOK_AT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetLookAtObject;
    m_pCommands[COMMAND_SET_DEATH_HINT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetDeathHintOverride;
    m_pCommands[COMMAND_SET_LOCAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCK_CAMERA] = &CVirtualMachineCommands::ExecuteCommandSetLockCamera;
    m_pCommands[COMMAND_SET_LOCKED] = &CVirtualMachineCommands::ExecuteCommandSetLocked;
    m_pCommands[COMMAND_SET_MAP_PIN_ENABLED] = &CVirtualMachineCommands::ExecuteCommandSetMapPinEnabled;
    m_pCommands[COMMAND_SET_MINIMUM_HEALTH] = &CVirtualMachineCommands::ExecuteCommandSetMinHealth;
    m_pCommands[COMMAND_SET_MINI_MAP_MODE] = &CVirtualMachineCommands::ExecuteCommandSetMiniMapMode;
    m_pCommands[COMMAND_SET_MONITORED_BUTTON] = &CVirtualMachineCommands::ExecuteCommandSetMonitoredButton;
    m_pCommands[COMMAND_SET_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandSetMusicState;
    m_pCommands[COMMAND_SET_NOISE] = &CVirtualMachineCommands::ExecuteCommandSetNoise;
    m_pCommands[COMMAND_SET_NOISE_TEXTURE] = &CVirtualMachineCommands::ExecuteCommandSetNoiseTexture;
    m_pCommands[COMMAND_SET_NO_REACTION_ANIMATIONS] = &CVirtualMachineCommands::ExecuteCommandSetNoReactionAnimations;
    m_pCommands[COMMAND_SET_OBJECT_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetObjectActive;
    m_pCommands[COMMAND_SET_CREATURE_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandSetCreatureMaterial;
    m_pCommands[COMMAND_SET_OBJECT_UNTARGETTABLE] = &CVirtualMachineCommands::ExecuteCommandSetObjectUntargetable;
    m_pCommands[COMMAND_SET_OBJECT_NO_COLLIDE] = &CVirtualMachineCommands::ExecuteCommandSetObjectNoCollide;
    m_pCommands[COMMAND_SET_OBTAIN_POWER_UP] = &CVirtualMachineCommands::ExecuteCommandSetObtainPowerUp;
    m_pCommands[COMMAND_SET_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandSetOceanFresnel;
    m_pCommands[COMMAND_SET_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetOceanHeight;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveClip;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirX;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirY;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_FREQ] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveFreq;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveHeight;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_OFFSET] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveOffset;
    m_pCommands[COMMAND_SET_ON_CLICKED_DEAD_TIME] = &CVirtualMachineCommands::ExecuteCommandSetOnClickedDeadTime;
    m_pCommands[COMMAND_SET_OVERRIDE_COMBAT_STANCE] = &CVirtualMachineCommands::ExecuteCommandSetOverrideCombatStance;
    m_pCommands[COMMAND_SET_OVERRIDE_EFFECT_DURATION] = &CVirtualMachineCommands::ExecuteCommandSetOverrideEffectDuration;
    m_pCommands[COMMAND_ZZ_SET_PLAYER_CREATURE_ALIGNMENT] = &CVirtualMachineCommands::ExecuteCommandSetPCAlignment;
    m_pCommands[COMMAND_SET_PIXEL_FLARE_THRESHOLD_COLOUR] = &CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdColour;
    m_pCommands[COMMAND_SET_PIXEL_FLARE_THRESHOLD_MAX_SCALE] = &CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdMaxScale;
    m_pCommands[COMMAND_SET_PLACEABLE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandSetPlaceableIllumination;
    m_pCommands[COMMAND_SET_PLOT_FLAG] = &CVirtualMachineCommands::ExecuteCommandSetPlotFlag;
    m_pCommands[COMMAND_SET_PLOT_GIVER] = &CVirtualMachineCommands::ExecuteCommandSetPlotGiver;
    m_pCommands[COMMAND_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandSetPosition;
    m_pCommands[COMMAND_SET_QUEST_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetQuestActive;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_XP] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_SILVER] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_TREASURE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_MAX_ITEM] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_POWER_UP_CLASS] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_POWER_UP_CHANCE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_WEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_REFRESH_ON_ACTIVATE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_WEIGHT_OVERLOAD] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RESISTANCE_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetResistanceOverride;
    m_pCommands[COMMAND_SET_RECOVERY_TIME] = &CVirtualMachineCommands::ExecuteCommandSetRecoveryTime;
    m_pCommands[COMMAND_SET_REGISTERED_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandSetRegisteredScript;
    m_pCommands[COMMAND_SET_ROMANCE_INDEX] = &CVirtualMachineCommands::ExecuteCommandSetRomanceIndex;
    m_pCommands[COMMAND_SET_SATURATION] = &CVirtualMachineCommands::ExecuteCommandSetSaturation;
    m_pCommands[COMMAND_SET_SELECTED_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandSetSelectedHenchman;
    m_pCommands[COMMAND_SET_SEPIA_EFFECT] = &CVirtualMachineCommands::ExecuteCommandSetSepiaEffect;
    m_pCommands[COMMAND_SET_STAY_TRANSFORMED] = &CVirtualMachineCommands::ExecuteCommandSetStayTransformed;
    m_pCommands[COMMAND_SET_COMBAT_NEUTRAL_BEHAVIOR] = &CVirtualMachineCommands::ExecuteCommandSetCombatNeutralBehavior;
    m_pCommands[COMMAND_SET_COMBAT_STYLE_SHOUT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatStyleShoutOverride;
    m_pCommands[COMMAND_SET_TASK_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandSetTaskComplete;
    m_pCommands[COMMAND_SET_TIME] = &CVirtualMachineCommands::ExecuteCommandSetTime;
    m_pCommands[COMMAND_SET_TRAVEL_GIVER] = &CVirtualMachineCommands::ExecuteCommandSetTravelGiver;
    m_pCommands[COMMAND_SET_TUTORIAL_MODE] = &CVirtualMachineCommands::ExecuteCommandSetTutorialMode;
    m_pCommands[COMMAND_SET_UNSELECTABLE] = &CVirtualMachineCommands::ExecuteCommandSetUnselectable;
    m_pCommands[COMMAND_SET_USE_DEFAULT_DEATH_TYPE] = &CVirtualMachineCommands::ExecuteCommandSetUseDefaultDeathType;
    m_pCommands[COMMAND_SET_USE_DEFAULT_STYLE_AI] = &CVirtualMachineCommands::ExecuteCommandSetUseDefaultStyleAI;
    m_pCommands[COMMAND_SET_USER_DEFINED_EVENT_NUMBER] = &CVirtualMachineCommands::ExecuteCommandSetUserDefinedEventNumber;
    m_pCommands[COMMAND_SET_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandSetWindDirection;
    m_pCommands[COMMAND_SET_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandSetWindVariation;
    m_pCommands[COMMAND_SET_XP] = &CVirtualMachineCommands::ExecuteCommandSetXP;
    m_pCommands[COMMAND_SHOW_AMULET_GUI] = &CVirtualMachineCommands::ExecuteCommandShowAmuletGui;
    m_pCommands[COMMAND_SHOW_AREA_TRANS_GUI] = &CVirtualMachineCommands::ExecuteCommandShowAreaTransGui;
    m_pCommands[COMMAND_SHOW_CHAPTER_SCREEN] = &CVirtualMachineCommands::ExecuteCommandShowChapterScreen;
    m_pCommands[COMMAND_SHOW_FLOATIES] = &CVirtualMachineCommands::ExecuteCommandShowFloaties;
    m_pCommands[COMMAND_SHOW_GUI_RING] = &CVirtualMachineCommands::ExecuteCommandShowGuiRing;
    m_pCommands[COMMAND_SHOW_GROUND_PILES] = &CVirtualMachineCommands::ExecuteCommandShowGroundPiles;
    m_pCommands[COMMAND_SHOW_REWARD_SCREEN] = &CVirtualMachineCommands::ExecuteCommandShowRewardScreen;
    m_pCommands[COMMAND_SHOW_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandShowScoreBoard;
    m_pCommands[COMMAND_SHOW_TUTORIAL] = &CVirtualMachineCommands::ExecuteCommandShowTutorial;
    m_pCommands[COMMAND_SHOW_WORLD_MAP] = &CVirtualMachineCommands::ExecuteCommandShowWorldMap;
    m_pCommands[COMMAND_SIGNAL_EVENT] = &CVirtualMachineCommands::ExecuteCommandSignalEvent;
    m_pCommands[COMMAND_SIGNAL_WAIT] = &CVirtualMachineCommands::ExecuteCommandSignalWait;
    m_pCommands[COMMAND_SIN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_SOUND_OBJECT_PLAY] = &CVirtualMachineCommands::ExecuteCommandSoundObjectPlay;
    m_pCommands[COMMAND_SOUND_OBJECT_STOP] = &CVirtualMachineCommands::ExecuteCommandSoundObjectStop;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandSoundObjectSetPosition;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_VOLUME] = &CVirtualMachineCommands::ExecuteCommandSoundObjectSetVolume;
    m_pCommands[COMMAND_SPEAK_ONE_LINER_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandSpeakOneLinerConversation;
    m_pCommands[COMMAND_SPLASH_SCREENS] = &CVirtualMachineCommands::ExecuteCommandSplashScreens;
    m_pCommands[COMMAND_SQRT] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_START_NEW_AREA] = &CVirtualMachineCommands::ExecuteCommandStartNewArea;
    m_pCommands[COMMAND_STORE_FX_STATES] = &CVirtualMachineCommands::ExecuteCommandStoreFXStates;
    m_pCommands[COMMAND_STRING_TO_FLOAT] = &CVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_STRING_TO_INT] = &CVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_CUTSCENE_START] = &CVirtualMachineCommands::ExecuteCommandStartCutscene;
    m_pCommands[COMMAND_START_CUTSCENE_AUDIO] = &CVirtualMachineCommands::ExecuteCommandStartCutsceneAudio;
    m_pCommands[COMMAND_START_SPEED_BLUR] = &CVirtualMachineCommands::ExecuteCommandSpeedBlur;
    m_pCommands[COMMAND_START_MINIGAME] = &CVirtualMachineCommands::ExecuteCommandStartMinigame;
    m_pCommands[COMMAND_STOP_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandStopConversation;
    m_pCommands[COMMAND_COMBAT_AREA_SUB_COMBAT_END] = &CVirtualMachineCommands::ExecuteCommandSubCombatEnd;
    m_pCommands[COMMAND_SURRENDER_TO_ENEMIES] = &CVirtualMachineCommands::ExecuteCommandSurrenderToEnemies;
    m_pCommands[COMMAND_TAKE_GOLD_FROM_PLAYER] = &CVirtualMachineCommands::ExecuteCommandTakeGoldFromPlayer;
    m_pCommands[COMMAND_TAN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_TOGGLE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandToggleDistortion;
    m_pCommands[COMMAND_TOGGLE_HEX_GRID_PATCH] = &CVirtualMachineCommands::ExecuteCommandToggleHexGridPatch;
    m_pCommands[COMMAND_TOGGLE_NOISE] = &CVirtualMachineCommands::ExecuteCommandToggleNoise;
    m_pCommands[COMMAND_TRANSFORM_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandTransformHenchman;
    m_pCommands[COMMAND_TURNS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_UNLOAD_ROOM] = &CVirtualMachineCommands::ExecuteCommandUnloadRoom;
    m_pCommands[COMMAND_UNLOCK_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandUnlockCombatTarget;
    m_pCommands[COMMAND_UPDATE_SCRIPTED_PROGRESS_STRING] = &CVirtualMachineCommands::ExecuteCommandUpdateScriptedProgressEntry;
    m_pCommands[COMMAND_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableUse;
    m_pCommands[COMMAND_UNLOCK_MG_GROUP] = &CVirtualMachineCommands::ExecuteCommandUnlockMGGroup;
    m_pCommands[COMMAND_VECTOR] = &CVirtualMachineCommands::ExecuteCommandVector;
    m_pCommands[COMMAND_VECTOR_MAGNITUDE] = &CVirtualMachineCommands::ExecuteCommandVectorMagnitude;
    m_pCommands[COMMAND_VECTOR_NORMALIZE] = &CVirtualMachineCommands::ExecuteCommandVectorNormalize;
    m_pCommands[COMMAND_VECTOR_TO_ANGLE] = &CVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_WRITE_TO_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandWriteToScoreBoard;
    m_pCommands[COMMAND_YARDS_TO_METERS] = &CVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_MG_CONFIRMATION] = &CVirtualMachineCommands::ExecuteCommandMGConfirmation;
    m_pCommands[COMMAND_CREATE_JADE_MASTER_SAVE] = &CVirtualMachineCommands::ExecuteCommandCreateJadeMasterSave;
}
