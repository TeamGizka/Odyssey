#include "nwvmachinecommands.h"
#include "exotlktable.h"

#include <stdlib.h>
#include <math.h>

#include "appmanager.h"
#include "clientexoapp.h"
#include "exoinput.h"
#include "nwscript.h"
#include "serverexoapp.h"
#include "serverinfo.h"
#include "serveraimaster.h"
#include "nwsobject.h"
#include "nwsscriptevent.h"
#include "nwseffect.h"
#include "resgff.h"
#include "exobase.h"
#include "guiingame.h"
#include "nwscreaturestats.h"
#include "nwsdoor.h"
#include "nwsitem.h"
#include "nwitem.h"
#include "nwmessage.h"
#include "nwsmodule.h"
#include "nwsparty.h"
#include "swparty.h"
#include "nwsplayer.h"
#include "nwssoundobject.h"
#include "partytables.h"
#include "worldtimer.h"
#include "nwsplaceable.h"
#include "nwstrigger.h"
#include "nwswaypoint.h"
#include "gameobjectarray.h"
#include "nwsarea.h"
#include "nwccreature.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "swcroom.h"
#include "nwsambientsound.h"
#include "factionmanager.h"
#include "pathfindinfo.h"
#include "serverexoappinternal.h"
#include "nwseffectlist.h"
#include "nwsencounter.h"
#include "nwsspellimpact.h"
#include "aurora.h"
#include "swmain.h"
#include "clientoptions.h"
#include "nwrules.h"
#include "nwspell.h"
#include "nwfeat.h"
#include "nwrace.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "nwitem.h"
#include "nwrules.h"
#include "nwjournal.h"
#include "nwsexpression.h"
#include "nwsstore.h"
#include "nwscombatround.h"
#include "nwclass.h"
#include "nwcprojectile.h"

#define NWVMACHINECOMMANDS_DEBUG 0

static inline void TraceBarkString();
#define NWVMACHINECOMMANDS_TRACE() TraceBarkString()
int g_nRunScriptVar = 0;
#ifdef _XBOX
BOOL bDisableScriptLogging = TRUE;
#else
BOOL bDisableScriptLogging = FALSE;
#endif
int LogCommandExecution = 0;
BOOL bShipBuild = FALSE;
int CSWVirtualMachineCommands::ExecuteCommandExploreAreaForPlayer(int, int)  // PC 0x00409EB0
{
    return 0;
}
// PC 0x00409EB0
int CSWVirtualMachineCommands::ExecuteCommandGetLastAssociateCommand(int, int)
{
    return 0;
}
// PC 0x00409EB0
int CSWVirtualMachineCommands::ExecuteCommandSetAssociateListenPatterns(int, int)
{
    return 0;
}
// PC 0x005B5E90
void CSWVirtualMachineCommands::ReportError(CExoString&, int)
{
}
// PC 0x0052BFC0  Xbox 0x002510A0
inline void CServerAIMaster::AppendToScriptsRun(const CExoString& sScript)
{
    CExoString sComma(",");

    m_sLastEvent = m_sLastEvent + sScript + sComma;
}
// PC 0x0052C070  Xbox 0x00251150
CSWVirtualMachineCommands::~CSWVirtualMachineCommands()
{
    if (m_pCommands != NULL)
    {
        delete m_pCommands;
        m_pCommands = NULL;
    }
}
// PC 0x0052C0D0  Xbox 0x002511B0
int CSWVirtualMachineCommands::ExecuteCommand(int nCommand, int nArgs)
{
    int (CSWVirtualMachineCommands::*pCommand)(int, int);

    if (nCommand < COMMAND_COUNT && (pCommand = m_pCommands[nCommand]) != NULL)
    {
        return (this->*pCommand)(nCommand, nArgs);
    }
    else
    {
        return VM_COMMAND_ERROR_INVALID_COMMAND;
    }
}
// PC 0x0052C100  Xbox 0x002511E0
void CSWVirtualMachineCommands::RunScriptCallback(CExoString& sScript)
{
    CServerAIMaster* pServerAIMaster;

    pServerAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (sScript != "")
    {
        pServerAIMaster->AppendToScriptsRun(sScript);
    }
}
// PC 0x0052C140  Xbox 0x00251220
void* CSWVirtualMachineCommands::CopyGameDefinedStructure(int nType,
                                                     void* pStructure)
{
    if (nType == 0)
    {
        CGameEffect* pEffect = new CGameEffect(FALSE);
        pEffect->CopyEffect((CGameEffect*)pStructure);
        return pEffect;
    }

    if (nType == 1)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->CopyScriptEvent((CScriptEvent*)pStructure);
        return pEvent;
    }
    if (nType == 2)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        pLocation->CopyScriptLocation((CScriptLocation*)pStructure);
        return pLocation;
    }
    if (nType == 3)
    {
        CScriptTalent* pTalent = new CScriptTalent;
        pTalent->CopyScriptTalent((CScriptTalent*)pStructure);
        return pTalent;
    }
    return NULL;
}
// PC 0x0052C2D0  Xbox 0x002513B0
BOOL CSWVirtualMachineCommands::SaveGameDefinedStructure(int nType, void* pStructure,
                                                   CResGFF* pRes,
                                                   CResStruct* pParent)
{
    CResStruct cStruct;
    pRes->AddStructToStruct(&cStruct, pParent, "GameDefinedStrct", nType);
    if (nType == 0)
    {
        ((CGameEffect*)pStructure)->SaveGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nType == 1)
    {
        return ((CScriptEvent*)pStructure)->SaveEvent(pRes, &cStruct);
    }
    if (nType == 2)
    {
        return ((CScriptLocation*)pStructure)->SaveLocation(pRes, &cStruct);
    }
    if (nType == 3)
    {
        return ((CScriptTalent*)pStructure)->SaveTalent(pRes, &cStruct);
    }
    return FALSE;
}
// PC 0x0052C360  Xbox 0x00251440
BOOL CSWVirtualMachineCommands::LoadGameDefinedStructure(int nType,
                                                   void** ppStructure,
                                                   CResGFF* pRes,
                                                   CResStruct* pParent)
{
    CResStruct cStruct;
    pRes->GetStructFromStruct(&cStruct, pParent, "GameDefinedStrct");
    if (nType == 0)
    {
        CGameEffect* pEffect = new CGameEffect;
        *ppStructure = pEffect;
        pEffect->LoadGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nType == 1)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        *ppStructure = pEvent;
        return pEvent->LoadEvent(pRes, &cStruct);
    }
    if (nType == 2)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        *ppStructure = pLocation;
        return pLocation->LoadLocation(pRes, &cStruct);
    }
    if (nType == 3)
    {
        CScriptTalent* pTalent = new CScriptTalent;
        *ppStructure = pTalent;
        return pTalent->LoadTalent(pRes, &cStruct);
    }
    return FALSE;
}
// PC 0x0052C510  Xbox 0x002515F0
BOOL CSWVirtualMachineCommands::GetEqualGameDefinedStructure(int nType, void* pFirst,
                                                       void* pSecond)
{
    if (nType == 0)
    {
        CGameEffect* pEffect = (CGameEffect*)pFirst;
        CGameEffect* pOtherEffect = (CGameEffect*)pSecond;
        if (pEffect->m_nID == pOtherEffect->m_nID)
        {
            return TRUE;
        }
    }
    else
    {
        if (nType == 1)
        {
            return ((CScriptEvent*)pFirst)->operator==(*(CScriptEvent*)pSecond);
        }
        if (nType == 2)
        {
            return ((CScriptLocation*)pFirst)
                ->Equals((CScriptLocation*)pSecond);
        }
        if (nType == 3)
        {
            return ((CScriptTalent*)pFirst)->Equals((CScriptTalent*)pSecond);
        }
    }
    return FALSE;
}
// PC 0x0052C580  Xbox 0x00251660
void* CSWVirtualMachineCommands::CreateGameDefinedStructure(int nType)
{
    if (nType == 0)
    {
        return new CGameEffect(FALSE);
    }
    if (nType == 1)
    {
        return new CScriptEvent;
    }
    if (nType == 2)
    {
        return new CScriptLocation;
    }
    if (nType == 3)
    {
        return new CScriptTalent;
    }
    return NULL;
}
// Dead code: not in the PC executable
int CSWVirtualMachineCommands::ExecuteCommandGetFactionNthNearestMember(int, int)
{
    return 0;
}
// PC 0x00548360  Xbox 0x0026D260
void CSWVirtualMachineCommands::DestroyGameDefinedStructure(int nType,
                                                          void* pStructure)
{
    if (nType == STRUCTURE_EFFECT)
    {
        delete (CGameEffect*)pStructure;
    }
    else if (nType == STRUCTURE_EVENT)
    {
        delete (CScriptEvent*)pStructure;
    }
    else if (nType == STRUCTURE_LOCATION)
    {
        delete (CScriptLocation*)pStructure;
    }
    else if (nType == STRUCTURE_TALENT)
    {
        delete (CScriptTalent*)pStructure;
    }
}
// PC 0x0052C6A0  Xbox 0x00251770
int CSWVirtualMachineCommands::ExecuteCommandActionBarkString(int nCommand,
                                                            int nArgs)
{
    CSWSCreature* pCreature;
    int nStringRef;

    if (!g_pVirtualMachine->StackPopInteger(&nStringRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
        if (pCreature != NULL)
        {
            pCreature->AddAction(CSWSObject::ACTION_BARK_STRING,
                CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_INTEGER,
                &nStringRef, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
    return 0;
}
// PC 0x0052C740  Xbox 0x00251810
int CSWVirtualMachineCommands::ExecuteCommandActionDoCommand(int nCommand,
                                                             int nArgs)
{
    void* nTemp;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    nTemp = NULL;
    if (!g_pVirtualMachine->StackPopCommand(&nTemp))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(m_oidObject, (struct CGameObject**)&pObject) ==
        CGameObjectArray::SUCCESS)
    {
        pObject->AddDoCommandAction(nTemp);
    }
    return 0;
}
// PC 0x0052C7B0  Xbox 0x00251880
int CSWVirtualMachineCommands::ExecuteCommandActionEquipMostDamagingMelee(
    int nCommand, int nArgs)
{
    BOOL bOffHand;
    OBJECT_ID oidVersus;

    if (!g_pVirtualMachine->StackPopObject(&oidVersus))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bOffHand))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->EquipMostDamagingMeleeWeapon(oidVersus, bOffHand);
    }
    return 0;
}
// PC 0x0052C820  Xbox 0x002518F0
int CSWVirtualMachineCommands::ExecuteCommandActionEquipMostDamagingRanged(
    int nCommand, int nArgs)
{
    OBJECT_ID oidVersus;
    if (!g_pVirtualMachine->StackPopObject(&oidVersus))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL &&
        !pCreature->EquipMostDamagingRangedWeapon(oidVersus))
    {
        pCreature->EquipMostDamagingMeleeWeapon(oidVersus, FALSE);
    }
    return 0;
}
// PC 0x0052C880  Xbox 0x00251950
int CSWVirtualMachineCommands::ExecuteCommandActionEquipMostEffectiveArmor(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->EquipMostEffectiveArmor();
    }
    return 0;
}
// PC 0x0052C8B0  Xbox 0x00251980
int CSWVirtualMachineCommands::ExecuteCommandActionExchangeItem(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidItem;
    OBJECT_ID oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL)
    {
        CServerExoApp* pItemApp = g_pAppManager->GetServerExoApp();
        if (pItemApp->GetItemByGameObjectID(oidItem) != NULL)
        {
            if (nCommand == COMMAND_ACTION_GIVE_ITEM)
            {
                pObject->AsSWSObject()->AddGiveItemActions(oidItem, oidTarget,
                                                           -1, TRUE);
            }
            else
            {
                pObject->AsSWSObject()->AddTakeItemActions(oidItem, oidTarget,
                                                           TRUE);
            }
        }
    }
    return 0;
}
// PC 0x0052C960  Xbox 0x00251A30
int CSWVirtualMachineCommands::ExecuteCommandActionFollowObject(
    int nCommand, int nArgs)
{

    OBJECT_ID oidFollow;
    BOOL bRun = TRUE;
    float fFollowDistance = 0.0f;

    if (!g_pVirtualMachine->StackPopObject(&oidFollow))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fFollowDistance))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (oidFollow != OBJECT_INVALID)
    {
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_oidObject);
        CGameObject* pTarget =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidFollow);
        CSWSObject* pTargetObject = pTarget->AsSWSObject();
        Vector vOffset(fFollowDistance * pTargetObject->m_vOrientation.m_fX,
            fFollowDistance * pTargetObject->m_vOrientation.m_fY,
            fFollowDistance * pTargetObject->m_vOrientation.m_fZ);
        Vector vDestination = pTarget->AsSWSObject()->m_vPosition + vOffset;

        if (pCreature != NULL)
        {
            OBJECT_ID oidCreature = pCreature->GetId();
            OBJECT_ID oidClientCreature =
                g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                    oidCreature);
            CSWCCreature* pClientCreature =
                g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                    oidClientCreature);
            if (pClientCreature != NULL && pClientCreature->m_bInParty)
            {
                OBJECT_ID oidPartyMember = pClientCreature->GetObjectId();
                int nIndex = g_pAppManager->GetClientExoApp()->GetSWParty()->
                    GetIndex(oidPartyMember);
                if (nIndex >= 0)
                {
                    CSWParty* pParty =
                        g_pAppManager->GetClientExoApp()->GetSWParty();
                    vDestination = pParty->m_aPartyMemberData[nIndex].m_vFormationOffset;
                    pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                    vDestination += Vector(0.0f,
                        -pParty->m_fFormationRange[pParty->m_nFormation], 0.0f);
                }
            }
        }

        Vector vPosition = pCreature->m_vPosition;
        BOOL bStarted = FALSE;
        EXOXBOXASSERT(vDestination.m_fX <= 100000.0f && vDestination.m_fX >= -100000.0f && vDestination.m_fY <= 100000.0f && vDestination.m_fY >= -100000.0f);
        pCreature->AddAction(CSWSObject::ACTION_FORCE_FOLLOW_OBJECT, CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_OBJECT, &oidFollow,
            CSWSObject::ACTION_PARAM_INTEGER, &bRun,
            CSWSObject::ACTION_PARAM_FLOAT, &vDestination.m_fX,
            CSWSObject::ACTION_PARAM_FLOAT, &vDestination.m_fY,
            CSWSObject::ACTION_PARAM_INTEGER, &bStarted,
            CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
            CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        pCreature->AddAction(CSWSObject::ACTION_CHECK_FORCE_FOLLOW_OBJECT, CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_OBJECT, &oidFollow,
            CSWSObject::ACTION_PARAM_INTEGER, &bRun,
            CSWSObject::ACTION_PARAM_FLOAT, &vDestination.m_fX,
            CSWSObject::ACTION_PARAM_FLOAT, &vDestination.m_fY,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
    }
    return 0;
}
// PC 0x0052CBE0  Xbox 0x00251D40
int CSWVirtualMachineCommands::ExecuteCommandActionFollowLeader(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL && pCreature->m_bInParty &&
        pCreature->m_bCommandable == TRUE)
    {
        if (RenderPartyFollow != 0)
        {

            EXOLOG("%s: follow leader\n", pCreature->m_sTag.CStr());
        }
        pCreature->AddAction(CSWSObject::ACTION_FOLLOW_LEADER,
            CSWSObject::ACTION_GROUP_NEW, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return 0;
}
// PC 0x0052CC70  Xbox 0x00251DC0
int CSWVirtualMachineCommands::ExecuteCommandActionInteractObject(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidPlaceable;
    CServerExoApp* pServerExoApp;
    CSWSPlaceable* pPlaceable;
    CSWSObject* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlaceable =
        pServerExoApp->GetPlaceableByGameObjectID(oidPlaceable);
    if (pPlaceable != NULL)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pCreature =
            pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
        if (pCreature != NULL)
        {
            pCreature->AddUseObjectAction(pPlaceable->GetId());
        }
    }
    return 0;
}
// PC 0x0052CCE0  Xbox 0x00251E30
int CSWVirtualMachineCommands::ExecuteCommandActionJumpToObject(
    int nCommand, int nArgs)
{
    CSWSObject* pCreature;
    BOOL bWalkStraightLineToPoint = TRUE;
    OBJECT_ID oidTarget;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL && pCreature->m_bCommandable)
    {

        if (nCommand == COMMAND_ACTION_JUMP_TO_OBJECT)
        {
            pCreature->AddAction(CSWSObject::ACTION_JUMP_TO_OBJECT, CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                CSWSObject::ACTION_PARAM_INTEGER, &bWalkStraightLineToPoint,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return 0;
        }
        pCreature->AddActionToFront(CSWSObject::ACTION_JUMP_TO_OBJECT, CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
            CSWSObject::ACTION_PARAM_INTEGER, &bWalkStraightLineToPoint,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return 0;
}
// PC 0x0052CDC0  Xbox 0x00251F10
int CSWVirtualMachineCommands::ExecuteCommandActionJumpToPoint(
    int nCommand, int nArgs)
{
    CScriptLocation* pLocation;
    BOOL bWalkStraightLineToPoint;
    OBJECT_ID oidArea;
    Vector vPosition(-1.0f, -1.0f, -1.0f);
    Vector vOrientation;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    vPosition = pLocation->m_vPosition;
    vOrientation = pLocation->m_vOrientation;
    delete pLocation;
    pLocation = NULL;
    if (nArgs < 2)
    {
        bWalkStraightLineToPoint = TRUE;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                           &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSCreature() != NULL &&
            pObject->AsSWSCreature()->m_bCommandable)
        {
            CSWSArea* pCreatureArea = pObject->AsSWSCreature()->GetArea();
            CGameObject* pArea =
                pCreatureArea != NULL ? pCreatureArea : NULL;
            oidArea = pArea->GetId();
            if (pArea->m_nObjectType ==
                CGameObject::OBJECT_TYPE_AREA)
            {
                float fTimeout = 20.0f;
                if (nCommand == COMMAND_ACTION_JUMP_TO_POINT)
                {
                    ((CSWSObject*)pObject)->AddAction(
                        CSWSObject::ACTION_JUMP_TO_POINT,
                        CSWSObject::ACTION_GROUP_NEW,
                        CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
                        CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
                        CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                        CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
                        CSWSObject::ACTION_PARAM_INTEGER,
                        &bWalkStraightLineToPoint,
                        CSWSObject::ACTION_PARAM_FLOAT, &fTimeout,
                        CSWSObject::ACTION_PARAM_FLOAT, &vOrientation.m_fX,
                        CSWSObject::ACTION_PARAM_FLOAT, &vOrientation.m_fY,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    return 0;
                }
                ((CSWSObject*)pObject)->AddActionToFront(
                    CSWSObject::ACTION_JUMP_TO_POINT,
                    CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
                    CSWSObject::ACTION_PARAM_INTEGER,
                    &bWalkStraightLineToPoint,
                    CSWSObject::ACTION_PARAM_FLOAT, &fTimeout,
                    CSWSObject::ACTION_PARAM_FLOAT, &vOrientation.m_fX,
                    CSWSObject::ACTION_PARAM_FLOAT, &vOrientation.m_fY,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
        }
    }
    return 0;
}
// PC 0x0052CFF0  Xbox 0x00252150
int CSWVirtualMachineCommands::ExecuteCommandActionLockActions(int nCommand,
                                                               int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    OBJECT_ID oidTarget;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        if (nCommand == COMMAND_ACTION_UNLOCK_OBJECT)
        {
            pObject->AsSWSObject()->AddUnlockObjectAction(oidTarget);
            return 0;
        }
        if (nCommand == COMMAND_ACTION_LOCK_OBJECT)
        {
            pObject->AsSWSObject()->AddLockObjectAction(oidTarget);
        }
    }
    return 0;
}
// PC 0x0052D090  Xbox 0x002521F0
int CSWVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation(
    int nCommand, int nArgs)
{

    CScriptLocation* pLocation;
    BOOL bRun = FALSE;
    float fMoveAwayRange = CSWSCreature::MOVE_AWAY_RADIUS;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRun))
        {
            if (pLocation != NULL)
            {
                delete pLocation;
            }
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopFloat(&fMoveAwayRange))
        {
            if (pLocation != NULL)
            {
                delete pLocation;
            }
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                           &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL &&
            pGameObject->AsSWSCreature()->m_bCommandable == TRUE)
        {
            Vector vMoveAwayFrom = pLocation->m_vPosition;
            CSWSArea* pArea = pGameObject->AsSWSCreature()->GetArea();

            CResRef cArea;
            if (pArea != NULL)
            {
                Vector vDifference =
                    ((CSWSObject*)pGameObject)->m_vPosition - vMoveAwayFrom;
                if (vDifference * vDifference <=
                    fMoveAwayRange * fMoveAwayRange)
                {
                    Vector vDestination = pArea->ComputeAwayVector(
                        ((CSWSObject*)pGameObject)->m_vPosition, vMoveAwayFrom,
                        fMoveAwayRange,
                        pGameObject->AsSWSCreature()->GetPathfindInformation());
                    int nTimeout = 10;
                    pGameObject->AsSWSCreature()->AddMoveToPointAction(
                        CSWSObject::ACTION_GROUP_NEW, vDestination,
                        pArea->GetId(), CGameObjectArray::INVALIDOBJID, bRun,
                        0.0f, 0.0f, FALSE, 0, 0, FALSE, TRUE, FALSE, Vector(), 0, 0, FALSE);
                    ((CSWSObject*)pGameObject)->AddAction(
                        CSWSObject::ACTION_CHECK_MOVE_AWAY_FROM_LOCATION,
                        CSWSObject::ACTION_GROUP_LAST,
                        CSWSObject::ACTION_PARAM_FLOAT,
                        &pLocation->m_vPosition.m_fX,
                        CSWSObject::ACTION_PARAM_FLOAT,
                        &pLocation->m_vPosition.m_fY,
                        CSWSObject::ACTION_PARAM_FLOAT,
                        &pLocation->m_vPosition.m_fZ,
                        CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                        CSWSObject::ACTION_PARAM_FLOAT, &fMoveAwayRange,
                        CSWSObject::ACTION_PARAM_INTEGER, &nTimeout,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                        0, NULL);
                }
                return 0;
            }
        }
    }
    delete pLocation;
    return 0;
}
// PC 0x0052D330  Xbox 0x002524A0
int CSWVirtualMachineCommands::ExecuteCommandActionPauseConversation(
    int nCommand, int nArgs)
{
    CGameObject* pGameObject;
    BOOL bDeadTemp;
    CServerExoApp* pServerExoApp;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSObject() != NULL &&
            pGameObject->AsSWSObject()->m_bCommandable)
        {
            bDeadTemp = FALSE;
            if (pGameObject->AsSWSCreature() != NULL)
            {
                CSWSCreature* pCreature = pGameObject->AsSWSCreature();
                bDeadTemp = pCreature->GetDeadTemp();
            }
            if (!(pGameObject->AsSWSObject()->GetDead() == TRUE ||
                  pGameObject->AsSWSObject()->GetIsPCDying() == TRUE ||
                  bDeadTemp == TRUE))
            {
                pGameObject->AsSWSObject()->m_bDialogPaused = TRUE;
                if (pGameObject->AsSWSCreature() != NULL)
                {
                    CSWSCreature* pCreature = pGameObject->AsSWSCreature();
                    pCreature->m_nActivitiesLocked |= CSWSCreature::DIALOG_PAUSED;
                    return 0;
                }
            }
            else
            {
                pGameObject->AsSWSObject()->SetLockOrientationToObject(
                    CGameObjectArray::INVALIDOBJID);
            }
        }
    }
    return 0;
}
// PC 0x0052D440  Xbox 0x002525B0
int CSWVirtualMachineCommands::ExecuteCommandActionRandomWalk(
    int nCommand, int nArgs)
{
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CSWSObject* pObject;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, (CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS)
        {
            Vector vPosition = pObject->m_vPosition;
            CSWSArea* pArea = pObject->GetArea();
            CResRef cResRef;
            if (pArea != NULL && pObject->m_bCommandable)
            {
                OBJECT_ID oidArea = pArea->GetId();

                pObject->AddAction(CSWSObject::ACTION_RANDOM_WALK, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
        }
    }
    return 0;
}
// PC 0x0052D520  Xbox 0x00252690
int CSWVirtualMachineCommands::ExecuteCommandActionResumeConversation(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(m_oidObject,
                                    (struct CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->m_bCommandable)
        {
            pObject->AddAction(CSWSObject::ACTION_RESUME_DIALOG, CSWSObject::ACTION_GROUP_NEW, 0, NULL, 0, NULL, 0, NULL, 0,
                               NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                               NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
    return 0;
}
// PC 0x0052D5B0  Xbox 0x00252710
int CSWVirtualMachineCommands::ExecuteCommandActionStartConversation(
    int nCommand, int nArgs)
{

    OBJECT_ID oidObjectToConverse;
    CExoString sDialogResRef("");
    BOOL bPrivateConversation = FALSE;
    int nDialogType = CONVERSATION_TYPE_COMPUTER;
    int nConversationType = CONVERSATION_TYPE_COMPUTER;
    BOOL bIgnoreStartRange = FALSE;
    CSWSObject* pObject;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (!g_pVirtualMachine->StackPopObject(&oidObjectToConverse) ||
        (nArgs >= 2 &&
         !g_pVirtualMachine->StackPopString(&sDialogResRef)) ||
        (nArgs >= 3 &&
         !g_pVirtualMachine->StackPopInteger(&bPrivateConversation)) ||
        (nArgs >= 4 &&
         !g_pVirtualMachine->StackPopInteger(&nConversationType)) ||
        (nArgs >= 5 &&
         !g_pVirtualMachine->StackPopInteger(&bIgnoreStartRange)))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    bIgnoreStartRange = TRUE;
    CExoString sNameObjectToIgnore;
    if (nArgs > 5)
    {
        for (int nIgnore = 0; nIgnore < 6; nIgnore++)
        {
            if (!g_pVirtualMachine->StackPopString(&sNameObjectToIgnore))
            {
                return VM_COMMAND_ERROR_STACK_OVERFLOW;
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui()
                ->AddToDialogNonDependantList(sNameObjectToIgnore);
        }
    }
    BOOL bUseLeader = FALSE;
    if (nArgs >= 12 &&
        !g_pVirtualMachine->StackPopInteger(&bUseLeader))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!bUseLeader)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_bUsePartyCharacterForDialog = FALSE;
    }
    else
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_bUsePartyCharacterForDialog = TRUE;
    }

    CSWCCreature* pCharacter =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (pCharacter != NULL)
    {
        pCharacter->ClearAllActions();
        OBJECT_ID oidCharacter = pCharacter->GetId();
        oidCharacter = g_pAppManager->GetServerExoApp()
            ->ClientToServerObjectId(oidCharacter);
        CGameObject* pGameObject =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidCharacter);
        if (pGameObject != NULL && pGameObject->AsSWSCreature() != NULL)
        {
            pGameObject->AsSWSCreature()->ClearAllActions(TRUE);
        }
    }

    if (g_pAppManager->GetClientExoApp()->GetInGameGui()
                ->m_nGlobalDialogState == 0 &&
        m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        if (pObjectArray->GetGameObject(
                m_oidObject, (CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->m_bCommandable)
        {
            if (pObject->m_nAILevel == CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                    ->SetAILevel(pObject, CServerAIMaster::AI_LEVEL_DIALOG);
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui()
                ->SetGlobalDialogState(1);
            OBJECT_ID oidDialogOwner = OBJECT_INVALID;
            pObject->AddAction(CSWSObject::ACTION_START_CONVERSATION,
                CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_OBJECT, &oidObjectToConverse,
                CSWSObject::ACTION_PARAM_STRING, &sDialogResRef,
                CSWSObject::ACTION_PARAM_INTEGER, &bPrivateConversation,
                CSWSObject::ACTION_PARAM_INTEGER, &nDialogType,
                CSWSObject::ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                CSWSObject::ACTION_PARAM_OBJECT, &oidDialogOwner,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL);
        }
    }
    return 0;
}
// PC 0x0052D8F0  Xbox 0x00252A50
int CSWVirtualMachineCommands::ExecuteCommandActionUseFeat(int nCommand,
                                                          int nArgs)
{
    int nFeat;
    OBJECT_ID oidTarget;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nFeat))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                        &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL &&
        pGameObject->AsSWSCreature()->GetArea() != NULL)
    {
        pGameObject->AsSWSCreature()->UseFeat(nFeat, 0, oidTarget,
            pGameObject->AsSWSCreature()->GetArea()->GetId());
    }
    return 0;
}
// PC 0x0052D9B0  Xbox 0x00252B10
int CSWVirtualMachineCommands::ExecuteCommandActionUseSkill(int nCommand,
                                                           int nArgs)
{

    int nSkill;
    OBJECT_ID oidTarget;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    int nSubSkill = 0;
    if (nArgs >= 3 &&
        !g_pVirtualMachine->StackPopInteger(&nSubSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    OBJECT_ID oidItemUsed = OBJECT_INVALID;
    if (nArgs >= 4 &&
        !g_pVirtualMachine->StackPopObject(&oidItemUsed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                    &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL &&
        pGameObject->AsSWSCreature()->GetArea() != NULL)
    {
        pGameObject->AsSWSCreature()->UseSkill(nSkill, nSubSkill, oidTarget,
            Vector(0.0f, 0.0f, 0.0f),
            pGameObject->AsSWSCreature()->GetArea()->GetId(), oidItemUsed);
    }
    return 0;
}
// PC 0x0052DAF0  Xbox 0x00252C50
int CSWVirtualMachineCommands::ExecuteCommandActionUseTalent(int nCommand,
                                                            int nArgs)
{
    CScriptTalent* pTalent;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_TALENT,
                                                  (void**)&pTalent))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    int nTalentType = pTalent->m_nType;
    if (nTalentType > -1)
    {
        int nTalentId = pTalent->m_nID;
        unsigned char nMultiClass = pTalent->m_nMultiClass;
        OBJECT_ID oidItem = pTalent->m_oidItem;
        int nItemPropertyIndex = pTalent->m_nItemPropertyIndex;
        unsigned char nCasterLevel = pTalent->m_nCasterLevel;
        unsigned char nMetaType = pTalent->m_nMetaType;

        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                m_oidObject);
        if (pCreature != NULL)
        {
            if (nCommand == COMMAND_ACTION_USE_TALENT_ON_OBJECT)
            {
                OBJECT_ID oidTarget = OBJECT_INVALID;
                if (!g_pVirtualMachine->StackPopObject(&oidTarget))
                {
                    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
                }
                pCreature->AddUseTalentOnObjectActions(
                    nTalentType, nTalentId, oidTarget, nMultiClass, oidItem,
                    nItemPropertyIndex, nCasterLevel, nMetaType);
            }
            else if (nCommand == COMMAND_ACTION_USE_TALENT_AT_LOCATION)
            {
                CScriptLocation* pLocation;
                if (!g_pVirtualMachine->StackPopEngineStructure(
                        STRUCTURE_LOCATION, (void**)&pLocation))
                {
                    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
                }
                pCreature->AddUseTalentAtLocationActions(
                    nTalentType, nTalentId, pLocation->m_vPosition,
                    nMultiClass, oidItem, nItemPropertyIndex, nCasterLevel,
                    nMetaType);
                delete pLocation;
            }
        }
    }
    delete pTalent;
    return 0;
}
// PC 0x0052DC40  Xbox 0x00252DA0
int CSWVirtualMachineCommands::ExecuteCommandAddAvailableNPCByObject(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    int nNPC;
    OBJECT_ID oidCreature;
    CSWSCreature* pCreature;
    BOOL bAdded;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pCreature = pServerExoApp->GetCreatureByGameObjectID(
            oidCreature);
        bAdded = pServerExoApp->GetPartyTable()->AddNPC(nNPC, pCreature);
        return g_pVirtualMachine->StackPushInteger(bAdded) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x0052DCD0  Xbox 0x00252E30
int CSWVirtualMachineCommands::ExecuteCommandAddAvailableNPCByTemplate(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    int nNPC;
    CExoString sTemplate;
    BOOL bAdded;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sTemplate))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bAdded = pServerExoApp->GetPartyTable()->AddNPC(nNPC, sTemplate);
    if (!g_pVirtualMachine->StackPushInteger(bAdded))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0052DDC0  Xbox 0x00252F20
int CSWVirtualMachineCommands::ExecuteCommandAddMultiClass(int nCommand,
                                                           int nArgs)
{
    int nClass;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nExperience;
    int nExperienceToNextLevel;

    if (!g_pVirtualMachine->StackPopInteger(&nClass))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nExperience = pCreature->m_pStats->m_nExperience;
        nExperienceToNextLevel =
            pCreature->m_pStats->CalculateExpNeededForNextLevel() - nExperience;
        pCreature->m_pStats->AddClass((unsigned char)nClass, 0);
        if (g_pAppManager->GetServerExoApp()->GetPartyTable() != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetPartyTable()
                ->DistributeExperience(nExperienceToNextLevel, TRUE);
        }
    }
    return 0;
}
// PC 0x0052DE70  Xbox 0x00252FD0
int CSWVirtualMachineCommands::ExecuteCommandAddPartyMember(int nCommand,
                                                            int nArgs)
{
    int nNPC;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    BOOL bAdded;
    CClientExoApp* pClientExoApp;
    OBJECT_ID oidClientCreature;
    CSWCCreature* pSWCCreature;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        bAdded = pServerExoApp->GetPartyTable()->AddMember(nNPC, oidCreature);
        if (bAdded)
        {
            pClientExoApp = g_pAppManager->GetClientExoApp();
            oidClientCreature = pClientExoApp->ServerToClientObjectId(oidCreature);
            pSWCCreature = pClientExoApp->GetCreatureByGameObjectID(oidClientCreature);
            pCreature = pServerExoApp->GetCreatureByGameObjectID(
                oidCreature);
            if (pSWCCreature != NULL)
            {
                pSWCCreature->SetInParty(TRUE);
            }
            if (pCreature != NULL)
            {
                pCreature->SetInParty(TRUE, TRUE);
            }
        }
        return g_pVirtualMachine->StackPushInteger(bAdded) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x0052DF40  Xbox 0x002530A0
int CSWVirtualMachineCommands::ExecuteCommandAddToParty(int nCommand, int nArgs)
{
    OBJECT_ID oidPC;
    OBJECT_ID oidPartyLeader;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pLeader;
    CSWSCreature* pPC;
    CSWSFaction* pFaction;

    if (!g_pVirtualMachine->StackPopObject(&oidPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidPartyLeader))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pLeader =
        pServerExoApp->GetCreatureByGameObjectID(oidPartyLeader);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPC = pServerExoApp->GetCreatureByGameObjectID((unsigned int)oidPC);
    if (pLeader != NULL && pLeader->m_bPlayerCharacter &&
        pPC != NULL && pPC->m_bPlayerCharacter)
    {
        pFaction = pLeader->GetFaction();
        if (pFaction != NULL)
        {
            pFaction->AddMember((unsigned int)oidPC);
        }
    }
    return 0;
}
// PC 0x0052DFE0  Xbox 0x00253140
int CSWVirtualMachineCommands::ExecuteCommandAdjustAlignment(int nCommand, int nArgs)
{

    OBJECT_ID oidSubject;
    int nAlignment;
    int nShift;
    if (!g_pVirtualMachine->StackPopObject(&oidSubject) ||
        !g_pVirtualMachine->StackPopInteger(&nAlignment) ||
        !g_pVirtualMachine->StackPopInteger(&nShift))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidSubject);
    if (pCreature == NULL)
    {
        return 0;
    }

    CSWSCreatureStats* pStats = pCreature->m_pStats;
    pStats->GetSimpleAlignmentGoodEvil();
    short nOldAlignment = pStats->m_nAlignmentGoodEvil;
    short nAdjustment = 0;
    switch (nAlignment)
    {
    case CSWSCreatureStats::ALIGNMENT_NEUTRAL:

        if (nOldAlignment > 50)
        {
            nAdjustment = max(-nShift, 50 - nOldAlignment);
        }
        else
        {
            nAdjustment = min(nShift, 50 - nOldAlignment);
        }
        break;
    case CSWSCreatureStats::ALIGNMENT_GOOD:
        nAdjustment = nShift;
        break;
    case CSWSCreatureStats::ALIGNMENT_EVIL:
        nAdjustment = -nShift;
        break;
    }
    pStats->ModifyAlignment(nAdjustment);

    CSWCCMessageData* pMessageData = new CSWCCMessageData;
    if (nAlignment != CSWSCreatureStats::ALIGNMENT_NEUTRAL)
    {
        pMessageData->SetInteger(0, nAlignment);
        pMessageData->SetInteger(1, nShift);
    }
    else
    {
        if (nOldAlignment > 50)
        {
            pMessageData->SetInteger(0, CSWSCreatureStats::ALIGNMENT_EVIL);
        }
        else
        {
            pMessageData->SetInteger(0, CSWSCreatureStats::ALIGNMENT_GOOD);
        }
        pMessageData->SetInteger(1, abs(nShift));
    }
    pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ALIGNMENT_SHIFT, pMessageData);
    if (nAdjustment != 0 && pCreature->m_bInParty)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->UpdateStatus(
            GUI_STATUS_DARK_SHIFT, nAdjustment);
    }
    return 0;
}
// PC 0x0052E1A0  Xbox 0x00253300
int CSWVirtualMachineCommands::ExecuteCommandAdjustReputation(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidTarget;
    OBJECT_ID oidSourceFactionMember;
    int nAdjustment;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pSource;
    CSWSCreature* pTarget;
    int nFactionId;

    oidTarget = OBJECT_INVALID;
    oidSourceFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidSourceFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAdjustment))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSource = pServerExoApp->GetCreatureByGameObjectID(oidSourceFactionMember);
    if (pSource == NULL || !pSource->m_bPlotObject)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pTarget =
            pServerExoApp->GetCreatureByGameObjectID(oidTarget);
        if (pTarget != NULL)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetFactionOfObject(oidSourceFactionMember, &nFactionId) == TRUE)
            {
                pTarget->AdjustReputation(nFactionId, nAdjustment);
            }
        }
    }
    return 0;
}
// PC 0x0052E270  Xbox 0x002533D0
int CSWVirtualMachineCommands::ExecuteCommandAmbientSound(int nCommand,
                                                          int nArgs)
{
    int nValue = 0;
    OBJECT_ID oidArea;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;

    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1 && !g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea == NULL)
    {
        return 0;
    }
    switch (nCommand)
    {
    case COMMAND_AMBIENT_SOUND_PLAY:
        pArea->m_pAmbientSound->PlayAmbientSound(TRUE);
        return 0;
    case COMMAND_AMBIENT_SOUND_STOP:
        pArea->m_pAmbientSound->PlayAmbientSound(FALSE);
        return 0;
    case COMMAND_AMBIENT_SOUND_CHANGE_DAY:
        pArea->m_pAmbientSound->SetAmbientDayTrack(nValue);
        return 0;
    case COMMAND_AMBIENT_SOUND_CHANGE_NIGHT:
        pArea->m_pAmbientSound->SetAmbientNightTrack(nValue);
        return 0;
    case COMMAND_AMBIENT_SOUND_SET_DAY_VOLUME:
        pArea->m_pAmbientSound->SetAmbientDayVolume(nValue);
        return 0;
    case COMMAND_AMBIENT_SOUND_SET_NIGHT_VOLUME:
        pArea->m_pAmbientSound->SetAmbientNightVolume(nValue);
        return 0;
    }
    return 0;
}
// PC 0x0052E430  Xbox 0x00253590
int CSWVirtualMachineCommands::ExecuteCommandApplyEffectAtPoint(int nCommand,
                                                              int nArgs)
{

    int nDurationType;
    CGameEffect* pEffect;
    void* pLocationData;
    float fDuration;

    if (!g_pVirtualMachine->StackPopInteger(&nDurationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT,
                                                   (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  &pLocationData))
    {
        if (!g_pVirtualMachine->StackPopFloat(&fDuration))
        {
            if (pLocationData != NULL)
            {
                operator delete(pLocationData);
                pLocationData = NULL;
            }
            if (pEffect != NULL)
            {
                operator delete(pEffect);
            }
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        CScriptLocation* pLocation = (CScriptLocation*)pLocationData;
        CGameEffect* pGameEffect = pEffect;
        switch (nDurationType)
        {
        case DURATION_TYPE_INSTANT:
            pEffect->m_nSubType &= ~CGameEffect::DURATION_MASK;
            break;
        case DURATION_TYPE_TEMPORARY:
            pEffect->m_nSubType =
                (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                DURATION_TYPE_TEMPORARY;
            pGameEffect->m_fDuration = fDuration;
            break;
        default:
            pEffect->m_nSubType =
                (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                DURATION_TYPE_PERMANENT;
            break;
        }
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidPlayer = pServer->GetPlayerCreatureId();
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidPlayer);
        CSWSArea* pArea;
        if (pCreature != NULL)
        {
            pArea = pCreature->GetArea();
            if (pArea != NULL)
            {
                pArea->ApplyEffect(pGameEffect, pLocation->m_vPosition,
                                  pLocation->m_vOrientation);
            }
            else
            {
                delete pGameEffect;
            }
        }
        else
        {
            delete pGameEffect;
        }
        delete pLocation;
        return 0;
    }
    if (pEffect != NULL)
    {
        operator delete(pEffect);
    }
    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
}
// PC 0x0052E570  Xbox 0x002536D0
int CSWVirtualMachineCommands::ExecuteCommandApplyEffectOnObject(int, int)
{
    CGameObjectArray* pObjects = g_pAppManager->GetServerExoApp()->GetObjectArray();
    int nDurationType;
    CGameEffect* pEffect;
    OBJECT_ID oidTarget;
    float fDuration;
    CGameObject* pTarget;
    CGameObject* pCreator;

    if (!g_pVirtualMachine->StackPopInteger(&nDurationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT,
                                                   (void**)&pEffect) ||
        !g_pVirtualMachine->StackPopObject(&oidTarget) ||
        !g_pVirtualMachine->StackPopFloat(&fDuration))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    CGameEffect* pGameEffect = pEffect;
    switch (nDurationType)
    {
    case DURATION_TYPE_INSTANT:
        pGameEffect->m_nSubType &= ~CGameEffect::DURATION_MASK;
        break;
    case DURATION_TYPE_TEMPORARY:
        pGameEffect->m_nSubType =
            (pGameEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            DURATION_TYPE_TEMPORARY;
        pGameEffect->m_fDuration = fDuration;
        break;
    default:
        pGameEffect->m_nSubType =
            (pGameEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            DURATION_TYPE_PERMANENT;
        break;
    }
    if (pObjects->GetGameObject(oidTarget, &pTarget) == CGameObjectArray::SUCCESS)
    {
        if (pTarget != NULL)
        {
            if (pObjects->GetGameObject(pGameEffect->GetCreator(), &pCreator) ==
                    CGameObjectArray::SUCCESS &&
                pCreator != NULL &&
                pCreator->m_nObjectType == SW_OBJECT_TYPE_CREATURE &&
                pCreator->AsSWSCreature()->m_bLastItemCastSpell)
            {
                pGameEffect->m_nCasterLevel =
                    pCreator->AsSWSCreature()->m_nLastItemCastSpellLevel;
            }
            if (pTarget->AsSWSObject() != NULL)
            {
                if (pGameEffect->m_nType == CSWSEffectListHandler::EFFECT_LINK)
                    pTarget->AsSWSObject()->m_bPendingEffectRemoval = TRUE;
                pTarget->AsSWSObject()->ApplyEffect(pGameEffect, FALSE, TRUE);
                pTarget->AsSWSObject()->m_bPendingEffectRemoval = FALSE;
            }
        }
        else
        {
            delete pGameEffect;
        }
    }
    else
    {
        delete pGameEffect;
    }
    return 0;
}
// PC 0x0052E720  Xbox 0x00253890
int CSWVirtualMachineCommands::ExecuteCommandAssignCommand(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidActionSubject;
    void* pAction;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidActionSubject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pAction = NULL;
    if (!g_pVirtualMachine->StackPopCommand(&pAction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidActionSubject, &pObject) == CGameObjectArray::SUCCESS)
    {
        OBJECT_ID oidCaller = CGameObjectArray::INVALIDOBJID;
        if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
        {
            oidCaller = m_oidObject;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCaller, oidActionSubject,
            CServerAIMaster::EVENT_TIMED_EVENT, pAction);
    }
    else if (pAction != NULL)
    {
        delete pAction;
    }
    return 0;
}
// PC 0x0052E7F0  Xbox 0x00253960
int CSWVirtualMachineCommands::ExecuteCommandAttack(int nCommand, int nArgs)
{
    BOOL bPassive;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    bPassive = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bPassive))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->AddAttackActions(oidTarget, 0, 0, bPassive, FALSE, FALSE, FALSE, 1, CSWSCombatRound::ATTACK_ANIMATION_DEFAULT,
                                    CSWSCombatRound::ATTACK_ACTION_TIME, 1, FALSE, 0, CSWSCombatRound::ATTACK_ACTION_OPTION_DEFAULT, 0);
    }
    return 0;
}
// PC 0x0052E890  Xbox 0x00253A00
int CSWVirtualMachineCommands::ExecuteCommandCutsceneAttack(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidTarget;
    int nAnimation;
    int nAttackResult;
    int nDamage;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidTarget = OBJECT_INVALID;
    nAnimation = 0;
    nAttackResult = 0;
    nDamage = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAttackResult))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->AddCutsceneAttackActions(oidTarget, nAnimation, nAttackResult,
                                            nDamage);
    }
    return 0;
}
// PC 0x0052E950  Xbox 0x00253AC0
int CSWVirtualMachineCommands::ExecuteCommandCutsceneMove(int nCommand,
                                                          int nArgs)
{
    int nRun;
    OBJECT_ID oidTarget;
    Vector vPosition;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRun))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->AddCutsceneMoveActions(oidTarget, vPosition, nRun);
    }
    return 0;
}
// PC 0x0052E9F0  Xbox 0x00253B60
int CSWVirtualMachineCommands::ExecuteCommandBeginConversation(int nCommand,
                                                               int nArgs)
{

    OBJECT_ID oidObjectToDialog = OBJECT_INVALID;
    BOOL bResult = FALSE;
    CExoString sResRef;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    Vector vObjectOrientation;
    Vector vSpeakerOrientation;
    CGameObject* pGameObject;
    CGameObject* pSpeakerGameObject;

    if (nArgs > 0 &&
        (!g_pVirtualMachine->StackPopString(&sResRef) ||
         !g_pVirtualMachine->StackPopObject(&oidObjectToDialog)))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    int nDialogState = g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_nGlobalDialogState;
    BOOL bActionConversation =
        g_pAppManager->GetServerExoApp()->GetActionConversation();
    g_pAppManager->GetServerExoApp()->SetActionConversation(FALSE);
    if ((bActionConversation || nDialogState == 0) &&
        m_nCommandContext == COMMAND_CONTEXT_SERVER &&
        pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
    {
        if (oidObjectToDialog == OBJECT_INVALID)
            oidObjectToDialog = ((CSWSObject*)pGameObject)->m_oidLastSpeaker;
        if (pObjectArray->GetGameObject(oidObjectToDialog,
                                      &pSpeakerGameObject) ==
                CGameObjectArray::SUCCESS)
        {
            CSWSObject* pSpeaker = (CSWSObject*)pSpeakerGameObject;
            if (pSpeaker != NULL)
            {
                CSWSObject* pObject = (CSWSObject*)pGameObject;
                if (pObject != NULL)
                {
                    OBJECT_ID oidPlayer =
                        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
                    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                        ->GetClientObjectByObjectId(oidPlayer);
                    if (pSpeakerGameObject->AsSWSCreature() != NULL && pPlayer != NULL)
                    {
                        if (pSpeakerGameObject->GetId() != pPlayer->m_oidPCObject)
                            pSpeakerGameObject->AsSWSCreature()->ClearAllActions(TRUE);
                        vSpeakerOrientation = pSpeaker->AsSWSCreature()->m_vOrientation;
                        CLastUpdateObject* pLastUpdate =
                            pPlayer->GetLastUpdateObject(pSpeaker->GetId());
                        if (pLastUpdate != NULL)
                        {
                            pSpeakerGameObject->AsSWSCreature()->SetAnimation(CSWSObject::ANIMATION_IDLE);
                            pSpeakerGameObject->AsSWSCreature()->ClearDirtyFlag(CSWSObject::DIRTY_ANIMATION_INDEX);
                            pLastUpdate->m_nAnimation = CSWSObject::ANIMATION_IDLE;
                        }
                    }
                    if (pGameObject->AsSWSCreature() != NULL && pPlayer != NULL)
                    {
                        if (pGameObject->GetId() != pPlayer->m_oidPCObject)
                            pGameObject->AsSWSCreature()->ClearAllActions(TRUE);
                        vObjectOrientation = pObject->AsSWSCreature()->m_vOrientation;
                        CLastUpdateObject* pLastUpdate =
                            pPlayer->GetLastUpdateObject(pObject->GetId());
                        if (pLastUpdate != NULL)
                        {
                            pGameObject->AsSWSCreature()->SetAnimation(CSWSObject::ANIMATION_IDLE);
                            pGameObject->AsSWSCreature()->ClearDirtyFlag(CSWSObject::DIRTY_ANIMATION_INDEX);
                            pLastUpdate->m_nAnimation = CSWSObject::ANIMATION_IDLE;
                        }
                    }
                    if (sResRef.IsEmpty())
                        sResRef = pObject->m_sLastListenText;
                    BOOL bPrivateConversation = pObject->m_bPrivateConversation;
                    CSWSPlayer* pSpeakerPlayer = g_pAppManager->GetServerExoApp()
                        ->GetClientObjectByObjectId(pSpeaker->GetId());
                    if (oidObjectToDialog == pPlayer->m_oidPCObject)
                    {
                        if (pObject->StartDialog(oidObjectToDialog, sResRef, bPrivateConversation))
                            bResult = TRUE;
                        else
                        {
                            if (pSpeaker->AsSWSCreature() != NULL)
                            {
                                pSpeaker->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pSpeaker->AsSWSCreature()->SetOrientation(vSpeakerOrientation);
                            }
                            if (pObject->AsSWSCreature() != NULL)
                            {
                                pObject->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pObject->AsSWSCreature()->SetOrientation(vObjectOrientation);
                            }
                        }
                    }
                    else if (m_oidObject == pPlayer->m_oidPCObject)
                    {
                        if (pSpeaker->StartDialog(m_oidObject, sResRef, bPrivateConversation))
                            bResult = TRUE;
                        else
                        {
                            if (pSpeaker->AsSWSCreature() != NULL)
                            {
                                pSpeaker->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pSpeaker->AsSWSCreature()->SetOrientation(vSpeakerOrientation);
                            }
                            if (pObject->AsSWSCreature() != NULL)
                            {
                                pObject->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pObject->AsSWSCreature()->SetOrientation(vObjectOrientation);
                            }
                        }
                    }
                    else if (pObject->AsSWSCreature() != NULL &&
                             pObject->AsSWSCreature()->GetInParty())
                    {
                        if (pSpeaker->StartDialog(m_oidObject, sResRef, bPrivateConversation))
                            bResult = TRUE;
                        else
                        {
                            if (pSpeaker->AsSWSCreature() != NULL)
                            {
                                pSpeaker->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pSpeaker->AsSWSCreature()->SetOrientation(vSpeakerOrientation);
                            }
                            if (pObject->AsSWSCreature() != NULL)
                            {
                                pObject->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pObject->AsSWSCreature()->SetOrientation(vObjectOrientation);
                            }
                        }
                    }
                    else
                    {
                        if (pObject->StartDialog(oidObjectToDialog, sResRef, bPrivateConversation))
                            bResult = TRUE;
                        else
                        {
                            if (pSpeaker->AsSWSCreature() != NULL)
                            {
                                pSpeaker->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pSpeaker->AsSWSCreature()->SetOrientation(vSpeakerOrientation);
                            }
                            if (pObject->AsSWSCreature() != NULL)
                            {
                                pObject->AsSWSCreature()->SetLockOrientationToObject(
                                    OBJECT_INVALID, FALSE);
                                pObject->AsSWSCreature()->SetOrientation(vObjectOrientation);
                            }
                        }
                    }
                }
            }
        }
    }
    if (!bResult)
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
    if (!g_pVirtualMachine->StackPushInteger(bResult))
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    return 0;
}
// PC 0x0052EE50  Xbox 0x00253FD0
int CSWVirtualMachineCommands::ExecuteCommandCastSpell(int nCommand, int nArgs)
{

    int nSpell;
    BOOL bLocation = FALSE;
    BOOL bInstant = FALSE;
    int nDomainLevel;
    BOOL bCheat;
    int nMetaMagic;
    int nProjectilePath;
    if (!g_pVirtualMachine->StackPopInteger(&nSpell))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    OBJECT_ID oidTarget = OBJECT_INVALID;
    CScriptLocation lTarget;
    if (nCommand == COMMAND_ACTION_CAST_SPELL_AT_OBJECT ||
        nCommand == COMMAND_ACTION_CAST_FAKE_SPELL_AT_OBJECT)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        CScriptLocation* pLocation;
        if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                     (void**)&pLocation))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        lTarget = *pLocation;
        bLocation = TRUE;
        delete pLocation;
    }
    BOOL bFake = FALSE;
    if (nCommand == COMMAND_ACTION_CAST_FAKE_SPELL_AT_OBJECT ||
        nCommand == COMMAND_ACTION_CAST_FAKE_SPELL_AT_LOCATION)
        bFake = TRUE;
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nMetaMagic) ||
            !g_pVirtualMachine->StackPopInteger(&bCheat))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        if (nCommand == COMMAND_ACTION_CAST_SPELL_AT_OBJECT)
        {
            if (!g_pVirtualMachine->StackPopInteger(&nDomainLevel))
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        else
            nDomainLevel = 0;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nProjectilePath))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if ((nCommand == COMMAND_ACTION_CAST_SPELL_AT_OBJECT ||
         nCommand == COMMAND_ACTION_CAST_SPELL_AT_LOCATION) && nArgs >= 7)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bInstant))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nSpell > g_pRules->m_pSpellArray->GetNumSpells() || nSpell < 0)
        return 0;
    switch (nProjectilePath)
    {
    case SCRIPT_PROJECTILE_PATH_DEFAULT:
        nProjectilePath = CSWSObject::SPELL_PROJECTILE_PATH_DEFAULT;
        break;
    case SCRIPT_PROJECTILE_PATH_HOMING:
        nProjectilePath = CSWCProjectile::PROJECTILE_PATH_TYPE_HOMING;
        break;
    case SCRIPT_PROJECTILE_PATH_BALLISTIC:
        nProjectilePath = CSWCProjectile::PROJECTILE_PATH_TYPE_BALLISTIC;
        break;
    case SCRIPT_PROJECTILE_PATH_HIGH_BALLISTIC:
        nProjectilePath = CSWCProjectile::PROJECTILE_PATH_TYPE_HIGH_BALLISTIC;
        break;
    case SCRIPT_PROJECTILE_PATH_ACCELERATING:
        nProjectilePath = CSWCProjectile::PROJECTILE_PATH_TYPE_ACCELERATING;
        break;
    default:
        return 0;
    }

    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(m_oidObject);
    if (m_nCommandContext != COMMAND_CONTEXT_SERVER || pObject == NULL)
        return 0;
    if ((nCommand == COMMAND_ACTION_CAST_SPELL_AT_OBJECT ||
         nCommand == COMMAND_ACTION_CAST_FAKE_SPELL_AT_OBJECT) &&
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget) == NULL)
        return 0;
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
    if (bFake)
    {
        if (pCreature != NULL)
            pCreature->AddCastSpellActions(nSpell, 0, 0, 0, FALSE,
                lTarget.m_vPosition, oidTarget, 0, bLocation, FALSE, TRUE,
                (unsigned char)nProjectilePath, bInstant,
                CSWSCreature::SPELL_ACTION_OPTION10_UNSET,
                CSWSCreature::SPELL_ACTION_OPTION11_UNSET, FALSE);
        else if (pPlaceable != NULL)
            pPlaceable->AddCastSpellActions(nSpell, 0, lTarget.m_vPosition,
                oidTarget, TRUE, (unsigned char)nProjectilePath);
        return 0;
    }
    if (pCreature != NULL)
    {
        unsigned char nCasterLevel = CSWSCreature::SPELL_ACTION_OPTION11_UNSET;
        if (!pCreature->m_bCommandable)
            return 0;
        unsigned char nMultiClass = CSWSCreatureStats::MAX_CLASSES;
        if (bCheat)
        {
            nMultiClass = CSWSCreatureStats::SPELL_CLASS_CHEAT;
            nMetaMagic = 0;
        }
        else
        {
            for (int nClass = 0; nClass < pCreature->GetStats()->GetNumClasses(); nClass++)
            {
                if (CSWClass::IsJedi(pCreature->GetStats()->GetClass(nClass)) &&
                    pCreature->GetStats()->GetSpellUsesLeft(nSpell, nClass, 0, 0))
                {
                    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
                    if (pSpell != NULL &&
                        pSpell->GetSpellLevel(pCreature->GetStats()->GetClass(nClass)) <
                            CSWSpell::SPELL_LEVEL_INVALID)
                    {
                        nMultiClass = (unsigned char)nClass;
                        break;
                    }
                }
            }
            if (nMultiClass == CSWSCreatureStats::MAX_CLASSES)
            {
                unsigned char nAbilityCasterLevel;
                if (pCreature->GetStats()->GetIsInSpellLikeAbilityList(nSpell) != TRUE ||
                    (nAbilityCasterLevel = pCreature->GetStats()->GetSpellLikeAbilityCasterLevel(nSpell)) == -1)
                    return 0;
                nMultiClass = CSWSCreatureStats::SPELL_CLASS_SPELL_LIKE_ABILITY;
                nCasterLevel = nAbilityCasterLevel;
            }
            nMetaMagic = 0;
        }
        pCreature->AddCastSpellActions(nSpell, nMultiClass, nDomainLevel, 0, FALSE,
            lTarget.m_vPosition, oidTarget, 0, bLocation, FALSE, FALSE,
            (unsigned char)nProjectilePath, bInstant,
            CSWSCreature::SPELL_ACTION_OPTION10_UNSET, nCasterLevel, FALSE);
        return 0;
    }
    else if (pPlaceable != NULL && pPlaceable->m_bCommandable)
        pPlaceable->AddCastSpellActions(nSpell, nMetaMagic, lTarget.m_vPosition,
            oidTarget, FALSE, (unsigned char)nProjectilePath);
    return 0;
}
// PC 0x0052F2F0  Xbox 0x002544A0
int CSWVirtualMachineCommands::ExecuteCommandChangeFaction(int nCommand, int nArgs)
{

    OBJECT_ID oidObjectToChangeFaction;
    int nFaction;
    OBJECT_ID oidMemberOfFactionToJoin;
    int nStandardFaction;

    if (!g_pVirtualMachine->StackPopObject(&oidObjectToChangeFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nCommand == COMMAND_CHANGE_FACTION)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidMemberOfFactionToJoin))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (nCommand == COMMAND_CHANGE_TO_STANDARD_FACTION &&
             !g_pVirtualMachine->StackPopInteger(&nStandardFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CServerExoAppInternal* pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
    if (pServerExoAppInternal == NULL)
    {
        return 0;
    }
    CFactionManager* pFactionManager = pServerExoAppInternal->m_pFactionManager;
    if (pFactionManager == NULL)
    {
        return 0;
    }
    if (nCommand == COMMAND_CHANGE_FACTION)
    {
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidObjectToChangeFaction);
        if (pCreature == NULL)
        {
            return 0;
        }
        if (pCreature->m_pStats->m_bIsPC)
        {
            return 0;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (!pServerExoApp->GetFactionOfObject(oidMemberOfFactionToJoin, &nFaction))
        {
            return 0;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pMember = pServerExoApp->GetCreatureByGameObjectID(oidMemberOfFactionToJoin);
        if (pMember == NULL)
        {
            return 0;
        }
        if (pMember->m_pStats->m_bIsPC)
        {
            return 0;
        }
    }
    else if (nCommand == COMMAND_CHANGE_TO_STANDARD_FACTION)
    {
        if (!pFactionManager->GetIsNPCFaction(nStandardFaction))
        {
            return 0;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidObjectToChangeFaction);
        if (pCreature != NULL && pCreature->m_pStats->m_bIsPC)
        {
            return 0;
        }
        nFaction = nStandardFaction;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSPlaceable* pPlaceable = pServerExoApp->GetPlaceableByGameObjectID(oidObjectToChangeFaction);
    if (pPlaceable != NULL)
    {
        pPlaceable->m_nFaction = nFaction;
        return 0;
    }
    pFactionManager->GetFaction(nFaction)->AddMember(oidObjectToChangeFaction);
    return 0;
}
// PC 0x0052F4A0  Xbox 0x00254650
int CSWVirtualMachineCommands::ExecuteCommandClearAllActions(int nCommand,
                                                             int nArgs)
{
    CSWSObject* pObject;
    int nResult;
    CServerExoApp* pServerExoApp;

    pObject = (CSWSObject*)this;
    nResult = m_nCommandContext;
    pObject = NULL;
    if (nResult != 0)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((unsigned char)(CGameObjectArray*)pServerExoApp->GetObjectArray()
                ->GetGameObject(m_oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS)
        {
            pObject->ClearAllActions(TRUE);
        }
    }
    return 0;
}
// PC 0x0052F4F0  Xbox 0x002546A0
int CSWVirtualMachineCommands::ExecuteCommandCloseDoor(int nCommand, int nArgs)
{
    OBJECT_ID oidDoor;
    CSWSObject* pObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidDoor))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                m_oidObject, (CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->GetArea() != NULL)
        {
            pObject->AsSWSObject()->AddCloseDoorAction(oidDoor);
        }
    }
    return 0;
}
// PC 0x0052F570  Xbox 0x00254720
int CSWVirtualMachineCommands::ExecuteCommandCreateItemOnObject(int nCommand,
                                                             int nArgs)
{

    CExoString sItemTemplate;
    OBJECT_ID oidTarget;
    CGameObject* pTarget;

    if (!g_pVirtualMachine->StackPopString(&sItemTemplate))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    int nStackSize = 1;
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nStackSize))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidItem = CGameObjectArray::INVALIDOBJID;
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidTarget, &pTarget) == CGameObjectArray::SUCCESS)
    {
        CResRef cTemplate(sItemTemplate.CStr());
        CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
        if (pItem->LoadFromTemplate(cTemplate))
        {
            pItem->m_bDropable = 1;
            CSWBaseItem* pBaseItem =
                g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem != NULL)
            {
                if (nStackSize > pBaseItem->GetMaxStackSize())
                {
                    nStackSize = pBaseItem->GetMaxStackSize();
                }
            }
            if (nStackSize >= 1)
            {
                pItem->m_nStackSize = (unsigned short)nStackSize;
                if (pTarget->AsSWSCreature() != NULL)
                {
                    pTarget->AsSWSCreature()->AcquireItem(
                        &pItem, OBJECT_INVALID, OBJECT_INVALID, TRUE);

                    if (pTarget->AsSWSCreature()->m_bInParty)
                    {
                        g_pAppManager->GetClientExoApp()->GetInGameGui()
                            ->UpdateStatus(GUI_STATUS_ITEM_RECEIVED, 0);
                    }
                }
                else if (pTarget->AsSWSPlaceable() != NULL)
                {
                    pTarget->AsSWSPlaceable()->AcquireItem(
                        &pItem, OBJECT_INVALID, TRUE);
                }
                else if (pTarget->AsSWSStore() != NULL)
                {
                    pTarget->AsSWSStore()->AcquireItem(pItem);
                }
                else
                {
                    delete pItem;
                    pItem = NULL;
                }
                if (pItem != NULL)
                {
                    oidItem = pItem->GetId();
                }
            }
            else
            {
                delete pItem;
            }
        }
        else
        {
            delete pItem;
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidItem))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0052F820  Xbox 0x002549D0
int CSWVirtualMachineCommands::ExecuteCommandCreateObject(int nCommand, int nArgs)
{

    OBJECT_ID oidObject = CGameObjectArray::INVALIDOBJID;
    CExoString sTemplate;
    int nObjectType;
    CScriptLocation* pLocation;
    BOOL bUseAppearAnimation = FALSE;

    if (!g_pVirtualMachine->StackPopInteger(&nObjectType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sTemplate))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 4)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bUseAppearAnimation))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        CSWSArea* pArea = pModule->GetArea();
        if (pArea != NULL)
        {
            CResRef cTemplate(sTemplate.CStr());
            switch (nObjectType)
            {
            case OBJECT_TYPE_ITEM:
                {
                    CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
                    pItem->LoadFromTemplate(cTemplate);
                    pItem->SetPosition(pLocation->m_vPosition, TRUE, TRUE, FALSE);
                    pItem->SetOrientation(pLocation->m_vOrientation);
                    pItem->AddToArea(pArea, pLocation->m_vPosition.m_fX,
                                     pLocation->m_vPosition.m_fY,
                                     pLocation->m_vPosition.m_fZ);
                    oidObject = pItem->GetId();
                    break;
                }
            case OBJECT_TYPE_CREATURE:
                {
                    Vector vPosition;
                    CSWSCreature* pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
                    if (!pCreature->LoadFromTemplate(cTemplate, FALSE))
                    {
                        delete pCreature;
                        if (pLocation != NULL)
                        {
                            delete pLocation;
                        }
                        if (!g_pVirtualMachine->StackPushObject(oidObject))
                            return VM_COMMAND_ERROR_STACK_OVERFLOW;
                        return 0;
                    }
                    pCreature->SetOrientation(pLocation->m_vOrientation);
                    vPosition = pLocation->m_vPosition;
                    if (pArea->ComputeSafeLocation(pLocation->m_vPosition,
                            SWVM_CREATE_OBJECT_SEARCH_RADIUS,
                            pCreature->GetPathfindInformation(), TRUE,
                            &vPosition))
                    {
                        pLocation->m_vPosition = vPosition;
                    }
                    vPosition.m_fZ = pArea->AsSWSArea()->ComputeHeight(vPosition, TRUE, NULL);
                    if (bUseAppearAnimation)
                    {
                        CGameEffect* pEffect = new CGameEffect;
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_APPEAR;
                        pEffect->SetCreator(m_oidObject);
                        pCreature->ApplyEffect(pEffect);
                    }
                    pCreature->AddToArea(pArea, vPosition.m_fX, vPosition.m_fY,
                                        vPosition.m_fZ, TRUE);
                    oidObject = pCreature->GetId();
                    break;
                }
            case OBJECT_TYPE_PLACEABLE:
                {
                    CSWSPlaceable* pPlaceable = new CSWSPlaceable(OBJECT_INVALID);
                    pPlaceable->LoadFromTemplate(cTemplate, FALSE);
                    pPlaceable->SetPosition(pLocation->m_vPosition, TRUE, TRUE, FALSE);
                    pPlaceable->CSWSObject::SetOrientation(pLocation->m_vOrientation);
                    const Vector& vOrientation = pLocation->m_vOrientation;
                    Vector vAxis(0.0f, 0.0f, 1.0f);
                    Quaternion qOrientation(vAxis, Yaw(vOrientation) *
                        (float)SWVM_DEGREES_TO_RADIANS);
                    pPlaceable->SetOrientation(qOrientation);
                    pPlaceable->AddToArea(pArea, pLocation->m_vPosition, TRUE);
                    oidObject = pPlaceable->GetId();
                    break;
                }
            case OBJECT_TYPE_STORE:
                {
                    CSWSStore* pStore = new CSWSStore(OBJECT_INVALID);
                    pStore->LoadFromTemplate(cTemplate, FALSE);
                    pStore->SetPosition(pLocation->m_vPosition, TRUE, TRUE, FALSE);
                    pStore->SetOrientation(pLocation->m_vOrientation);
                    pStore->AddToArea(pArea, pLocation->m_vPosition.m_fX,
                                      pLocation->m_vPosition.m_fY,
                                      pLocation->m_vPosition.m_fZ);
                    oidObject = pStore->GetId();
                    break;
                }
            case OBJECT_TYPE_WAYPOINT:
                {
                    CSWSWaypoint* pWaypoint = new CSWSWaypoint(OBJECT_INVALID);
                    pWaypoint->LoadFromTemplate(cTemplate);
                    pWaypoint->SetPosition(pLocation->m_vPosition, TRUE, TRUE, FALSE);
                    pWaypoint->SetOrientation(pLocation->m_vOrientation);
                    pWaypoint->AddToArea(pArea, pLocation->m_vPosition.m_fX,
                                         pLocation->m_vPosition.m_fY,
                                         pLocation->m_vPosition.m_fZ, FALSE);
                    break;
                }
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidObject))
    {
        if (pLocation != NULL)
        {
            delete pLocation;
            pLocation = NULL;
        }
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    return 0;
}
// PC 0x0052FE30  Xbox 0x00255010
int CSWVirtualMachineCommands::ExecuteCommandDelayCommand(int nCommand,
                                                          int nArgs)
{
    float fSeconds;
    void* pAction = NULL;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopCommand(&pAction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER &&
        (unsigned char)(pServerExoApp = g_pAppManager->GetServerExoApp())
                ->GetObjectArray()->GetGameObject(m_oidObject, &pObject) ==
            CGameObjectArray::SUCCESS)
    {
        OBJECT_ID oidCaller = CGameObjectArray::INVALIDOBJID;
        if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
        {
            oidCaller = m_oidObject;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
            0, (int)(fSeconds * 1000.0f), oidCaller, m_oidObject,
            CServerAIMaster::EVENT_TIMED_EVENT, pAction);
    }
    else if (pAction != NULL)
    {
        delete pAction;
    }
    return 0;
}
// PC 0x0052FF20  Xbox 0x00255100
int CSWVirtualMachineCommands::ExecuteCommandDestroyObject(int nCommand, int nArgs)
{
    OBJECT_ID oidDestroy;
    float fDelay = 0.0f;
    BOOL bNoFade = FALSE;
    float fDelayUntilFade = 0.0f;

    if (!g_pVirtualMachine->StackPopObject(&oidDestroy))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2 && !g_pVirtualMachine->StackPopFloat(&fDelay))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 3 && !g_pVirtualMachine->StackPopInteger(&bNoFade))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 4 && !g_pVirtualMachine->StackPopFloat(&fDelayUntilFade))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CSWCCreature* pCharacter =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    if (pCharacter != NULL &&
        g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
            pCharacter->GetId()) == oidDestroy)
    {
        OBJECT_ID oidCharacter = pCharacter->GetId();
        unsigned char nAttempts = 0;
        while (nAttempts < g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters)
        {
            g_pAppManager->GetClientExoApp()->ChangeCharacter(CSWParty::LEADER_NEXT, TRUE);
            pCharacter =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
            if (pCharacter != NULL &&
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
                    g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
                        pCharacter->GetId())) != NULL)
            {
                g_pAppManager->GetClientExoApp()->SetPlayerCreature(pCharacter->GetId());
                g_pAppManager->GetClientExoApp()->AttachPlayerGameObjectToArea();
                break;
            }
            nAttempts++;
        }
        g_pAppManager->GetClientExoApp()->GetSWParty()->RemoveCharacter(oidCharacter);
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pObject = pServerExoApp->GetGameObject(oidDestroy);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        unsigned long nFadeOutTime = (unsigned long)(fDelayUntilFade * 1000.0f);
        pObject->AsSWSObject()->SetDeleteNoFade(bNoFade);
        pObject->AsSWSObject()->SetFadeOutTime(nFadeOutTime);
    }
    pServerExoApp->GetPartyTable()->ClearMember(
        pServerExoApp->GetPartyTable()->GetNPCID(oidDestroy));
    pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
        0, (int)(fDelay * 1000.0f), m_oidObject, oidDestroy,
        CServerAIMaster::EVENT_DESTROY_OBJECT, (void*)1);
    return 0;
}
// PC 0x00530170  Xbox 0x00255350
int CSWVirtualMachineCommands::ExecuteCommandDisplayFeedBackText(int nCommand,
                                                               int nArgs)
{

    OBJECT_ID oidCreature;
    int nTextConstant;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    oidCreature = pClientExoApp->ServerToClientObjectId(oidCreature);
    if (!g_pVirtualMachine->StackPopInteger(&nTextConstant))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    CGameObject* pObject = pClientExoApp->GetGameObject(oidCreature);
    int nStrRef = 0;
    if (pObject != NULL && pObject->AsSWCObject() != NULL)
    {
        {
            CExoString sColumn("StrRef");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pFeedBackText);
            C2DA* pFeedBackText = p2DArrays->m_pFeedBackText;
            pFeedBackText->GetINTEntry(nTextConstant, sColumn, &nStrRef);
        }
        if (nStrRef != 0)
        {
            CTlkTable* pTlkTable = g_pTlkTable;
            CExoString sFeedback = pTlkTable->GetSimpleString(nStrRef);
            pObject->AsSWCObject()->SetFeedbackInfo(sFeedback);
        }
        else
        {
            CExoString sFeedback("BAD STRREF");
            pObject->AsSWCObject()->SetFeedbackInfo(sFeedback);
        }
    }
    return 0;
}
// PC 0x005302F0  Xbox 0x002554D0
int CSWVirtualMachineCommands::ExecuteCommandDistanceConversions(int nCommand,
                                                                 int nArgs)
{
    float fDistance;
    float fMeters;

    if (!g_pVirtualMachine->StackPopFloat(&fDistance))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    switch (nCommand)
    {
    case COMMAND_FEET_TO_METERS:
        fMeters = fDistance * 0.3048f;
        break;
    case COMMAND_YARDS_TO_METERS:
        fMeters = fDistance * 0.91439998f;
        break;
    }

    return g_pVirtualMachine->StackPushFloat(fMeters) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00530360  Xbox 0x00255540
int CSWVirtualMachineCommands::ExecuteCommandDoDoorAction(int nCommand, int nArgs)
{

    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(m_oidObject);
    OBJECT_ID oidTarget;
    int nDoorAction;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDoorAction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL && pCreature != NULL)
    {
        CSWSObject* pObject = pGameObject->AsSWSObject();
        switch (nDoorAction)
        {
        case DOOR_ACTION_OPEN:
            if (nCommand == COMMAND_DO_DOOR_ACTION)
                pCreature->AddActionToFront(CSWSObject::ACTION_OPEN_DOOR, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            else
                pCreature->AddActionToFront(CSWSObject::ACTION_USE_OBJECT, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            break;
        case DOOR_ACTION_UNLOCK:
            if (nCommand == COMMAND_DO_DOOR_ACTION)
                pCreature->AddActionToFront(CSWSObject::ACTION_OPEN_DOOR, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            else
                pCreature->AddActionToFront(CSWSObject::ACTION_USE_OBJECT, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            pCreature->AddActionToFront(CSWSObject::ACTION_UNLOCK_OBJECT, CSWSObject::ACTION_GROUP_LAST,
                CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            break;
        case DOOR_ACTION_BASH:
            pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, TRUE, FALSE, 1,
                CSWSCombatRound::ATTACK_ANIMATION_DEFAULT, CSWSCombatRound::ATTACK_ACTION_TIME,
                1, FALSE, 0, CSWSCombatRound::ATTACK_ACTION_OPTION_DEFAULT, 0);
            break;
        case DOOR_ACTION_IGNORE:
            if (nCommand == COMMAND_DO_DOOR_ACTION)
                pCreature->GetPathfindInformation()->m_oidIgnoreDoor = oidTarget;
            break;
        case DOOR_ACTION_KNOCK:
            if (!pObject->m_bPlotObject)
            {
                for (unsigned char nClass = 0; nClass < pCreature->m_pStats->m_nNumMultiClasses; nClass++)
                {
                    if (pCreature->m_pStats->GetSpellUsesLeft(CSWSpell::SPELL_KNOCK, nClass, 0, 0) > 0)
                    {
                        pCreature->AddCastSpellActions(CSWSpell::SPELL_KNOCK, nClass, 0, 0, FALSE,
                            pObject->m_vPosition, oidTarget, 0, FALSE, TRUE, FALSE, 0, FALSE,
                            CSWSCreature::SPELL_ACTION_OPTION10_UNSET,
                            CSWSCreature::SPELL_ACTION_OPTION11_UNSET, FALSE);
                        break;
                    }
                }
            }
            break;
        }
    }
    return 0;
}
// PC 0x00530660  Xbox 0x00255840
int CSWVirtualMachineCommands::ExecuteCommandDoSinglePlayerAutoSave(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->SetAutoSavePending(TRUE);
    return 0;
}
// PC 0x00530680  Xbox 0x00255860
int CSWVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease(int nCommand,
                                                                   int nArgs)
{
    int nAbility;
    int nModifyBy;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nAbility))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nAbility < 0 || nAbility > CSWSEffectListHandler::EFFECT_ABILITY_CHARISMA)
    {
        nAbility = CSWSEffectListHandler::EFFECT_ABILITY_STRENGTH;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nAbility);
    pEffect->SetInteger(1, nModifyBy);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005307F0  Xbox 0x002559D0
int CSWVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease(int nCommand,
                                                                   int nArgs)
{
    int nAbilityToIncrease;
    int nModifyBy;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nAbilityToIncrease))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nAbilityToIncrease < 0 ||
        nAbilityToIncrease > CSWSEffectListHandler::EFFECT_ABILITY_CHARISMA)
    {
        nAbilityToIncrease = CSWSEffectListHandler::EFFECT_ABILITY_STRENGTH;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nAbilityToIncrease);
    pEffect->SetInteger(1, nModifyBy);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00530960  Xbox 0x00255B40
int CSWVirtualMachineCommands::ExecuteCommandEffectACDecrease(int nCommand,
                                                              int nArgs)
{
    int nValue;
    int nModifyType;
    int nDamageType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifyType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL;
    if (nArgs >= 3 && !g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nModifyType < 0 || nModifyType > CSWSEffectListHandler::AC_DEFLECTION)
    {
        nModifyType = 0;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE, nModifyType);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS, nValue);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS, nDamageType);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00530B20  Xbox 0x00255D00
int CSWVirtualMachineCommands::ExecuteCommandEffectACIncrease(int nCommand,
                                                              int nArgs)
{
    int nValue;
    int nModifyType;
    int nDamageType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifyType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL;
    if (nArgs >= 3 && !g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nModifyType < 0 || nModifyType > CSWSEffectListHandler::AC_DEFLECTION)
    {
        nModifyType = 0;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_AC_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_TYPE, nModifyType);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS, nValue);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pEffect->SetInteger(CSWSEffectListHandler::AC_INTEGER_DAMAGE_FLAGS, nDamageType);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00530CE0  Xbox 0x00255EC0
int CSWVirtualMachineCommands::ExecuteCommandEffectAreaEffect(int nCommand,
                                                             int nArgs)
{

    int nAreaEffectId;
    CExoString sOnEnterScript;
    CExoString sHeartbeatScript;
    CExoString sOnExitScript;
    CGameEffect* pEffect;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nAreaEffectId) ||
        !g_pVirtualMachine->StackPopString(&sOnEnterScript) ||
        !g_pVirtualMachine->StackPopString(&sHeartbeatScript) ||
        !g_pVirtualMachine->StackPopString(&sOnExitScript))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_AREA_OF_EFFECT;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nAreaEffectId);
    pEffect->SetFloat(0, 0.0f);
    pEffect->SetFloat(1, 0.0f);
    pEffect->SetFloat(2, 0.0f);
    pEffect->SetString(0, sOnEnterScript);
    pEffect->SetString(1, sHeartbeatScript);
    pEffect->SetString(2, sOnExitScript);

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT,
                                                  pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00530F60  Xbox 0x00256140
int CSWVirtualMachineCommands::ExecuteCommandEffectAttackDecrease(int nCommand,
                                                                  int nArgs)
{
    int nPenalty;
    int nModifierType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nPenalty))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifierType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nModifierType < 0 ||
        nModifierType > CSWSEffectListHandler::ATTACK_BONUS_UNARMED)
    {
        nModifierType = CSWSEffectListHandler::ATTACK_BONUS_MISC;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_ATTACK_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_BONUS, nPenalty);
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON, nModifierType);
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005310E0  Xbox 0x002562C0
int CSWVirtualMachineCommands::ExecuteCommandEffectAttackIncrease(int nCommand,
                                                                  int nArgs)
{
    int nBonus;
    int nModifierType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nBonus))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nModifierType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nModifierType < 0 ||
        nModifierType > CSWSEffectListHandler::ATTACK_BONUS_UNARMED)
    {
        nModifierType = CSWSEffectListHandler::ATTACK_BONUS_MISC;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_ATTACK_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_BONUS, nBonus);
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_WEAPON, nModifierType);
    pEffect->SetInteger(CSWSEffectListHandler::ATTACK_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00531260  Xbox 0x00256440
int CSWVirtualMachineCommands::ExecuteCommandEffectBeam(int nCommand, int nArgs)
{

    int nBeamVisualEffect;
    OBJECT_ID oidEffector;
    int nBodyPart;
    BOOL bMissEffect = FALSE;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nBeamVisualEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidEffector))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nBodyPart))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bMissEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (!CLoopingVisualEffect::GetIsBeam(nBeamVisualEffect))
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_BEAM;
        pEffect->SetCreator(m_oidObject);
        pEffect->SetInteger(0, nBeamVisualEffect);
        pEffect->SetInteger(1, nBodyPart);
        pEffect->SetInteger(2, bMissEffect);
        pEffect->SetObjectID(0, oidEffector);
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005313F0  Xbox 0x002565D0
int CSWVirtualMachineCommands::ExecuteCommandEffectComplex(int nCommand, int nArgs)
{

    CGameEffect* pEffect;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    switch (nCommand)
    {
    case COMMAND_EFFECT_ENTANGLE:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_ENTANGLE;
        break;
    case COMMAND_EFFECT_DEATH:
        {
            BOOL bSpectacularDeath = FALSE;
            BOOL bDisplayFeedback = TRUE;
            if (nArgs >= 1)
            {
                if (!g_pVirtualMachine->StackPopInteger(&bSpectacularDeath))
                {
                    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
                }
            }
            if (nArgs >= 2)
            {
                if (!g_pVirtualMachine->StackPopInteger(&bDisplayFeedback))
                {
                    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
                }
            }
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
            pEffect->SetInteger(0, bSpectacularDeath);
            pEffect->SetInteger(1, bDisplayFeedback);
        }
        break;
    case COMMAND_EFFECT_KNOCKDOWN:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_KNOCKDOWN;
        break;
    case COMMAND_EFFECT_PARALYZE:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_HOLD);
        break;
    case COMMAND_EFFECT_SLEEP:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_SLEEP);
        break;
    case COMMAND_EFFECT_CONFUSED:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_CONFUSION);
        break;
    case COMMAND_EFFECT_FRIGHTENED:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_FEAR);
        break;
    case COMMAND_EFFECT_STUNNED:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_STUN);
        break;
    case COMMAND_EFFECT_REGENERATE:
        {
            int nAmount;
            float fIntervalSeconds;
            if (!g_pVirtualMachine->StackPopInteger(&nAmount))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            if (!g_pVirtualMachine->StackPopFloat(&fIntervalSeconds))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            int nInterval = (int)(fIntervalSeconds * EFFECT_MILLISECONDS_PER_SECOND);
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_REGENERATE;
            pEffect->SetInteger(0, nAmount);
            pEffect->SetInteger(1, nInterval);
        }
        break;
    case COMMAND_EFFECT_ASSURED_HIT:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_ASSUREDHIT;
        break;
    case COMMAND_EFFECT_ASSURED_DEFLECTION:
        {
            BOOL bReturn = FALSE;
            if (!g_pVirtualMachine->StackPopInteger(&bReturn))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_ASSUREDDEFLECTION;
            pEffect->SetInteger(0, bReturn);
        }
        break;
    case COMMAND_EFFECT_HASTE:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_HASTE;
        break;
    int nInteger2;
    case COMMAND_EFFECT_DISPEL_MAGIC_BEST:
        {
            int nCasterLevel;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_DISPEL_BEST_MAGIC;
            if (!g_pVirtualMachine->StackPopInteger(&nCasterLevel))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
        }
        break;
    case COMMAND_EFFECT_DISPEL_MAGIC_ALL:
        {
            int nCasterLevel;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_DISPEL_ALL_MAGIC;
            if (!g_pVirtualMachine->StackPopInteger(&nCasterLevel))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
        }
        break;
    case COMMAND_EFFECT_DISGUISE:
        {
            int nDisguise;
            if (!g_pVirtualMachine->StackPopInteger(&nDisguise))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_DISGUISE;
            pEffect->SetInteger(0, nDisguise);
            pEffect->SetInteger(1, 0);
        }
        break;
    case COMMAND_EFFECT_FORCE_RESISTED:
        {
            OBJECT_ID oidSource = OBJECT_INVALID;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCERESISTED;
            if (!g_pVirtualMachine->StackPopObject(&oidSource))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            pEffect->SetObjectID(0, oidSource);
        }
        break;
    case COMMAND_EFFECT_FORCE_FIZZLE:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEFIZZLE;
        break;
    case COMMAND_EFFECT_TIME_STOP:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_TIMESTOP;
        break;
    case COMMAND_EFFECT_CUTSCENE_HORRIFIED:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_HORRIFIED);
        pEffect->SetInteger(1, 1);
        break;
    case COMMAND_EFFECT_CUTSCENE_PARALYZE:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_HOLD);
        pEffect->SetInteger(1, 1);
        break;
    case COMMAND_EFFECT_CUTSCENE_STUNNED:
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
        pEffect->SetInteger(0, CSWSEffectListHandler::STATE_STUN);
        pEffect->SetInteger(1, 1);
        break;
    }
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS && pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005319A0  Xbox 0x00256B80
int CSWVirtualMachineCommands::ExecuteCommandEffectConcealment(int nCommand,
                                                               int nArgs)
{
    int nPercentage;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nPercentage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nPercentage < 1 || nPercentage > 100)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->SetCreator(m_oidObject);
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_CONCEALMENT;
        pEffect->SetInteger(0, nPercentage);
        pEffect->SetInteger(1, g_pRules->m_nNumRaces);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00531AE0  Xbox 0x00256CC0
int CSWVirtualMachineCommands::ExecuteCommandEffectDamage(int nCommand, int nArgs)
{

    int nDamageAmount;
    int nDamageType;
    int nDamagePower;
    CGameEffect* pEffect;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nDamageAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        nDamageType = SCRIPT_EFFECT_DAMAGE_DEFAULT_TYPE;
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nDamagePower))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        nDamagePower = CSWSEffectListHandler::DAMAGE_POWER_NORMAL;
    }
    if (nDamageAmount < 0 || nDamageAmount > SCRIPT_MAX_DAMAGE_AMOUNT)
    {
        nDamageAmount = 1;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    if (nDamagePower < 0 ||
        nDamagePower > CSWSEffectListHandler::DAMAGE_POWER_ENERGY)
    {
        nDamagePower = CSWSEffectListHandler::DAMAGE_POWER_NORMAL;
    }
    pEffect = new CGameEffect;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
    pEffect->SetNumIntegers(21);
    for (int nDamageIndex = 0; nDamageIndex < 15; nDamageIndex++)
    {
        pEffect->SetInteger(nDamageIndex, -1);
    }
    pEffect->SetInteger(Log_Base2(nDamageType), nDamageAmount);
    pEffect->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_BASE, nDamageAmount);
    pEffect->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_ANIMATION_DELAY, 1000);
    pEffect->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_FLAGS, nDamageType);
    pEffect->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_POWER, nDamagePower);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(m_oidObject, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00531D50  Xbox 0x00256F30
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageDecrease(int nCommand,
                                                                  int nArgs)
{
    int nPenalty;
    int nDamageType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nPenalty))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nPenalty <= 0 || nPenalty > 10)
    {
        nPenalty = 0;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS, nPenalty);
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_TYPE, nDamageType);
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00531EF0  Xbox 0x002570D0
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageImmunityDecrease(
    int nCommand, int nArgs)
{
    CGameEffect* pEffect;
    int nPercentImmunity;
    int nDamageType;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_DECREASE;
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPercentImmunity))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nPercentImmunity <= 100)
    {
        if (nPercentImmunity < -100)
        {
            nPercentImmunity = -100;
        }
    }
    else
    {
        nPercentImmunity = 100;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
        SUBTYPE_MAGICAL;
    pEffect->SetCreator(m_oidObject);
    pEffect->SetInteger(0, nDamageType);
    pEffect->SetInteger(1, nPercentImmunity);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532050  Xbox 0x00257230
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageImmunityIncrease(
    int nCommand, int nArgs)
{
    CGameEffect* pEffect;
    int nPercentImmunity;
    int nDamageType;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_INCREASE;
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPercentImmunity))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nPercentImmunity <= 100)
    {
        if (nPercentImmunity < 0)
        {
            nPercentImmunity = 0;
        }
    }
    else
    {
        nPercentImmunity = 100;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
        SUBTYPE_MAGICAL;
    pEffect->SetCreator(m_oidObject);
    pEffect->SetInteger(0, nDamageType);
    pEffect->SetInteger(1, nPercentImmunity);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005321B0  Xbox 0x00257390
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageIncrease(int nCommand,
                                                                  int nArgs)
{
    int nBonus;
    int nDamageType;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nBonus))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nBonus <= 0 || nBonus > 10)
    {
        nBonus = 0;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS, nBonus);
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_TYPE, nDamageType);
    pEffect->SetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_RACIAL_GROUP, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532350  Xbox 0x00257530
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageReduction(int nCommand,
                                                                   int nArgs)
{
    int nAmount;
    int nDamagePower;
    int nLimit;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamagePower))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nLimit))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nDamagePower < 0 ||
        nDamagePower > CSWSEffectListHandler::DAMAGE_POWER_ENERGY)
    {
        nDamagePower = CSWSEffectListHandler::DAMAGE_POWER_NORMAL;
    }
    nAmount = (nAmount < 0) ? 0 : nAmount;
    nLimit = (nLimit < 0) ? 0 : nLimit;
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nAmount);
    pEffect->SetInteger(1, nDamagePower);
    pEffect->SetInteger(2, nLimit);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532500  Xbox 0x002576E0
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageResistance(
    int nCommand, int nArgs)
{
    int nDamageType;
    int nAmount;
    int nLimit;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nLimit))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_TYPE, nDamageType);
    pEffect->SetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_AMOUNT, nAmount);
    pEffect->SetInteger(CSWSEffectListHandler::RESISTANCE_INTEGER_LIMIT, nLimit);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532690  Xbox 0x00257870
int CSWVirtualMachineCommands::ExecuteCommandEffectForceShield(int nCommand,
                                                               int nArgs)
{
    int nShield;
    CGameEffect* pGameEffect2;

    nShield = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nShield))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->SetCreator(m_oidObject);
    pGameEffect2->m_nType = CSWSEffectListHandler::EFFECT_FORCESHIELD;
    pGameEffect2->SetInteger(0, nShield);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00532790  Xbox 0x00257970
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageShield(int nCommand,
                                                                int nArgs)
{
    int nDamageAmount;
    int nRandomAmount;
    int nDamageType;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nDamageAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRandomAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nDamageAmount < 0 || nDamageAmount > SCRIPT_MAX_DAMAGE_AMOUNT)
    {
        nDamageAmount = 1;
    }
    if (nRandomAmount <= 0 || nRandomAmount > 10)
    {
        nRandomAmount = 0;
    }
    if (nDamageType < 0 ||
        nDamageType > CSWSEffectListHandler::DAMAGE_FLAG_POISON)
    {
        nDamageType = CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD;
    pEffect->SetCreator(m_oidObject);
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nDamageAmount);
    pEffect->SetInteger(1, nRandomAmount);
    pEffect->SetInteger(2, nDamageType);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532920  Xbox 0x00257B00
int CSWVirtualMachineCommands::ExecuteCommandEffectForceDrain(int nCommand,
                                                              int nArgs)
{
    int nDamage;
    CGameEffect* pGameEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nDamage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect = new CGameEffect;
    pGameEffect->m_nSubType =
        (pGameEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (nDamage > 0)
    {
        pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEDRAIN;
        pGameEffect->SetNumIntegers(1);
        pGameEffect->SetInteger(0, nDamage);
    }
    else
    {
        pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pGameEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00532A70  Xbox 0x00257C50
int CSWVirtualMachineCommands::ExecuteCommandEffectHeal(int nCommand, int nArgs)
{
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (nArgs != 1)
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nArgs))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (nArgs > 0)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_HEAL;
        pEffect->SetInteger(0, nArgs);
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532BD0  Xbox 0x00257DB0
int CSWVirtualMachineCommands::ExecuteCommandEffectHitPointChangeWhenDying(
    int nCommand, int nArgs)
{
    float fHitPointChangePerRound;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopFloat(&fHitPointChangePerRound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (fHitPointChangePerRound == 0.0f)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->SetCreator(m_oidObject);
        pEffect->m_nType =
            CSWSEffectListHandler::EFFECT_HITPOINTCHANGEWHENDYING;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pEffect->SetFloat(0, fHitPointChangePerRound);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532D00  Xbox 0x00257EE0
int CSWVirtualMachineCommands::ExecuteCommandEffectImmunity(int nCommand,
                                                            int nArgs)
{
    int nImmunityType;
    CGameEffect* pEffect;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_IMMUNITY;
    pEffect->SetCreator(m_oidObject);
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (!g_pVirtualMachine->StackPopInteger(&nImmunityType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nImmunityType = max(0, min(CSWSEffectListHandler::IMMUNITY_TYPE_MAX,
                               nImmunityType));
    pEffect->SetInteger(0, nImmunityType);
    pEffect->SetInteger(1, g_pRules->m_nNumRaces);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532E40  Xbox 0x00258020
int CSWVirtualMachineCommands::ExecuteCommandEffectInvisibility(int nCommand,
                                                                int nArgs)
{
    int nInvisibilityType;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nInvisibilityType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nInvisibilityType == CSWSEffectListHandler::INVISIBILITY_TYPE_NORMAL || nInvisibilityType == CSWSEffectListHandler::INVISIBILITY_TYPE_DARKNESS ||
        nInvisibilityType == CSWSEffectListHandler::INVISIBILITY_TYPE_IMPROVED)
    {
        pEffect->SetCreator(m_oidObject);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVISIBILITY;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->SetInteger(0, nInvisibilityType);
        pEffect->SetInteger(1, g_pRules->m_nNumRaces);
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00532F80  Xbox 0x00258160
int CSWVirtualMachineCommands::ExecuteCommandEffectLinkEffects(int nCommand,
                                                               int nArgs)
{
    CGameEffect* pEffect;
    CGameEffect* pGameEffect2;
    CGameEffect* pGameEffect3;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_LINK;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pGameEffect3))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pEffect->SetLinked(pGameEffect2, pGameEffect3);
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetCreator(m_oidObject);
    pEffect->UpdateLinked();
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533090  Xbox 0x00258270
int CSWVirtualMachineCommands::ExecuteCommandEffectMissChance(int nCommand,
                                                              int nArgs)
{
    int nPercentage;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nPercentage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nPercentage >= 1 && nPercentage <= 100)
    {
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->SetCreator(m_oidObject);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_CONCEALMENT;
        pEffect->SetInteger(0, nPercentage);
        pEffect->SetInteger(1, CSWSEffectListHandler::MISS_CHANCE_TYPE_NORMAL);
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005331C0  Xbox 0x002583A0
int CSWVirtualMachineCommands::ExecuteCommandEffectModifyAttacks(int nCommand,
                                                                 int nArgs)
{
    int nAttacks;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nAttacks))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nAttacks > 5)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_MODIFYNUMATTACKS;
        pEffect->SetCreator(m_oidObject);
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->SetInteger(0, nAttacks);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005332E0  Xbox 0x002584C0
int CSWVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease(
    int nCommand, int nArgs)
{
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (nArgs != 1)
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nArgs))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType =
        CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nArgs);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533420  Xbox 0x00258600
int CSWVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease(
    int nCommand, int nArgs)
{
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (nArgs != 1)
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nArgs))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType =
        CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nArgs);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533560  Xbox 0x00258740
int CSWVirtualMachineCommands::ExecuteCommandEffectPoison(int nCommand,
                                                          int nArgs)
{
    int nPoisonType;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nPoisonType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetCreator(m_oidObject);
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_POISON;
    pEffect->SetInteger(0, nPoisonType);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533660  Xbox 0x00258840
int CSWVirtualMachineCommands::ExecuteCommandEffectResurrection(int nCommand,
                                                                int nArgs)
{
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533760  Xbox 0x00258940
int CSWVirtualMachineCommands::ExecuteCommandEffectSavingThrowDecrease(
    int nCommand, int nArgs)
{
    int nSaveType;
    int nSave;
    int nValue;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    nSaveType = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nSave))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nSave < 0 || nSave >= 4)
    {
        nSave = 0;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nSaveType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nValue);
    pEffect->SetInteger(1, nSave);
    pEffect->SetInteger(2, nSaveType);
    pEffect->SetInteger(3, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533910  Xbox 0x00258AF0
int CSWVirtualMachineCommands::ExecuteCommandEffectSavingThrowIncrease(
    int nCommand, int nArgs)
{
    int nSaveType;
    int nSave;
    int nValue;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    nSaveType = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nSave))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nSave < 0 || nSave >= 4)
    {
        nSave = 0;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nSaveType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nValue);
    pEffect->SetInteger(1, nSave);
    pEffect->SetInteger(2, nSaveType);
    pEffect->SetInteger(3, g_pRules->m_nNumRaces);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533AC0  Xbox 0x00258CA0
int CSWVirtualMachineCommands::ExecuteCommandEffectSeeInvisible(int nCommand,
                                                                int nArgs)
{
    CGameEffect* pEffect;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_SEEINVISIBLE;
    pEffect->SetCreator(m_oidObject);
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533B90  Xbox 0x00258D70
int CSWVirtualMachineCommands::ExecuteCommandEffectSkillDecrease(int nCommand,
                                                                 int nArgs)
{
    int nSkill;
    int nValue;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SKILL_DECREASE;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        if (nSkill > 0 && nSkill < g_pRules->m_nNumSkills ||
            nSkill == 255)
        {
            pEffect->SetInteger(0, nSkill);
            pEffect->SetInteger(1, nValue);
            pEffect->SetInteger(2, g_pRules->m_nNumRaces);
        }
        else
        {
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject != NULL)
        {
            pEffect->SetCreator(m_oidObject);
        }
        return g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect)
                   ? 0
                   : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00533D00  Xbox 0x00258EE0
int CSWVirtualMachineCommands::ExecuteCommandEffectSkillIncrease(int nCommand,
                                                                 int nArgs)
{
    int nSkill;
    int nValue;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SKILL_INCREASE;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        if (nSkill > 0 && nSkill < g_pRules->m_nNumSkills ||
            nSkill == 255)
        {
            pEffect->SetInteger(0, nSkill);
            pEffect->SetInteger(1, nValue);
            pEffect->SetInteger(2, g_pRules->m_nNumRaces);
        }
        else
        {
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject != NULL)
        {
            pEffect->SetCreator(m_oidObject);
        }
        return g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect)
                   ? 0
                   : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00533E70  Xbox 0x00259050
int CSWVirtualMachineCommands::ExecuteCommandEffectSpellImmunity(int nCommand,
                                                                 int nArgs)
{
    int nSpell;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nSpell < -1 || nSpell > g_pRules->m_pSpellArray->GetNumSpells())
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->SetCreator(m_oidObject);
        pEffect->SetInteger(0, nSpell);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00533FA0  Xbox 0x00259180
int CSWVirtualMachineCommands::ExecuteCommandEffectSpellLevelAbsorption(
    int nCommand, int nArgs)
{
    int nMaxSpellLevelAbsorbed;
    int nTotalSpellLevelsAbsorbed;
    int nSpellSchool;
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nMaxSpellLevelAbsorbed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nTotalSpellLevelsAbsorbed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSpellSchool))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    if (nMaxSpellLevelAbsorbed > 9 || nMaxSpellLevelAbsorbed < -1)
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    else
    {
        pEffect->m_nType =
            CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pEffect->SetCreator(m_oidObject);
        pEffect->SetInteger(0, nMaxSpellLevelAbsorbed);
        pEffect->SetInteger(1, nTotalSpellLevelsAbsorbed);
        pEffect->SetInteger(2, nSpellSchool);
    }
    if (nTotalSpellLevelsAbsorbed == 0)
    {
        pEffect->SetInteger(3, 1);
    }
    else
    {
        pEffect->SetInteger(3, 0);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00534120  Xbox 0x00259300
int CSWVirtualMachineCommands::ExecuteCommandEffectForceResistanceDecrease(
    int nCommand, int nArgs)
{
    int nValue;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType =
        CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_DECREASE;
    pGameEffect2->SetCreator(m_oidObject);
    pGameEffect2->SetInteger(0, nValue);
    pGameEffect2->m_nSubType =
        (pGameEffect2->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00534230  Xbox 0x00259410
int CSWVirtualMachineCommands::ExecuteCommandEffectForceResistanceIncrease(
    int nCommand, int nArgs)
{
    int nValue;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType =
        CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_INCREASE;
    pGameEffect2->SetCreator(m_oidObject);
    pGameEffect2->SetInteger(0, nValue);
    pGameEffect2->m_nSubType =
        (pGameEffect2->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00534340  Xbox 0x00259520
int CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryFP(int nCommand,
                                                               int nArgs)
{
    int nTempForce;
    CGameEffect* pGameEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nTempForce))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect = new CGameEffect;
    pGameEffect->m_nSubType =
        (pGameEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (nTempForce > 0)
    {
        pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_TEMPORARY_FORCE;
        pGameEffect->SetInteger(0, nTempForce);
    }
    else
    {
        pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        pGameEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00534490  Xbox 0x00259670
int CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryHP(int nCommand,
                                                               int nArgs)
{
    int nHitPoints;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nHitPoints))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (nHitPoints > 0)
    {
        pEffect->m_nType =
            CSWSEffectListHandler::EFFECT_TEMPORARY_HITPOINTS;
        pEffect->SetInteger(0, nHitPoints);
    }
    else
    {
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005345E0  Xbox 0x002597C0
int CSWVirtualMachineCommands::ExecuteCommandEffectTrueSeeing(int nCommand,
                                                              int nArgs)
{
    CGameEffect* pEffect;

    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_TRUESEEING;
    pEffect->SetCreator(m_oidObject);
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005346B0  Xbox 0x00259890
int CSWVirtualMachineCommands::ExecuteCommandEffectVisualEffect(int nCommand,
                                                                int nArgs)
{
    BOOL bMissEffect;
    int nVisualEffectId;
    CGameEffect* pEffect;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    bMissEffect = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&nVisualEffectId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bMissEffect))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
    pEffect->m_nSubType =
        (pEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
        SUBTYPE_MAGICAL;
    pEffect->SetInteger(0, nVisualEffectId);
    pEffect->SetInteger(2, bMissEffect);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pEffect->SetCreator(m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00534810  Xbox 0x002599F0
int CSWVirtualMachineCommands::ExecuteCommandEffectDroidStun(int nCommand,
                                                             int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
    pGameEffect->SetInteger(0, 3);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x005348C0  Xbox 0x00259AA0
int CSWVirtualMachineCommands::ExecuteCommandEffectForceJump(int, int nArgs)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    BOOL bAdvanced;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    bAdvanced = FALSE;
    if (nArgs >= 2 && !g_pVirtualMachine->StackPopInteger(&bAdvanced))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEJUMP;
    pEffect->SetObjectID(0, oidTarget);
    pEffect->SetInteger(0, bAdvanced);
    pEffect->SetCreator(m_oidObject);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    delete pEffect;
    return 0;
}
// PC 0x005349F0  Xbox 0x00259BD0
int CSWVirtualMachineCommands::ExecuteCommandEffectForcePushed(int nCommand,
                                                               int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEPUSHED;
    pGameEffect->SetCreator(m_oidObject);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00534AB0  Xbox 0x00259C90
int CSWVirtualMachineCommands::ExecuteCommandEffectForcePushTargeted(
    int nCommand, int nArgs)
{
    CScriptLocation* pLocation;
    int nIgnoreTestDirectLine;
    CGameEffect* pEffect;

    pLocation = NULL;
    nIgnoreTestDirectLine = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIgnoreTestDirectLine))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_FORCEPUSHED;
    pEffect->SetCreator(m_oidObject);
    pEffect->SetInteger(0, 1);
    pEffect->SetInteger(1, nIgnoreTestDirectLine);
    pEffect->SetFloat(0, pLocation->m_vPosition.m_fX);
    pEffect->SetFloat(1, pLocation->m_vPosition.m_fY);
    pEffect->SetFloat(2, pLocation->m_vPosition.m_fZ);
    delete pLocation;
    pLocation = NULL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00534C20  Xbox 0x00259E00
int CSWVirtualMachineCommands::ExecuteCommandEffectWhirlwind(int nCommand,
                                                             int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
    pGameEffect->SetInteger(0, 10);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00534CD0  Xbox 0x00259EB0
int CSWVirtualMachineCommands::ExecuteCommandEffectBlasterDeflectionIncrease(
    int nCommand, int nArgs)
{
    int nChange;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nChange))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType =
        CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONINCREASE;
    pGameEffect2->SetInteger(0, nChange);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00534DB0  Xbox 0x00259F90
int CSWVirtualMachineCommands::ExecuteCommandEffectBlasterDeflectionDecrease(
    int nCommand, int nArgs)
{
    int nChange;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nChange))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType =
        CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONDECREASE;
    pGameEffect2->SetInteger(0, nChange);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00534E90  Xbox 0x0025A070
int CSWVirtualMachineCommands::ExecuteCommandEffectHorrified(int nCommand,
                                                             int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
    pGameEffect->SetInteger(0, 8);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00534F40  Xbox 0x0025A120
int CSWVirtualMachineCommands::ExecuteCommandEffectDamageForcePoints(
    int nCommand, int nArgs)
{
    int nDamage;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nDamage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType = CSWSEffectListHandler::EFFECT_DAMAGEFORCEPOINTS;
    pGameEffect2->SetInteger(0, nDamage);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00535020  Xbox 0x0025A200
int CSWVirtualMachineCommands::ExecuteCommandEffectHealForcePoints(int nCommand,
                                                                   int nArgs)
{
    int nHeal;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nHeal))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType = CSWSEffectListHandler::EFFECT_HEALFORCEPOINTS;
    pGameEffect2->SetInteger(0, nHeal);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x00535100  Xbox 0x0025A2E0
int CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryForcePoints(
    int nCommand, int nArgs)
{
    int nTempForce;
    CGameEffect* pGameEffect2;

    if (!g_pVirtualMachine->StackPopInteger(&nTempForce))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pGameEffect2 = new CGameEffect;
    pGameEffect2->m_nType = CSWSEffectListHandler::EFFECT_TEMPORARY_FORCE;
    pGameEffect2->SetInteger(0, nTempForce);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect2))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect2;
    return 0;
}
// PC 0x005351E0  Xbox 0x0025A3C0
int CSWVirtualMachineCommands::ExecuteCommandEffectChoke(int nCommand,
                                                         int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_SETSTATE;
    pGameEffect->SetInteger(0, 7);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00535290  Xbox 0x0025A470
int CSWVirtualMachineCommands::ExecuteCommandEffectBodyFuel(int nCommand,
                                                            int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_BODYFUEL;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00535340  Xbox 0x0025A520
int CSWVirtualMachineCommands::ExecuteCommandEffectPsychicStatic(int nCommand,
                                                                 int nArgs)
{
    CGameEffect* pGameEffect;

    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_PSYCHICSTATIC;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x005353F0  Xbox 0x0025A5D0
int CSWVirtualMachineCommands::ExecuteCommandEffectLightsaberThrow(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID oidTarget1;
    OBJECT_ID oidTarget2;
    OBJECT_ID oidTarget3;
    int nAdvancedDamage;
    CGameEffect* pGameEffect;

    oidTarget1 = OBJECT_INVALID;
    oidTarget2 = OBJECT_INVALID;
    oidTarget3 = OBJECT_INVALID;
    nAdvancedDamage = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget1))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget2))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget3))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nArgs >= 4)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nAdvancedDamage))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pGameEffect = new CGameEffect;
    pGameEffect->m_nType = CSWSEffectListHandler::EFFECT_LIGHTSABERTHROW;
    pGameEffect->SetObjectID(0, oidTarget1);
    pGameEffect->SetObjectID(1, oidTarget2);
    pGameEffect->SetObjectID(2, oidTarget3);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00535570  Xbox 0x0025A750
int CSWVirtualMachineCommands::ExecuteCommandEndGame(int nCommand, int nArgs)
{
    BOOL bEndGame = TRUE;

    if (nArgs >= 1 && !g_pVirtualMachine->StackPopInteger(&bEndGame))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    g_pAppManager->GetClientExoApp()->SetEndGamePending(
        TRUE, bEndGame ? 5.0f : 0.0f, bEndGame);
    if (bEndGame)
    {
        g_pAppManager->GetClientExoApp()->SetGameOver(TRUE);
    }
    return 0;
}
// PC 0x005355F0  Xbox 0x0026DF50
int CSWVirtualMachineCommands::ExecuteCommandEquipItem(int nCommand, int nArgs)
{
    OBJECT_ID oidItem;
    int nInventorySlot;
    BOOL bInstant;
    OBJECT_ID oidCaller;
    CServerExoApp* pServerExoApp;
    CGameObject* pCreatureObject;
    CGameObject* pItemObject;
    CSWSCreature* pCreature;
    CSWSItem* pItem;

    oidCaller = m_oidObject;
    bInstant = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nInventorySlot))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bInstant))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nInventorySlot >= 0 && nInventorySlot < 18)
    {
        nInventorySlot = (int)pow(2.0, nInventorySlot);
        if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetObjectArray()->GetGameObject(
                    oidCaller, &pCreatureObject) == CGameObjectArray::SUCCESS)
            {
                pCreature = pCreatureObject->AsSWSCreature();
                if (pCreature != NULL)
                {
                    pServerExoApp = g_pAppManager->GetServerExoApp();
                    if (pServerExoApp->GetObjectArray()->GetGameObject(
                            oidItem, &pItemObject) ==
                        CGameObjectArray::SUCCESS)
                    {
                        pItem = pItemObject->AsSWSItem();
                        if (pItem != NULL)
                        {
                            pCreature->AddEquipItemActions(
                                pItem, nInventorySlot, FALSE, FALSE, bInstant, 0, FALSE);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// PC 0x00535710  Xbox 0x0025A7C0
int CSWVirtualMachineCommands::ExecuteCommandEventActivateItem(int nCommand,
                                                               int nArgs)
{

    CScriptEvent* pEvent = new CScriptEvent;
    OBJECT_ID oidItem;
    OBJECT_ID oidTarget;
    OBJECT_ID oidArea = OBJECT_INVALID;
    CScriptLocation* pLocation = NULL;

    if (!g_pVirtualMachine->StackPopObject(&oidItem) ||
        !g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                 (void**)&pLocation) ||
        !g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        oidArea = pItem->m_oidArea;
    }
    pEvent->m_nType = CScriptEvent::EVENT_ACTIVATE_ITEM;
    pEvent->SetObjectID(0, oidItem);
    pEvent->SetObjectID(1, m_oidObject);
    pEvent->SetObjectID(2, oidArea);
    pEvent->SetObjectID(3, oidTarget);
    pEvent->SetFloat(0, pLocation->m_vPosition.m_fX);
    pEvent->SetFloat(1, pLocation->m_vPosition.m_fY);
    pEvent->SetFloat(2, pLocation->m_vPosition.m_fZ);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, pEvent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEvent;
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return 0;
}
// PC 0x005358C0  Xbox 0x0025A970
int CSWVirtualMachineCommands::ExecuteCommandEventConversation(int nCommand,
                                                               int nArgs)
{
    CScriptEvent* pEvent = new CScriptEvent;
    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DIALOGUE;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, pEvent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEvent;
    return 0;
}
// PC 0x00535960  Xbox 0x0025AA10
int CSWVirtualMachineCommands::ExecuteCommandEventSpellCastAt(int nCommand,
                                                              int nArgs)
{
    CScriptEvent* pEvent = new CScriptEvent;
    OBJECT_ID oidCaster;
    int nSpell;
    BOOL bHarmful = TRUE;

    if (!g_pVirtualMachine->StackPopObject(&oidCaster))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bHarmful))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_SPELLCASTAT;
    pEvent->SetInteger(0, nSpell);
    pEvent->SetInteger(1, bHarmful);
    pEvent->SetObjectID(0, oidCaster);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, pEvent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEvent;
    return 0;
}
// PC 0x00535A90  Xbox 0x0025AB40
int CSWVirtualMachineCommands::ExecuteCommandEventUserDefined(int nCommand,
                                                              int nArgs)
{
    CScriptEvent* pEvent = new CScriptEvent;
    int nEvent;

    if (!g_pVirtualMachine->StackPopInteger(&nEvent))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT;
    pEvent->SetInteger(0, nEvent);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, pEvent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEvent;
    return 0;
}
// PC 0x00535B70  Xbox 0x0025AC20
int CSWVirtualMachineCommands::ExecuteCommandExecuteScript(int nCommand,
                                                           int nArgs)
{
    CExoString sScript;
    OBJECT_ID oidTarget;

    if (!g_pVirtualMachine->StackPopString(&sScript))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 3)
    {
        int nRunScriptVar = -1;
        if (!g_pVirtualMachine->StackPopInteger(&nRunScriptVar))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        g_nRunScriptVar = nRunScriptVar;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        g_pVirtualMachine->RunScript(&sScript, oidTarget, TRUE);
    }
    else
    {
        g_pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
    }
    return 0;
}
// PC 0x00535C70  Xbox 0x0025AD20
int CSWVirtualMachineCommands::ExecuteCommandExportAllCharacters(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->SetExportAllCharactersPending(TRUE);
    return 0;
}
// PC 0x00535C90  Xbox 0x0025AD40
int CSWVirtualMachineCommands::ExecuteCommandFindSubString(int nCommand,
                                                           int nArgs)
{
    CExoString sString;
    CExoString sSubString;
    int nResult;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sSubString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nResult = sString.Find(sSubString);
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x005483F0  Xbox 0x0026D2F0
int CSWVirtualMachineCommands::ExecuteCommandAddJournalQuestEntry(
    int nCommand, int nArgs)
{

    CExoString szPlotID;
    int nState;
    BOOL bAllowOverrideHigher = FALSE;
    if (!g_pVirtualMachine->StackPopString(&szPlotID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nState))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bAllowOverrideHigher))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nState < 0)
    {
        nState = abs(nState);
    }
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return 1;
    }
    int nExperience = 0;
    CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
    while (pPosition != NULL)
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
        {
            CSWSCreature* pCreature =
                pPlayer->GetGameObject()->AsSWSCreature();
            if (pCreature != NULL)
            {
                if (bAllowOverrideHigher ||
                    pCreature->GetJournal()->GetState(szPlotID) < nState)
                {
                    pCreature->GetJournal()->SetDate(szPlotID, nCalendarDay);
                    pCreature->GetJournal()->SetTime(szPlotID, nTimeOfDay);
                    pCreature->GetJournal()->SetState(szPlotID, nState);
                    nExperience = pCreature->GetJournal()->GetQuestEntryXP(szPlotID);
                }
            }
        }
        pPlayerList->GetNext(pPosition);
    }
    if (nExperience != 0 &&
        g_pAppManager->GetServerExoApp()->GetPartyTable() != NULL)
    {
        g_pAppManager->GetServerExoApp()->GetPartyTable()->DistributeExperience(
            nExperience, TRUE);
    }
    return 0;
}
// PC 0x00548640  Xbox 0x0026D540
int CSWVirtualMachineCommands::ExecuteCommandAddJournalWorldEntry(
    int nCommand, int nArgs)
{

    CExoString szEntry;
    CExoString szTitle;
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    int nIndex;
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&szEntry))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&szTitle))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    if (pModule != NULL)
    {
        pModule->AddWorldJournalEntry(nIndex, szEntry, szTitle,
                                      nCalendarDay, nTimeOfDay);
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pMessage != NULL)
            {
                pMessage->SendServerToPlayerJournalAddWorld(
                    pPlayer, nIndex, szEntry, szTitle, nCalendarDay, nTimeOfDay);
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x005487F0  Xbox 0x0026D700
int CSWVirtualMachineCommands::ExecuteCommandAddJournalWorldEntryStrref(
    int nCommand, int nArgs)
{

    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    int nStrRef;
    int nStrRefTitle;
    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStrRefTitle))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    if (pModule != NULL)
    {
        pModule->AddWorldJournalEntryStrref(nStrRef, nStrRefTitle,
                                           nCalendarDay, nTimeOfDay);
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pMessage != NULL)
            {
                pMessage->SendServerToPlayerJournalAddWorldStrref(
                    pPlayer, nStrRef, nStrRefTitle, nCalendarDay, nTimeOfDay);
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x00548900  Xbox 0x0026D810
int CSWVirtualMachineCommands::ExecuteCommandBarkString(int nCommand, int nArgs)
{
    NWVMACHINECOMMANDS_TRACE();

    OBJECT_ID oidCreature;
    int nStrRef;
    CClientExoApp* pClientExoApp;
    int nDialogState;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nDialogState = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState;
    if (nDialogState == 0)
    {
        STR_RES cResult;
        g_pTlkTable->Fetch(nStrRef, cResult);
        CResRef resSound(cResult.m_resSound);
        CExoString sBarkString(cResult.m_sString);
        if (oidCreature == OBJECT_INVALID)
        {
            pClientExoApp = g_pAppManager->GetClientExoApp();
            pClientExoApp->GetInGameGui()->ShowBarkBubble(
                OBJECT_INVALID, sBarkString, resSound, FALSE);
        }
        else
        {
            pClientExoApp = g_pAppManager->GetClientExoApp();
            oidCreature = pClientExoApp->ServerToClientObjectId(oidCreature);
            pClientExoApp = g_pAppManager->GetClientExoApp();
            pClientExoApp->BarkString(oidCreature, sBarkString, resSound, FALSE);
        }
    }
    return 0;
}
// PC 0x00548A80  Xbox 0x0026D990
int CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldAllEntries(
    int nCommand, int nArgs)
{
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        pModule->DeleteWorldJournalAllEntries();
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pMessage != NULL)
            {
                pMessage->SendServerToPlayerJournalDeleteWorldAll(pPlayer);
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x00548B20  Xbox 0x0026DA30
int CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldEntry(
    int nCommand, int nArgs)
{
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    int nIndex;
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pModule != NULL)
    {
        pModule->DeleteWorldJournalEntry(nIndex);
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pMessage != NULL)
            {
                pMessage->SendServerToPlayerJournalDeleteWorld(pPlayer, nIndex);
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x00548BE0  Xbox 0x0026DAF0
int CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldEntryStrref(
    int nCommand, int nArgs)
{
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    int nStrRef;
    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pModule != NULL)
    {
        pModule->DeleteWorldJournalEntryStrref(nStrRef);
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pMessage != NULL)
            {
                pMessage->SendServerToPlayerJournalDeleteWorldStrref(pPlayer,
                                                                    nStrRef);
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x00548CA0  Xbox 0x0026DBB0
int CSWVirtualMachineCommands::ExecuteCommandDoTouchAttack(int nCommand, int nArgs)
{

    int nResult = CSWCCMessageData::TOUCH_ATTACK_MISS;
    BOOL bDisplayFeedback = TRUE;
    unsigned char nAttackResult = 0;
    unsigned char nConcealment = 0;
    OBJECT_ID oidTarget;
    CGameObject* pTarget;
    CGameObject* pAttacker;
    int nAttackBonus;
    int nRoll;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (nArgs >= 2)
        {
            if (!g_pVirtualMachine->StackPopInteger(&bDisplayFeedback))
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
        if (pObjectArray->GetGameObject(oidTarget, &pTarget) == CGameObjectArray::SUCCESS &&
            pObjectArray->GetGameObject(m_oidObject, &pAttacker) == CGameObjectArray::SUCCESS)
        {
            if (pAttacker->AsSWSCreature() != NULL)
            {
                if (pTarget->AsSWSCreature() != NULL)
                {
                    if (nCommand == COMMAND_TOUCH_ATTACK_MELEE)
                        nAttackBonus = pAttacker->AsSWSCreature()->GetStats()->GetMeleeAttackBonus(FALSE, TRUE, TRUE, FALSE);
                    else
                        nAttackBonus = pAttacker->AsSWSCreature()->GetStats()->GetRangedAttackBonus(FALSE, TRUE, TRUE);
                    int nArmorClass = pTarget->AsSWSCreature()->GetStats()->GetArmorClassVersus(pAttacker->AsSWSCreature(), TRUE);
                    nRoll = g_pRules->RollDice(1, 20);
                    if (pAttacker->AsSWSCreature()->ResolveDefensiveEffects(pTarget->AsSWSObject()))
                    {
                        nResult = CSWCCMessageData::TOUCH_ATTACK_MISS;
                        CSWSCombatRound* pCurrentRound = pAttacker->AsSWSCreature()->m_pcCombatRound;
                        int nCurrentAttack = pCurrentRound->m_nCurrentAttack;
                        CSWSCombatRound* pCombatRound = pAttacker->AsSWSCreature()->m_pcCombatRound;
                        CSWSCombatAttackData* pAttackData = pCombatRound->GetAttack(nCurrentAttack);
                        nAttackResult = pAttackData->m_nAttackResult;
                        nConcealment = pAttackData->m_nConcealment;
                    }
                    else if (nRoll != CSWRules::ATTACK_ROLL_AUTOMATIC_MISS && (nAttackBonus + nRoll >= nArmorClass || nRoll == CSWRules::ATTACK_ROLL_AUTOMATIC_HIT))
                    {
                        if (nRoll == CSWRules::ATTACK_ROLL_CRITICAL_THREAT)
                        {
                            int nCriticalRoll = g_pRules->RollDice(1, 20);
                            if (nAttackBonus + nCriticalRoll >= nArmorClass)
                                nResult = CSWCCMessageData::TOUCH_ATTACK_CRITICAL;
                            else
                                nResult = CSWCCMessageData::TOUCH_ATTACK_HIT;
                        }
                        else
                            nResult = CSWCCMessageData::TOUCH_ATTACK_HIT;
                    }
                    else
                        nResult = CSWCCMessageData::TOUCH_ATTACK_MISS;
                }
                else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
                         pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                    nResult = CSWCCMessageData::TOUCH_ATTACK_HIT;
                else
                    nResult = CSWCCMessageData::TOUCH_ATTACK_MISS;
            }
            else
                nResult = CSWCCMessageData::TOUCH_ATTACK_MISS;
        }
        else
            bDisplayFeedback = FALSE;
        if (bDisplayFeedback == TRUE)
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(CSWCCMessageData::TOUCH_ATTACK_ATTACKER, m_oidObject);
            pMessageData->SetObjectID(CSWCCMessageData::TOUCH_ATTACK_TARGET, pTarget->GetId());
            pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_BONUS, nAttackBonus);
            pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_ROLL, nRoll);
            if (nResult == CSWCCMessageData::TOUCH_ATTACK_MISS)
            {
                if (nAttackResult == 0)
                    pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_RESULT, CSWCCMessageData::TOUCH_ATTACK_MESSAGE_MISS);
                else
                {
                    pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_RESULT, nAttackResult);
                    pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_CONCEALMENT, nConcealment);
                }
            }
            else if (nResult == CSWCCMessageData::TOUCH_ATTACK_HIT)
                pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_RESULT, CSWCCMessageData::TOUCH_ATTACK_HIT);
            else if (nResult == CSWCCMessageData::TOUCH_ATTACK_CRITICAL)
                pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_RESULT, CSWCCMessageData::TOUCH_ATTACK_CRITICAL);
            if (nCommand == COMMAND_TOUCH_ATTACK_RANGED)
                pMessageData->SetInteger(CSWCCMessageData::TOUCH_ATTACK_RANGED, 1);
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(m_oidObject);
            if (pPlayer != NULL)
                g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerToPlayerCCMessage(
                    pPlayer->GetPlayerId(), CSWSMessage::CC_MESSAGE_TOUCH_ATTACK, pMessageData, NULL);
            pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pTarget->GetId());
            if (pPlayer != NULL)
                g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerToPlayerCCMessage(
                    pPlayer->GetPlayerId(), CSWSMessage::CC_MESSAGE_TOUCH_ATTACK, pMessageData, NULL);
            delete pMessageData;
        }
        return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00535DB0  Xbox 0x0025AE60
int CSWVirtualMachineCommands::ExecuteCommandFloatingText(int nCommand, int nArgs)
{

    CExoString sStringToDisplay;
    int nStrRefToDisplay;
    int nValue;
    OBJECT_ID oidCreatureToFloatAbove;
    BOOL bBroadcastToFaction = TRUE;

    if (nCommand == COMMAND_FLOATING_TEXT_STR_REF_ON_CREATURE)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        nStrRefToDisplay = nValue;
    }
    else if (nCommand == COMMAND_FLOATING_TEXT_STRING_ON_CREATURE)
    {
        if (!g_pVirtualMachine->StackPopString(&sStringToDisplay))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreatureToFloatAbove))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (nArgs >= 3 &&
        !g_pVirtualMachine->StackPopInteger(&bBroadcastToFaction))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    CGameObject* pGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidCreatureToFloatAbove);
    CSWSObject* pObject = NULL;
    if (pGameObject != NULL &&
        pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        pObject = pGameObject->AsSWSObject();
    }
    if (pObject != NULL)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        if (pMessageData != NULL)
        {
            pMessageData->SetObjectID(CSWCCMessageData::FLOATING_TEXT_CREATURE,
                                      oidCreatureToFloatAbove);
            if (nCommand == COMMAND_FLOATING_TEXT_STR_REF_ON_CREATURE)
            {
                pMessageData->SetInteger(CSWCCMessageData::FLOATING_TEXT_FEEDBACK,
                                         CSWSCreature::FEEDBACK_FLOATY_DATA);
                pMessageData->SetInteger(CSWCCMessageData::FLOATING_TEXT_STR_REF,
                                         nStrRefToDisplay);
            }
            else if (nCommand == COMMAND_FLOATING_TEXT_STRING_ON_CREATURE)
            {
                pMessageData->SetInteger(CSWCCMessageData::FLOATING_TEXT_FEEDBACK,
                                         CSWSCreature::FEEDBACK_FLOATY_STRING);
                pMessageData->SetString(CSWCCMessageData::FLOATING_TEXT_STRING,
                                        sStringToDisplay);
            }
            if (!bBroadcastToFaction)
            {
                CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                    ->GetClientObjectByObjectId(oidCreatureToFloatAbove);
                if (pPlayer != NULL)
                {
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()
                        ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                            CSWSMessage::CC_MESSAGE_FEEDBACK, pMessageData, NULL);
                }
            }
            delete pMessageData;
        }
    }
    return 0;
}
// PC 0x00535FB0  Xbox 0x0025B060
int CSWVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommand, int nArgs)
{
    float fValue;

    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

#ifdef _XBOX
    int nValue = (int)fValue; if (!g_pVirtualMachine->StackPushInteger(nValue)) return VM_COMMAND_ERROR_STACK_OVERFLOW;
#else
    if (!g_pVirtualMachine->StackPushInteger((int)fValue)) { return VM_COMMAND_ERROR_STACK_OVERFLOW; }
#endif
    return 0;
}
// PC 0x00536000  Xbox 0x0025B0A0
int CSWVirtualMachineCommands::ExecuteCommandFloatToString(int nCommand, int nArgs)
{
    int nDecimals;
    int nWidth;
    float fFloat;

    if (!g_pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nWidth))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nWidth >= 18)
        nWidth = 18;
    else if (nWidth < 0)
        nWidth = 0;

    if (!g_pVirtualMachine->StackPopInteger(&nDecimals))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nDecimals >= 10)
        nDecimals = 9;
    else if (nDecimals < 0)
        nDecimals = 0;

    CExoString sFormat;
    if (nWidth >= 10)
        sFormat.Format("%%%2d.%02df\n", nWidth, nDecimals);
    else
        sFormat.Format("%%%1d.%02df\n", nWidth, nDecimals);

    CExoString sString;
    sString.Format(sFormat.CStr(), fFloat);
    if (!g_pVirtualMachine->StackPushString(sString.CStr()))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else
    {
        return 0;
    }
}
// PC 0x005361B0  Xbox 0x0025B250
int CSWVirtualMachineCommands::ExecuteCommandGetAbilityScore(
    int nCommand, int nArgs)
{

    OBJECT_ID oidCreature;
    int nAbilityType;
    CGameObject* pGameObject;
    int nAbilityScore = 0;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAbilityType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature,
            &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_STRENGTH)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetSTRStat();
        else if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_DEXTERITY)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetDEXStat();
        else if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_CONSTITUTION)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetCONStat();
        else if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_INTELLIGENCE)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetINTStat();
        else if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_WISDOM)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetWISStat();
        else if (nAbilityType == CSWSEffectListHandler::EFFECT_ABILITY_CHARISMA)
            nAbilityScore = pGameObject->AsSWSCreature()->m_pStats->GetCHAStat();
    }

    if (g_pVirtualMachine->StackPushInteger(nAbilityScore))
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536310  Xbox 0x0025B3B0
int CSWVirtualMachineCommands::ExecuteCommandGetAbilityModifier(
    int nCommand, int nArgs)
{
    int nAbility;
    OBJECT_ID oidCreature;
    int nModifier;

    if (!g_pVirtualMachine->StackPopInteger(&nAbility))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;

        nModifier = 0;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature =
            pServerExoApp->GetCreatureByGameObjectID(oidCreature);
        if (pCreature != NULL)
        {
            switch (nAbility)
            {
            case CSWRules::ABILITY_STRENGTH:
                nModifier = pCreature->m_pStats->m_nStrengthModifier;
                break;
            case CSWRules::ABILITY_DEXTERITY:
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                nModifier = pStats->GetDEXMod();
                break;
            }
            case CSWRules::ABILITY_CONSTITUTION:
                nModifier = pCreature->m_pStats->m_nConstitutionModifier;
                break;
            case CSWRules::ABILITY_INTELLIGENCE:
                nModifier = pCreature->m_pStats->m_nIntelligenceModifier;
                break;
            case CSWRules::ABILITY_WISDOM:
                nModifier = pCreature->m_pStats->m_nWisdomModifier;
                break;
            case CSWRules::ABILITY_CHARISMA:
                nModifier = pCreature->m_pStats->m_nCharismaModifier;
                break;
            }
        }
        return g_pVirtualMachine->StackPushInteger(nModifier)
            ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00536410  Xbox 0x0025B4B0
int CSWVirtualMachineCommands::ExecuteCommandGetAC(int nCommand, int nArgs)
{
    int nArmorClass = -1;
    int nForFutureUse = 0;
    OBJECT_ID oidObject;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (nArgs >= 2)
        {
            if (!g_pVirtualMachine->StackPopInteger(&nForFutureUse))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
        }

        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(oidObject, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
        {
            switch (pObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                nArmorClass = pObject->AsSWSCreature()->GetArmorClass();
                break;
            case SW_OBJECT_TYPE_ITEM:
            case SW_OBJECT_TYPE_PLACEABLE:
            case SW_OBJECT_TYPE_DOOR:
                nArmorClass = 0;
                break;
            }
        }
        return g_pVirtualMachine->StackPushInteger(nArmorClass) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x005364F0  Xbox 0x0025B590
int CSWVirtualMachineCommands::ExecuteCommandGetAlignment(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    int nAlignment = -1;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        pCreature = pObject->AsSWSCreature();
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        switch (nCommand)
        {
        case COMMAND_GET_GOOD_EVIL_VALUE:
            nAlignment = pStats->m_nAlignmentGoodEvil;
            break;
        case COMMAND_GET_ALIGNMENT_GOOD_EVIL:
            nAlignment = pStats->GetSimpleAlignmentGoodEvil();
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nAlignment) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005365A0  Xbox 0x0025B640
int CSWVirtualMachineCommands::ExecuteCommandGetAOEObjectCreator(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidAOE;
    OBJECT_ID oidCreator;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopObject(&oidAOE))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    oidCreator = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(oidAOE, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        if (pGameObject->AsSWSAreaOfEffectObject() != NULL)
        {
            oidCreator = pGameObject->AsSWSAreaOfEffectObject()->m_oidCreator;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidCreator) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536630  Xbox 0x0025B6D0
int CSWVirtualMachineCommands::ExecuteCommandGetAppearanceType(int nCommand,
                                                               int nArgs)
{
    int nAppearance;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nAppearance = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nAppearance = pCreature->m_pStats->m_nAppearance;
    }
    return g_pVirtualMachine->StackPushInteger(nAppearance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005366A0  Xbox 0x0025B740
int CSWVirtualMachineCommands::ExecuteCommandGetArea(int nCommand, int nArgs)
{

    OBJECT_ID oidTarget;
    CGameObject* pObject;
    CExoString sString;
    OBJECT_ID oidArea = CGameObjectArray::INVALIDOBJID;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidTarget, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        if (pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
        {
            CSWSArea* pArea = ((CSWSObject*)pObject)->GetArea();
            if (pArea != NULL)
            {
                oidArea = pArea->GetId();
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
        {
            oidArea = pObject->GetId();
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidArea))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x005367B0  Xbox 0x0025B850
int CSWVirtualMachineCommands::ExecuteCommandGetAreaUnescapable(int nCommand,
                                                                int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    CSWSArea* pArea;
    BOOL bResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    pArea = pCreature->GetArea();
    bResult = pArea->m_bUnescapable;
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536800  Xbox 0x0025B8A0
int CSWVirtualMachineCommands::ExecuteCommandGetAttackTarget(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidCreature;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    oidTarget = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        oidTarget = pCreature->m_oidAttackTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidTarget) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536860  Xbox 0x0025B900
int CSWVirtualMachineCommands::ExecuteCommandGetAttemptedAttackTarget(
    int nCommand, int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidTarget = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        oidTarget = pCreature->m_oidAttemptedAttackTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidTarget) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005368B0  Xbox 0x0025B950
int CSWVirtualMachineCommands::ExecuteCommandGetAttemptedSpellTarget(
    int nCommand, int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidTarget = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        oidTarget = pCreature->m_oidAttemptedSpellTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidTarget) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536900  Xbox 0x0025B9A0
int CSWVirtualMachineCommands::ExecuteCommandGetAttemptedMovementTarget(
    int nCommand, int nArgs)
{
    OBJECT_ID oidResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidResult = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        oidResult = pCreature->m_oidAttemptedMovementTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536950  Xbox 0x0025B9F0
int CSWVirtualMachineCommands::ExecuteCommandGetSpellTarget(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidCreature;
    OBJECT_ID oidResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    oidResult = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        oidResult = pCreature->m_oidSpellTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005369B0  Xbox 0x0025BA50
int CSWVirtualMachineCommands::ExecuteCommandGetBaseItemType(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidItem;
    int nBaseItem;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nBaseItem = 256;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nBaseItem = pItem->GetBaseItemType();
    }
    return g_pVirtualMachine->StackPushInteger(nBaseItem) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536A10  Xbox 0x0025BAB0
int CSWVirtualMachineCommands::ExecuteCommandGetBattleTrack(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidArea;
    int nTrack;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;

    nTrack = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea != NULL)
    {
        nTrack = pArea->m_pAmbientSound->m_nBattleTrack;
    }
    return g_pVirtualMachine->StackPushInteger(nTrack) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536A80  Xbox 0x0025BB20
int CSWVirtualMachineCommands::ExecuteCommandGetBlockingDoor(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidDoor;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidDoor = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        oidDoor = pCreature->m_oidBlockingDoor;
    }
    return g_pVirtualMachine->StackPushObject(oidDoor) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536AD0  Xbox 0x0025BB70
int CSWVirtualMachineCommands::ExecuteCommandGetCasterLevel(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    int nCasterLevel = 0;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidCreature, &pObject) == CGameObjectArray::SUCCESS)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
        int nSpellId;

        if (pCreature != NULL)
        {
            nSpellId = pCreature->m_nLastSpellId;
        }
        else if (pPlaceable == NULL &&
                 pObject->AsSWSAreaOfEffectObject() != NULL)
        {
            nSpellId =
                pObject->AsSWSAreaOfEffectObject()->GetEffectSpellId();
            OBJECT_ID oidCreator =
                pObject->AsSWSAreaOfEffectObject()->m_oidCreator;
            pCreature = g_pAppManager->GetServerExoApp()
                            ->GetCreatureByGameObjectID(oidCreator);
            pPlaceable = g_pAppManager->GetServerExoApp()
                             ->GetPlaceableByGameObjectID(oidCreator);
        }

        if (pCreature != NULL)
        {
            if (pCreature->m_bLastItemCastSpell)
            {
                nCasterLevel = pCreature->m_nLastItemCastSpellLevel;
            }
            else
            {
                int nClass = pCreature->m_nLastSpellCastMultiClass;

                if (nClass == CSWSObject::CASTING_CLASS_INNATE_FF)
                {
                    int nLastSpellId = pCreature->m_nLastSpellId;
                    CSWSpell* pSpell =
                        g_pRules->m_pSpellArray->GetSpell(nLastSpellId);
                    if (pSpell != NULL)
                    {
                        nCasterLevel = pSpell->m_nInnateLevel * 2 - 1;
                        if (nCasterLevel < 10)
                        {
                            nCasterLevel = 10;
                        }
                    }
                }
                else if (nClass == CSWSObject::CASTING_CLASS_INNATE_FE)
                {
                    nCasterLevel =
                        pCreature->m_pStats->GetSpellLikeAbilityCasterLevel(
                            nSpellId);
                }
                else
                {
                    nCasterLevel =
                        pCreature->m_pStats->GetClassLevel(nClass, TRUE);
                }
            }
        }
        else if (pPlaceable != NULL)
        {
            int nLastSpellId = pPlaceable->m_nLastSpellId;
            CSWSpell* pSpell =
                g_pRules->m_pSpellArray->GetSpell(nLastSpellId);
            if (pSpell != NULL)
            {
                nCasterLevel = pSpell->m_nInnateLevel * 2 - 1;
                if (nCasterLevel < 10)
                {
                    nCasterLevel = 10;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nCasterLevel)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536C60  Xbox 0x0025BD00
int CSWVirtualMachineCommands::ExecuteCommandGetChallengeRating(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidCreature;
    float fChallengeRating;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    fChallengeRating = 0.0f;
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
        if (pStats != NULL)
        {
            fChallengeRating = pStats->m_fChallengeRating;
        }
    }
    return g_pVirtualMachine->StackPushFloat(fChallengeRating) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536CE0  Xbox 0x0025BD80
int CSWVirtualMachineCommands::ExecuteCommandGetClassInformation(int nCommand,
                                                                int nArgs)
{

    int nClassPosition;
    OBJECT_ID oidCreature;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nClassPosition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        if (nCommand == COMMAND_GET_CLASS_BY_POSITION)
        {
            nResult = CLASS_TYPE_INVALID;
            if (nClassPosition >= 1 &&
                nClassPosition <= pCreature->m_pStats->m_nNumMultiClasses)
            {
                pCreature->m_pStats->GetClass(nClassPosition - 1);
                if (pCreature->m_pStats->GetClass(nClassPosition - 1) <=
                    MAX_SCRIPT_CLASS_TYPE)
                {
                    CSWSCreatureStats* pStats = pCreature->m_pStats;
                    nResult = pStats->GetClass(nClassPosition - 1);
                }
            }
        }
        else if (nCommand == COMMAND_GET_LEVEL_BY_POSITION)
        {
            if (nClassPosition >= 1 &&
                nClassPosition <= pCreature->m_pStats->m_nNumMultiClasses)
            {
                nResult = pCreature->m_pStats->GetClassLevel(nClassPosition - 1, FALSE);
            }
        }
        else if (nCommand == COMMAND_GET_LEVEL_BY_CLASS)
        {
            for (int nMultiClass = 0; nMultiClass < CSWSCreatureStats::MAX_CLASSES; nMultiClass++)
            {
                if (pCreature->m_pStats->GetClass(nMultiClass) == nClassPosition)
                {
                    nResult = pCreature->m_pStats->GetClassLevel(nMultiClass, FALSE);
                }
            }
        }
    }
    if (g_pVirtualMachine->StackPushInteger(nResult))
    {
        return 0;
    }
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536E40  Xbox 0x0025BEE0
int CSWVirtualMachineCommands::ExecuteCommandGetCommandable(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;

    oidObject = m_oidObject;
    if (nArgs >= 1 && !g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    return g_pVirtualMachine->StackPushInteger(
               (pServerExoApp
                                   ->GetObjectArray())
                           ->GetGameObject(oidObject,
                                           (CGameObject**)&nArgs) ==
                       CGameObjectArray::SUCCESS
                   ? ((CSWSObject*)nArgs)->m_bCommandable
                   : nArgs)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536EC0  Xbox 0x0025BF60
int CSWVirtualMachineCommands::ExecuteCommandGetCreatureHasTalent(int nCommand,
                                                               int nArgs)
{
    CScriptTalent* pTalent;
    OBJECT_ID oidCreature;
    BOOL bHasTalent;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    bHasTalent = FALSE;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_TALENT,
                                                 (void**)&pTalent))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1 && !g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        bHasTalent = pStats->GetCreatureHasTalent(pTalent->m_nType,
                                                 pTalent->m_nID);
    }
    if (!g_pVirtualMachine->StackPushInteger(bHasTalent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pTalent;
    return 0;
}
// PC 0x00536F80  Xbox 0x0025C020
int CSWVirtualMachineCommands::ExecuteCommandGetCreatureSize(int nCommand,
                                                             int nArgs)
{
    int nSize;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    nSize = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nSize = pCreature->m_nCreatureSize;
    }
    return g_pVirtualMachine->StackPushInteger(nSize) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00536FE0  Xbox 0x0025C080
int CSWVirtualMachineCommands::ExecuteCommandGetCreatureTalent(int nCommand,
                                                               int nArgs)
{
    int nCategory;
    int nCRMax;
    OBJECT_ID oidCreature;
    int nInclusion;
    int nExcludeType;
    int nExcludeId;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    nInclusion = 0;
    nExcludeType = -1;
    nExcludeId = -1;
    oidCreature = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopInteger(&nCategory))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nCommand == COMMAND_GET_CREATURE_TALENT_BEST)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nCRMax))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nArgs > 2 && !g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nArgs > 3 && !g_pVirtualMachine->StackPopInteger(&nInclusion))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nArgs > 4 && !g_pVirtualMachine->StackPopInteger(&nExcludeType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nArgs > 5 && !g_pVirtualMachine->StackPopInteger(&nExcludeId))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (nCommand == COMMAND_GET_CREATURE_TALENT_RANDOM)
    {
        if (nArgs > 1 && !g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nArgs > 2 && !g_pVirtualMachine->StackPopInteger(&nInclusion))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CScriptTalent cTalent;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        int nTalentType;
        int nTalent;
        unsigned char nMultiClass;
        OBJECT_ID oidItem;
        int nItemPropertyIndex;
        unsigned char nCasterLevel;

        if (nCommand == COMMAND_GET_CREATURE_TALENT_BEST)
        {
            pCreature->GetStats()->GetCreatureTalentRandom(
                nCategory, nCRMax, nTalentType, nTalent, nMultiClass, oidItem,
                nItemPropertyIndex, nCasterLevel, nInclusion, nExcludeType,
                nExcludeId);
        }
        else if (nCommand == COMMAND_GET_CREATURE_TALENT_RANDOM)
        {
            pCreature->GetStats()->GetCreatureTalentRandom(
                nCategory, -1, nTalentType, nTalent, nMultiClass, oidItem,
                nItemPropertyIndex, nCasterLevel, nInclusion, -1, CSWSCreatureStats::INVALID_TALENT);
        }
        cTalent.m_nID = nTalent;
        cTalent.m_nType = nTalentType;
        cTalent.m_nMultiClass = nMultiClass;
        cTalent.m_oidItem = oidItem;
        cTalent.m_nItemPropertyIndex = nItemPropertyIndex;
        cTalent.m_nCasterLevel = nCasterLevel;
    }
    else
    {
        cTalent.m_nID = -1;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_TALENT, &cTalent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00537250  Xbox 0x0025C2F0
int CSWVirtualMachineCommands::ExecuteCommandGetDamageDealtByType(int nCommand,
                                                                  int nArgs)
{
    int nResult;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;
    int nDamageType;
    char nObjectType;

    nResult = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pSWSObject != NULL && nDamageType > 0 &&
        nDamageType < CSWSEffectListHandler::DAMAGE_FLAG_SONIC)
    {
        nObjectType = pSWSObject->m_nObjectType;
        if (nObjectType == SW_OBJECT_TYPE_CREATURE || nObjectType == SW_OBJECT_TYPE_PLACEABLE || nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            nResult = pSWSObject->GetLastDamageAmountByFlags(nDamageType);
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537300  Xbox 0x0025C3A0
int CSWVirtualMachineCommands::ExecuteCommandGetDayTrack(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidArea;
    int nTrack;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;

    nTrack = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea != NULL)
    {
        nTrack = pArea->m_pAmbientSound->m_nMusicDayTrack;
    }
    return g_pVirtualMachine->StackPushInteger(nTrack) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537370  Xbox 0x0025C410
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetween(int nCommand, int nArgs)
{

    float fDistance = 0.0f;
    OBJECT_ID oidObjectA;
    OBJECT_ID oidObjectB;
    CGameObject* pObjectA;
    CGameObject* pObjectB;
    CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (g_pVirtualMachine->StackPopObject(&oidObjectA))
    {
        if (!g_pVirtualMachine->StackPopObject(&oidObjectB))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (pObjectArray->GetGameObject(oidObjectA, &pObjectA) == CGameObjectArray::SUCCESS &&
            pObjectArray->GetGameObject(oidObjectB, &pObjectB) == CGameObjectArray::SUCCESS)
        {
            fDistance = magnitude(((CSWSObject*)pObjectA)->m_vPosition -
                                  ((CSWSObject*)pObjectB)->m_vPosition);
        }
        return g_pVirtualMachine->StackPushFloat(fDistance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
}
// PC 0x00537470  Xbox 0x0025C520
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetween2D(int nCommand, int nArgs)
{

    float fDistance = 0.0f;
    OBJECT_ID oidObjectA;
    OBJECT_ID oidObjectB;
    CGameObject* pObjectA;
    CGameObject* pObjectB;
    CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (g_pVirtualMachine->StackPopObject(&oidObjectA))
    {
        if (!g_pVirtualMachine->StackPopObject(&oidObjectB))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (pObjectArray->GetGameObject(oidObjectA, &pObjectA) == CGameObjectArray::SUCCESS &&
            pObjectArray->GetGameObject(oidObjectB, &pObjectB) == CGameObjectArray::SUCCESS)
        {
            Vector vPositionA = ((CSWSObject*)pObjectA)->m_vPosition;
            Vector vPositionB = ((CSWSObject*)pObjectB)->m_vPosition;
            Vector vDifference(vPositionA.m_fX - vPositionB.m_fX,
                               vPositionA.m_fY - vPositionB.m_fY, 0.0f);
            fDistance = magnitude(vDifference);
        }
        return g_pVirtualMachine->StackPushFloat(fDistance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
}
// PC 0x00537590  Xbox 0x0025C650
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations(int nCommand, int nArgs)
{

    CScriptLocation* pLocationA;
    CScriptLocation* pLocationB;
    float fDistance;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocationA))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocationB))
    {
        if (pLocationA != NULL)
        {
            delete pLocationA;
        }
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        fDistance = magnitude(pLocationA->m_vPosition - pLocationB->m_vPosition);
        if (!g_pVirtualMachine->StackPushFloat(fDistance))
        {
            if (pLocationA != NULL)
            {
                delete pLocationA;
                pLocationA = NULL;
            }
            if (pLocationB != NULL)
            {
                delete pLocationB;
            }
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            if (pLocationA != NULL)
            {
                delete pLocationA;
                pLocationA = NULL;
            }
            if (pLocationB != NULL)
            {
                delete pLocationB;
            }
            return 0;
        }
    }
}
// PC 0x005376C0  Xbox 0x0025C790
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations2D(int nCommand, int nArgs)
{

    CScriptLocation* pLocationA;
    CScriptLocation* pLocationB;
    float fDistance;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocationA))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocationB))
    {
        if (pLocationA != NULL)
        {
            delete pLocationA;
        }
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        Vector vPositionA = pLocationA->m_vPosition;
        Vector vPositionB = pLocationB->m_vPosition;
        Vector vDifference(vPositionA.m_fX - vPositionB.m_fX,
                           vPositionA.m_fY - vPositionB.m_fY, 0.0f);
        fDistance = magnitude(vDifference);
        if (!g_pVirtualMachine->StackPushFloat(fDistance))
        {
            if (pLocationA != NULL)
            {
                delete pLocationA;
                pLocationA = NULL;
            }
            if (pLocationB != NULL)
            {
                delete pLocationB;
            }
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            if (pLocationA != NULL)
            {
                delete pLocationA;
                pLocationA = NULL;
            }
            if (pLocationB != NULL)
            {
                delete pLocationB;
            }
            return 0;
        }
    }
}
// PC 0x00537820  Xbox 0x0025C900
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceToObject(int nCommand, int nArgs)
{

    float fDistance = -1.0f;
    OBJECT_ID oidTarget;
    CGameObject* pSource;
    CGameObject* pTarget;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject, &pSource) ==
            CGameObjectArray::SUCCESS)
        {
            Vector vCallerPosition = ((CSWSObject*)pSource)->m_vPosition;
            CSWSArea* pCallerArea = ((CSWSObject*)pSource)->GetArea();
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetObjectArray()->GetGameObject(
                    oidTarget, &pTarget) == CGameObjectArray::SUCCESS &&
                pTarget != NULL &&
                pTarget->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            {
                Vector vTargetPosition = ((CSWSObject*)pTarget)->m_vPosition;
                if (((CSWSObject*)pTarget)->GetArea() == pCallerArea)
                {
                    fDistance = magnitude(vTargetPosition - vCallerPosition);
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushFloat(fDistance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537960  Xbox 0x0025CA60
int CSWVirtualMachineCommands::ExecuteCommandGetDistanceToObject2D(int nCommand, int nArgs)
{

    float fDistance = -1.0f;
    OBJECT_ID oidTarget;
    CGameObject* pCaller;
    CGameObject* pTarget;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject, &pCaller) ==
            CGameObjectArray::SUCCESS)
        {
            Vector vCallerPosition = ((CSWSObject*)pCaller)->m_vPosition;
            CSWSArea* pCallerArea = ((CSWSObject*)pCaller)->GetArea();
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetObjectArray()->GetGameObject(
                    oidTarget, &pTarget) == CGameObjectArray::SUCCESS &&
                pTarget != NULL &&
                pTarget->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            {
                Vector vTargetPosition = ((CSWSObject*)pTarget)->m_vPosition;
                if (((CSWSObject*)pTarget)->GetArea() == pCallerArea)
                {
                    Vector vDifference(vTargetPosition.m_fX - vCallerPosition.m_fX,
                                       vTargetPosition.m_fY - vCallerPosition.m_fY,
                                       0.0f);
                    fDistance = magnitude(vDifference);
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushFloat(fDistance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537AA0  Xbox 0x0025CBB0
int CSWVirtualMachineCommands::ExecuteCommandGetEffectCreator(int nCommand,
                                                              int nArgs)
{
    CGameEffect* pEffect = NULL;
    OBJECT_ID oidCreator = OBJECT_INVALID;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pEffect != NULL)
    {
        oidCreator = pEffect->m_oidCreator;
    }
    if (!g_pVirtualMachine->StackPushObject(oidCreator))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00537B20  Xbox 0x0025CC30
int CSWVirtualMachineCommands::ExecuteCommandGetEffectDurationType(int nCommand,
                                                                   int nArgs)
{
    CGameEffect* pEffect = NULL;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(pEffect->m_nSubType &
                                            CGameEffect::DURATION_MASK))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00537B90  Xbox 0x0025CCA0
int CSWVirtualMachineCommands::ExecuteCommandGetEffectSpellId(int nCommand,
                                                              int nArgs)
{
    CGameEffect* pEffect = NULL;
    int nSpellId;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nSpellId = pEffect->m_nSpellId;
    if (!g_pVirtualMachine->StackPushInteger(nSpellId))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00537C00  Xbox 0x0025CD10
int CSWVirtualMachineCommands::ExecuteCommandGetEffectSubType(int nCommand,
                                                              int nArgs)
{
    CGameEffect* pEffect = NULL;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(pEffect->m_nSubType &
                                            CGameEffect::SUBTYPE_MASK))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00537C70  Xbox 0x0025CD80
int CSWVirtualMachineCommands::ExecuteCommandGetEffectType(int nCommand,
                                                           int nArgs)
{
    CGameEffect* pEffect = NULL;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(
            pEffect->GetEffectTypeScriptConstant()))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00537CE0  Xbox 0x0025CDF0
int CSWVirtualMachineCommands::ExecuteCommandGetEmotions(int nCommand, int nArgs)
{
    OBJECT_ID oidSource = OBJECT_INVALID;
    OBJECT_ID oidTarget = OBJECT_INVALID;
    CGameObject* pGameObject;
    BOOL bResult = FALSE;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
        {
            oidSource = m_oidObject;
        }
        if (nArgs > 1 && !g_pVirtualMachine->StackPopObject(&oidSource))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(oidTarget, &pGameObject) ==
            CGameObjectArray::SUCCESS)
        {
            CSWSObject* pObject = pGameObject->AsSWSObject();
            if (pObject != NULL)
            {
                switch (nCommand)
                {
                case COMMAND_GET_IS_ENEMY:
                    if (pGameObject->AsSWSPlaceable() != NULL)
                    {
                        if (pGameObject->AsSWSPlaceable()->m_bHostile)
                        {
                            bResult = pObject->GetReputation(oidSource, FALSE) <= 10;
                        }
                        else
                        {
                            bResult = FALSE;
                        }
                    }
                    else
                    {
                        bResult = pObject->GetReputation(oidSource, FALSE) <= 10;
                    }
                    break;
                case COMMAND_GET_IS_FRIEND:
                    bResult = pObject->GetReputation(oidSource, FALSE) >= 90;
                    break;
                case COMMAND_GET_IS_NEUTRAL:
                    {
                        int nReputation = pObject->GetReputation(oidSource, FALSE);
                        bResult = nReputation > REPUTATION_HOSTILE_LIMIT && nReputation < REPUTATION_FRIENDLY_LIMIT;
                    }
                    break;
                }
            }
        }
        return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00537E30  Xbox 0x0025CF40
int CSWVirtualMachineCommands::ExecuteCommandGetEncounterData(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidEncounter = OBJECT_INVALID;
    int nResult;
    CServerExoApp* pServerExoApp;
    CSWSEncounter* pEncounter;

    if (nArgs >= 1)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidEncounter))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pEncounter = pServerExoApp->GetEncounterByGameObjectID(oidEncounter);
    if (pEncounter != NULL)
    {
        if (nCommand == COMMAND_GET_ENCOUNTER_ACTIVE)
        {
            nResult = pEncounter->m_bActive;
        }
        else if (nCommand == COMMAND_GET_ENCOUNTER_DIFFICULTY)
        {
            nResult = pEncounter->m_nDifficulty;
        }
        else if (nCommand == COMMAND_GET_ENCOUNTER_SPAWNS_MAX)
        {
            nResult = pEncounter->m_nRespawns;
        }
        else if (nCommand == COMMAND_GET_ENCOUNTER_SPAWNS_CURRENT)
        {
            nResult = pEncounter->m_nCurrentSpawns;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537EE0  Xbox 0x0025CFF0
int CSWVirtualMachineCommands::ExecuteCommandGetEnteringObject(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidEntering = CGameObjectArray::INVALIDOBJID;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CGameObject* pGameObject = pServerExoApp->GetGameObject(m_oidObject);
        if (pGameObject != NULL)
        {
            switch (pGameObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_DOOR:
            {
                CSWSDoor* pDoor = pGameObject->AsSWSDoor();
                if (pDoor != NULL)
                    oidEntering = pDoor->m_oidLastTriggeredBy;
                break;
            }
            case SW_OBJECT_TYPE_PLACEABLE:
            {
                CSWSPlaceable* pPlaceable = pGameObject->AsSWSPlaceable();
                if (pPlaceable != NULL)
                    oidEntering = pPlaceable->m_oidLastTriggeredBy;
                break;
            }
            case SW_OBJECT_TYPE_TRIGGER:
            {
                CSWSTrigger* pTrigger = pGameObject->AsSWSTrigger();
                if (pTrigger != NULL)
                    oidEntering = pTrigger->m_oidLastEntered;
                break;
            }
            case SW_OBJECT_TYPE_AREA_OF_EFFECT:
            {
                CSWSAreaOfEffectObject* pAreaOfEffect =
                    pGameObject->AsSWSAreaOfEffectObject();
                if (pAreaOfEffect != NULL)
                    oidEntering = pAreaOfEffect->m_oidLastEntered;
                break;
            }
            case SW_OBJECT_TYPE_MODULE:
            {
                CSWSModule* pModule = pGameObject->AsSWSModule();
                if (pModule != NULL)
                    oidEntering = pModule->m_oidClientEnter;
                break;
            }
            case SW_OBJECT_TYPE_AREA:
            {
                CSWSArea* pArea = pGameObject->AsSWSArea();
                if (pArea != NULL)
                    oidEntering = pArea->m_oidEnteringObject;
                break;
            }
            case SW_OBJECT_TYPE_ENCOUNTER:
            {
                CSWSEncounter* pEncounter = pGameObject->AsSWSEncounter();
                if (pEncounter != NULL)
                    oidEntering = pEncounter->m_oidLastEntered;
                break;
            }
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidEntering) ?
        0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00537FE0  Xbox 0x0025D0F0
int CSWVirtualMachineCommands::ExecuteCommandGetFacing(int nCommand, int nArgs)
{

    float fFacing = -1.0f;
    OBJECT_ID oidTarget;
    CGameObject* pObject;
    Vector vOrientation;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidTarget, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        vOrientation = ((CSWSObject*)pObject)->m_vOrientation;
        vOrientation.m_fZ = 0.0f;
        Vector vNormalized = normalize(vOrientation);
        fFacing = (float)atan2(vOrientation.m_fY, vOrientation.m_fX) *
                  RAD_TO_DEG;
        if (vNormalized.m_fY < 0.0f)
        {
            fFacing += 360.0f;
        }
    }
    return g_pVirtualMachine->StackPushFloat(fFacing) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005380F0  Xbox 0x0025D200
int CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageGoodEvilAlignment(
    int nCommand, int nArgs)
{
    int nResult;
    OBJECT_ID oidFactionMember;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nFactionId;
    CServerExoAppInternal* pServerExoAppInternal;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;

    nResult = -1;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                pFaction = pFactionManager->GetFaction(nFactionId);
                nResult = pFaction->GetAverageGoodEvilAlignment();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538190  Xbox 0x0025D2A0
int CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageLevel(
    int nCommand, int nArgs)
{
    int nResult;
    OBJECT_ID oidFactionMember;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nFactionId;
    CServerExoAppInternal* pServerExoAppInternal;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;

    nResult = -1;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                pFaction = pFactionManager->GetFaction(nFactionId);
                nResult = pFaction->GetAverageLevel();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538230  Xbox 0x0025D340
int CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageReputation(
    int nCommand, int nArgs)
{
    int nResult;
    OBJECT_ID oidSourceFactionMember;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    nResult = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidSourceFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidSourceFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                nResult =
                    pFactionManager->GetFaction(nFactionId)->GetAverageReputation(
                        oidTarget);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x005382E0  Xbox 0x0025D400
int CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageXP(int nCommand,
                                                                 int nArgs)
{
    int nResult;
    OBJECT_ID oidFactionMember;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nFactionId;
    CServerExoAppInternal* pServerExoAppInternal;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;

    nResult = -1;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                pFaction = pFactionManager->GetFaction(nFactionId);
                nResult = pFaction->GetAverageXP();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538380  Xbox 0x0025D4A0
int CSWVirtualMachineCommands::ExecuteCommandGetFactionBestAC(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult = pFactionManager->GetFaction(nFactionId)->GetBestAC(
                    oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538450  Xbox 0x0025D570
int CSWVirtualMachineCommands::ExecuteCommandGetFactionEqual(int nCommand,
                                                             int nArgs)
{
    BOOL bResult;
    OBJECT_ID oidFirstObject;
    OBJECT_ID oidSecondObject;
    int nSecondFactionId;
    int nFirstFactionId;
    CServerExoApp* pServerExoApp;

    bResult = false;
    if (!g_pVirtualMachine->StackPopObject(&oidFirstObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidSecondObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetFactionOfObject(oidFirstObject, &nFirstFactionId) == TRUE)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetFactionOfObject(oidSecondObject, &nSecondFactionId) == TRUE)
        {
            if (nFirstFactionId == nSecondFactionId)
            {
                bResult = TRUE;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538500  Xbox 0x0025D620
int CSWVirtualMachineCommands::ExecuteCommandGetFactionGold(int nCommand,
                                                            int nArgs)
{
    int nResult;
    OBJECT_ID oidFactionMember;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nFactionId;
    CServerExoAppInternal* pServerExoAppInternal;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;

    nResult = -1;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                pFaction = pFactionManager->GetFaction(nFactionId);
                nResult = pFaction->GetGold();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005385A0  Xbox 0x0025D6C0
int CSWVirtualMachineCommands::ExecuteCommandGetFactionLeastDamagedMember(
    int nCommand, int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult = pFactionManager->GetFaction(nFactionId)
                                ->GetLeastDamagedMember(oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538670  Xbox 0x0025D790
int CSWVirtualMachineCommands::ExecuteCommandGetFactionLeader(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidMemberOfFaction;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreature* pCreature2;
    CSWSFaction* pFaction;

    oidResult = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidMemberOfFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(
        oidMemberOfFaction);
    pCreature2 = pCreature;
    if (pCreature != NULL && pCreature->GetFaction() != NULL)
    {
        pFaction = pCreature2->GetFaction();
        oidResult = pFaction->GetLeader();
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005386F0  Xbox 0x0025D810
int CSWVirtualMachineCommands::ExecuteCommandGetFactionMember(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidMemberOfFaction = OBJECT_INVALID;
    BOOL bPCOnly = TRUE;
    OBJECT_ID oidResult = OBJECT_INVALID;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidMemberOfFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPCOnly))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                oidMemberOfFaction, &pObject) == CGameObjectArray::SUCCESS)
        {
            CServerExoAppInternal* pServer =
                g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
            if (pServer != NULL)
            {
                CFactionManager* pFactionManager = pServer->m_pFactionManager;
                int nFaction;
                if (pFactionManager != NULL &&
                    g_pAppManager->GetServerExoApp()->GetFactionOfObject(
                        oidMemberOfFaction, &nFaction) == TRUE)
                {
                    CSWSFaction* pFaction = pFactionManager->GetFaction(nFaction);
                    if (pFaction != NULL)
                    {
                        if (nCommand == COMMAND_GET_FIRST_FACTION_MEMBER)
                        {
                            oidResult = pFaction->GetFactionMember(0, bPCOnly);
                        }
                        else if (nCommand == COMMAND_GET_NEXT_FACTION_MEMBER)
                        {
                            int nMember = pFaction->m_nLastFactionMember;
                            oidResult = pFaction->GetFactionMember(nMember, bPCOnly);
                        }
                    }
                }
            }
        }
        return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00538800  Xbox 0x0025D920
int CSWVirtualMachineCommands::ExecuteCommandGetFactionMostDamagedMember(
    int nCommand, int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult =
                    pFactionManager->GetFaction(nFactionId)->GetMostDamagedMember(
                        oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x005388D0  Xbox 0x0025D9F0
int CSWVirtualMachineCommands::ExecuteCommandGetFactionMostFrequentClass(
    int nCommand, int nArgs)
{
    int nResult;
    OBJECT_ID oidFactionMember;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nFactionId;
    CServerExoAppInternal* pServerExoAppInternal;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;

    nResult = -1;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                pFaction = pFactionManager->GetFaction(nFactionId);
                nResult = pFaction->GetMostFrequentClass();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538970  Xbox 0x0025DA90
int CSWVirtualMachineCommands::ExecuteCommandGetFactionStrongestMember(
    int nCommand, int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult =
                    pFactionManager->GetFaction(nFactionId)->GetStrongestMember(
                        oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538A40  Xbox 0x0025DB60
int CSWVirtualMachineCommands::ExecuteCommandGetFactionWeakestMember(
    int nCommand, int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult =
                    pFactionManager->GetFaction(nFactionId)->GetWeakestMember(
                        oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538B10  Xbox 0x0025DC30
int CSWVirtualMachineCommands::ExecuteCommandGetFactionWorstAC(int nCommand,
                                                               int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidFactionMember;
    BOOL bMustBeVisible;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CServerExoAppInternal* pServerExoAppInternal;
    int nFactionId;
    CFactionManager* pFactionManager;

    oidResult = OBJECT_INVALID;
    oidFactionMember = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFactionMember))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bMustBeVisible = TRUE;
    if (nArgs == 2 && !g_pVirtualMachine->StackPopInteger(&bMustBeVisible))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidFactionMember);
    if (pCreature != NULL)
    {
        nFactionId = pCreature->m_pStats->m_nFactionId;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
#ifdef _XBOX
        if (pServerExoAppInternal == NULL)
        {
            EXOXBOXASSERT(0);
        }
        else
#else
        if (pServerExoAppInternal != NULL)
#endif
        {
            pFactionManager =
                pServerExoAppInternal->m_pFactionManager;
#ifdef _XBOX
            if (pFactionManager == NULL)
            {
                EXOXBOXASSERT(0);
            }
            else
#else
            if (pFactionManager != NULL)
#endif
            {
                oidResult = pFactionManager->GetFaction(nFactionId)->GetWorstAC(
                    oidFactionMember, bMustBeVisible);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538BE0  Xbox 0x0025DD00
int CSWVirtualMachineCommands::ExecuteCommandGetFortitudeSavingThrow(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    int nSavingThrow;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidTarget);
    nSavingThrow = 0;
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    nSavingThrow = pStats->GetFortSavingThrow();
                }
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            if (pDoor != NULL)
            {
                nSavingThrow = pDoor->m_nFortSave;
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            if (pPlaceable != NULL)
            {
                nSavingThrow = pPlaceable->m_nFortSave;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nSavingThrow)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538CA0  Xbox 0x0025DDC0
int CSWVirtualMachineCommands::ExecuteCommandGetGameDifficulty(int nCommand,
                                                                int nArgs)
{
    int nDifficulty;

    nDifficulty =
        (g_pAppManager->GetServerExoApp()->GetServerInfo())
            ->m_nDifficultyLevel;
    return g_pVirtualMachine->StackPushInteger(nDifficulty) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00538CD0  Xbox 0x0025DDF0
int CSWVirtualMachineCommands::ExecuteCommandGetGlobalLocation(int nCommand,
                                                               int nArgs)
{
    CExoString sIdentifier;
    CScriptLocation lValue;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetGlobalVariableTable()->GetValueLocation(sIdentifier,
                                                            lValue);
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                   &lValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538DC0  Xbox 0x0025DEE0
int CSWVirtualMachineCommands::ExecuteCommandGetGlobalNumber(int nCommand,
                                                             int nArgs)
{

    CExoString sIdentifier;
    char cValue = 0;
    BOOL bValue;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }

    switch (nCommand)
    {
        case COMMAND_GET_GLOBAL_BOOLEAN:
            pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->GetGlobalVariableTable()->GetValueBoolean(sIdentifier,
                                                                   bValue);
            cValue = (bValue != FALSE);
            break;
        case COMMAND_GET_GLOBAL_NUMBER:
            pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->GetGlobalVariableTable()->GetValueNumber(sIdentifier,
                                                                  cValue);
            break;
#ifdef _XBOX
        default:
            EXOXBOXASSERT(0);
            break;
#endif
    }
    if (!g_pVirtualMachine->StackPushInteger(cValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538ED0  Xbox 0x0025DFF0
int CSWVirtualMachineCommands::ExecuteCommandGetGlobalString(int nCommand,
                                                             int nArgs)
{
    CExoString sIdentifier;
    CExoString sValue;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {

        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetGlobalVariableTable()->GetValueString(sIdentifier,
                                                          sValue);
    if (!g_pVirtualMachine->StackPushString(sValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00538FC0  Xbox 0x0025E0E0
int CSWVirtualMachineCommands::ExecuteCommandGetGoingToBeAttackedBy(
    int nCommand, int nArgs)
{
    OBJECT_ID oidTarget;
    OBJECT_ID oidAttacker;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidAttacker = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        oidAttacker = pCreature->m_oidGoingToBeAttackedBy;
    }
    return g_pVirtualMachine->StackPushObject(oidAttacker) ? 0 : VM_COMMAND_ERROR_STACK_UNDERFLOW;
}
// PC 0x00539030  Xbox 0x0025E150
int CSWVirtualMachineCommands::ExecuteCommandGetGold(int nCommand, int nArgs)
{
    OBJECT_ID oidTarget;
    int nGold;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSPlaceable* pPlaceable;
    CItemRepository* pRepository;
    OBJECT_ID oidItem;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    nGold = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        nGold = pCreature->GetGold();
    }
    else
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pPlaceable = pServerExoApp->GetPlaceableByGameObjectID(oidTarget);
        if (pPlaceable != NULL)
        {
            pRepository = pPlaceable->m_pcItemRepository;
            if (pRepository != NULL)
            {
                oidItem = pRepository->FindItemWithBaseItemType(23, 0);
                pServerExoApp = g_pAppManager->GetServerExoApp();
                pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
                if (pItem != NULL)
                {
                    nGold = pItem->m_nStackSize;
                }
            }
        }
    }

    return g_pVirtualMachine->StackPushInteger(nGold) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005390E0  Xbox 0x0025E200
int CSWVirtualMachineCommands::ExecuteCommandGetGoldPieceValue(int nCommand,
                                                               int nArgs)
{
    int nResult;
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSItem* pItem;

    nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((unsigned char)(CGameObjectArray*)pServerExoApp->GetObjectArray()
                ->GetGameObject(oidItem, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->AsSWSItem() != NULL)
    {
        pItem = pObject->AsSWSItem();
        nResult = pItem->GetCost();
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539170  Xbox 0x0025E290
int CSWVirtualMachineCommands::ExecuteCommandGetHasFeat(int nCommand, int nArgs)
{
    BOOL bHasFeat = FALSE;
    int nFeat;
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;

    if (!g_pVirtualMachine->StackPopInteger(&nFeat))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(oidCreature, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSCreature() != NULL)
        {
            pCreature = pObject->AsSWSCreature();
            pStats = pCreature->m_pStats;
            bHasFeat = pStats->GetFeatRemainingUses(nFeat) > 0;
        }
        return g_pVirtualMachine->StackPushInteger(bHasFeat)
                   ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00539230  Xbox 0x0025E350
int CSWVirtualMachineCommands::ExecuteCommandGetHasFeatEffect(int nCommand,
                                                              int nArgs)
{
    BOOL bResult;
    int nFeat;
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    bResult = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&nFeat))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidObject))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(oidObject,
                                    (struct CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSObject() != NULL)
        {
            bResult = pObject->GetHasFeatEffectApplied(nFeat);
        }
        return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x005392D0  Xbox 0x0025E3F0
int CSWVirtualMachineCommands::ExecuteCommandGetHasInventory(int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bHasInventory = FALSE;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->AsSWSCreature() != NULL ||
            pGameObject->AsSWSStore() != NULL)
        {
            bHasInventory = TRUE;
        }
        else if (pGameObject->AsSWSPlaceable() != NULL)
        {
            bHasInventory = pGameObject->AsSWSPlaceable()->m_bHasInventory;
        }
        else if (pGameObject->AsSWSItem() != NULL &&
                 pGameObject->AsSWSItem()->m_pItemRepository != NULL)
        {
            bHasInventory = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bHasInventory)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539380  Xbox 0x0025E4A0
int CSWVirtualMachineCommands::ExecuteCommandGetHasSkill(int nCommand, int nArgs)
{
    BOOL bHasSkill = FALSE;
    int nSkill;
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;

    if (!g_pVirtualMachine->StackPopInteger(&nSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSCreature() != NULL)
        {
            pCreature = pObject->AsSWSCreature();
            pStats = pCreature->m_pStats;
            if (pStats->GetCanUseSkill(nSkill) == TRUE)
            {
                bHasSkill = TRUE;
            }
        }
        return g_pVirtualMachine->StackPushInteger(bHasSkill)
            ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00539440  Xbox 0x0025E560
int CSWVirtualMachineCommands::ExecuteCommandGetHasSpell(int nCommand, int nArgs)
{
    BOOL bResult = FALSE;
    int nSpell;
    OBJECT_ID oidCreature;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
        if (pCreature != NULL)
        {
            pStats = pCreature->m_pStats;
            bResult = pStats->HasSpell(0, nSpell, TRUE);
        }
        return g_pVirtualMachine->StackPushInteger(bResult)
                   ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x005394D0  Xbox 0x0025E5F0
int CSWVirtualMachineCommands::ExecuteCommandGetHasSpellEffect(int nCommand,
                                                               int nArgs)
{
    BOOL bResult;
    int nSpell;
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    bResult = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidObject))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(oidObject,
                                    (struct CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSObject() != NULL)
        {
            bResult = pObject->HasSpellEffectApplied(nSpell);
        }
        return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00539570  Xbox 0x0025E690
int CSWVirtualMachineCommands::ExecuteCommandGetHitDice(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    int nHitDice = 0;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(oidCreature, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            nHitDice = pStats->GetLevel();
        }
    }
    return g_pVirtualMachine->StackPushInteger(nHitDice) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539610  Xbox 0x0025E730
int CSWVirtualMachineCommands::ExecuteCommandGetHitpoints(int nCommand,
                                                          int nArgs)
{
    OBJECT_ID oidObject;
    int nHitPoints = 0;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidObject,
                                                       &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        if (nCommand == COMMAND_GET_CURRENT_HIT_POINTS)
        {
            if (pObject->AsSWSCreature() != NULL)
            {
                nHitPoints = pObject->AsSWSCreature()->GetCurrentHitPoints();
            }
            else
            {
                nHitPoints = pObject->AsSWSObject()->GetCurrentHitPoints();
            }
        }
        else
        {
            if (pObject->AsSWSCreature() != NULL)
            {
                nHitPoints = pObject->AsSWSCreature()->GetMaxHitPoints();
            }
            else
            {
                nHitPoints = pObject->AsSWSObject()->GetMaxHitPoints();
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nHitPoints) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005396F0  Xbox 0x0025E810
int CSWVirtualMachineCommands::ExecuteCommandGetCurrentForcePoints(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidObject);
    nResult = 0;
    if (pCreature != NULL)
    {
        nResult = (__int16)(pCreature->m_pStats->m_nCurrentForcePoints +
                            pCreature->m_pStats->m_nTemporaryForcePoints);
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539760  Xbox 0x0025E880
int CSWVirtualMachineCommands::ExecuteCommandGetMaxForcePoints(int nCommand,
                                                               int nArgs)
{
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidObject);
    nResult = 0;
    if (pCreature != NULL)
    {
        nResult = (__int16)pCreature->GetMaxForcePoints();
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005397C0  Xbox 0x0025E8E0
int CSWVirtualMachineCommands::ExecuteCommandGetIdentified(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    nResult = 0;
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nResult = 1;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539820  Xbox 0x0025E940
int CSWVirtualMachineCommands::ExecuteCommandGetInventoryDisturbItem(
    int nCommand, int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;

    oidItem = CGameObjectArray::INVALIDOBJID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
        if (pSWSObject != NULL)
        {
            oidItem = pSWSObject->m_oidInventoryDisturbItem;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidItem) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539870  Xbox 0x0025E990
int CSWVirtualMachineCommands::ExecuteCommandGetInventoryDisturbType(
    int nCommand, int nArgs)
{
    int nDisturbType;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;

    nDisturbType = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
        if (pSWSObject != NULL)
        {
            nDisturbType = pSWSObject->m_nInventoryDisturbType;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nDisturbType) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005398C0  Xbox 0x0025E9E0
int CSWVirtualMachineCommands::ExecuteCommandGetIsDawn(int nCommand, int nArgs)
{
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    bResult = false;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pModule = pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        if (pModule->m_nTimeOfDayState == CSWSModule::TIME_DAWN)
        {
            bResult = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539900  Xbox 0x0025EA20
int CSWVirtualMachineCommands::ExecuteCommandGetIsDay(int nCommand, int nArgs)
{
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    bResult = false;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pModule = pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        if (pModule->m_nTimeOfDayState == CSWSModule::TIME_DAY)
        {
            bResult = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539940  Xbox 0x0025EA60
int CSWVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible(int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    BOOL bResult = FALSE;
    CSWSDoor* pDoor = NULL;
    CSWSPlaceable* pPlaceable = NULL;
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    OBJECT_ID oidTarget;
    int nDoorAction;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nDoorAction))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nCommand == COMMAND_GET_IS_DOOR_ACTION_POSSIBLE)
        {
            pDoor = g_pAppManager->GetServerExoApp()->GetDoorByGameObjectID(oidTarget);
        }
        else
        {
            pPlaceable = g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidTarget);
        }
        if (pCreature != NULL &&
            ((pDoor != NULL && !pDoor->m_bStatic) ||
             (pPlaceable != NULL && !pPlaceable->m_bStatic)))
        {
            switch (nDoorAction)
            {
            case DOOR_ACTION_OPEN:
                if (nCommand == COMMAND_GET_IS_DOOR_ACTION_POSSIBLE && pDoor != NULL)
                {
                    if (pDoor->m_nAnimation == DOOR_ANIMATION_CLOSED &&
                        !pDoor->m_bLocked)
                    {
                        bResult = TRUE;
                    }
                }
                else if (pPlaceable != NULL &&
                         pPlaceable->m_nAnimation == PLACEABLE_ANIMATION_CLOSED &&
                         !pPlaceable->m_bLocked)
                {
                    bResult = TRUE;
                }
                break;
            case DOOR_ACTION_UNLOCK:
                {
                    char nSkillRank = pCreature->GetStats()->GetSkillRank(CSWRules::SKILL_SECURITY, NULL);
                    if (nCommand == COMMAND_GET_IS_DOOR_ACTION_POSSIBLE && pDoor != NULL)
                    {
                        if (pDoor->m_bLocked && !pDoor->m_bKeyRequired &&
                            nSkillRank > 0 &&
                            nSkillRank + CSWSCreatureStats::SKILL_CHECK_TAKE_20 >= pDoor->m_nOpenLockDC)
                        {
                            bResult = TRUE;
                        }
                    }
                    else if (pPlaceable != NULL && pPlaceable->m_bLocked &&
                             !pPlaceable->m_bKeyRequired && nSkillRank > 0 &&
                             nSkillRank + CSWSCreatureStats::SKILL_CHECK_TAKE_20 >= pPlaceable->m_nOpenLockDC)
                    {
                        bResult = TRUE;
                    }
                }
                break;
            case DOOR_ACTION_BASH:
                if ((pDoor != NULL && !pDoor->m_bPlotObject) ||
                    (pPlaceable != NULL && !pPlaceable->m_bPlotObject))
                {
                    bResult = TRUE;
                }
                break;
            case DOOR_ACTION_IGNORE:
                bResult = TRUE;
                break;
            case DOOR_ACTION_KNOCK:
                if ((pDoor != NULL && !pDoor->m_bPlotObject && !pDoor->m_bKeyRequired) ||
                    (pPlaceable != NULL && !pPlaceable->m_bPlotObject && !pPlaceable->m_bKeyRequired))
                {
                    unsigned char nClass = 0;
                    do
                    {
                        bResult = pCreature->GetStats()->GetSpellUsesLeft(CSWSpell::SPELL_KNOCK, nClass, 0, 0) > 0;
                        nClass++;
                    }
                    while (!bResult && nClass <= pCreature->GetStats()->m_nNumMultiClasses);
                }
                break;
            }
        }
        return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x00539BD0  Xbox 0x0025ECF0
int CSWVirtualMachineCommands::ExecuteCommandGetIsDusk(int nCommand, int nArgs)
{
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    bResult = false;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pModule = pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        if (pModule->m_nTimeOfDayState == CSWSModule::TIME_DUSK)
        {
            bResult = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539C10  Xbox 0x0025ED30
int CSWVirtualMachineCommands::ExecuteCommandGetIsEncounterCreature(
    int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    BOOL bEncounterCreature = FALSE;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL && pCreature->m_oidEncounter != OBJECT_INVALID)
    {
        bEncounterCreature = TRUE;
    }
    return g_pVirtualMachine->StackPushInteger(bEncounterCreature)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539C80  Xbox 0x0025EDA0
int CSWVirtualMachineCommands::ExecuteCommandGetIsImmune(int nCommand, int nArgs)
{

    BOOL bIsImmune = FALSE;
    OBJECT_ID oidCreature;
    int nImmunityType;
    OBJECT_ID oidVersus;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nImmunityType))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    oidVersus = OBJECT_INVALID;
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidVersus))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pVersus = pServerExoApp->GetCreatureByGameObjectID(oidVersus);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(oidCreature, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL &&
        nImmunityType > 0 &&
        nImmunityType < CSWSEffectListHandler::IMMUNITY_TYPE_MAX)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        bIsImmune = pStats->GetEffectImmunity(nImmunityType, pVersus);
    }
    if (!g_pVirtualMachine->StackPushInteger(bIsImmune))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00539D80  Xbox 0x0025EEA0
int CSWVirtualMachineCommands::ExecuteCommandGetIsInCombat(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidCreature;
    BOOL bInCombat;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    bInCombat = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        bInCombat = pCreature->m_bCombatState;
    }
    return g_pVirtualMachine->StackPushInteger(bInCombat) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539DE0  Xbox 0x0025EF00
int CSWVirtualMachineCommands::ExecuteCommandGetIsNight(int nCommand, int nArgs)
{
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    bResult = false;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pModule = pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        if (pModule->m_nTimeOfDayState == CSWSModule::TIME_NIGHT)
        {
            bResult = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539E20  Xbox 0x0025EF40
int CSWVirtualMachineCommands::ExecuteCommandGetIsOpen(int nCommand, int nArgs)
{
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bIsOpen = FALSE;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->AsSWSDoor() != NULL)
        {
            bIsOpen = pGameObject->AsSWSDoor()->m_nOpenState != CSWSDoor::OPEN_STATE_CLOSED;
        }
        else if (pGameObject->AsSWSPlaceable() != NULL)
        {
            bIsOpen = pGameObject->AsSWSPlaceable()->m_nAnimation == 10075;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bIsOpen) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539ED0  Xbox 0x0025EFF0
int CSWVirtualMachineCommands::ExecuteCommandGetIsRacialTypePlayable(int nCommand,
                                                                   int nArgs)
{
    BOOL bPlayable = false;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    int nRace;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(oidCreature, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            nRace = pObject->AsSWSCreature()->m_pStats->m_nRace;
        }
        else
        {
            nRace = g_pRules->m_nNumRaces;
        }
    }
    if (g_pRules->m_lstRaces[(unsigned short)nRace].m_bPlayerRace)
    {
        bPlayable = true;
    }
    return g_pVirtualMachine->StackPushInteger(bPlayable)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00539F90  Xbox 0x0025F0B0
int CSWVirtualMachineCommands::ExecuteCommandGetIsTalentValid(int nCommand,
                                                              int nArgs)
{
    CScriptTalent* pTalent;
    int nResult;

    nResult = 1;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_TALENT, (void**)&pTalent))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pTalent->m_nType == -1)
    {
        nResult = 0;
    }
    delete pTalent;
    pTalent = NULL;
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A000  Xbox 0x0025F120
int CSWVirtualMachineCommands::ExecuteCommandGetIsMined(int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bIsMined;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bIsMined = FALSE;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            bIsMined = pGameObject->AsSWSTrigger()->m_bTrap;
        }
        else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            bIsMined = pGameObject->AsSWSPlaceable()->m_nTrapFlag;
        }
        else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            bIsMined = pGameObject->AsSWSDoor()->m_bTrapFlag;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bIsMined) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A0A0  Xbox 0x0025F1C0
int CSWVirtualMachineCommands::ExecuteCommandGetIsWeaponEffective(int nCommand,
                                                                  int nArgs)
{
    BOOL bResult;
    OBJECT_ID oidVersus;
    int nOffHand;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    bResult = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidVersus))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nOffHand))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pCreature = pServerExoApp->GetCreatureByGameObjectID(
            m_oidObject);
        if (pCreature != NULL)
        {
            bResult = pCreature->GetIsWeaponEffective(oidVersus, nOffHand);
        }
        return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x0053A130  Xbox 0x0025F250
int CSWVirtualMachineCommands::ExecuteCommandGetItemACValue(int nCommand,
                                                          int nArgs)
{
    OBJECT_ID oidItem;
    int nAC;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nAC = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nAC = pItem->m_nBaseAC;
        for (int nProperty = 0; nProperty < pItem->m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = pItem->GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS)
            {
                nAC += pProperty->m_nCostValue;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nAC) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A1D0  Xbox 0x0025F2F0
int CSWVirtualMachineCommands::ExecuteCommandGetItemHasItemProperty(int nCommand,
                                                                  int nArgs)
{

    OBJECT_ID oidItem;
    int nProperty;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nProperty))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    BOOL bHasProperty = FALSE;
    CSWSItem* pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        int nIndex;
        for (nIndex = 0; nIndex < pItem->m_nActiveProperties; nIndex++)
        {
            CSWItemProperty* pProperty = pItem->GetActiveProperty(nIndex);
            if (pProperty != NULL &&
                (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                 ((1 << pProperty->m_nUpgradeType) & pItem->m_nUpgrades)) &&
                pProperty->m_nPropertyName == nProperty)
            {
                bHasProperty = TRUE;
                goto Exit;
            }
        }
        for (nIndex = 0; nIndex < pItem->m_nPassiveProperties; nIndex++)
        {
            CSWItemProperty* pProperty = pItem->GetPassiveProperty(nIndex);
            if (pProperty != NULL && pProperty->m_nPropertyName == nProperty)
            {
                bHasProperty = TRUE;
                break;
            }
        }
    }
Exit:
    if (g_pVirtualMachine->StackPushInteger(bHasProperty))
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A2C0  Xbox 0x0026EF30
int CSWVirtualMachineCommands::ExecuteCommandGetItemInSlot(int nCommand,
                                                          int nArgs)
{
    int nInventorySlot;
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWInventory* pInventory;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopInteger(&nInventorySlot))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nInventorySlot = (int)pow(2.0, nInventorySlot);
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidItem = CGameObjectArray::INVALIDOBJID;
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature,
                                                     &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            pInventory = pCreature->m_pInventory;
            if (pInventory != NULL)
            {
                pItem = pInventory->GetItemInSlot(nInventorySlot);
                if (pItem != NULL)
                {
                    oidItem = pItem->GetId();
                }
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(oidItem))
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A390  Xbox 0x0025F3E0
int CSWVirtualMachineCommands::ExecuteCommandGetItemPossessedBy(int nCommand,
                                                              int nArgs)
{

    OBJECT_ID oidItem = OBJECT_INVALID;
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;
    CExoString sItemTag;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sItemTag))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoString sLowerTag = sItemTag.LowerCase();
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidCreature, &pGameObject) == CGameObjectArray::SUCCESS)
    {
        if (pGameObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pGameObject->AsSWSCreature();
            OBJECT_ID oidFoundItem =
                pCreature->GetItemRepository(TRUE)->FindItemWithTag(sLowerTag);
            BOOL bFound = oidFoundItem != OBJECT_INVALID;
            CSWInventory* pInventory = pCreature->m_pInventory;
            for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT && !bFound; nSlot++)
            {
                CSWSItem* pItem = pInventory->GetItemInSlot(1 << nSlot);
                if (pItem != NULL && pItem->m_sTag == sLowerTag)
                {
                    oidFoundItem = pItem->GetId();
                    bFound = TRUE;
                }
            }
            oidItem = oidFoundItem;
        }
        else if (pGameObject->AsSWSPlaceable() != NULL)
        {
            if (pGameObject->AsSWSPlaceable()->m_bHasInventory &&
                pGameObject->AsSWSPlaceable()->m_pcItemRepository != NULL)
            {
                CItemRepository* pRepository =
                    pGameObject->AsSWSPlaceable()->m_pcItemRepository;
                oidItem = pRepository->FindItemWithTag(sLowerTag);
            }
        }
        else if (pGameObject->AsSWSItem() != NULL)
        {
            if (pGameObject->AsSWSItem()->m_pItemRepository != NULL)
            {
                CItemRepository* pRepository =
                    pGameObject->AsSWSItem()->m_pItemRepository;
                oidItem = pRepository->FindItemWithTag(sLowerTag);
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidItem))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053A5C0  Xbox 0x0025F640
int CSWVirtualMachineCommands::ExecuteCommandGetItemPossessor(int nCommand,
                                                            int nArgs)
{

    OBJECT_ID oidItem;
    OBJECT_ID oidPossessor;
    CGameObject* pObject;
    CGameObject* pPossessor;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    oidPossessor = CGameObjectArray::INVALIDOBJID;
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidItem, &pObject) == CGameObjectArray::SUCCESS &&
        pObject->AsSWSItem() != NULL)
    {
        oidPossessor = pObject->AsSWSItem()->m_oidPossessor;
    }
    pPossessor = g_pAppManager->GetServerExoApp()->GetGameObject(oidPossessor);
    if (pPossessor != NULL && pPossessor->AsSWSItem() != NULL)
    {
        oidPossessor = pPossessor->AsSWSItem()->m_oidPossessor;
    }
    return g_pVirtualMachine->StackPushObject(oidPossessor)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A680  Xbox 0x0025F700
int CSWVirtualMachineCommands::ExecuteCommandGetJournalQuestExperience(
    int nCommand, int nArgs)
{

    CExoString sPlotID;
    unsigned long nXP = 0;
    BOOL bSuccess = TRUE;
    if (!g_pVirtualMachine->StackPopString(&sPlotID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CResGFF* pJournal = new CResGFF(RESTYPE_JRL, "JRL ", "Global");
    if (pJournal->m_bLoaded)
    {
        CResStruct cTopLevel;
        CResList lstCategories;
        CResStruct cCategory;
        pJournal->GetTopLevelStruct(&cTopLevel);
        pJournal->GetList(&lstCategories, &cTopLevel, "Categories");
        int nCategories = pJournal->GetListCount(&lstCategories);
        for (int nCategory = 0; nCategory < nCategories; nCategory++)
        {
            pJournal->GetListElement(&cCategory, &lstCategories, nCategory);
            if (pJournal->ReadFieldCExoString(
                    &cCategory, "Tag", bSuccess) == sPlotID)
            {
                nXP = pJournal->ReadFieldDWORD(&cCategory, "XP", bSuccess);
                break;
            }
        }
        delete pJournal;
    }
    if (!g_pVirtualMachine->StackPushInteger(nXP))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053A880  Xbox 0x0025F930
int CSWVirtualMachineCommands::ExecuteCommandGetLastAttacker(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidObject = OBJECT_INVALID;
    OBJECT_ID oidAttacker;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    oidAttacker = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        oidAttacker = pObject->AsSWSObject()->m_oidLastAttacker;
    }
    return g_pVirtualMachine->StackPushObject(oidAttacker) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A900  Xbox 0x0025F9B0
int CSWVirtualMachineCommands::ExecuteCommandGetLastHostileTarget(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidResult = OBJECT_INVALID;
    oidCreature = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        oidResult = pCreature->m_oidLastHostileTarget;
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A970  Xbox 0x0025FA20
int CSWVirtualMachineCommands::ExecuteCommandGetLastAttackAction(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidCreature;
    int nResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nResult = pCreature->m_nLastAttackAction;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053A9E0  Xbox 0x0025FA90
int CSWVirtualMachineCommands::ExecuteCommandGetLastAttackMode(int nCommand,
                                                               int nArgs)
{
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;
    int nAttackMode;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    nAttackMode = OBJECT_INVALID;
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        if (pCreature->m_bCombatState)
        {
            switch (pCreature->m_nAttackMode)
            {
            case SWSOBJECT_COMBAT_MODE_PARRY:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_PARRY;
                break;
            case SWSOBJECT_COMBAT_MODE_POWER_ATTACK:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_POWER_ATTACK;
                break;
            case SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_IMPROVED_POWER_ATTACK;
                break;
            case SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_FLURRY_OF_BLOWS;
                break;
            case SWSOBJECT_COMBAT_MODE_RAPID_SHOT:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_RAPID_SHOT;
                break;
            default:
                nAttackMode = SWSOBJECT_SCRIPT_COMBAT_MODE_INVALID;
                break;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nAttackMode)
        ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AAD0  Xbox 0x0025FB80
int CSWVirtualMachineCommands::ExecuteCommandGetLastAttackResult(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidCreature;
    int nResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nResult = pCreature->m_nLastAttackResult;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AB40  Xbox 0x0025FBF0
int CSWVirtualMachineCommands::ExecuteCommandGetWasForcePowerSuccessful(
    int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    bResult = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        bResult = pCreature->m_nLastForcePowerSuccessful;
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053ABB0  Xbox 0x0025FC60
int CSWVirtualMachineCommands::ExecuteCommandGetLastAttackType(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;
    int nAttackType;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    nAttackType = SWSOBJECT_SCRIPT_ATTACK_NONE;
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        if (pCreature->m_bCombatState)
        {
            switch (pCreature->m_nAttackType)
            {
            case SWSOBJECT_COMBAT_ATTACK_MELEE:
                nAttackType = SWSOBJECT_SCRIPT_ATTACK_MELEE;
                break;
            case SWSOBJECT_COMBAT_ATTACK_RANGED:
                nAttackType = SWSOBJECT_SCRIPT_ATTACK_RANGED;
                break;
            default:
                nAttackType = SWSOBJECT_SCRIPT_ATTACK_NONE;
                break;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nAttackType)
        ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AC60  Xbox 0x0025FD10
int CSWVirtualMachineCommands::ExecuteCommandGetLastClosedBy(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    OBJECT_ID oidClosedBy;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    oidClosedBy = OBJECT_INVALID;
    if (pObject != NULL)
    {
        if (pObject->AsSWSPlaceable() != NULL)
        {
            oidClosedBy = pObject->AsSWSPlaceable()->m_oidLastClosedBy;
        }
        else if (pObject->AsSWSDoor() != NULL)
        {
            oidClosedBy = pObject->AsSWSDoor()->m_oidLastCloser;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidClosedBy) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053ACD0  Xbox 0x0025FD80
int CSWVirtualMachineCommands::ExecuteCommandGetLastCombatFeatUsed(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID oidCreature;
    int nFeat;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    nFeat = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nFeat = pCreature->m_nLastCombatFeatUsed;
    }
    return g_pVirtualMachine->StackPushInteger(nFeat) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AD40  Xbox 0x0025FDF0
int CSWVirtualMachineCommands::ExecuteCommandGetLastDamager(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidDamager;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;

    oidDamager = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
    }
    if (pSWSObject != NULL)
    {
        oidDamager = pSWSObject->m_oidLastDamager;
    }
    return g_pVirtualMachine->StackPushObject(oidDamager) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053ADB0  Xbox 0x0025FE60
int CSWVirtualMachineCommands::ExecuteCommandGetLastDisarmed(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidDisarmer;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    oidDisarmer = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
    }
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            oidDisarmer = pObject->AsSWSPlaceable()->m_oidLastDisarmedBy;
        }
        else if (pObject->m_nObjectType == SW_OBJECT_TYPE_TRIGGER)
        {
            oidDisarmer = pObject->AsSWSTrigger()->m_oidLastDisarmedBy;
        }
        else if (pObject->m_nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            oidDisarmer = pObject->AsSWSDoor()->m_oidLastDisarmedBy;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidDisarmer)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AE50  Xbox 0x0025FF00
int CSWVirtualMachineCommands::ExecuteCommandGetLastDisturbed(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidDisturber;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    oidDisturber = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
    }
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            oidDisturber = pObject->AsSWSCreature()->m_oidLastDisturbed;
        }
        else if (pObject->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            oidDisturber = pObject->AsSWSPlaceable()->m_oidLastDisturbed;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidDisturber)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AED0  Xbox 0x0025FF80
int CSWVirtualMachineCommands::ExecuteCommandGetLastForcePowerUsed(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID oidCreature;
    int nPower;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    nPower = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nPower = pCreature->m_nLastForcePowerUsed;
    }
    return g_pVirtualMachine->StackPushInteger(nPower) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053AF40  Xbox 0x0025FFF0
int CSWVirtualMachineCommands::ExecuteCommandGetLastHostileActor(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidVictim;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;
    CGameObject* pActor;
    CSWSCreature* pCreature;

    oidResult = OBJECT_INVALID;
    oidVictim = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidVictim))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidVictim);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
        if (pObject != NULL)
        {
            if (pObject->m_bPlotObject == TRUE)
            {
                if (pObject->m_oidLastHostileActor != OBJECT_INVALID)
                {
                    pObject->SetLastHostileActor(OBJECT_INVALID, TRUE);
                }
                oidResult = OBJECT_INVALID;
            }
            else
            {
                oidResult = pObject->m_oidLastHostileActor;
                pActor = g_pAppManager->GetServerExoApp()->GetGameObject(oidResult);
                if (pActor != NULL)
                {
                    if (pActor->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
                    {
                        oidResult = pActor->AsSWSAreaOfEffectObject()->m_oidCreator;
                        pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidResult);
                    }
                    else if (pActor->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                    {
                        pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidResult);
                    }
                    else
                    {
                        pCreature = NULL;
                    }
                    if (pCreature == NULL ||
                        pCreature->GetDead() == TRUE ||
                        pCreature->GetIsPCDying() == TRUE ||
                        pCreature->GetDeadTemp())
                    {
                        pObject->SetLastHostileActor(OBJECT_INVALID, TRUE);
                        oidResult = OBJECT_INVALID;
                    }
                }
                else
                {
                    pObject->SetLastHostileActor(OBJECT_INVALID, TRUE);
                    oidResult = OBJECT_INVALID;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B080  Xbox 0x00260130
int CSWVirtualMachineCommands::ExecuteCommandGetLastKiller(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidKiller;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;

    oidKiller = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
        if (pSWSObject != NULL)
        {
            oidKiller = pSWSObject->m_oidLastKiller;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidKiller) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B0E0  Xbox 0x00260190
int CSWVirtualMachineCommands::ExecuteCommandGetLastLocked(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidLocker = OBJECT_INVALID;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
    }
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            oidLocker = pObject->AsSWSDoor()->m_oidLastLockedBy;
        }
        else if (pObject->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            oidLocker = pObject->AsSWSPlaceable()->m_oidLastLockedBy;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidLocker)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B170  Xbox 0x00260220
int CSWVirtualMachineCommands::ExecuteCommandGetLastOpenedBy(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    OBJECT_ID oidOpener;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    oidOpener = OBJECT_INVALID;
    if (pObject != NULL)
    {
        if (pObject->AsSWSPlaceable() != NULL)
        {
            oidOpener = pObject->AsSWSPlaceable()->m_oidLastOpenedBy;
        }
        else if (pObject->AsSWSDoor() != NULL)
        {
            oidOpener = pObject->AsSWSDoor()->m_oidLastOpener;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidOpener) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B1E0  Xbox 0x00260290
int CSWVirtualMachineCommands::ExecuteCommandGetLastPazaakResult(int nCommand,
                                                                 int nArgs)
{
    int nResult = 0;
    int nWager = 0;

    g_pAppManager->GetClientExoApp()->GetPazaakResults(&nResult, &nWager);
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B230  Xbox 0x002602E0
int CSWVirtualMachineCommands::ExecuteCommandGetLastPerceived(int nCommand,
                                                               int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    OBJECT_ID oidPerceived;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    (pServerExoApp->GetObjectArray())
        ->GetGameObject(m_oidObject, &pObject);
    oidPerceived = CGameObjectArray::INVALIDOBJID;
    if (pObject->AsSWSCreature() != NULL)
    {
        oidPerceived =
            pObject->AsSWSCreature()->m_oidLastPerception;
    }
    return g_pVirtualMachine->StackPushObject(oidPerceived) ? 0
                                                                     : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B2A0  Xbox 0x00260350
int CSWVirtualMachineCommands::ExecuteCommandGetLastPerception(int nCommand,
                                                              int nArgs)
{
    BOOL bResult = FALSE;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;

    if (nCommand == COMMAND_GET_LAST_PERCEPTION_HEARD)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL)
        {
            bResult = pGameObject->AsSWSCreature()->m_bLastPerceptionHeard;
        }
    }
    else if (nCommand == COMMAND_GET_LAST_PERCEPTION_INAUDIBLE)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL)
        {
            bResult = pGameObject->AsSWSCreature()->m_bLastPerceptionInaudible;
        }
    }
    else if (nCommand == COMMAND_GET_LAST_PERCEPTION_SEEN)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL)
        {
            bResult = pGameObject->AsSWSCreature()->m_bLastPerceptionSeen;
        }
    }
    else if (nCommand == COMMAND_GET_LAST_PERCEPTION_VANISHED)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL)
        {
            bResult = pGameObject->AsSWSCreature()->m_bLastPerceptionVanished;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0
                                                           : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B410  Xbox 0x002604C0
int CSWVirtualMachineCommands::ExecuteCommandGetLastSpeaker(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidSpeaker = OBJECT_INVALID;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                        &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->AsSWSCreature() != NULL)
    {
        oidSpeaker =
            pObject->AsSWSCreature()->m_oidLastSpeaker;
    }
    return g_pVirtualMachine->StackPushObject(oidSpeaker) ? 0
                                                                    : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B480  Xbox 0x00260530
int CSWVirtualMachineCommands::ExecuteCommandGetLastMineDetected(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidCreature;
    OBJECT_ID oidMine;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    oidMine = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        oidMine = pCreature->m_oidLastMineDetected;
    }
    return g_pVirtualMachine->StackPushObject(oidMine) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B4E0  Xbox 0x00260590
int CSWVirtualMachineCommands::ExecuteCommandGetLastUnlocked(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidUnlocker = OBJECT_INVALID;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
    }
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            oidUnlocker = pObject->AsSWSDoor()->m_oidLastUnlockedBy;
        }
        else if (pObject->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            oidUnlocker = pObject->AsSWSPlaceable()->m_oidLastUnlockedBy;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidUnlocker)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B570  Xbox 0x00260620
int CSWVirtualMachineCommands::ExecuteCommandGetLastUsedBy(int nCommand,
                                                           int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    OBJECT_ID oidLastUser;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    oidLastUser = OBJECT_INVALID;
    if (pObject->AsSWSPlaceable() != NULL)
    {
        oidLastUser = pObject->AsSWSPlaceable()->m_oidLastUsedBy;
    }
    else if (pObject->AsSWSDoor() != NULL)
    {
        oidLastUser = pObject->AsSWSDoor()->m_oidLastOpener;
    }
    return g_pVirtualMachine->StackPushObject(oidLastUser) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B5E0  Xbox 0x00260690
int CSWVirtualMachineCommands::ExecuteCommandGetLastWeaponUsed(int nCommand,
                                                               int nArgs)
{
    OBJECT_ID oidCreature;
    OBJECT_ID oidWeapon;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    oidWeapon = OBJECT_INVALID;
    if (pCreature != NULL)
    {
        oidWeapon = pCreature->m_oidLastWeaponAttackedWith;
    }
    return g_pVirtualMachine->StackPushObject(oidWeapon) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B640  Xbox 0x002606F0
int CSWVirtualMachineCommands::ExecuteCommandGetLeavingObject(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidLeaving = CGameObjectArray::INVALIDOBJID;
    CGameObject* pGameObject;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
        {
            switch (pGameObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_TRIGGER:
            {
                CSWSTrigger* pTrigger = pGameObject->AsSWSTrigger();
                if (pTrigger != NULL)
                    oidLeaving = pTrigger->m_oidLastLeft;
                break;
            }
            case SW_OBJECT_TYPE_AREA_OF_EFFECT:
            {
                CSWSAreaOfEffectObject* pAreaOfEffect =
                    pGameObject->AsSWSAreaOfEffectObject();
                if (pAreaOfEffect != NULL)
                    oidLeaving = pAreaOfEffect->m_oidLastLeft;
                break;
            }
            case SW_OBJECT_TYPE_MODULE:
            {
                CSWSModule* pModule = pGameObject->AsSWSModule();
                if (pModule != NULL)
                    oidLeaving = pModule->m_oidClientLeave;
                break;
            }
            case SW_OBJECT_TYPE_AREA:
            {
                CSWSArea* pArea = pGameObject->AsSWSArea();
                if (pArea != NULL)
                    oidLeaving = pArea->m_oidExitingObject;
                break;
            }
            case SW_OBJECT_TYPE_ENCOUNTER:
            {
                CSWSEncounter* pEncounter = pGameObject->AsSWSEncounter();
                if (pEncounter != NULL)
                    oidLeaving = pEncounter->m_oidLastLeft;
                break;
            }
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidLeaving) ?
        0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B730  Xbox 0x002607E0
int CSWVirtualMachineCommands::ExecuteCommandGetLoadFromSaveGame(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;
    BOOL bResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    bResult = pServerExoApp->GetLoadFromSaveGame();
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053B760  Xbox 0x00260810
int CSWVirtualMachineCommands::ExecuteCommandGetLocalValue(int nCommand,
                                                          int nArgs)
{
    int nResult = 0;
    OBJECT_ID oidObject;
    int nIndex;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nIndex))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }

        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CGameObject* pGameObject = pServerExoApp->GetGameObject(oidObject);
        if (pGameObject != NULL)
        {
            CSWVarTable* pVarTable;
            int nObjectType = pGameObject->m_nObjectType;
            if (nObjectType == CGameObject::OBJECT_TYPE_AREA)
            {
                pVarTable = &pGameObject->AsSWSArea()->m_lVarTable;
            }
            else if (nObjectType == CGameObject::OBJECT_TYPE_MODULE)
            {
                pVarTable = &pGameObject->AsSWSModule()->m_lVarTable;
            }
            else
            {
                pVarTable = &((CSWSObject*)pGameObject)->m_lVarTable;
            }
            if (pVarTable != NULL)
            {
                switch (nCommand)
                {
                case COMMAND_GET_LOCAL_BOOLEAN:
                    nResult = pVarTable->GetLocalBoolean(nIndex);
                    break;
                case COMMAND_GET_LOCAL_NUMBER:
                    nResult = pVarTable->GetLocalNumber(nIndex);
                    break;
                }
            }
        }
        return g_pVirtualMachine->StackPushInteger(nResult)
                   ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x0053B840  Xbox 0x002608F0
int CSWVirtualMachineCommands::ExecuteCommandGetLocation(int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    CGameObject* pObject;
    CScriptLocation lLocation;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        lLocation = ((CSWSObject*)pObject)->GetScriptLocation();
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                   &lLocation))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053B960  Xbox 0x00260A20
int CSWVirtualMachineCommands::ExecuteCommandGetLocked(int nCommand, int nArgs)
{
    BOOL bLocked = FALSE;
    OBJECT_ID oidTarget;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) == CGameObjectArray::SUCCESS)
    {
        if (pObject->AsSWSDoor() != NULL)
        {
            bLocked = pObject->AsSWSDoor()->m_bLocked;
        }
        else if (pObject->AsSWSPlaceable() != NULL)
        {
            bLocked = pObject->AsSWSPlaceable()->m_bLocked;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bLocked)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BA10  Xbox 0x00260AD0
int CSWVirtualMachineCommands::ExecuteCommandGetLockInfo(int nCommand, int nArgs)
{

    OBJECT_ID oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidTarget);
    if (nCommand == COMMAND_GET_LOCK_KEY_REQUIRED)
    {
        BOOL bKeyRequired = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bKeyRequired = pGameObject->AsSWSDoor()->m_bKeyRequired;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bKeyRequired = pGameObject->AsSWSPlaceable()->m_bKeyRequired;
        }
        if (!g_pVirtualMachine->StackPushInteger(bKeyRequired))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_LOCK_KEY_TAG)
    {
        CExoString* psKeyName = NULL;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                psKeyName = &pGameObject->AsSWSDoor()->m_sKeyName;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                psKeyName = &pGameObject->AsSWSPlaceable()->m_sKeyName;
        }
        if (psKeyName == NULL)
        {
            if (!g_pVirtualMachine->StackPushString(""))
                return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            if (!g_pVirtualMachine->StackPushString(*psKeyName))
                return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommand == COMMAND_GET_LOCK_LOCKABLE)
    {
        BOOL bLockable = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bLockable = pGameObject->AsSWSDoor()->m_bLockable;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bLockable = pGameObject->AsSWSPlaceable()->m_bLockable;
        }
        if (!g_pVirtualMachine->StackPushInteger(bLockable))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_LOCK_UNLOCK_DC)
    {
        int nUnlockDC = 0;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nUnlockDC = pGameObject->AsSWSDoor()->m_nOpenLockDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nUnlockDC = pGameObject->AsSWSPlaceable()->m_nOpenLockDC;
        }
        if (!g_pVirtualMachine->StackPushInteger(nUnlockDC))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_LOCK_LOCK_DC)
    {
        int nLockDC = 0;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nLockDC = pGameObject->AsSWSDoor()->m_nCloseLockDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nLockDC = pGameObject->AsSWSPlaceable()->m_nCloseLockDC;
        }
        if (!g_pVirtualMachine->StackPushInteger(nLockDC))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053BCC0  Xbox 0x00260D80
int CSWVirtualMachineCommands::ExecuteCommandGetMatchedStringsCount(
    int nCommand, int nArgs)
{
    int nResult;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    nResult = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((unsigned char)(CGameObjectArray*)pServerExoApp->GetObjectArray()
                ->GetGameObject(m_oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        nResult = pObject->m_aExpressionStrings.num;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BD20  Xbox 0x00260DE0
int CSWVirtualMachineCommands::ExecuteCommandGetMatchedStringsNum(int nCommand,
                                                                   int nArgs)
{
    int nMatchedPos;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    nMatchedPos = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            m_oidObject, (CGameObject**)&pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
    nMatchedPos = pObject->m_nMatchedPos;
    }
    return g_pVirtualMachine->StackPushInteger(nMatchedPos) ? 0 :
                                                                        VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BD80  Xbox 0x00260E40
int CSWVirtualMachineCommands::ExecuteCommandGetMetaMagicFeat(int nCommand,
                                                              int nArgs)
{
    unsigned char nMetaType;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSObject* pSWSObject;

    nMetaType = -1;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
    }
    else
    {
    }
    if (pSWSObject != NULL)
    {
        nMetaType = pSWSObject->m_nLastSpellCastMetaType;
    }
    return g_pVirtualMachine->StackPushInteger(nMetaType) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BDF0  Xbox 0x00260EB0
int CSWVirtualMachineCommands::ExecuteCommandGetModule(int nCommand, int nArgs)
{
    OBJECT_ID oidModule;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    oidModule = OBJECT_INVALID;
    if (g_pAppManager != NULL)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp != NULL)
        {
            pModule = pServerExoApp->GetModule();
            if (pModule != NULL)
            {
                oidModule = pModule->GetId();
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidModule) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BE30  Xbox 0x00260EF0
int CSWVirtualMachineCommands::ExecuteCommandGetModuleItemStuff(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidResult;
    CSWSModule* pModule;

    oidResult = OBJECT_INVALID;
    pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_GET_MODULE_ITEM_ACQUIRED:
            oidResult = pModule->m_oidAcquiredItem;
            break;
        case COMMAND_GET_MODULE_ITEM_ACQUIRED_FROM:
            oidResult = pModule->m_oidItemAcquirer;
            break;
        case COMMAND_GET_MODULE_ITEM_LOST:
            oidResult = pModule->m_oidUnacquiredItem;
            break;
        case COMMAND_GET_MODULE_ITEM_LOST_BY:
            oidResult = pModule->m_oidItemUnacquirer;
            break;
        }
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053BEC0  Xbox 0x00260F80
int CSWVirtualMachineCommands::ExecuteCommandGetModuleName(int nCommand, int nArgs)
{

    CExoString sResult;

    switch (nCommand)
    {
    case COMMAND_GET_MODULE_NAME:
        {
            CExoLocString lsName(g_pAppManager->GetServerExoApp()->GetModule()->m_lsName);
            int nLanguage = g_pAppManager->GetServerExoApp()->GetModuleLanguage();
            lsName.GetStringLoc(nLanguage,
                                &sResult, 0);
        }
        break;
    case COMMAND_GET_MODULE_FILE_NAME:
        {
            sResult = g_pAppManager->GetServerExoApp()->GetModule()->m_sModuleResourceName;
            int nSeparator = sResult.Find(':');
            if (nSeparator != -1)
            {
                sResult = sResult.Right(sResult.GetLength() - nSeparator - 1);
            }
        }
        break;
    }

    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053C010  Xbox 0x002610D0
int CSWVirtualMachineCommands::ExecuteCommandGetMovementRate(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidCreature;
    int nMovementRate;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    nMovementRate = 0;
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
        if (pStats != NULL)
        {
            nMovementRate = pStats->m_nMovementRate;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nMovementRate) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C080  Xbox 0x00261140
int CSWVirtualMachineCommands::ExecuteCommandGetName(int nCommand, int nArgs)
{

    CExoString sName;
    OBJECT_ID oidObject;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidObject, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        if (pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
        {
            CSWSMessage::GetLocStringServer(
                (unsigned long)-1, pObject->AsSWSObject()->GetFirstName(),
                pObject->AsSWSObject()->GetLastName(), sName, 0);
        }
    }

    if (!g_pVirtualMachine->StackPushString(sName))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053C1B0  Xbox 0x00261270
int CSWVirtualMachineCommands::ExecuteCommandGetNightTrack(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidArea;
    int nTrack;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;

    nTrack = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea != NULL)
    {
        nTrack = pArea->m_pAmbientSound->m_nMusicNightTrack;
    }
    return g_pVirtualMachine->StackPushInteger(nTrack) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C220  Xbox 0x002612E0
int CSWVirtualMachineCommands::ExecuteCommandGetNumStackedItems(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;
    int nStackSize;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nStackSize = pItem->m_nStackSize;
    }
    else
    {
        nStackSize = -1;
    }
    return g_pVirtualMachine->StackPushInteger(nStackSize) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C280  Xbox 0x00261340
int CSWVirtualMachineCommands::ExecuteCommandGetObjectByTag(int nCommand,
                                                          int nArgs)
{

    CExoString sTag;
    int nNth;
    OBJECT_ID oidObject;

    if (!g_pVirtualMachine->StackPopString(&sTag) ||
        !g_pVirtualMachine->StackPopInteger(&nNth))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp;
    oidObject = (pServerExoApp = g_pAppManager->GetServerExoApp())->GetModule()
                    ->FindObjectByTagOrdinal(sTag.LowerCase(),
                                             (unsigned long)nNth);
    if (!g_pVirtualMachine->StackPushObject(oidObject))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053C390  Xbox 0x00261450
int CSWVirtualMachineCommands::ExecuteCommandGetObjectInArea(int nCommand,
                                                           int nArgs)
{

    OBJECT_ID oidArea;
    CGameObject* pGameObject;
    int nObjectFilter;
    CSWSArea* pArea = NULL;
    CExoString sString;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    OBJECT_ID oidObject = CGameObjectArray::INVALIDOBJID;

    if (nArgs >= 1)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidArea))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (pObjectArray->GetGameObject(oidArea, &pGameObject) ==
                CGameObjectArray::SUCCESS && pGameObject != NULL)
        {
            pArea = pGameObject->AsSWSArea();
        }
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nObjectFilter))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        nObjectFilter = OBJECT_TYPE_ALL;
    }

    if (pArea == NULL)
    {
        if (pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
                CGameObjectArray::SUCCESS && pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            {
                pArea = ((CSWSObject*)pGameObject)->GetArea();
            }
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
            {
                pArea = pGameObject->AsSWSArea();
            }
        }
    }

    if (pArea != NULL)
    {
        if (nCommand == COMMAND_GET_FIRST_OBJECT_IN_AREA)
        {
            if (!pArea->GetFirstObjectInArea(oidObject))
            {
                oidObject = CGameObjectArray::INVALIDOBJID;
            }
        }
        else
        {
            if (!pArea->GetNextObjectInArea(oidObject))
            {
                oidObject = CGameObjectArray::INVALIDOBJID;
            }
        }

        CGameObject* pAreaObject;
        while (pObjectArray->GetGameObject(oidObject, &pAreaObject) ==
               CGameObjectArray::SUCCESS)
        {
            int nObjectType = pAreaObject->m_nObjectType;
            if (nObjectType == 0 ||
                ((nObjectFilter & OBJECT_TYPE_CREATURE) &&
                 nObjectType == SW_OBJECT_TYPE_CREATURE) ||
                ((nObjectFilter & OBJECT_TYPE_ITEM) &&
                 nObjectType == SW_OBJECT_TYPE_ITEM) ||
                ((nObjectFilter & OBJECT_TYPE_TRIGGER) &&
                 nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
                ((nObjectFilter & OBJECT_TYPE_DOOR) &&
                 nObjectType == SW_OBJECT_TYPE_DOOR) ||
                ((nObjectFilter & OBJECT_TYPE_AREA_OF_EFFECT) &&
                 nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||

                ((nObjectFilter & OBJECT_TYPE_WAYPOINT) && nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
                ((nObjectFilter & OBJECT_TYPE_PLACEABLE) &&
                 nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
                ((nObjectFilter & OBJECT_TYPE_STORE) && nObjectType == SW_OBJECT_TYPE_STORE) ||
                ((nObjectFilter & OBJECT_TYPE_ENCOUNTER) &&
                 nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
                ((nObjectFilter & OBJECT_TYPE_SOUND) && nObjectType == SW_OBJECT_TYPE_SOUND))
            {
                break;
            }
            if (!pArea->GetNextObjectInArea(oidObject))
            {
                oidObject = CGameObjectArray::INVALIDOBJID;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidObject))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053C610  Xbox 0x002616F0
int CSWVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommand,
                                                           int nArgs)
{
    int nResult;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    unsigned char nObjectType;

    nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(oidTarget, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        nObjectType = pObject->m_nObjectType;
        if (nObjectType > (unsigned char)CGameObject::OBJECT_TYPE_AREA)
        {
            switch (nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                nResult = OBJECT_TYPE_CREATURE;
                break;
            case SW_OBJECT_TYPE_ITEM:
                nResult = OBJECT_TYPE_ITEM;
                break;
            case SW_OBJECT_TYPE_TRIGGER:
                nResult = OBJECT_TYPE_TRIGGER;
                break;
            case SW_OBJECT_TYPE_DOOR:
                nResult = OBJECT_TYPE_DOOR;
                break;
            case SW_OBJECT_TYPE_AREA_OF_EFFECT:
                nResult = OBJECT_TYPE_AREA_OF_EFFECT;
                break;
            case SW_OBJECT_TYPE_WAYPOINT:
                nResult = OBJECT_TYPE_WAYPOINT;
                break;
            case SW_OBJECT_TYPE_PLACEABLE:
                nResult = OBJECT_TYPE_PLACEABLE;
                break;
            case SW_OBJECT_TYPE_STORE:
                nResult = OBJECT_TYPE_STORE;
                break;
            case SW_OBJECT_TYPE_ENCOUNTER:
                nResult = OBJECT_TYPE_ENCOUNTER;
                break;
            case SW_OBJECT_TYPE_SOUND:
                nResult = OBJECT_TYPE_SOUND;
                break;
            default:
                nResult = OBJECT_TYPE_INVALID;
                break;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C720  Xbox 0x00261800
int CSWVirtualMachineCommands::ExecuteCommandGetObjectValid(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    BOOL bValid;

    bValid = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        bValid = TRUE;
    }
    return g_pVirtualMachine->StackPushInteger(bValid) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C780  Xbox 0x00261860
int CSWVirtualMachineCommands::ExecuteCommandGetObjectVisibility(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidTarget;
    OBJECT_ID oidSource;
    CGameObject* pSource;
    CSWVisibilityNode* pNode;
    BOOL bResult = FALSE;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidSource))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidSource,
            &pSource) == CGameObjectArray::SUCCESS &&
        pSource->AsSWSCreature() != NULL)
    {
        if (nCommand == COMMAND_GET_OBJECT_SEEN)
        {
            pNode = pSource->AsSWSCreature()->GetVisibleListElement(oidTarget);
            if (pNode != NULL)
            {
                bResult = pNode->m_bSeen;
            }
        }
        else if (nCommand == COMMAND_GET_OBJECT_HEARD)
        {
            pNode = pSource->AsSWSCreature()->GetVisibleListElement(oidTarget);
            if (pNode != NULL)
            {
                bResult = pNode->m_bHeard;
            }
        }
    }

    if (g_pVirtualMachine->StackPushInteger(bResult))
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C870  Xbox 0x00261950
int CSWVirtualMachineCommands::ExecuteCommandGetPartyMemberByIndex(int nCommand,
                                                                   int nArgs)
{
    int nIndex;
    OBJECT_ID oidResult;
    CClientExoApp* pClientExoApp;
    CSWCCreature* pCharacter;

    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    oidResult = OBJECT_INVALID;
    pCharacter = pClientExoApp->GetSWParty()->GetCharacter(nIndex);
    if (pCharacter != NULL)
    {
        oidResult = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
            pCharacter->GetId());
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C8F0  Xbox 0x002619D0
int CSWVirtualMachineCommands::ExecuteCommandGetPartyMemberCount(int nCommand,
                                                                 int nArgs)
{
    int nPartyMembers;

    nPartyMembers = g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters;
    return g_pVirtualMachine->StackPushInteger(nPartyMembers) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C920  Xbox 0x00261A00
int CSWVirtualMachineCommands::ExecuteCommandGetPC(int nCommand, int nArgs)
{
    OBJECT_ID oidPC;

    oidPC = CGameObjectArray::INVALIDOBJID;
    if (nCommand == COMMAND_GET_FIRST_PC)
    {
        oidPC = g_pAppManager->GetServerExoApp()->GetFirstPCObject();
    }
    else if (nCommand == COMMAND_GET_NEXT_PC)
    {
        oidPC = g_pAppManager->GetServerExoApp()->GetNextPCObject();
    }
    return g_pVirtualMachine->StackPushObject(oidPC) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C980  Xbox 0x00261A60
int CSWVirtualMachineCommands::ExecuteCommandGetPCLevellingUp(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidPC;
    CSWSModule* pModule;

    oidPC = OBJECT_INVALID;
    pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        oidPC = pModule->m_oidLevelingPlayer;
    }
    return g_pVirtualMachine->StackPushObject(oidPC) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053C9C0  Xbox 0x00261AA0
int CSWVirtualMachineCommands::ExecuteCommandGetPCSpeaker(int nCommand,
                                                          int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSPlayer* pPlayer;
    OBJECT_ID oidSpeaker;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlayer = pServerExoApp->GetClientObjectByObjectId(oidResult);
    oidSpeaker = pPlayer->m_oidPCObject;
    return g_pVirtualMachine->StackPushObject(oidSpeaker) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CA00  Xbox 0x00261AE0
int CSWVirtualMachineCommands::ExecuteCommandGetPlaceableIllumination(
    int nCommand, int nArgs)
{
    OBJECT_ID oidPlaceable;
    BOOL bIlluminated;
    CServerExoApp* pServerExoApp;
    CSWSPlaceable* pPlaceable;

    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bIlluminated = FALSE;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlaceable =
        pServerExoApp->GetPlaceableByGameObjectID(oidPlaceable);
    if (pPlaceable != NULL)
    {
        bIlluminated = pPlaceable->GetLightIsOn();
    }
    return g_pVirtualMachine->StackPushInteger(bIlluminated) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CA60  Xbox 0x00261B40
int CSWVirtualMachineCommands::ExecuteCommandGetPlotFlag(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bPlot = FALSE;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        if (pObject->AsSWSObject()->m_bPlotObject)
        {
            bPlot = TRUE;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bPlot) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CAE0  Xbox 0x00261BC0
int CSWVirtualMachineCommands::ExecuteCommandGetPosition(int nCommand, int nArgs)
{
    OBJECT_ID oidTarget;
    CGameObject* pObject;
    Vector vPosition;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidTarget, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        vPosition = ((CSWSObject*)pObject)->m_vPosition;
    }
    return g_pVirtualMachine->StackPushVector(vPosition) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CBA0  Xbox 0x00261C80
int CSWVirtualMachineCommands::ExecuteCommandGetRacialType(int nCommand,
                                                          int nArgs)
{
    int nRace = 0;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(oidCreature, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        if (pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            nRace = pObject->AsSWSCreature()->m_pStats->m_nRace;
        }
        else
        {
            nRace = 0;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nRace)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CC30  Xbox 0x00261D10
int CSWVirtualMachineCommands::ExecuteCommandGetReflexAdjustedDamage(
    int nCommand, int nArgs)
{

    int nDamage;
    OBJECT_ID oidTarget;
    int nDC;
    int nSaveType;
    OBJECT_ID oidSaveVersus;

    if (nArgs == 4)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&nDamage))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&nSaveType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopObject(&oidSaveVersus))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        if (!g_pVirtualMachine->StackPopInteger(&nDamage))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopObject(&oidTarget))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&nDC))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&nSaveType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopObject(&oidSaveVersus))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL &&
        pCreature->SavingThrowRoll(CSWSCreature::SAVING_THROW_REFLEX,
                                  nDC, nSaveType, oidSaveVersus))
    {
        nDamage /= 2;
        CGameEffect* pEffect = new CGameEffect;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pEffect->SetCreator(oidSaveVersus);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;

        pEffect->SetInteger(0, 4000);
        pCreature->ApplyEffect(pEffect);
    }
    if (!g_pVirtualMachine->StackPushInteger(nDamage))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053CE10  Xbox 0x00261EF0
int CSWVirtualMachineCommands::ExecuteCommandGetReflexSavingThrow(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    int nSavingThrow;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidTarget);
    nSavingThrow = 0;
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    nSavingThrow = pStats->GetReflexSavingThrow();
                }
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            if (pDoor != NULL)
            {
                nSavingThrow = pDoor->m_nReflexSave;
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            if (pPlaceable != NULL)
            {
                nSavingThrow = pPlaceable->m_nReflexSave;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nSavingThrow)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053CED0  Xbox 0x00261FB0
int CSWVirtualMachineCommands::ExecuteCommandGetReputation(int nCommand,
                                                           int nArgs)
{
    int nResult;
    OBJECT_ID oidSource;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    nResult = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidSource))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(oidTarget, &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            nResult = (pObject->AsSWSObject())
                          ->GetReputation(oidSource, FALSE);
        }
        return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
}
// PC 0x0053CF70  Xbox 0x00262050
int CSWVirtualMachineCommands::ExecuteCommandGetRestrictMode(int nCommand,
                                                             int nArgs)
{
    int nRestrict = 0;
    OBJECT_ID oidCreature = OBJECT_INVALID;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL && pCreature->m_bInParty)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetModule() != NULL)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetModule()->GetArea() != NULL)
            {
                pServerExoApp = g_pAppManager->GetServerExoApp();
                nRestrict = pServerExoApp->GetModule()->GetArea()
                               ->m_nPlayerRestrictMode;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nRestrict)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D020  Xbox 0x00262190
int CSWVirtualMachineCommands::ExecuteCommandGetRunScriptVar(int nCommand,
                                                             int nArgs)
{
    return g_pVirtualMachine->StackPushInteger(g_nRunScriptVar) ? 0
                                                                     : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D050  Xbox 0x002621C0
int CSWVirtualMachineCommands::ExecuteCommandGetSkillRank(int nCommand, int nArgs)
{
    int nSkill;
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    int nResult;

    if (!g_pVirtualMachine->StackPopInteger(&nSkill))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    nResult = -1;
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidCreature, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pStats = pCreature->m_pStats;
        nResult = pStats->GetSkillRank(nSkill, NULL);
    }
    if (g_pVirtualMachine->StackPushInteger(nResult))
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D110  Xbox 0x00262280
int CSWVirtualMachineCommands::ExecuteCommandGetSpellCast(int nCommand,
                                                          int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    BOOL bValid;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    bValid = pServerExoApp->GetObjectArray()->GetGameObject(
                 m_oidObject, &pGameObject) == CGameObjectArray::SUCCESS;
    if (nCommand == COMMAND_GET_LAST_SPELL_CASTER)
    {
        OBJECT_ID oidCaster = OBJECT_INVALID;
        if (bValid)
        {
            switch (pGameObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                oidCaster = pGameObject->AsSWSCreature()->m_oidLastSpellCaster;
                break;
            case SW_OBJECT_TYPE_PLACEABLE:
                oidCaster = pGameObject->AsSWSPlaceable()->m_oidLastSpellCaster;
                break;
            case SW_OBJECT_TYPE_DOOR:
                oidCaster = pGameObject->AsSWSDoor()->m_oidLastSpellCaster;
                break;
            }
        }
        if (!g_pVirtualMachine->StackPushObject(oidCaster))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommand == COMMAND_GET_LAST_SPELL)
    {
        int nSpell = -1;
        if (bValid)
        {
            switch (pGameObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                nSpell = pGameObject->AsSWSCreature()->m_nLastSpellCastAtMeId;
                break;
            case SW_OBJECT_TYPE_PLACEABLE:
                nSpell = pGameObject->AsSWSPlaceable()->m_nLastSpellCastAtMeId;
                break;
            case SW_OBJECT_TYPE_DOOR:
                nSpell = pGameObject->AsSWSDoor()->m_nLastSpellCastAtMeId;
                break;
            }
        }
        if (!g_pVirtualMachine->StackPushInteger(nSpell))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommand == COMMAND_GET_LAST_SPELL_HARMFUL)
    {
        BOOL bHarmful = FALSE;
        if (bValid)
        {
            switch (pGameObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                bHarmful = pGameObject->AsSWSCreature()->m_bLastSpellCastAtMeHarmful;
                break;
            case SW_OBJECT_TYPE_PLACEABLE:
                bHarmful = pGameObject->AsSWSPlaceable()->m_bLastSpellCastAtMeHarmful;
                break;
            case SW_OBJECT_TYPE_DOOR:
                bHarmful = pGameObject->AsSWSDoor()->m_bLastSpellCastAtMeHarmful;
                break;
            }
        }
        if (!g_pVirtualMachine->StackPushInteger(bHarmful))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}
// PC 0x0053D250  Xbox 0x002623C0
int CSWVirtualMachineCommands::ExecuteCommandGetSpellCasterItem(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    oidItem = OBJECT_INVALID;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        oidItem = pObject->AsSWSCreature()->m_oidLastSpellCastItem;
    }
    return g_pVirtualMachine->StackPushObject(oidItem) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D2B0  Xbox 0x00262420
int CSWVirtualMachineCommands::ExecuteCommandGetSpellId(int nCommand,
                                                       int nArgs)
{
    CGameObject* pObject;
    int nSpellId = -1;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();

    if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                     &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->AsSWSCreature() != NULL)
    {
        nSpellId = pObject->AsSWSCreature()->m_nLastSpellId;
    }
    return g_pVirtualMachine->StackPushInteger(nSpellId)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D320  Xbox 0x00262490
int CSWVirtualMachineCommands::ExecuteCommandGetSpellSaveDC(int nCommand,
                                                           int nArgs)
{
    CGameObject* pGameObject;
    int nSaveDC = CSWSAreaOfEffectObject::DEFAULT_SPELL_SAVE_DC;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();

    if (pServerExoApp->GetObjectArray()->GetGameObject(
            m_oidObject, &pGameObject) == CGameObjectArray::SUCCESS)
    {
        CSWSCreature* pCreature = NULL;
        int nSpellId = -1;

        if (pGameObject->AsSWSCreature() != NULL)
        {
            pCreature = pGameObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                nSpellId = pCreature->m_nLastSpellId;
            }
        }
        else if (pGameObject->AsSWSAreaOfEffectObject() != NULL)
        {
            OBJECT_ID oidCreator =
                pGameObject->AsSWSAreaOfEffectObject()->m_oidCreator;
            pServerExoApp = g_pAppManager->GetServerExoApp();
            pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreator);
            if (pCreature == NULL)
            {
                nSaveDC = pGameObject->AsSWSAreaOfEffectObject()->m_nSpellSaveDC;
            }
            nSpellId = pGameObject->AsSWSAreaOfEffectObject()->GetEffectSpellId();
        }

        if (pCreature != NULL)
        {
            nSaveDC = pCreature->CalculateSpellSaveDC(nSpellId);
        }
    }
    return g_pVirtualMachine->StackPushInteger(nSaveDC)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D400  Xbox 0x00262570
int CSWVirtualMachineCommands::ExecuteCommandGetSpellTargetLoc(
    int nCommand, int nArgs)
{

    CScriptLocation lTarget;
    CGameObject* pGameObject;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        if (pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
        {
            CSWSObject* pObject = pGameObject->AsSWSObject();
            if (pObject != NULL &&
                (pObject->AsSWSCreature() != NULL ||
                 pObject->AsSWSPlaceable() != NULL))
            {
                lTarget.m_vPosition = pObject->m_vLastSpellTarget;
                lTarget.m_vOrientation = pObject->m_vOrientation;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                   &lTarget))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053D510  Xbox 0x00262680
int CSWVirtualMachineCommands::ExecuteCommandGetSpellTargetObject(
    int nCommand, int nArgs)
{
    OBJECT_ID oidTarget = CGameObjectArray::INVALIDOBJID;
    CGameObject* pGameObject;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
        {
            CSWSObject* pObject = pGameObject->AsSWSObject();
            if (pObject != NULL &&
                (pObject->AsSWSCreature() != NULL ||
                 pObject->AsSWSPlaceable() != NULL))
            {
                oidTarget = pObject->m_oidLastSpellTarget;
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidTarget)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D5A0  Xbox 0x00262710
int CSWVirtualMachineCommands::ExecuteCommandGetStat(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    int nStat;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    nStat = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL && nCommand == COMMAND_GET_GENDER)
    {
        nStat = pCreature->m_pStats->m_nGender;
    }
    return g_pVirtualMachine->StackPushInteger(nStat) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053D610  Xbox 0x00262780
int CSWVirtualMachineCommands::ExecuteCommandGetStrByStrRef(int nCommand,
                                                        int nArgs)
{

    int nStrRef;
    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    STR_RES strRes;
    g_pTlkTable->Fetch(nStrRef, strRes);
    CExoString sText(strRes.m_sString);
    if (!g_pVirtualMachine->StackPushString(sText))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053D720  Xbox 0x00262890
int CSWVirtualMachineCommands::ExecuteCommandGetStringLeft(int nCommand,
                                                         int nArgs)
{

    CExoString sString;
    CExoString sResult;
    int nCount;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.Left(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053D860  Xbox 0x002629D0
int CSWVirtualMachineCommands::ExecuteCommandGetStringLength(int nCommand,
                                                             int nArgs)
{
    CExoString sString;
    int nResult;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nResult = sString.GetLength();
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053D920  Xbox 0x00262A90
int CSWVirtualMachineCommands::ExecuteCommandGetStringLowerCase(int nCommand,
                                                                int nArgs)
{

    CExoString sString;
    CExoString sResult;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.LowerCase();
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053DA40  Xbox 0x00262BB0
int CSWVirtualMachineCommands::ExecuteCommandGetStringRight(int nCommand,
                                                          int nArgs)
{

    CExoString sString;
    CExoString sResult;
    int nCount;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.Right(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053DB80  Xbox 0x00262CF0
int CSWVirtualMachineCommands::ExecuteCommandGetStringUpperCase(int nCommand,
                                                                int nArgs)
{

    CExoString sString;
    CExoString sResult;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.UpperCase();
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053DCA0  Xbox 0x00262E10
int CSWVirtualMachineCommands::ExecuteCommandGetStrRefSoundDuration(int nCommand,
                                                                 int nArgs)
{

    int nStrRef;
    STR_RES cResult;

    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nStrRef < 0 ||
        !g_pTlkTable->Fetch(nStrRef, cResult))
    {
        cResult.m_fSoundLength = 0.0f;
    }
    if (!g_pVirtualMachine->StackPushFloat(cResult.m_fSoundLength))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053DDA0  Xbox 0x00262F10
int CSWVirtualMachineCommands::ExecuteCommandGetSubString(int nCommand,
                                                         int nArgs)
{

    CExoString sString;
    CExoString sResult;
    int nStart;
    int nCount;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.SubString(nStart, nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053DF00  Xbox 0x00263070
int CSWVirtualMachineCommands::ExecuteCommandGetTag(int nCommand, int nArgs)
{

    CExoString sTag;
    OBJECT_ID oidObject;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(oidObject, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_MODULE)
        {
            sTag = pGameObject->AsSWSModule()->m_sTag;
        }
        else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
        {
            sTag = pGameObject->AsSWSArea()->m_sTag;
        }
        else
        {
            sTag = ((CSWSObject*)pGameObject)->m_sTag;
        }
    }

    if (!g_pVirtualMachine->StackPushString(sTag))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053E020  Xbox 0x00263190
int CSWVirtualMachineCommands::ExecuteCommandGetTimeHour(int nCommand,
                                                         int nArgs)
{
    CServerExoApp* pServerExoApp;
    CWorldTimer* pWorldTimer;
    int nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pWorldTimer = pServerExoApp->GetWorldTimer();
    nResult = pWorldTimer->GetWorldTimeHour();
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E060  Xbox 0x002631D0
int CSWVirtualMachineCommands::ExecuteCommandGetTimeMillisecond(int nCommand,
                                                                int nArgs)
{
    CServerExoApp* pServerExoApp;
    CWorldTimer* pWorldTimer;
    unsigned long nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pWorldTimer = pServerExoApp->GetWorldTimer();
    nResult = pWorldTimer->GetWorldTimeMillisecond();
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E0A0  Xbox 0x00263210
int CSWVirtualMachineCommands::ExecuteCommandGetTimeMinute(int nCommand,
                                                           int nArgs)
{
    CServerExoApp* pServerExoApp;
    CWorldTimer* pWorldTimer;
    int nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pWorldTimer = pServerExoApp->GetWorldTimer();
    nResult = pWorldTimer->GetWorldTimeMinute();
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E0E0  Xbox 0x00263250
int CSWVirtualMachineCommands::ExecuteCommandGetTimeSecond(int nCommand,
                                                           int nArgs)
{
    CServerExoApp* pServerExoApp;
    CWorldTimer* pWorldTimer;
    unsigned long nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pWorldTimer = pServerExoApp->GetWorldTimer();
    nResult = pWorldTimer->GetWorldTimeSecond();
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E120  Xbox 0x00263290
int CSWVirtualMachineCommands::ExecuteCommandGetTotalDamageDealt(int nCommand,
                                                               int nArgs)
{
    int nResult;
    CGameObject* pObject;
    CSWSObject* pSWSObject;
    int nDamageType;

    nResult = 0;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pSWSObject = pObject->AsSWSObject();
    }
    if (pSWSObject != NULL)
    {
        for (nDamageType = 0; nDamageType < CSWSObject::LAST_DAMAGE_TYPE_COUNT;
             nDamageType++)
        {
            if (pSWSObject->GetLastDamageAmountByFlags(1 << nDamageType) > 0)
            {
                nResult += pSWSObject->GetLastDamageAmountByFlags(1 << nDamageType);
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E1B0  Xbox 0x00263320
int CSWVirtualMachineCommands::ExecuteCommandGetUserActionsPending(int nCommand,
                                                                   int nArgs)
{
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSCreature* pCreature;

    bResult = FALSE;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((unsigned char)(CGameObjectArray*)pServerExoApp->GetObjectArray()
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        pCreature = pGameObject->AsSWSCreature();
        bResult = pCreature->GetUserActionsPending();
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E220  Xbox 0x00263390
int CSWVirtualMachineCommands::ExecuteCommandGetUserDefinedEventNumber(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    int nEventNumber;

    nEventNumber = -1;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(m_oidObject, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        switch (pObject->m_nObjectType)
        {
        case SW_OBJECT_TYPE_MODULE:
            nEventNumber = pObject->AsSWSModule()->m_nUserDefinedEvent;
            break;
        case SW_OBJECT_TYPE_AREA:
            nEventNumber = pObject->AsSWSArea()->m_nCustomScriptEventId;
            break;
        case SW_OBJECT_TYPE_ENCOUNTER:
            nEventNumber = pObject->AsSWSEncounter()->m_nCustomScriptId;
            break;
        default:
            nEventNumber = ((CSWSObject*)pObject)->m_nCustomScriptEventId;
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nEventNumber) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E2B0  Xbox 0x00263420
int CSWVirtualMachineCommands::ExecuteCommandGetWaypointByTag(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidResult;
    CExoString sWaypointTag;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;

    oidResult = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopString(&sWaypointTag))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppManager != NULL)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp != NULL)
        {
            pModule = pServerExoApp->GetModule();
            if (pModule != NULL)
            {
                oidResult = pModule->GetWaypoint(sWaypointTag.LowerCase());
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0053E3C0  Xbox 0x00263530
int CSWVirtualMachineCommands::ExecuteCommandGetWaypointByTrigger(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidWaypoint;
    OBJECT_ID oidTrigger;
    CGameObject* pGameObject;

    oidWaypoint = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidTrigger, &pGameObject) == CGameObjectArray::SUCCESS)
    {
        if (pGameObject->AsSWSTrigger() != NULL)
        {
            CSWSTrigger* pTrigger = pGameObject->AsSWSTrigger();
            if (pGameObject->AsSWSTrigger()->m_nLinkedToFlags ==
                CSWSTrigger::TRIGGER_LINK_WAYPOINT)
            {
                oidWaypoint = (g_pAppManager->GetServerExoApp()
                                   ->GetModule())->GetWaypoint(pTrigger->m_sLinkedTo);
            }
            else
            {
                oidWaypoint = (g_pAppManager->GetServerExoApp()
                                   ->GetModule())->FindObjectByTagOrdinal(pTrigger->m_sLinkedTo);
            }
        }
        else if (pGameObject->AsSWSDoor() != NULL)
        {
            CSWSObject* pLinkedObject = pGameObject->AsSWSDoor()->GetLinkedObject();
            if (pLinkedObject != NULL)
            {
                oidWaypoint = pLinkedObject->GetId();
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidWaypoint) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E4C0  Xbox 0x00263630
int CSWVirtualMachineCommands::ExecuteCommandGetWeaponRanged(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidItem;
    BOOL bRanged;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;
    int nBaseItem;

    bRanged = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nBaseItem = pItem->GetBaseItemType();
        bRanged = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)
                      ->m_nRangedWeapon > 0;
    }
    return g_pVirtualMachine->StackPushInteger(bRanged) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E540  Xbox 0x002636B0
int CSWVirtualMachineCommands::ExecuteCommandGetWillSavingThrow(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    int nSavingThrow;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidTarget);
    nSavingThrow = 0;
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                CSWSCreatureStats* pStats = pCreature->m_pStats;
                if (pStats != NULL)
                {
                    nSavingThrow = pStats->GetWillSavingThrow();
                }
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            if (pDoor != NULL)
            {
                nSavingThrow = pDoor->m_nWillSave;
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            if (pPlaceable != NULL)
            {
                nSavingThrow = pPlaceable->m_nWillSave;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nSavingThrow)
               ? 0
               : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E600  Xbox 0x00263770
int CSWVirtualMachineCommands::ExecuteCommandGetXP(int nCommand, int nArgs)
{
    int nXP;
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSCreature* pCreature;

    nXP = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(oidCreature, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            nXP = pCreature->m_pStats->m_nExperience;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nXP) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053E690  Xbox 0x00263800
int CSWVirtualMachineCommands::ExecuteCommandGiveGoldToCreature(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidCreature;
    int nGP;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    CSWSCreature* pCreature;
    CSWSCreature* pCreature2;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGP))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nGP > 0)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((unsigned char)(CGameObjectArray*)pServerExoApp->GetObjectArray()
                    ->GetGameObject(oidCreature, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject != NULL)
        {
            pCreature = pObject->AsSWSCreature();
            pCreature2 = pCreature;
            if (pCreature != NULL)
            {
                pCreature->AddGold(nGP);
                if (pCreature2->m_bInParty)
                {
                    pClientExoApp = g_pAppManager->GetClientExoApp();
                    pClientExoApp->GetInGameGui()->UpdateStatus(1u, nGP);
                }
            }
        }
    }
    return 0;
}
// PC 0x0053E750  Xbox 0x002638C0
int CSWVirtualMachineCommands::ExecuteCommandGiveXPToCreature(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidCreature;
    int nXpAmount;
    CGameObject* pObject;
    CSWSCreature* pCreature;
    CServerExoApp* pServerExoApp;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nXpAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nXpAmount > 0)
    {
        int nExperience = nXpAmount;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()
                    ->GetGameObject(oidCreature, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject != NULL)
        {
            pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                if (pCreature->m_bInParty)
                {
                    pClientExoApp = g_pAppManager->GetClientExoApp();
                    pClientExoApp->GetInGameGui()->UpdateStatus(GUI_STATUS_XP,
                                                              nExperience);
                }
                if (g_pAppManager->GetServerExoApp()->GetPartyTable() != NULL)
                {
                    pServerExoApp = g_pAppManager->GetServerExoApp();
                    pServerExoApp->GetPartyTable()
                        ->DistributeExperience(nXpAmount, TRUE);
                }
            }
        }
    }
    return 0;
}
// PC 0x0053E830  Xbox 0x002639A0
int CSWVirtualMachineCommands::ExecuteCommandGiveItem(int nCommand, int nArgs)
{

    OBJECT_ID oidItem;
    OBJECT_ID oidGiveTo;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidGiveTo))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGiveTo = pServerExoApp->GetGameObject(oidGiveTo);
    if (pItem != NULL && pGiveTo != NULL)
    {
        if (pGiveTo->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            OBJECT_ID oidPossessor = pItem->m_oidPossessor;
            pGiveTo->AsSWSCreature()->AcquireItem(
                &pItem, oidPossessor, OBJECT_INVALID, FALSE);
        }
        else if (pGiveTo->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            OBJECT_ID oidPossessor = pItem->m_oidPossessor;
            pGiveTo->AsSWSPlaceable()->AcquireItem(&pItem, oidPossessor, FALSE);
        }
        else if (pGiveTo->m_nObjectType == SW_OBJECT_TYPE_ITEM)
        {
            if (g_pRules->m_pBaseItemArray
                    ->GetBaseItem(pGiveTo->AsSWSItem()->GetBaseItemType())
                    ->m_bContainer)
            {
                OBJECT_ID oidPossessor = pItem->m_oidPossessor;
                pGiveTo->AsSWSItem()->AcquireItem(&pItem, oidPossessor, FALSE);
            }
        }
    }
    return 0;
}
// PC 0x0053E960  Xbox 0x00263AD0
int CSWVirtualMachineCommands::ExecuteCommandInsertString(int nCommand, int nArgs)
{

    CExoString sString;
    CExoString sDestination;
    int nPosition;

    if (!g_pVirtualMachine->StackPopString(&sDestination))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        sDestination.Insert(sString, nPosition);
        if (!g_pVirtualMachine->StackPushString(sDestination))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            return 0;
        }
    }
}
// PC 0x0053EAA0  Xbox 0x00263C10
int CSWVirtualMachineCommands::ExecuteCommandIntToFloat(int nCommand, int nArgs)
{
    int nValue;
    float fValue;

    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    fValue = (float)nValue;
    return g_pVirtualMachine->StackPushFloat(fValue) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053EAF0  Xbox 0x00263C60
int CSWVirtualMachineCommands::ExecuteCommandIntToHexString(int nCommand, int nArgs)
{
    int nInteger;
    CExoString sHexString;

    if (!g_pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        sHexString.Format("0x%08x", nInteger);
        if (!g_pVirtualMachine->StackPushString(sHexString))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            return 0;
        }
    }
}
// PC 0x0053EBC0  Xbox 0x00263D30
int CSWVirtualMachineCommands::ExecuteCommandIntToString(int nCommand, int nArgs)
{
    int nInteger;
    CExoString sString;

    if (!g_pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        sString = nInteger;
        if (!g_pVirtualMachine->StackPushString(sString))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            return 0;
        }
    }
}
// PC 0x0053ECB0  Xbox 0x00263E20
int CSWVirtualMachineCommands::ExecuteCommandIsAIState(int nCommand,
                                                        int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bValue;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;

    bValue = TRUE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pObject = pServerExoApp->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsSWSCreature() != NULL)
        {
            bValue = pObject->AsSWSCreature()->GetDead() ||
                     pObject->AsSWSCreature()->GetIsPCDying() ||
                     pObject->AsSWSCreature()->GetDeadTemp();
        }
        else
        {
            bValue = ((CSWSObject*)pObject)->GetDead();
        }
    }
    return g_pVirtualMachine->StackPushInteger(bValue)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053ED70  Xbox 0x00263EE0
int CSWVirtualMachineCommands::ExecuteCommandIsAvailableNPC(int nCommand,
                                                           int nArgs)
{
    int nNPC;
    int nResult = 0;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    switch (nCommand)
    {
    case COMMAND_IS_AVAILABLE_NPC:
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            nResult = pServerExoApp->GetPartyTable()->GetIsNPCAvailable(nNPC);
            break;
        }
    case COMMAND_GET_NPC_SELECTABILITY:
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            nResult = pServerExoApp->GetPartyTable()->GetNPCSelectability(nNPC);
            break;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053EE00  Xbox 0x00263F70
int CSWVirtualMachineCommands::ExecuteCommandIsEffectValid(int nCommand, int nArgs)
{
    CGameEffect* pEffect = NULL;
    BOOL bValid;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bValid = TRUE;
    if (pEffect == NULL || pEffect->m_nType == CSWSEffectListHandler::EFFECT_INVALIDEFFECT)
    {
        bValid = FALSE;
    }
    else if (!pEffect->m_bExposed)
    {
        bValid = FALSE;
    }
    if ((pEffect->m_nSubType & (unsigned short)CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_INSTANTANEOUS
        && (pEffect->m_nSubType & (unsigned short)CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_TEMPORARY
        && (pEffect->m_nSubType & (unsigned short)CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_PERMANENT
        && (pEffect->m_nSubType & (unsigned short)CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_EQUIPPED
        && (pEffect->m_nSubType & (unsigned short)CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_INNATE)
    {
        bValid = FALSE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    CGameEffect* pTempEffect;
    pTempEffect = pEffect;
    if (pTempEffect != NULL)
    {
        pTempEffect->~CGameEffect();
        operator delete(pTempEffect);
    }
    return 0;
}
// PC 0x0053EEC0  Xbox 0x00264030
int CSWVirtualMachineCommands::ExecuteCommandGetIsInConversation(
    int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    OBJECT_ID oidDialogOwner;
    CGameObject* pGameObject;
    CGameObject* pOwner;
    BOOL bInConversation;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL &&
        (oidDialogOwner = pGameObject->AsSWSObject()->m_oidDialogOwner,
         pOwner = g_pAppManager->GetServerExoApp()->GetGameObject(oidDialogOwner),
         pOwner != NULL) && pOwner->AsSWSObject() != NULL)
    {
        bInConversation =
            pOwner->AsSWSObject()->m_oidDialogOwner == oidDialogOwner;
    }
    else
    {
        bInConversation = FALSE;
    }

    return g_pVirtualMachine->StackPushInteger(bInConversation)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053EF70  Xbox 0x002640E0
int CSWVirtualMachineCommands::ExecuteCommandGetIsConversationActive(
    int nCommand, int nArgs)
{
    CClientExoApp* pClientExoApp;
    CGuiInGame* pGuiInGame;
    int nResult;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    pGuiInGame = pClientExoApp->GetInGameGui();
    nResult = pGuiInGame->m_nGlobalDialogState;
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053EFA0  Xbox 0x00264110
int CSWVirtualMachineCommands::ExecuteCommandGetCreatureMovmentType(
    int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    int nRate;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nRate = 1;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        nRate = pCreature->m_pStats->m_nMovementRate;
    }
    return g_pVirtualMachine->StackPushInteger(nRate) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F010  Xbox 0x00264180
int CSWVirtualMachineCommands::ExecuteCommandGetLastConversation(int nCommand,
                                                                 int nArgs)
{
    int nResult;
    CServerExoApp* pServerExoApp;
    BOOL bPushed;

    nResult = 0;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bPushed = g_pVirtualMachine->StackPushString(
        pServerExoApp->GetLastConversation());
    nResult = -1;
    return bPushed ? VM_COMMAND_ERROR_STACK_OVERFLOW : 0;
}
// PC 0x0053F080  Xbox 0x002641F0
int CSWVirtualMachineCommands::ExecuteCommandIsListening(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bListening = FALSE;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        bListening = pObject->m_bListening;
    }
    return g_pVirtualMachine->StackPushInteger(bListening) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F100  Xbox 0x00264270
int CSWVirtualMachineCommands::ExecuteCommandIsNPCPartyMember(int nCommand,
                                                              int nArgs)
{
    int nNPC;
    CServerExoApp* pServerExoApp;
    BOOL bIsMember;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bIsMember = pServerExoApp->GetPartyTable()->GetIsMember(nNPC);
    return g_pVirtualMachine->StackPushInteger(bIsMember) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F160  Xbox 0x002642D0
int CSWVirtualMachineCommands::ExecuteCommandIsObjectPartyMember(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidCreature;
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bResult = FALSE;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        bResult = pCreature->m_bInParty;
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F1C0  Xbox 0x00264330
int CSWVirtualMachineCommands::ExecuteCommandIsPC(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    CServerExoApp* pServerExoApp;
    CSWSPlayer* pPlayer;
    BOOL bResult;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlayer = pServerExoApp->GetClientObjectByObjectId(oidCreature);
    bResult = (pPlayer != NULL);
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F220  Xbox 0x00264390
int CSWVirtualMachineCommands::ExecuteCommandItemActivated(int nCommand,
                                                         int nArgs)
{

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSModule* pModule = pServerExoApp->GetModule();
    if (nCommand == COMMAND_GET_ITEM_ACTIVATED_TARGET_LOCATION)
    {
        CScriptLocation lLocation;
        if (pModule != NULL)
        {
            OBJECT_ID oidActivator = pModule->m_oidItemActivator;
            pServerExoApp = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(
                oidActivator);
            lLocation.m_vPosition = pModule->m_vActivatedLocation;
            if (pCreature != NULL &&
                equal(pCreature->m_vPosition, lLocation.m_vPosition) == 0)
            {
                lLocation.m_vOrientation =
                    normalize(lLocation.m_vPosition - pCreature->m_vPosition);
            }
        }
        if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                       &lLocation))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        OBJECT_ID oidResult = OBJECT_INVALID;
        if (pModule != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_GET_ITEM_ACTIVATED:
                oidResult = pModule->m_oidActivatedItem;
                break;
            case COMMAND_GET_ITEM_ACTIVATOR:
                oidResult = pModule->m_oidItemActivator;
                break;
            case COMMAND_GET_ITEM_ACTIVATED_TARGET:
                oidResult = pModule->m_oidActivatedTarget2;
                break;
            }
        }
        if (!g_pVirtualMachine->StackPushObject(oidResult))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}
// PC 0x0053F3B0  Xbox 0x00264530
int CSWVirtualMachineCommands::ExecuteCommandLocation(int nCommand, int nArgs)
{

    Vector vPosition;
    float fOrientation;
    CScriptLocation* pLocation = new CScriptLocation;

    if (g_pVirtualMachine->StackPopVector(&vPosition))
    {
        if (!g_pVirtualMachine->StackPopFloat(&fOrientation))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }

        pLocation->m_vPosition = vPosition;
        pLocation->m_vOrientation = normalize(Vector(
            (float)cos(fOrientation * SWVM_DEGREES_TO_RADIANS),
            (float)sin(fOrientation * SWVM_DEGREES_TO_RADIANS), 0.0f));
        if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                       pLocation))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        delete pLocation;
        return 0;
    }
    else
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
}
// PC 0x0053F500  Xbox 0x00264680
int CSWVirtualMachineCommands::ExecuteCommandLocationAccess(int nCommand,
                                                          int nArgs)
{
    CScriptLocation* pLocation;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    BOOL bSuccess = TRUE;
    switch (nCommand)
    {
    case COMMAND_GET_POSITION_FROM_LOCATION:
        bSuccess = g_pVirtualMachine->StackPushVector(pLocation->m_vPosition);
        break;
    case COMMAND_GET_FACING_FROM_LOCATION:
        {
            float fFacing = (float)atan2(pLocation->m_vOrientation.m_fY,
                                        pLocation->m_vOrientation.m_fX) * RAD_TO_DEG;
            bSuccess = g_pVirtualMachine->StackPushFloat(fFacing);
        }
        break;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    if (bSuccess)
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0053F5C0  Xbox 0x00264730
int CSWVirtualMachineCommands::ExecuteCommandMath(int nCommand, int nArgs)
{

    if (nCommand == COMMAND_ABS)
    {
        int nValue;
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPushInteger(abs(nValue)))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        float fValue;
        float fExponent;
        float fResult = 0.0f;
        if (!g_pVirtualMachine->StackPopFloat(&fValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        switch (nCommand)
        {
        case COMMAND_FABS:
            fResult = fabs(fValue);
            break;
        case COMMAND_COS:
            fResult = cos(fValue * SWVM_DEGREES_TO_RADIANS);
            break;
        case COMMAND_SIN:
            fResult = sin(fValue * SWVM_DEGREES_TO_RADIANS);
            break;
        case COMMAND_TAN:
            fResult = tan(fValue * SWVM_DEGREES_TO_RADIANS);
            break;
        case COMMAND_ACOS:
            fResult = fabs(fValue) <= 1.0
                          ? (float)acos(fValue) * RAD_TO_DEG
                          : 0.0f;
            break;
        case COMMAND_ASIN:
            fResult = fabs(fValue) <= 1.0
                          ? (float)asin(fValue) * RAD_TO_DEG
                          : 0.0f;
            break;
        case COMMAND_ATAN:
            fResult = (float)atan(fValue) * RAD_TO_DEG;
            break;
        case COMMAND_LOG:
            fResult = fValue > 0.0f ? (float)log(fValue) : 0.0f;
            break;
        case COMMAND_POW:
            if (!g_pVirtualMachine->StackPopFloat(&fExponent))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
            fResult = fValue != 0.0 || fExponent >= 0.0f
                          ? (float)pow(fValue, fExponent) : 0.0f;
            break;
        case COMMAND_SQRT:
            fResult = fValue > 0.0f ? (float)sqrt(fValue) : 0.0f;
            break;
        }
        if (!g_pVirtualMachine->StackPushFloat(fResult))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}
// PC 0x0053F800  Xbox 0x00264960
int CSWVirtualMachineCommands::ExecuteCommandModuleAccess(int nCommand, int nArgs)
{
    CScriptLocation lLocation;
    OBJECT_ID oidObject = OBJECT_INVALID;
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        if (nCommand == COMMAND_GET_LAST_PLAYER_DIED)
            oidObject = pModule->m_oidDeadPlayer;
        else if (nCommand == COMMAND_GET_LAST_PLAYER_DYING)
            oidObject = pModule->m_oidDyingPlayer;
        else if (nCommand == COMMAND_GET_STARTING_LOCATION)
        {
            lLocation.m_vPosition.m_fX = pModule->m_pEntryInfo->m_fEntryX;
            lLocation.m_vPosition.m_fY = pModule->m_pEntryInfo->m_fEntryY;
            lLocation.m_vPosition.m_fZ = pModule->m_pEntryInfo->m_fEntryZ;
            lLocation.m_vOrientation.m_fX = pModule->m_pEntryInfo->m_fEntryDirX;
            CSWSModuleEntryInfo* pEntryInfo = pModule->m_pEntryInfo;
            lLocation.m_vOrientation.m_fY = pEntryInfo->m_fEntryDirY;
        }
        else if (nCommand == COMMAND_GET_LAST_RESPAWN_BUTTON_PRESSER)
            oidObject = pModule->m_oidRespawningPlayer;
        else if (nCommand == COMMAND_GET_LAST_ITEM_EQUIPPED)
            oidObject = pModule->m_oidEquippedItem;
    }

    switch (nCommand)
    {
    case COMMAND_GET_LAST_PLAYER_DIED:
    case COMMAND_GET_LAST_PLAYER_DYING:
    case COMMAND_GET_LAST_RESPAWN_BUTTON_PRESSER:
    case COMMAND_GET_LAST_ITEM_EQUIPPED:
        if (!g_pVirtualMachine->StackPushObject(oidObject))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        break;
    case COMMAND_GET_STARTING_LOCATION:
        if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION,
                                                       &lLocation))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        break;
    }
    return 0;
}
// PC 0x0053F990  Xbox 0x00264B00
int CSWVirtualMachineCommands::ExecuteCommandMoveAwayFromObject(int nCommand,
                                                                int nArgs)
{

    OBJECT_ID oidFleeFrom;
    BOOL bRun = FALSE;
    float fMoveAwayRange = CSWSCreature::MOVE_AWAY_RADIUS;
    CGameObject* pGameObject;
    CGameObject* pFleeFrom;

    if (!g_pVirtualMachine->StackPopObject(&oidFleeFrom))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRun))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopFloat(&fMoveAwayRange))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        unsigned char nResult = pServerExoApp->GetObjectArray()->GetGameObject(
            m_oidObject, &pGameObject);
        if (nResult == CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL &&
            pGameObject->AsSWSCreature()->m_bCommandable)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetObjectArray()->GetGameObject(oidFleeFrom,
                                                               &pFleeFrom) ==
                CGameObjectArray::SUCCESS)
            {
                int nTimeout = 10;
                ((CSWSObject*)pGameObject)->AddAction(
                    CSWSObject::ACTION_CHECK_MOVE_AWAY_FROM_OBJECT,
                    CSWSObject::ACTION_GROUP_LAST,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidFleeFrom,
                    CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                    CSWSObject::ACTION_PARAM_FLOAT, &fMoveAwayRange,
                    CSWSObject::ACTION_PARAM_INTEGER, &nTimeout, 0, NULL, 0,
                    NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                    NULL, 0, NULL);
            }
        }
    }
    return 0;
}
// PC 0x0053FB00  Xbox 0x00264C70
int CSWVirtualMachineCommands::ExecuteCommandMoveToObject(int nCommand,
                                                         int nArgs)
{

    OBJECT_ID oidMoveTo;
    BOOL bRun = FALSE;
    float fUseRange = 0.5f;
    float fRange = 1.0f;
    float fTimeout = 0.0f;
    CGameObject* pObject;
    if (!g_pVirtualMachine->StackPopObject(&oidMoveTo))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRun))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopFloat(&fRange))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nCommand == COMMAND_ACTION_FORCE_MOVE_TO_OBJECT)
    {
        if (nArgs >= 4)
        {
            if (!g_pVirtualMachine->StackPopFloat(&fTimeout))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
        }
        else
        {
            fTimeout = 30.0f;
        }
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                           &pObject) ==
                CGameObjectArray::SUCCESS)
        {
            CGameObject* pMoveTo;
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if (pServerExoApp->GetObjectArray()->GetGameObject(oidMoveTo,
                                                               &pMoveTo) ==
                    CGameObjectArray::SUCCESS &&
                pObject->AsSWSCreature() != NULL &&
                pObject->AsSWSCreature()->m_bCommandable)
            {
                Vector vUsePosition;
                pObject->AsSWSCreature()->GetUseRange(
                    oidMoveTo, vUsePosition, fUseRange, FALSE);
                fRange = fRange > fUseRange ? fRange : fUseRange;
                Vector vDestination = ((CSWSObject*)pMoveTo)->m_vPosition;
                CSWSArea* pArea = ((CSWSObject*)pMoveTo)->GetArea();

                CResRef cArea;
                if (pArea != NULL)
                {
                    BOOL bCheckRange = TRUE;
                    pObject->AsSWSCreature()->AddMoveToPointAction(
                        CSWSObject::ACTION_GROUP_NEW, vDestination,
                        pArea->GetId(), oidMoveTo, bRun, fRange, fTimeout,
                        FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                    ((CSWSObject*)pObject)->AddAction(
                        CSWSObject::ACTION_CHECK_MOVE_TO_OBJECT_RADIUS,
                        CSWSObject::ACTION_GROUP_LAST,
                        CSWSObject::ACTION_PARAM_OBJECT, &oidMoveTo,
                        CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                        CSWSObject::ACTION_PARAM_FLOAT, &fRange,
                        CSWSObject::ACTION_PARAM_FLOAT, &fRange,
                        CSWSObject::ACTION_PARAM_INTEGER, &bCheckRange,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                        NULL, 0, NULL, 0, NULL);
                    if (pObject->AsSWSPlaceable() != NULL &&
                        pObject->AsSWSPlaceable()->m_bPreciseUse)
                    {
                        ((CSWSObject*)pObject)->AddAction(
                            CSWSObject::ACTION_CHANGE_FACING_OBJECT,
                            CSWSObject::ACTION_GROUP_LAST,
                            CSWSObject::ACTION_PARAM_OBJECT, &oidMoveTo,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                            NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                            NULL, 0, NULL);
                    }
                }
            }
        }
    }
    return 0;
}
// PC 0x0053FE00  Xbox 0x00264F80
int CSWVirtualMachineCommands::ExecuteCommandMoveToPoint(int nCommand,
                                                        int nArgs)
{
    CScriptLocation* pLocation;
    BOOL bRun = FALSE;
    float fTimeout = 30.0f;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRun))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nCommand == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION && nArgs > 2)
        {
            if (!g_pVirtualMachine->StackPopFloat(&fTimeout))
            {
                return VM_COMMAND_ERROR_STACK_UNDERFLOW;
            }
        }
    }

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                            &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSCreature() != NULL)
        {
            CSWSArea* pArea = pObject->AsSWSCreature()->GetArea();
            if (pArea != NULL)
            {
                OBJECT_ID oidMoveTo = CGameObjectArray::INVALIDOBJID;
                if (nCommand == COMMAND_ACTION_MOVE_TO_LOCATION)
                {
                    pObject->AsSWSCreature()->AddMoveToPointAction(
                        CSWSObject::ACTION_GROUP_NEW, pLocation->m_vPosition,
                        pArea->GetId(), oidMoveTo, bRun,
                        0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                }
                else if (nCommand == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
                {
                    pObject->AsSWSCreature()->AddMoveToPointAction(
                        CSWSObject::ACTION_GROUP_NEW, pLocation->m_vPosition,
                        pArea->GetId(), oidMoveTo, bRun,
                        0.0f, fTimeout, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                }

                return 0;
            }
        }
    }

    delete pLocation;
    return 0;
}
// PC 0x0053FFB0  Xbox 0x00265130
int CSWVirtualMachineCommands::ExecuteCommandMusicBackground(int nCommand,
                                                             int nArgs)
{
    int nValue;
    OBJECT_ID oidArea;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;
    BOOL bStreamingMusicForMovie;

    nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea == NULL)
    {
        return 0;
    }
    switch (nCommand)
    {
    case COMMAND_MUSIC_BACKGROUND_PLAY:
        pArea->m_pAmbientSound->PlayMusic(TRUE);
        bStreamingMusicForMovie = FALSE;
        break;
    case COMMAND_MUSIC_BACKGROUND_STOP:
        pArea->m_pAmbientSound->PlayMusic(FALSE);
        bStreamingMusicForMovie = FALSE;
        break;
    case COMMAND_MUSIC_BACKGROUND_SET_DELAY:
        pArea->m_pAmbientSound->SetMusicDelay(nValue);
        bStreamingMusicForMovie = FALSE;
        break;
    case COMMAND_MUSIC_BACKGROUND_CHANGE_DAY:
        pArea->m_pAmbientSound->SetMusicDayTrack(nValue);
        bStreamingMusicForMovie = FALSE;
        break;
    case COMMAND_MUSIC_BACKGROUND_CHANGE_NIGHT:
        pArea->m_pAmbientSound->SetMusicNightTrack(nValue);
        return 0;
    default:
        return 0;
    }
    return bStreamingMusicForMovie;
}
// PC 0x005400C0  Xbox 0x00265230
int CSWVirtualMachineCommands::ExecuteCommandMusicBattle(int nCommand,
                                                         int nArgs)
{
    int nValue;
    OBJECT_ID oidArea;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;

    nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea != NULL)
    {
        switch (nCommand)
        {
        case COMMAND_MUSIC_BATTLE_PLAY:
            pArea->m_pAmbientSound->PlayBattleMusic(TRUE);
            break;
        case COMMAND_MUSIC_BATTLE_STOP:
            pArea->m_pAmbientSound->PlayBattleMusic(FALSE);
            break;
        case COMMAND_MUSIC_BATTLE_CHANGE:
            pArea->m_pAmbientSound->SetBattleMusicTrack(nValue);
            return 0;
        default:
            break;
        }
    }
    return 0;
}
// PC 0x00540170  Xbox 0x002652E0
int CSWVirtualMachineCommands::ExecuteCommandObjectToString(int nCommand, int nArgs)
{

    OBJECT_ID oidObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        CExoString sObject;
        sObject.Format("%x", oidObject);
        if (!g_pVirtualMachine->StackPushString(sObject.CStr()))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            return 0;
        }
    }
}
// PC 0x00540260  Xbox 0x002653D0
int CSWVirtualMachineCommands::ExecuteCommandOpenDoor(int nCommand, int nArgs)
{
    OBJECT_ID oidDoor;
    CSWSObject* pObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidDoor))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                m_oidObject, (CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->GetArea() != NULL &&
            pObject->AsSWSObject()->m_bCommandable == TRUE)
        {
            pObject->AsSWSObject()->AddOpenDoorAction(oidDoor);
        }
    }
    return 0;
}
// PC 0x00540300  Xbox 0x00265470
int CSWVirtualMachineCommands::ExecuteCommandOpenStore(int nCommand, int nArgs)
{
    OBJECT_ID oidStore;
    OBJECT_ID oidPC;
    int nBonusMarkUp = 0;
    int nBonusMarkDown = 0;

    if (!g_pVirtualMachine->StackPopObject(&oidStore) ||
        !g_pVirtualMachine->StackPopObject(&oidPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nBonusMarkUp) ||
            !g_pVirtualMachine->StackPopInteger(&nBonusMarkDown))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nBonusMarkUp <= CSWSStore::MAX_BONUS_PERCENT)
    {
        if (nBonusMarkUp < CSWSStore::MIN_BONUS_PERCENT)
            nBonusMarkUp = CSWSStore::MIN_BONUS_PERCENT;
    }
    else
        nBonusMarkUp = CSWSStore::MAX_BONUS_PERCENT;
    if (nBonusMarkDown <= CSWSStore::MAX_BONUS_PERCENT)
    {
        if (nBonusMarkDown < CSWSStore::MIN_BONUS_PERCENT)
            nBonusMarkDown = CSWSStore::MIN_BONUS_PERCENT;
    }
    else
        nBonusMarkDown = CSWSStore::MAX_BONUS_PERCENT;

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSPlayer* pPlayer = pServerExoApp->GetClientObjectByObjectId(oidPC);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pObject = pServerExoApp->GetGameObject(oidStore);
    if (pObject != NULL)
    {
        CSWSStore* pStore = pObject->AsSWSStore();
        if (pStore != NULL)
        {
            pStore->m_nBonusMarkUp = nBonusMarkUp;
            pStore->m_nBonusMarkDown = nBonusMarkDown;
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            pClientExoApp->GetInGameGui()->ShowStoreGui(oidStore, oidPC);
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OPEN;
            if (pPlayer == NULL)
            {
                CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
                pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, pServerExoApp->GetPlayerCreatureId(),
                    oidStore, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            else
            {
                OBJECT_ID oidPlayer = pPlayer->GetGameObject()->GetId();
                CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
                pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, oidPlayer, oidStore,
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
    return 0;
}
// PC 0x005404F0  Xbox 0x00265660
int CSWVirtualMachineCommands::ExecuteCommandPickUpItem(int nCommand, int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->AddPickUpItemActions(oidItem, OBJECT_INVALID, 0xFFu);
    }
    return 0;
}
// PC 0x00540550  Xbox 0x002656C0
int CSWVirtualMachineCommands::ExecuteCommandPlayAnimation(int nCommand, int nArgs)
{

    int nAnimation;
    float fSpeed;
    float fSeconds;
    CGameObject* pObject;
    BOOL bPlay;

    BOOL bObjectFound;

    if (!g_pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fSpeed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                m_oidObject, &pObject) == CGameObjectArray::SUCCESS)
        {
            bObjectFound = TRUE;
        }
    }
    int nDialogState = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState;
    if (nDialogState != 0)
    {
        OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(m_oidObject);
        OBJECT_ID oidDialog1 = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_oidDialogObject1;
        OBJECT_ID oidDialog2 = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_oidDialogObject2;
        if (oidClient == oidDialog1)
        {
            CSWCObject* pClientObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidDialog1);
            if (pClientObject != NULL && pClientObject->AsSWCObject() != NULL)
                pClientObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 0);
        }
        if (oidClient == oidDialog2)
        {
            CSWCObject* pClientObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidDialog2);
            if (pClientObject != NULL && pClientObject->AsSWCObject() != NULL)
                pClientObject->AsSWCObject()->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 0);
        }
    }
    int nScriptAnimation = nAnimation;
    if (bObjectFound == TRUE)
    {
        if (pObject->AsSWSCreature() != NULL)
        {
            switch (nAnimation)
            {
            case ANIMATION_LOOPING_PAUSE:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
                break;
            case ANIMATION_LOOPING_PAUSE2:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE2;
                break;
            case ANIMATION_LOOPING_LISTEN:
                nAnimation = CREATURE_ANIMATION_LOOPING_LISTEN;
                break;
            case ANIMATION_LOOPING_MEDITATE:
                nAnimation = CREATURE_ANIMATION_LOOPING_MEDITATE;
                break;
            case ANIMATION_LOOPING_WORSHIP:
                nAnimation = CREATURE_ANIMATION_LOOPING_WORSHIP;
                break;
            case ANIMATION_LOOPING_TALK_NORMAL:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_NORMAL;
                break;
            case ANIMATION_LOOPING_TALK_PLEADING:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_PLEADING;
                break;
            case ANIMATION_LOOPING_TALK_FORCEFUL:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL;
                break;
            case ANIMATION_LOOPING_TALK_LAUGHING:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_LAUGHING;
                break;
            case ANIMATION_LOOPING_TALK_SAD:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_SAD;
                break;
            case ANIMATION_LOOPING_GET_LOW:
                nAnimation = CREATURE_ANIMATION_LOOPING_GET_LOW;
                break;
            case ANIMATION_LOOPING_GET_MID:
                nAnimation = CREATURE_ANIMATION_LOOPING_GET_MID;
                break;
            case ANIMATION_LOOPING_PAUSE_TIRED:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE_TIRED;
                break;
            case ANIMATION_LOOPING_PAUSE_DRUNK:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE_DRUNK;
                break;
            case ANIMATION_LOOPING_FLIRT:
                nAnimation = CREATURE_ANIMATION_LOOPING_FLIRT;
                break;
            case ANIMATION_LOOPING_USE_COMPUTER:
                nAnimation = CREATURE_ANIMATION_LOOPING_USE_COMPUTER;
                break;
            case ANIMATION_LOOPING_DANCE:
                nAnimation = CREATURE_ANIMATION_LOOPING_DANCE;
                break;
            case ANIMATION_LOOPING_DANCE1:
                nAnimation = CREATURE_ANIMATION_LOOPING_DANCE1;
                break;
            case ANIMATION_LOOPING_HORROR:
                nAnimation = CREATURE_ANIMATION_LOOPING_HORROR;
                break;
            case ANIMATION_LOOPING_READY:
            case ANIMATION_LOOPING_DEACTIVATE:
                nAnimation = CREATURE_ANIMATION_LOOPING_DEACTIVATE;
                break;
            case ANIMATION_LOOPING_SPASM:
                nAnimation = CREATURE_ANIMATION_LOOPING_SPASM;
                break;
            case ANIMATION_LOOPING_SLEEP:
                nAnimation = CREATURE_ANIMATION_LOOPING_SLEEP;
                break;
            case ANIMATION_LOOPING_PRONE:
                nAnimation = CREATURE_ANIMATION_LOOPING_PRONE;
                break;
            case ANIMATION_LOOPING_PAUSE3:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE3;
                break;
            case ANIMATION_LOOPING_WELD:
                nAnimation = CREATURE_ANIMATION_LOOPING_WELD;
                break;
            case ANIMATION_LOOPING_DEAD:
                nAnimation = CREATURE_ANIMATION_LOOPING_DEAD;
                break;
            case ANIMATION_LOOPING_TALK_INJURED:
                nAnimation = CREATURE_ANIMATION_LOOPING_TALK_INJURED;
                break;
            case ANIMATION_LOOPING_LISTEN_INJURED:
                nAnimation = CREATURE_ANIMATION_LOOPING_LISTEN_INJURED;
                break;
            case ANIMATION_LOOPING_TREAT_INJURED:
                nAnimation = CREATURE_ANIMATION_LOOPING_TREAT_INJURED;
                break;
            case ANIMATION_LOOPING_DEAD_PRONE:
                nAnimation = CREATURE_ANIMATION_LOOPING_DEAD_PRONE;
                break;
            case ANIMATION_LOOPING_KNEEL_TALK_ANGRY:
                nAnimation = CREATURE_ANIMATION_LOOPING_KNEEL_TALK_ANGRY;
                break;
            case ANIMATION_LOOPING_KNEEL_TALK_SAD:
                nAnimation = CREATURE_ANIMATION_LOOPING_KNEEL_TALK_SAD;
                break;
            case ANIMATION_FIREFORGET_HEAD_TURN_LEFT:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_HEAD_TURN_LEFT;
                break;
            case ANIMATION_FIREFORGET_HEAD_TURN_RIGHT:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_HEAD_TURN_RIGHT;
                break;
            case ANIMATION_FIREFORGET_PAUSE_SCRATCH_HEAD:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_PAUSE_SCRATCH_HEAD;
                break;
            case ANIMATION_FIREFORGET_PAUSE_BORED:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_PAUSE_BORED;
                break;
            case ANIMATION_FIREFORGET_SALUTE:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_SALUTE;
                break;
            case ANIMATION_FIREFORGET_BOW:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_BOW;
                break;
            case ANIMATION_FIREFORGET_GREETING:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_GREETING;
                break;
            case ANIMATION_FIREFORGET_TAUNT:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_TAUNT;
                break;
            case ANIMATION_FIREFORGET_VICTORY1:
            case ANIMATION_FIREFORGET_VICTORY2:
            case ANIMATION_FIREFORGET_VICTORY3:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_VICTORY;
                break;
            case ANIMATION_FIREFORGET_INJECT:
            {
                CExoString sModelType;
                {
                    CExoString sColumn("MODELTYPE");
                    CSWSCreature* pCreature = pObject->AsSWSCreature();
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    p2DArrays->m_pAppearance->GetCExoStringEntry(
                        pCreature->m_cAppearanceInfo.m_nAppearance, sColumn, &sModelType);
                }
                if (sModelType.CompareNoCase("B") || sModelType.CompareNoCase("F"))
                    nAnimation = CREATURE_ANIMATION_FIREFORGET_INJECT;
                else
                    nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
                break;
            }
            case ANIMATION_FIREFORGET_USE_COMPUTER:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_USE_COMPUTER;
                break;
            case ANIMATION_FIREFORGET_PERSUADE:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_PERSUADE;
                break;
            case ANIMATION_FIREFORGET_ACTIVATE:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_ACTIVATE;
                break;
            case ANIMATION_FIREFORGET_CHOKE:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_CHOKE;
                break;
            case ANIMATION_FIREFORGET_THROW_HIGH:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_THROW_HIGH;
                break;
            case ANIMATION_FIREFORGET_THROW_LOW:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_THROW_LOW;
                break;
            case ANIMATION_FIREFORGET_CUSTOM01:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_CUSTOM01;
                break;
            case ANIMATION_FIREFORGET_TREAT_INJURED:
                nAnimation = CREATURE_ANIMATION_FIREFORGET_TREAT_INJURED;
                break;
            default:
                nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
                break;
            }
        }
        else if (pObject->AsSWSPlaceable() != NULL)
        {
            switch (nAnimation)
            {
            case ANIMATION_PLACEABLE_ACTIVATE:
                nAnimation = PLACEABLE_ANIMATION_ACTIVATE;
                break;
            case ANIMATION_PLACEABLE_DEACTIVATE:
                nAnimation = PLACEABLE_ANIMATION_DEACTIVATE;
                break;
            case ANIMATION_PLACEABLE_OPEN:
                nAnimation = PLACEABLE_ANIMATION_OPEN;
                break;
            case ANIMATION_PLACEABLE_CLOSE:
                nAnimation = PLACEABLE_ANIMATION_CLOSED;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP01:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP01;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP02:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP02;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP03:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP03;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP04:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP04;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP05:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP05;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP06:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP06;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP07:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP07;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP08:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP08;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP09:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP09;
                break;
            case ANIMATION_PLACEABLE_ANIMLOOP10:
                nAnimation = PLACEABLE_ANIMATION_ANIMLOOP10;
                break;
            default:
                nAnimation = PLACEABLE_ANIMATION_BASE;
                break;
            }
        }
        if (fSeconds < 0.0f)
        {
            if (nScriptAnimation >= ANIMATION_LOOPING_PAUSE &&
                nScriptAnimation <= ANIMATION_LOOPING_KNEEL_TALK_SAD)
            {
                CGameObject* pGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(m_oidObject);
                if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
                    pGameObject->AsSWSObject()->SetAnimation(nAnimation);
            }
        }
        else if (pObject->AsSWSObject()->m_bCommandable)
        {
            bPlay = TRUE;
            if (nCommand == COMMAND_PLAY_ANIMATION)
            {
                pObject->AsSWSObject()->ClearAllActions(TRUE);
                pObject->AsSWSObject()->AddActionToFront(CSWSObject::ACTION_PLAY_ANIMATION,
                    CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_INTEGER, &nAnimation,
                    CSWSObject::ACTION_PARAM_FLOAT, &fSpeed,
                    CSWSObject::ACTION_PARAM_FLOAT, &fSeconds,
                    CSWSObject::ACTION_PARAM_INTEGER, &bPlay,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL);
            }
            else
            {
                pObject->AsSWSObject()->AddAction(CSWSObject::ACTION_PLAY_ANIMATION,
                    CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_INTEGER, &nAnimation,
                    CSWSObject::ACTION_PARAM_FLOAT, &fSpeed,
                    CSWSObject::ACTION_PARAM_FLOAT, &fSeconds,
                    CSWSObject::ACTION_PARAM_INTEGER, &bPlay,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL);
            }
        }
    }
    return 0;
}
// PC 0x00540DD0  Xbox 0x00265F30
int CSWVirtualMachineCommands::ExecuteCommandPlayRoomAnimation(int nCommand,
                                                            int nArgs)
{

    CExoString sRoom;
    int nAnimation;
    if (!g_pVirtualMachine->StackPopString(&sRoom))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule != NULL)
    {
        CSWCArea* pArea = pModule->m_pArea;
        if (pArea != NULL)
        {
            CSWCRoom* pRoom = pArea->GetRoom(sRoom.CStr());
            if (pRoom != NULL)
            {
                pRoom->PlayAnimation(nAnimation);
                return 0;
            }
        }
    }
    return 0;
}
// PC 0x00540ED0  Xbox 0x00266030
int CSWVirtualMachineCommands::ExecuteCommandPlayMovie(int nCommand, int nArgs)
{

    CExoString sMovie;
    int nMovieResult;

    if (!g_pVirtualMachine->StackPopString(&sMovie))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    g_pExoInput->ClearEvents();
    g_pAppManager->GetClientExoApp()->ResetDriveAcceleration();
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_PAUSE_ALL);
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->HideLoadScreen(FALSE);
#else
    g_pAppManager->GetClientExoApp()->HideLoadScreen(FALSE, TRUE);
#endif
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->PlayMovie(sMovie, nMovieResult, FALSE, FALSE);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    return 0;
}
// PC 0x00540FD0  Xbox 0x00266120
int CSWVirtualMachineCommands::ExecuteCommandPlayPazaak(int nCommand, int nArgs)
{

    int nOpponentPazaakDeck;
    if (!g_pVirtualMachine->StackPopInteger(&nOpponentPazaakDeck))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CExoString sEndScript;
    if (!g_pVirtualMachine->StackPopString(&sEndScript))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    int nMaxWager;
    if (!g_pVirtualMachine->StackPopInteger(&nMaxWager))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    BOOL bShowTutorial = FALSE;
    if (nArgs >= 4)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bShowTutorial))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    OBJECT_ID oidOpponent = OBJECT_INVALID;
    if (nArgs >= 5)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidOpponent))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->StartPazaakGame(
        nOpponentPazaakDeck, sEndScript, nMaxWager, bShowTutorial != FALSE,
        oidOpponent);
    return 0;
}
// PC 0x00541120  Xbox 0x00266270
int CSWVirtualMachineCommands::ExecuteCommandPlayRumblePattern(int nCommand,
                                                               int nArgs)
{
    int nPattern;
    CClientExoApp* pClientExoApp;
    BOOL bResult;

    if (!g_pVirtualMachine->StackPopInteger(&nPattern))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    bResult = pClientExoApp->PlayRumblePattern(nPattern);
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00541170  Xbox 0x002662C0
int CSWVirtualMachineCommands::ExecuteCommandPlaySound(int nCommand, int nArgs)
{
    CExoString sSoundName;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopString(&sSoundName))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(m_oidObject,
                                    (struct CGameObject**)&pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->m_bCommandable)
        {
            pObject->AddAction(CSWSObject::ACTION_PLAY_SOUND, CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_STRING, &sSoundName, 0, NULL, 0,
                               NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                               NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                               NULL);
        }
    }
    return 0;
}
// PC 0x00541280  Xbox 0x002663D0
int CSWVirtualMachineCommands::ExecuteCommandPlayVisualAreaEffect(int nCommand,
                                                                 int nArgs)
{
    int nEffectID;
    CScriptLocation* pLocation;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSArea* pArea;

    if (!g_pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(
        pServerExoApp->GetPlayerCreatureId());
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->PlayVisualEffect(nEffectID, pLocation->m_vPosition);
        }
        if (pLocation != NULL)
        {
            delete pLocation;
        }
    }
    return 0;
}
// PC 0x00541320  Xbox 0x00266470
int CSWVirtualMachineCommands::ExecuteCommandPopUpGUIPanel(int nCommand, int nArgs)
{

    OBJECT_ID oidPC = OBJECT_INVALID;
    int nGUIPanel = 0;
    BOOL bRespawnButtonEnabled = TRUE;
    BOOL bWaitForHelpButtonEnabled = TRUE;
    int nHelpStringReference = 0;
    CExoString sHelpString("");

    if (!g_pVirtualMachine->StackPopObject(&oidPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nCommand == COMMAND_POP_UP_GUI_PANEL)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nGUIPanel))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (nCommand == COMMAND_POP_UP_DEATH_GUI_PANEL)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRespawnButtonEnabled) ||
            !g_pVirtualMachine->StackPopInteger(&bWaitForHelpButtonEnabled) ||
            !g_pVirtualMachine->StackPopInteger(&nHelpStringReference) ||
            !g_pVirtualMachine->StackPopString(&sHelpString))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (oidPC != OBJECT_INVALID)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->GetSWSMessage()->SendServerToPlayerPopUpGUIPanel(
            oidPC, nGUIPanel, bRespawnButtonEnabled != FALSE,
            bWaitForHelpButtonEnabled != FALSE, nHelpStringReference, sHelpString);
    }
    return 0;
}
// PC 0x005414D0  Xbox 0x002665E0
int CSWVirtualMachineCommands::ExecuteCommandPrintFloat(int nCommand, int nArgs)
{
    int nDecimals;
    int nWidth;

    BOOL bPrefix;
    float fFloat;

    if (!g_pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nWidth))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nWidth >= 18)
            nWidth = 18;
        else if (nWidth < 0)
            nWidth = 0;
    }
    else
        nWidth = 18;

    if (nArgs >= 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nDecimals))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (nDecimals >= 10)
            nDecimals = 9;
        else if (nDecimals < 0)
            nDecimals = 0;
    }
    else
        nDecimals = 9;

    if (nArgs >= 4)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bPrefix))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
        bPrefix = FALSE;

    CExoString sFormat;
    if (!bPrefix)
    {
        if (nWidth >= 10)
            sFormat.Format("%%%2d.%02df\n", nWidth, nDecimals);
        else
            sFormat.Format("%%%1d.%02df\n", nWidth, nDecimals);
    }
    else
    {
        if (nWidth >= 10)
            sFormat.Format("PRINTFLOAT2: %%%2d.%02df\n", nWidth, nDecimals);
        else
            sFormat.Format("PRINTFLOAT2: %%%1d.%02df\n", nWidth, nDecimals);
    }

    if (!bDisableScriptLogging)
        EXOLOG(sFormat.CStr(), fFloat);
    return 0;
}
// PC 0x00541640  Xbox 0x00266750
int CSWVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommand,
                                                          int nArgs)
{
    int nResult;
    int nInteger;

    if (!g_pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nResult))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    return 0;
}
// PC 0x00541690  Xbox 0x002667A0
int CSWVirtualMachineCommands::ExecuteCommandPrintLogEntry(int nCommand,
                                                         int nArgs)
{
    CExoString sLogEntry;

    if (!g_pVirtualMachine->StackPopString(&sLogEntry))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CExoString sTimestamp;
    g_pExoBase->m_pcExoDebug->GetCurrentTimestamp(sTimestamp);

    if (!bDisableScriptLogging)
        EXOLOG("%s [%s]\n", sLogEntry.CStr(), sTimestamp.CStr());
    return 0;
}
// PC 0x00541770  Xbox 0x00266870
int CSWVirtualMachineCommands::ExecuteCommandPrintObject(int nCommand,
                                                         int nArgs)
{
    int nResult;
    OBJECT_ID oidObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nResult))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    return 0;
}
// PC 0x005417C0  Xbox 0x002668C0
int CSWVirtualMachineCommands::ExecuteCommandPrintString(int nCommand, int nArgs)
{
    CExoString sString;

    BOOL bPrintPrefix;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bPrintPrefix))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        bPrintPrefix = FALSE;
    }

    if (bPrintPrefix == TRUE)
    {
        if (!bDisableScriptLogging)
            EXOLOG("PRINTSTRING: %s\n", sString.CStr());
        g_pExoBase->m_pcExoDebug->m_sLogString.Format("PRINTSTRING: %s\n", sString.CStr());
    }
    else
    {
        if (!bDisableScriptLogging)
            EXOLOG("%s\n", sString.CStr());
        g_pExoBase->m_pcExoDebug->m_sLogString.Format("%s\n", sString.CStr());
    }
    if (!bDisableScriptLogging)
    {
        g_pExoBase->m_pcExoDebug->WriteToScriptLogFile(g_pExoBase->m_pcExoDebug->m_sLogString);
        g_pExoBase->m_pcExoDebug->FlushScriptLogFile();
    }
    return 0;
}
// PC 0x00541910  Xbox 0x00266A00
int CSWVirtualMachineCommands::ExecuteCommandPrintVector(int nCommand,
                                                         int nArgs)
{
    BOOL bPrepend;
    Vector vVector;

    if (!g_pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bPrepend))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    return 0;
}
// PC 0x00541970  Xbox 0x00266A60
int CSWVirtualMachineCommands::ExecuteCommandPutDownItem(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
    if (pCreature != NULL)
    {
        pCreature->AddDropItemActions(oidItem, pCreature->m_vPosition, FALSE);
    }
    return 0;
}
// PC 0x005419D0  Xbox 0x00266AC0
int CSWVirtualMachineCommands::ExecuteCommandRandom(int nCommand, int nArgs)
{
    int nRandom = 0;
    int nMaximum;

    if (!g_pVirtualMachine->StackPopInteger(&nMaximum))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    if (nMaximum != 0)
    {
        nRandom = rand() % nMaximum;
        if (nMaximum < 0)
        {
            nRandom = -nRandom;
        }
    }

    return g_pVirtualMachine->StackPushInteger(nRandom) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00541A30  Xbox 0x00266B20
int CSWVirtualMachineCommands::ExecuteCommandRandomName(int nCommand, int nArgs)
{

    CSWNameGen cNameGen;
    CExoString sName;

    cNameGen.LoadNameTable("names");
    sName = cNameGen.GetRandomName(0);
    cNameGen.UnloadNameTable();

    if (!g_pVirtualMachine->StackPushString(sName))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00541B40  Xbox 0x00266C30
int CSWVirtualMachineCommands::ExecuteCommandRemoveAvailableNPC(int nCommand,
                                                                int nArgs)
{
    int nNPC;
    CServerExoApp* pServerExoApp;
    BOOL bRemoved;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bRemoved = pServerExoApp->GetPartyTable()->RemoveNPC(nNPC);
    return g_pVirtualMachine->StackPushInteger(bRemoved) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00541BA0  Xbox 0x00266C90
int CSWVirtualMachineCommands::ExecuteCommandRemoveFromParty(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidPC;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSFaction* pFaction;

    if (!g_pVirtualMachine->StackPopObject(&oidPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidPC);
    if (pCreature != NULL && pCreature->m_bPlayerCharacter)
    {
        pFaction = pCreature->GetFaction();
        if (pFaction != NULL)
        {
            pFaction->RemoveMember(oidPC);
        }
    }
    return 0;
}
// PC 0x00541C00  Xbox 0x00266CF0
int CSWVirtualMachineCommands::ExecuteCommandRemovePartyMember(int nCommand,
                                                               int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWPartyTable* pPartyTable;
    OBJECT_ID oidNPC;
    BOOL bResult;
    CClientExoApp* pClientExoApp;
    CSWCCreature* pClientCreature;
    CSWSCreature* pServerCreature;
    int nNPC;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPartyTable = pServerExoApp->GetPartyTable();
    oidNPC = pPartyTable->GetNPCObject(nNPC, FALSE, TRUE);
    bResult = pPartyTable->RemoveMember(nNPC);
    if (bResult)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientCreature = pClientExoApp->GetCreatureByGameObjectID(
            pClientExoApp->ServerToClientObjectId(oidNPC));
        pServerCreature = pServerExoApp->GetCreatureByGameObjectID(oidNPC);
        if (pClientCreature != NULL)
        {
            pClientCreature->SetInParty(FALSE);
        }
        if (pServerCreature != NULL)
        {
            pServerCreature->SetInParty(FALSE, TRUE);
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}

inline unsigned char CSWSpell::GetInnateLevel() { return m_nInnateLevel; }
inline unsigned char CSWSpell::GetUserType() { return m_nUserType; }
inline BOOL CSWSCreature::GetLastItemCastSpell() { return m_bLastItemCastSpell; }
// PC 0x00541CC0  Xbox 0x00266DB0
int CSWVirtualMachineCommands::ExecuteCommandResistSpell(int nCommand,
                                                       int nArgs)
{
    OBJECT_ID oidCaster;
    OBJECT_ID oidTarget;
    CGameObject* pCasterGameObject;
    CGameObject* pTargetGameObject;
    CGameObject* pOwnerGameObject;
    CSWSCreature* pCasterCreature;
    CSWSCreature* pTargetCreature;
    CSWSpell* pSpell;
    int nSpellLevel;
    int nResult;
    int nForceResistance;
    int nRoll;
    CSWCCMessageData* pMessageData;
    CSWSPlayer* pPlayer;

    BOOL bStackPopObject = g_pVirtualMachine->StackPopObject(&oidCaster);
    if (!bStackPopObject)
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pCasterGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidCaster);
    pTargetGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pCasterGameObject != NULL && pTargetGameObject != NULL)
    {
        int nSpellId = pCasterGameObject->AsSWSObject()->m_nLastSpellId;
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
        if (pSpell != NULL)
        {
            pOwnerGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(
                m_oidObject);
            if (pOwnerGameObject != NULL &&
                pOwnerGameObject->AsSWSAreaOfEffectObject() != NULL)
            {
                nSpellLevel =
                    pOwnerGameObject->AsSWSAreaOfEffectObject()->m_nSpellLevel;
            }
            else if (pCasterGameObject->m_nObjectType ==
                     CGameObject::OBJECT_TYPE_CREATURE)
            {
                pCasterCreature = pCasterGameObject->AsSWSCreature();
                if (pCasterCreature->GetLastItemCastSpell() == TRUE)
                {
                    nSpellLevel = pCasterCreature->m_nLastItemCastSpellLevel;
                }
                else
                {
                    unsigned char nClass = pCasterCreature->m_nLastSpellCastMultiClass;

                    if (nClass == CSWSObject::CASTING_CLASS_INNATE_FF ||
                        nClass == CSWSObject::CASTING_CLASS_INNATE_FE)
                    {
                        nSpellLevel = pSpell->GetInnateLevel() * 2 - 1;
                    }
                    else
                    {
                        nSpellLevel = pCasterCreature->GetStats()->GetLevel();
                    }
                }
            }
            else
            {
                nSpellLevel = pSpell->GetInnateLevel() * 2 - 1;
            }

            if (pTargetGameObject->m_nObjectType ==
                CGameObject::OBJECT_TYPE_CREATURE)
            {
                pTargetCreature = pTargetGameObject->AsSWSCreature();
                nResult = pTargetCreature->DoSpellLevelAbsorption(
                    pCasterGameObject->AsSWSObject());
                if (nResult == CSWSObject::SPELL_RESISTANCE_UNRESOLVED)
                {
                    nResult = pTargetCreature->DoSpellImmunity(
                        pCasterGameObject->AsSWSObject());
                }

                nForceResistance = 0;
                if (nResult == CSWSObject::SPELL_RESISTANCE_UNRESOLVED)
                {
                    if (pSpell->GetUserType() == CSWSpell::USER_TYPE_FORCE_POWER)
                    {
                        nForceResistance = (char)pTargetCreature->GetStats()
                                               ->GetForceResistance();
                        if (nForceResistance > 0)
                        {
                            int nTotal;
                            unsigned short nRollDice = g_pRules->RollDice(1, 20);
                            nRoll = nTotal = nRollDice;
                            nTotal += nSpellLevel;
                            if (nTotal < nForceResistance)
                            {
                                nResult =
                                    CSWSObject::SPELL_RESISTANCE_RESISTED;
                            }
                            else
                            {
                                nResult = 0;
                            }
                        }
                        else
                        {
                            nResult = 0;
                        }
                    }
                }
            }
            else
            {
                nResult = 0;
            }
        }
        else
        {
            nResult = 0;
        }
    }
    else
    {
        nResult = 0;
    }
    if (nResult == CSWSObject::SPELL_RESISTANCE_RESISTED)
    {
        pMessageData = new CSWCCMessageData;
        pMessageData->SetObjectID(0, oidTarget);
        pMessageData->SetInteger(0, 1);
        pPlayer = g_pAppManager->GetServerExoApp()
                      ->GetClientObjectByObjectId(oidCaster);
        if (pPlayer != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                              CSWSMessage::CC_MESSAGE_FORCE_RESISTANCE, pMessageData,
                                              NULL);
        }
        pPlayer = g_pAppManager->GetServerExoApp()
                      ->GetClientObjectByObjectId(oidTarget);
        if (pPlayer != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                              CSWSMessage::CC_MESSAGE_FORCE_RESISTANCE, pMessageData,
                                              NULL);
        }
        delete pMessageData;

        pMessageData = new CSWCCMessageData;
        pMessageData->SetObjectID(0, oidTarget);
        pMessageData->SetObjectID(1, oidCaster);
        pMessageData->SetInteger(0, nRoll);
        pMessageData->SetInteger(1, nSpellLevel);
        pMessageData->SetInteger(2, nForceResistance);
        pPlayer = g_pAppManager->GetServerExoApp()
                      ->GetClientObjectByObjectId(oidCaster);
        if (pPlayer != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                              CSWSMessage::CC_MESSAGE_SPELL_RESISTANCE_CHECK, pMessageData,
                                              NULL);
        }
        pPlayer = g_pAppManager->GetServerExoApp()
                      ->GetClientObjectByObjectId(oidTarget);
        if (pPlayer != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                              CSWSMessage::CC_MESSAGE_SPELL_RESISTANCE_CHECK, pMessageData,
                                              NULL);
        }
        delete pMessageData;
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x005420B0  Xbox 0x002671A0
int CSWVirtualMachineCommands::ExecuteCommandRollDice(int nCommand, int nArgs)
{

    int nNumDice = 1;
    int nDie;

    switch (nCommand)
    {
    case COMMAND_D2: nDie = 2; break;
    case COMMAND_D3: nDie = 3; break;
    case COMMAND_D4: nDie = 4; break;
    case COMMAND_D6: nDie = 6; break;
    case COMMAND_D8: nDie = 8; break;
    case COMMAND_D10: nDie = 10; break;
    case COMMAND_D12: nDie = 12; break;
    case COMMAND_D20: nDie = 20; break;
    case COMMAND_D100: nDie = 100; break;
    }

    if (nArgs == 1)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nNumDice))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nNumDice <= 1)
    {
        nNumDice = 1;
    }

    int nResult = g_pRules->RollDice(nNumDice, nDie);
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005421A0  Xbox 0x00267290
int CSWVirtualMachineCommands::ExecuteCommandSaveNPCState(int nCommand,
                                                          int nArgs)
{
    int nNPC;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SaveMember(nNPC, FALSE);
    return 0;
}
// PC 0x005421E0  Xbox 0x002672D0
int CSWVirtualMachineCommands::ExecuteCommandSavingThrow(int nCommand, int nArgs)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    OBJECT_ID oidSaveVersus = m_oidObject;
    int nDC;
    int nSaveVsType;
    CGameObject* pObject;
    int nSaveType;
    int nResult = 0;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nSaveVsType))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopObject(&oidSaveVersus))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) == CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
    {
        switch (nCommand)
        {
        case COMMAND_FORTITUDE_SAVE:
            nSaveType = CSWSCreature::SAVING_THROW_FORT;
            break;
        case COMMAND_REFLEX_SAVE:
            nSaveType = CSWSCreature::SAVING_THROW_REFLEX;
            break;
        case COMMAND_WILL_SAVE:
            nSaveType = CSWSCreature::SAVING_THROW_WILL;
            break;
        }
        nResult = pObject->AsSWSCreature()->SavingThrowRoll(
            nSaveType, (unsigned short)nDC, (unsigned char)nSaveVsType,
            oidSaveVersus);
    }

    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00542300  Xbox 0x002673F0
int CSWVirtualMachineCommands::ExecuteCommandSendMessageToPC(int nCommand,
                                                             int nArgs)
{
    CExoString sMessage;
    OBJECT_ID oidPC;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWCCMessageData* pMessageData;

    if (nArgs != 2)
    {
        EXOXBOXASSERT(0);
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sMessage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidPC);
    if (pCreature != NULL)
    {
        pMessageData = new CSWCCMessageData();
        pMessageData->SetString(0, sMessage);
        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_CUSTOM_STRING, pMessageData);
    }
    return 0;
}
// PC 0x00542410  Xbox 0x00267500
int CSWVirtualMachineCommands::ExecuteCommandSetAreaTransitionBMP(int nCommand,
                                                                  int nArgs)
{
    int nResult;
    int nPredefinedAreaTransition;
    CExoString sCustomAreaTransitionBMP;
    CServerExoApp* pServerExoApp;
    CSWSPlayer* pPlayer;

    nResult = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nPredefinedAreaTransition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sCustomAreaTransitionBMP))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlayer = pServerExoApp->GetClientObjectByObjectId(m_oidObject);
    if (pPlayer != NULL)
    {
        pPlayer->SetAreaTransitionBMP(nPredefinedAreaTransition,
                                      sCustomAreaTransitionBMP);
    }
    nResult = -1;
    return 0;
}
// PC 0x005424E0  Xbox 0x002675D0
int CSWVirtualMachineCommands::ExecuteCommandSetAreaUnescapable(int nCommand,
                                                                int nArgs)
{
    int nUnescapable;
    CServerExoApp* pServerExoApp;
    CSWSModule* pModule;
    CSWSArea* pArea;

    if (!g_pVirtualMachine->StackPopInteger(&nUnescapable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pModule = pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        pArea = pModule->GetArea();
        if (pArea != NULL)
        {
            pArea->m_bUnescapable = nUnescapable;
        }
    }
    return 0;
}
// PC 0x00542530  Xbox 0x00267620
int CSWVirtualMachineCommands::ExecuteCommandSetCameraLocation(int nCommand,
                                                               int nArgs)
{

    float fFacing;
    CGameObject* pGameObject;
    float fPitch;
    float fDistance;
    BOOL bTransition;
    int nCameraMode;

    if (!g_pVirtualMachine->StackPopFloat(&fFacing))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
#ifdef _XBOX
    fFacing *= RAD_TO_DEG; nCameraMode = 1; fPitch = 0.0f; fDistance = 0.0f; bTransition = FALSE;
#else
    nCameraMode = 1; fPitch = 0.0f; fFacing *= RAD_TO_DEG; fDistance = 0.0f; bTransition = FALSE;
#endif
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                        &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSCreature() != NULL &&
            pGameObject->AsSWSCreature()->m_bCommandable)
        {

            pGameObject->AsSWSCreature()->AddAction(CSWSObject::ACTION_ORIENT_CAMERA,
                CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_INTEGER,
                &nCameraMode, CSWSObject::ACTION_PARAM_FLOAT, &fFacing,
                CSWSObject::ACTION_PARAM_FLOAT, &fPitch,
                CSWSObject::ACTION_PARAM_FLOAT, &fDistance,
                CSWSObject::ACTION_PARAM_INTEGER, &bTransition, 0, NULL, 0,
                NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
    return 0;
}
// PC 0x00542640  Xbox 0x00267730
int CSWVirtualMachineCommands::ExecuteCommandSetCameraMode(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidPlayer;
    int nCameraMode;
    CServerExoApp* pServerExoApp;
    CSWSPlayer* pPlayer;
    CSWSMessage* pMessage;

    if (!g_pVirtualMachine->StackPopObject(&oidPlayer))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCameraMode))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlayer = pServerExoApp->GetClientObjectByObjectId(oidPlayer);
    if (pPlayer != NULL)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pMessage = pServerExoApp->GetSWSMessage();
        if (pMessage != NULL)
        {
            pMessage->SendServerToPlayerCamera_SetMode(pPlayer, nCameraMode);
        }
    }
    return 0;
}
// PC 0x005426C0  Xbox 0x002677B0
int CSWVirtualMachineCommands::ExecuteCommandSetCommandable(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidTarget;
    CGameObject* pObject;
    BOOL bCommandable;
    CServerExoApp* pServerExoApp;

    oidTarget = m_oidObject;
    if (!g_pVirtualMachine->StackPopInteger(&bCommandable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2 &&
        !g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
            ->GetGameObject(oidTarget, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        ((CSWSObject*)pObject)->m_bCommandable = bCommandable != FALSE;
    }
    return 0;
}
// PC 0x00542760  Xbox 0x00267840
int CSWVirtualMachineCommands::ExecuteCommandSetEncounterData(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidEncounter;
    int nValue;
    CServerExoApp* pServerExoApp;
    CSWSEncounter* pEncounter;

    oidEncounter = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidEncounter))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pEncounter = pServerExoApp->GetEncounterByGameObjectID(oidEncounter);
    if (pEncounter != NULL)
    {
        if (nCommand == COMMAND_SET_ENCOUNTER_ACTIVE)
        {
            pEncounter->SetActive(nValue);
            return 0;
        }
        else if (nCommand == COMMAND_SET_ENCOUNTER_DIFFICULTY)
        {
            pEncounter->SetDifficulty(nValue);
            return 0;
        }
        else if (nCommand == COMMAND_SET_ENCOUNTER_SPAWNS_MAX)
        {
            pEncounter->m_nRespawns = nValue;
            return 0;
        }
        else if (nCommand == COMMAND_SET_ENCOUNTER_SPAWNS_CURRENT)
        {
            pEncounter->m_nCurrentSpawns = nValue;
        }
    }
    return 0;
}
// PC 0x00542830  Xbox 0x00267910
int CSWVirtualMachineCommands::ExecuteCommandSetFacing(int nCommand, int nArgs)
{

    Vector vOrientation;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    bool bSetOrientation = false;
    Vector vTarget;

    if (nCommand == COMMAND_SET_FACING)
    {
        float fDirection;
        if (!g_pVirtualMachine->StackPopFloat(&fDirection))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        fDirection *= (float)SWVM_DEGREES_TO_RADIANS;
        vOrientation = Vector((float)cos(fDirection),
                              (float)sin(fDirection), 0.0f);
        bSetOrientation = true;
    }
    else if (nCommand == COMMAND_SET_FACING_POINT)
    {
        if (!g_pVirtualMachine->StackPopVector(&vTarget))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CSWSObject* pObject;
    if (pObjectArray->GetGameObject(m_oidObject, (CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        if (nCommand == COMMAND_SET_FACING_POINT)
        {
            Vector vDirection = vTarget - pObject->m_vPosition;
            if (vDirection.m_fX != 0.0f || vDirection.m_fY != 0.0f ||
                vDirection.m_fZ != 0.0f)
            {
                vOrientation = normalize(vDirection);
                bSetOrientation = true;
            }
        }

        if (m_nCommandContext == COMMAND_CONTEXT_SERVER && bSetOrientation)
        {
            CSWCObject* pClientObject =
                g_pAppManager->m_pClientExoApp->GetGameObject(
                    g_pAppManager->m_pClientExoApp->ServerToClientObjectId(
                        pObject->m_nId));
            if (pClientObject != NULL && pClientObject->AsSWCCreature() != NULL)
            {
                pClientObject->AsSWCCreature()->SetLockOrientationToObject(
                    OBJECT_INVALID, FALSE);
            }
            pObject->SetLockOrientationToObject(OBJECT_INVALID);
            pObject->SetOrientation(vOrientation);
        }
    }
    return 0;
}
// PC 0x00542A50  Xbox 0x00267B30
int CSWVirtualMachineCommands::ExecuteCommandSetGlobalLocation(int nCommand,
                                                               int nArgs)
{
    CExoString sIdentifier;
    void* pStructure;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                 &pStructure))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pStructure != NULL)
    {
        CScriptLocation* pLocation = (CScriptLocation*)pStructure;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->GetGlobalVariableTable()
            ->SetValueLocation(sIdentifier, *pLocation);
        delete (CScriptLocation*)pStructure;
        pStructure = NULL;
    }
    return 0;
}
// PC 0x00542B60  Xbox 0x00267C40
int CSWVirtualMachineCommands::ExecuteCommandSetGlobalNumber(int nCommand,
                                                             int nArgs)
{
    CExoString sIdentifier;
    int nValue;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }

    switch (nCommand)
    {
        case COMMAND_SET_GLOBAL_BOOLEAN:
        {
            BOOL bValue = (nValue != 0);
            pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->GetGlobalVariableTable()->SetValueBoolean(sIdentifier,
                                                                   bValue);
            break;
        }
        case COMMAND_SET_GLOBAL_NUMBER:
            pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->GetGlobalVariableTable()->SetValueNumber(sIdentifier,
                                                                  nValue);
            break;
#ifdef _XBOX
        default:
            EXOXBOXASSERT(0);
            break;
#endif
    }
    return 0;
}
// PC 0x00542C60  Xbox 0x00267D40
int CSWVirtualMachineCommands::ExecuteCommandSetGlobalString(int nCommand,
                                                             int nArgs)
{
    CExoString sIdentifier;
    CExoString sValue;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopString(&sIdentifier))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetGlobalVariableTable()->SetValueString(sIdentifier,
                                                            sValue);
    return 0;
}
// PC 0x00542D50  Xbox 0x00267E30
int CSWVirtualMachineCommands::ExecuteCommandSetIdentified(int nCommand,
                                                           int nArgs)
{
    OBJECT_ID oidItem;
    int nIdentified;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIdentified))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->SetIdentified(nIdentified);
    }
    return 0;
}
// PC 0x00542DC0  Xbox 0x00267E90
int CSWVirtualMachineCommands::ExecuteCommandSetIsDestroyable(int nCommand,
                                                              int nArgs)
{
    BOOL bDestroyable;
    BOOL bRaiseable = TRUE;
    BOOL bSelectableWhenDead = FALSE;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;
    CSWSCreature* pCreature;
    CServerAIMaster* pAIMaster;

    if (!g_pVirtualMachine->StackPopInteger(&bDestroyable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bRaiseable))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&bSelectableWhenDead))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            m_oidObject, (CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
    {
        pObject->m_bDestroyable = bDestroyable != FALSE;
        if (pObject->m_bDestroyable == TRUE)
        {
            pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL && pCreature->GetDead() &&
                !pCreature->m_bInParty)
            {
                pCreature->SetLockOrientationToObject(
                    CGameObjectArray::INVALIDOBJID, FALSE);
                if (!pCreature->m_bPlayerCharacter)
                {
                    pAIMaster =
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster();
                    pAIMaster->AddEventDeltaTime(
                        0, 3000, pCreature->m_oidLastKiller, pCreature->GetId(),
                        CServerAIMaster::EVENT_DESTROY_OBJECT);
                }
            }
        }
        pObject->m_bRaiseable = bRaiseable;
        pObject->m_bDeadSelectable = bSelectableWhenDead;
    }
    return 0;
}
// PC 0x00542F10  Xbox 0x00267FE0
int CSWVirtualMachineCommands::ExecuteCommandSetLightsaberPowered(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidCreature;
    int nOverride;
    int nPowered;
    int nShowTransition;
    CClientExoApp* pClientExoApp;
    OBJECT_ID oidResult;
    CSWCCreature* pSWCCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nOverride))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPowered))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nShowTransition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    oidResult = pClientExoApp->ServerToClientObjectId(oidCreature);
    pSWCCreature = pClientExoApp->GetCreatureByGameObjectID(oidResult);
    if (pSWCCreature != NULL)
    {
        pSWCCreature->SetOverrideLightsaberState(nOverride, nPowered,
                                                 nShowTransition);
    }
    return 0;
}
// PC 0x00542FB0  Xbox 0x00268080
int CSWVirtualMachineCommands::ExecuteCommandSetListening(int nCommand,
                                                          int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bListening;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject) ||
        !g_pVirtualMachine->StackPopInteger(&bListening))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        pObject->m_bListening = bListening;
    }
    return 0;
}
// PC 0x00543030  Xbox 0x00268100
int CSWVirtualMachineCommands::ExecuteCommandSetListenString(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidObject;
    CExoString sPattern;
    int nNumber;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject) ||
        !g_pVirtualMachine->StackPopString(&sPattern) ||
        !g_pVirtualMachine->StackPopInteger(&nNumber))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        pObject->SetListenExpression(sPattern, nNumber);
    }
    return 0;
}
// PC 0x00543130  Xbox 0x002681F0
int CSWVirtualMachineCommands::ExecuteCommandSetLocalValue(int nCommand,
                                                          int nArgs)
{

    OBJECT_ID oidObject;
    int nIndex;
    int nValue;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        CSWVarTable* pVarTable;
        int nObjectType = pGameObject->m_nObjectType;
        if (nObjectType == CGameObject::OBJECT_TYPE_AREA)
        {
            pVarTable = &pGameObject->AsSWSArea()->m_lVarTable;
        }
        else if (nObjectType == CGameObject::OBJECT_TYPE_MODULE)
        {
            pVarTable = &pGameObject->AsSWSModule()->m_lVarTable;
        }
        else
        {
            pVarTable = &((CSWSObject*)pGameObject)->m_lVarTable;
        }
        if (pVarTable != NULL)
        {
            switch (nCommand)
            {
            case COMMAND_SET_LOCAL_BOOLEAN:
                pVarTable->SetLocalBoolean(nIndex, nValue);
                break;
            case COMMAND_SET_LOCAL_NUMBER:
                if (nValue < SWVARTABLE_LOCAL_NUMBER_MIN ||
                    nValue > SWVARTABLE_LOCAL_NUMBER_MAX)
                {

                    EXOLOG("SetLocalNumber on %s: value %d out of range\n",
                           ((CSWSObject*)pGameObject)->m_sTag.CStr(), nValue);
                    EXOLOG("SetLocalNumber on %s failed\n",
                           ((CSWSObject*)pGameObject)->m_sTag.CStr());
                }
                else
                {
                    pVarTable->SetLocalNumber(nIndex, (unsigned char)nValue);
                }
                break;
            }
        }
    }
    return 0;
}
// PC 0x00543240  Xbox 0x00268300
int CSWVirtualMachineCommands::ExecuteCommandSetLocked(int nCommand, int nArgs)
{
    BOOL bLocked = FALSE;
    OBJECT_ID oidTarget;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bLocked))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) == CGameObjectArray::SUCCESS)
    {
        if (pObject->AsSWSDoor() != NULL)
        {
            pObject->AsSWSDoor()->SetLocked(bLocked);
        }
        else if (pObject->AsSWSPlaceable() != NULL)
        {
            pObject->AsSWSPlaceable()->SetLocked(bLocked);
        }
    }
    return 0;
}
// PC 0x00543300  Xbox 0x002683C0
int CSWVirtualMachineCommands::ExecuteCommandSetNPCSelectability(int nCommand,
                                                                 int nArgs)
{
    int nNPC;
    int nSelectability;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSelectability))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetNPCSelectability(nNPC, nSelectability);
    return 0;
}
// PC 0x00543360  Xbox 0x00268420
int CSWVirtualMachineCommands::ExecuteCommandSetPlaceableIllumination(
    int nCommand, int nArgs)
{
    OBJECT_ID oidPlaceable;
    int nIlluminate;
    CServerExoApp* pServerExoApp;
    CSWSPlaceable* pPlaceable;

    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIlluminate))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pPlaceable =
        pServerExoApp->GetPlaceableByGameObjectID(oidPlaceable);
    if (pPlaceable != NULL)
    {
        pPlaceable->SetLightIsOn(nIlluminate);
    }
    return 0;
}
// PC 0x005433D0  Xbox 0x00268480
int CSWVirtualMachineCommands::ExecuteCommandSetPlotFlag(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bPlot;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPlot))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
        pObject->m_bPlotObject = bPlot;
    }
    return 0;
}
// PC 0x00543450  Xbox 0x00268500
int CSWVirtualMachineCommands::ExecuteCommandSetRestrictMode(int nCommand,
                                                             int nArgs)
{
    int nRestrict;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nRestrict))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetModule() != NULL)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetModule())->GetArea() != NULL)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            ((pServerExoApp->GetModule())->GetArea())
                ->SetPlayerRestrictMode(nRestrict);
        }
    }
    return 0;
}
// PC 0x005434C0  Xbox 0x00268570
int CSWVirtualMachineCommands::ExecuteCommandSetReturnStrref(int nCommand,
                                                             int nArgs)
{
    int nReturnQueryStrRef;
    int nStrRef;
    BOOL bShow;
    CServerExoApp* pServerExoApp;

    nReturnQueryStrRef = 0;
    if (!g_pVirtualMachine->StackPopInteger(&bShow))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nReturnQueryStrRef))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetReturnStrref(bShow, nStrRef,
                                                    nReturnQueryStrRef);
    return 0;
}
// PC 0x00543550  Xbox 0x00268600
int CSWVirtualMachineCommands::ExecuteCommandSetSpeedBlurEffect(int nCommand,
                                                                int nArgs)
{
    BOOL bEnabled;

    if (!g_pVirtualMachine->StackPopInteger(&bEnabled))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        float fRatio = 0.75f;
        if (!g_pVirtualMachine->StackPopFloat(&fRatio))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        AurSetSpeedBlurRatio(fRatio);
    }
    if (bEnabled)
    {
        AurEnableSpeedBlur();
    }
    else
    {
        AurDisableSpeedBlur();
    }
    return 0;
}
// PC 0x005435C0  Xbox 0x00268670
int CSWVirtualMachineCommands::ExecuteCommandSetSubType(int nCommand, int nArgs)
{
    CGameEffect* pEffect;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    switch (nCommand)
    {
    case COMMAND_MAGICAL_EFFECT:
        pEffect->m_nSubType =
            (pEffect->m_nSubType & (unsigned short)~SUBTYPE_SUPERNATURAL) |
            SUBTYPE_MAGICAL;
        break;
    case COMMAND_SUPERNATURAL_EFFECT:
        pEffect->m_nSubType =
            (pEffect->m_nSubType & (unsigned short)~SUBTYPE_MAGICAL) |
            SUBTYPE_SUPERNATURAL;
        break;
    case COMMAND_EXTRAORDINARY_EFFECT:
        pEffect->m_nSubType |= CGameEffect::SUBTYPE_MASK;
        break;
    }
    if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_LINK)
    {
        pEffect->UpdateLinked();
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete (void*)pEffect;
    return 0;
}
// PC 0x00543670  Xbox 0x00268710
int CSWVirtualMachineCommands::ExecuteCommandSetTime(int nCommand, int nArgs)
{
    int nHour;
    int nMinute;
    int nSecond;
    int nMillisecond;
    CServerExoApp* pServerExoApp;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;

    if (!g_pVirtualMachine->StackPopInteger(&nHour))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMinute))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSecond))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMillisecond))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    (pServerExoApp->GetWorldTimer())
        ->AdvanceToTime(nHour, nMinute, nSecond, nMillisecond);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    (pServerExoApp->GetWorldTimer())
        ->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    (pServerExoApp->GetModule())
        ->UpdateTime(nCalendarDay, nTimeOfDay, 0);
    return 0;
}
// PC 0x00543740  Xbox 0x002687E0
int CSWVirtualMachineCommands::ExecuteCommandSetForcePowerUnsuccessful(
    int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    OBJECT_ID nResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    nResult = 0;
    oidCreature = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&nResult) ||
        !g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_nLastForcePowerSuccessful = nResult;
    }
    return 0;
}
// PC 0x005437B0  Xbox 0x00268850
int CSWVirtualMachineCommands::ExecuteCommandSetXP(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    int nXpAmount;
    CGameObject* pObject;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nXpAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nXpAmount >= 0)
    {
        unsigned long nExperience = nXpAmount;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()
                    ->GetGameObject(oidCreature, &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject != NULL)
        {
            pCreature = pObject->AsSWSCreature();
            if (pCreature != NULL)
            {
                pCreature->m_pStats->SetExperience(nExperience);
            }
        }
    }
    return 0;
}
// PC 0x00543840  Xbox 0x002688E0
int CSWVirtualMachineCommands::ExecuteCommandShipBuild(int nCommand, int nArgs)
{
    bShipBuild = TRUE;
    return g_pVirtualMachine->StackPushInteger(1) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00543870  Xbox 0x00268910
int CSWVirtualMachineCommands::ExecuteCommandShowLevelUpGUI(int nCommand,
                                                            int nArgs)
{
    BOOL bResult;

    bResult = g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowLevelUpGUI(TRUE);
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005438B0  Xbox 0x00268950
int CSWVirtualMachineCommands::ExecuteCommandShowPartySelection(int nCommand,
                                                                int nArgs)
{
    CExoString sExitScript;
    int nForceNPC1;
    int nForceNPC2;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopString(&sExitScript))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs == 3)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nForceNPC1))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        if (!g_pVirtualMachine->StackPopInteger(&nForceNPC2))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->ShowPartySelection(sExitScript, TRUE, nForceNPC1,
                                                      nForceNPC2);
    return 0;
}
// PC 0x00543990  Xbox 0x00268A30
int CSWVirtualMachineCommands::ExecuteCommandShowUpgradeScreen(int nCommand,
                                                               int nArgs)
{
    OBJECT_ID oidItem;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->ShowUpgradeScreen(oidItem);
    return 0;
}
// PC 0x005439D0  Xbox 0x00268A70
int CSWVirtualMachineCommands::ExecuteCommandSignalEvent(int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    void* pStructure;
    CGameObject* pCaller;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EVENT, &pStructure))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CScriptEvent* pEvent = (CScriptEvent*)pStructure;
    OBJECT_ID oidCaller = OBJECT_INVALID;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(m_oidObject, &pCaller) == CGameObjectArray::SUCCESS)
    {
        oidCaller = m_oidObject;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(oidObject, &pObject) == CGameObjectArray::SUCCESS)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCaller, oidObject, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    return 0;
}
// PC 0x00543AA0  Xbox 0x00268B40
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetFixedVariance(
    int nCommand, int nArgs)
{
    OBJECT_ID oidSoundObject;
    float fFixedVariance;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSoundObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSoundObject);
    if (pSoundObject != NULL)
    {
        fFixedVariance = pSoundObject->m_fFixedVariance;
    }
    return g_pVirtualMachine->StackPushFloat(fFixedVariance) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00543B10  Xbox 0x00268BB0
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetPitchVariation(
    int nCommand, int nArgs)
{
    OBJECT_ID oidSoundObject;
    float fPitchVariation;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSoundObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSoundObject);
    if (pSoundObject != NULL)
    {
        fPitchVariation = pSoundObject->m_fPitchVariation;
    }
    return g_pVirtualMachine->StackPushFloat(fPitchVariation) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00543B80  Xbox 0x00268C20
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetVolume(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidSound;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        nResult = pSoundObject->m_nVolume;
    }
    else
    {
        nResult = oidSound;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00543BE0  Xbox 0x00268C80
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectPlay(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidSound;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->Play();
    }
    return 0;
}
// PC 0x00543C30  Xbox 0x00268CC0
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetFixedVariance(
    int nCommand, int nArgs)
{
    OBJECT_ID oidSound;
    float fFixedVariance;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fFixedVariance))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->ChangeFixedVariance(fFixedVariance);
    }
    return 0;
}
// PC 0x00543CA0  Xbox 0x00268D20
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetPitchVariation(
    int nCommand, int nArgs)
{
    OBJECT_ID oidSound;
    float fVariance;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fVariance))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->ChangePitchVariation(fVariance);
    }
    return 0;
}
// PC 0x00543D10  Xbox 0x00268D80
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetPosition(int nCommand,
                                                                    int nArgs)
{
    OBJECT_ID oidSound;
    Vector vPosition;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->ChangePosition(vPosition);
    }
    return 0;
}
// PC 0x00543DA0  Xbox 0x00268E10
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetVolume(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidSound;
    int nVolume;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nVolume))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->ChangeVolume(nVolume);
    }
    return 0;
}
// PC 0x00543E10  Xbox 0x00268E70
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectStop(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidSound;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->Stop();
    }
    return 0;
}
// PC 0x00543E60  Xbox 0x00268EB0
int CSWVirtualMachineCommands::ExecuteCommandSoundObjectFadeAndStop(
    int nCommand, int nArgs)
{
    unsigned long oidSound;
    float fSeconds;
    unsigned long nFadeTime;
    CServerExoApp* pServerExoApp;
    CSWSSoundObject* pSoundObject;

    if (!g_pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nFadeTime = (int)(fSeconds * 1000.0f);
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSoundObject = pServerExoApp->GetSoundObjectByGameObjectID(oidSound);
    if (pSoundObject != NULL)
    {
        pSoundObject->FadeAndStop(nFadeTime);
    }
    return 0;
}
// PC 0x00543ED0  Xbox 0x00268F20
int CSWVirtualMachineCommands::ExecuteCommandSpawnAvailableNPC(int nCommand,
                                                              int nArgs)
{
    int nNPC;
    CScriptLocation* pLocation;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (!g_pVirtualMachine->StackPushObject(pServerExoApp->GetPartyTable()->SpawnNPC(
            nNPC, TRUE, pLocation->m_vPosition, pLocation->m_vOrientation, TRUE)))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pLocation;
    return 0;
}
// PC 0x00543F70  Xbox 0x00268FC0
int CSWVirtualMachineCommands::ExecuteCommandSpeakOneLinerConversation(
    int nCommand, int nArgs)
{
    CExoString sDialogResRef("");
    OBJECT_ID oidTokenTarget = OBJECT_INVALID;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CGameObject* pObject;

    if (nArgs >= 1 && !g_pVirtualMachine->StackPopString(&sDialogResRef))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (nArgs >= 2 && !g_pVirtualMachine->StackPopObject(&oidTokenTarget))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER &&
        pObjectArray->GetGameObject(m_oidObject, &pObject) ==
            CGameObjectArray::SUCCESS &&
        pObject->AsSWSObject() != NULL)
    {
        pObject->AsSWSObject()->RunDialogOneLiner(sDialogResRef,
                                                     oidTokenTarget);
    }
    return 0;
}
// PC 0x00544090  Xbox 0x002690E0
int CSWVirtualMachineCommands::ExecuteCommandSpeakString(int nCommand, int nArgs)
{
    CExoString sString;
    int nTalkVolume;
    CSWSObject* pObject;
    int nTalkType;

    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nTalkVolume))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                m_oidObject, (CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS)
        {

            nTalkType = CSWMessage::CHAT_TALK;
            if (nTalkVolume == TALKVOLUME_WHISPER)
            {
                nTalkType = CSWMessage::CHAT_WHISPER;
            }
            else if (nTalkVolume == TALKVOLUME_SHOUT)
            {
                nTalkType = CSWMessage::CHAT_SHOUT;
            }
            else if (nTalkVolume == TALKVOLUME_SILENT_TALK)
            {
                nTalkType = CSWMessage::CHAT_DIALOG;
            }
            else if (nTalkVolume == TALKVOLUME_SILENT_SHOUT)
            {
                nTalkType = CSWMessage::CHAT_DIALOG_SHOUT;
            }
            if (pObject != NULL)
            {
                if (nCommand == COMMAND_SPEAK_STRING)
                {
                    CExoString sTargetName("");
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()
                        ->SendServerToPlayerChatMessage(nTalkType, m_oidObject,
                                                        sString, -1, sTargetName);
                }
                else if (pObject->m_bCommandable)
                {
                    pObject->AddAction(CSWSObject::ACTION_SPEAK_STRING,
                        CSWSObject::ACTION_GROUP_NEW,
                        CSWSObject::ACTION_PARAM_STRING, &sString,
                        CSWSObject::ACTION_PARAM_INTEGER, &nTalkType, 0, NULL,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL);
                }
            }
        }
    }
    return 0;
}
// PC 0x00544270  Xbox 0x002692C0
int CSWVirtualMachineCommands::ExecuteCommandSpeakStrRef(int nCommand, int nArgs)
{
    int nStrRef;
    int nTalkVolume;
    CGameObject* pGameObject;
    BOOL bValidObject;
    int nTalkType;

    if (!g_pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nTalkVolume))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bValidObject = FALSE;
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        bValidObject = pServerExoApp->GetObjectArray()->GetGameObject(
                           m_oidObject, &pGameObject) ==
                       CGameObjectArray::SUCCESS;
    }
    if (bValidObject == TRUE)
    {

        nTalkType = CSWMessage::CHAT_STRREF_TALK;
        if (nTalkVolume == TALKVOLUME_WHISPER)
        {
            nTalkType = CSWMessage::CHAT_STRREF_WHISPER;
        }
        else if (nTalkVolume == TALKVOLUME_SHOUT)
        {
            nTalkType = CSWMessage::CHAT_STRREF_SHOUT;
        }
        if (pGameObject->AsSWSObject() != NULL &&
            pGameObject->AsSWSObject()->m_bCommandable)
        {

            pGameObject->AsSWSObject()->AddAction(CSWSObject::ACTION_SPEAK_STR_REF,
                CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_INTEGER, &nStrRef,
                CSWSObject::ACTION_PARAM_INTEGER, &nTalkType, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
    return 0;
}
// PC 0x00544390  Xbox 0x002693E0
int CSWVirtualMachineCommands::ExecuteCommandStartNewModule(int nCommand,
                                                          int nArgs)
{

    CExoString sModuleName;
    if (!g_pVirtualMachine->StackPopString(&sModuleName))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoString sWayPoint;
    if (!g_pVirtualMachine->StackPopString(&sWayPoint))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoString sMovie1;
    if (!g_pVirtualMachine->StackPopString(&sMovie1))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoString sMovie2;
    if (!g_pVirtualMachine->StackPopString(&sMovie2))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoString sMovie3;
    CExoString sMovie4;
    CExoString sMovie5;
    CExoString sMovie6;
    if (nArgs > 4)
    {
        if (!g_pVirtualMachine->StackPopString(&sMovie3) ||
            !g_pVirtualMachine->StackPopString(&sMovie4) ||
            !g_pVirtualMachine->StackPopString(&sMovie5) ||
            !g_pVirtualMachine->StackPopString(&sMovie6))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pServerExoApp->SetMoveToModulePending(TRUE);
    pServerExoApp->SetMoveToModuleString(sModuleName);
    pServerExoApp->SetMoveToModuleStartWaypoint(sWayPoint);
    pClientExoApp->AddMoveToModuleMovie(sMovie1);
    pClientExoApp->AddMoveToModuleMovie(sMovie2);
    pClientExoApp->AddMoveToModuleMovie(sMovie3);
    pClientExoApp->AddMoveToModuleMovie(sMovie4);
    pClientExoApp->AddMoveToModuleMovie(sMovie5);
    pClientExoApp->AddMoveToModuleMovie(sMovie6);

    CGuiInGame* pGuiInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGuiInGame != NULL &&
        (pGuiInGame->m_nGlobalDialogState != 0 ||
         pGuiInGame->m_bTransitionScriptRunning))
    {
        Vector vColor;
        pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->StartGlobalFade(FALSE, 0.0f, 0.0f, vColor);
    }
    return 0;
}
// PC 0x005446C0  Xbox 0x00269710
int CSWVirtualMachineCommands::ExecuteCommandStopRumblePattern(int nCommand,
                                                               int nArgs)
{
    int nPattern;
    CClientExoApp* pClientExoApp;
    int nResult;

    if (!g_pVirtualMachine->StackPopInteger(&nPattern))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    nResult = pClientExoApp->StopRumblePattern(nPattern);
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00544710  Xbox 0x00269760
int CSWVirtualMachineCommands::ExecuteCommandStringConversions(int nCommand,
                                                               int nArgs)
{

    CExoString sNumber;

    if (!g_pVirtualMachine->StackPopString(&sNumber))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    if (nCommand == COMMAND_STRING_TO_INT)
    {
        if (!g_pVirtualMachine->StackPushInteger(atoi(sNumber.CStr())))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        if (!g_pVirtualMachine->StackPushFloat((float)atof(sNumber.CStr())))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }

    return 0;
}
// PC 0x00544830  Xbox 0x00269850
int CSWVirtualMachineCommands::ExecuteCommandSurrenderToEnemies(
    int nCommand, int nArgs)
{
    CGameObject* pGameObject;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER &&
        pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        if (pCreature != NULL && !pCreature->m_pStats->m_bIsPC)
        {
            if (nCommand == COMMAND_ACTION_SURRENDER_TO_ENEMIES)
            {

                pCreature->AddAction(CSWSObject::ACTION_SURRENDER_TO_ENEMIES,
                    CSWSObject::ACTION_GROUP_NEW, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
            else if (nCommand == COMMAND_SURRENDER_TO_ENEMIES)
            {
                pCreature->SurrenderToEnemies(FALSE);
            }
            else if (nCommand == COMMAND_SURRENDER_RETAIN_BUFFS)
            {
                pCreature->SurrenderToEnemies(TRUE);
            }
        }
    }
    return 0;
}
// PC 0x00544910  Xbox 0x00269930
int CSWVirtualMachineCommands::ExecuteCommandSwitchPlayerCreature(int nCommand,
                                                                  int nArgs)
{
    int nNPC;
    CServerExoApp* pServerExoApp;
    BOOL bSwitched;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bSwitched = pServerExoApp->GetPartyTable()->SwitchPlayerCharacter(nNPC);
    return g_pVirtualMachine->StackPushInteger(bSwitched) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00544970  Xbox 0x00269990
int CSWVirtualMachineCommands::ExecuteCommandTakeGoldFromCreature(int nCommand,
                                                               int nArgs)
{

    int nAmount;
    OBJECT_ID oidCreature;
    BOOL bDestroy;

    if (!g_pVirtualMachine->StackPopInteger(&nAmount))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bDestroy))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nAmount > 0)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
        if (pCreature != NULL)
        {
            if (nAmount > pCreature->GetGold())
            {
                nAmount = pCreature->GetGold();
            }
            if (nAmount > 0)
            {
                pServerExoApp = g_pAppManager->GetServerExoApp();
                CSWSObject* pCaller = pServerExoApp->GetGameObject(m_oidObject)->AsSWSObject();
                if (pCaller != NULL)
                {
                    if (pCaller->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
                    {
                        pCreature->RemoveGold(nAmount);
                        if (!bDestroy)
                        {
                            CSWSCreature* pRecipient =
                                pCaller->AsSWSCreature();
                            if (pRecipient != NULL)
                            {
                                pRecipient->AddGold(nAmount);
                            }
                        }
                    }
                    else if (pCaller->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
                    {
                        pCreature->RemoveGold(nAmount);
                        if (!bDestroy)
                        {
                            CSWSPlaceable* pPlaceable = pCaller->AsSWSPlaceable();
                            if (pPlaceable != NULL && pPlaceable->m_bHasInventory &&
                                pPlaceable->m_pcItemRepository != NULL)
                            {
                                CSWSItem* pGold = new CSWSItem(OBJECT_INVALID);
                                CResRef cTemplate("g_i_credits001");
                                pGold->LoadFromTemplate(cTemplate);
                                pGold->m_nStackSize = nAmount;
                                pPlaceable->AcquireItem(&pGold, OBJECT_INVALID, TRUE);
                            }
                        }
                    }
                    else if (pCaller->m_nObjectType == SW_OBJECT_TYPE_ITEM)
                    {
                        pCreature->RemoveGold(nAmount);
                        if (!bDestroy)
                        {
                            CSWSItem* pContainer = pCaller->AsSWSItem();
                            if (pContainer != NULL && g_pRules->m_pBaseItemArray
                                    ->GetBaseItem(pContainer->GetBaseItemType())
                                    ->m_bContainer)
                            {
                                CItemRepository* pRepository = pContainer->m_pItemRepository;
                                if (pRepository != NULL)
                                {
                                    CSWSItem* pGold = new CSWSItem(OBJECT_INVALID);
                                    CResRef cTemplate("g_i_credits001");
                                    pGold->LoadFromTemplate(cTemplate);
                                    pGold->m_nStackSize = nAmount;
                                    pRepository->AddItem(&pGold, TRUE, FALSE, TRUE);
                                }
                            }
                        }
                    }
                    else
                    {
                        pCreature->RemoveGold(nAmount);
                    }
                    if (pCreature->m_bInParty)
                    {
                        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
                        pClientExoApp->GetInGameGui()->UpdateStatus(GUI_STATUS_CREDITS, -nAmount);
                    }
                }
            }
        }
    }
    return 0;
}
// PC 0x00544C70  Xbox 0x00269C90
int CSWVirtualMachineCommands::ExecuteCommandTalent(int nCommand, int nArgs)
{
    CScriptTalent* pTalent = new CScriptTalent;
    int nID;
    if (!g_pVirtualMachine->StackPopInteger(&nID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    if (nCommand == COMMAND_TALENT_SPELL)
    {
        pTalent->m_nType = CScriptTalent::TALENT_TYPE_SPELL;
    }
    else if (nCommand == COMMAND_TALENT_FEAT)
    {
        pTalent->m_nType = CScriptTalent::TALENT_TYPE_FEAT;
    }
    else if (nCommand == COMMAND_TALENT_SKILL)
    {
        pTalent->m_nType = CScriptTalent::TALENT_TYPE_SKILL;
    }
    pTalent->m_nID = nID;
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_TALENT, pTalent))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pTalent;
    return 0;
}
// PC 0x00544D70  Xbox 0x00269D90
int CSWVirtualMachineCommands::ExecuteCommandTalentAccess(int nCommand,
                                                        int nArgs)
{
    CScriptTalent* pTalent;
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_TALENT,
                                                  (void**)&pTalent))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    BOOL bResult = TRUE;
    int nCategory = 0;
    switch (nCommand)
    {
    case COMMAND_GET_TYPE_FROM_TALENT:
        bResult = g_pVirtualMachine->StackPushInteger(pTalent->m_nType);
        break;
    case COMMAND_GET_ID_FROM_TALENT:
        bResult = g_pVirtualMachine->StackPushInteger(pTalent->m_nID);
        break;
    case COMMAND_GET_CATEGORY_FROM_TALENT:

        if (pTalent->m_nType == CScriptTalent::TALENT_TYPE_SPELL)
        {
            CSWSpell* pSpell;
            int nID = pTalent->m_nID;
            pSpell = g_pRules->m_pSpellArray->GetSpell(nID);
            if (pSpell != NULL)
            {
                nCategory = pSpell->m_nCategory;
            }
        }
        else if (pTalent->m_nType == CScriptTalent::TALENT_TYPE_FEAT)
        {
            CSWFeat* pFeat = g_pRules->GetFeat((unsigned short)pTalent->m_nID);
            if (pFeat != NULL)
            {
                nCategory = pFeat->m_nCategory;
            }
        }
        bResult = g_pVirtualMachine->StackPushInteger(nCategory);
        break;
    }
    if (pTalent != NULL)
    {
        delete pTalent;
    }
    if (bResult)
        return 0;
    return VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00544E50  Xbox 0x00269E70
int CSWVirtualMachineCommands::ExecuteCommandTimeConversions(int nCommand,
                                                             int nArgs)
{
    float fSeconds = 0.0f;
    int nTime;

    if (!g_pVirtualMachine->StackPopInteger(&nTime))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    switch (nCommand)
    {
    case COMMAND_ROUNDS_TO_SECONDS:
        fSeconds = nTime * 3.0f;
        break;
    case COMMAND_HOURS_TO_SECONDS:
        fSeconds = (float)g_pAppManager->GetServerExoApp()->GetWorldTimer()
                       ->m_nMinutesPerHour * nTime * 60.0f;
        break;
    case COMMAND_TURNS_TO_SECONDS:
        fSeconds = nTime * 30.0f;
        break;
    }

    return g_pVirtualMachine->StackPushFloat(fSeconds) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00544EF0  Xbox 0x00269F20
int CSWVirtualMachineCommands::ExecuteCommandTestString(int nCommand, int nArgs)
{

    CExoString sPattern;
    CExoString sStringToTest;

    if (!g_pVirtualMachine->StackPopString(&sPattern) ||
        !g_pVirtualMachine->StackPopString(&sStringToTest))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CSWSExpression expression;
    expression.ParseString(sPattern);
    if (!g_pVirtualMachine->StackPushInteger(expression.TestString(sStringToTest)))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x00545050  Xbox 0x0026A080
int CSWVirtualMachineCommands::ExecuteCommandUnequipItem(int nCommand,
                                                         int nArgs)
{
    BOOL bInstant;
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CGameObject* pGameObject2;

    bInstant = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bInstant))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            if ((pServerExoApp->GetObjectArray())
                    ->GetGameObject(oidItem, &pGameObject2) ==
                CGameObjectArray::SUCCESS)
            {
                (pGameObject->AsSWSCreature())
                    ->AddUnequipActions(pGameObject2->AsSWSItem(),
                                        CGameObjectArray::INVALIDOBJID, FALSE, FALSE,
                                        bInstant);
            }
        }
    }
    return 0;
}
// PC 0x00545120  Xbox 0x0026A150
int CSWVirtualMachineCommands::ExecuteCommandVector(int nCommand, int nArgs)
{
    Vector vVector;

    if (!g_pVirtualMachine->StackPopFloat(&vVector.m_fX) ||
        !g_pVirtualMachine->StackPopFloat(&vVector.m_fY) ||
        !g_pVirtualMachine->StackPopFloat(&vVector.m_fZ))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    return g_pVirtualMachine->StackPushVector(vVector) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005451C0  Xbox 0x0026A1F0
int CSWVirtualMachineCommands::ExecuteCommandVectorConversions(int nCommand,
                                                              int nArgs)
{

    if (nCommand == COMMAND_VECTOR_TO_ANGLE)
    {
        Vector vVector;
        float fAngle;

        if (!g_pVirtualMachine->StackPopVector(&vVector))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        vVector = normalize(vVector);
        fAngle = (float)acos(vVector.m_fX);
        if (vVector.m_fY < 0.0f)
        {
            fAngle = SWVM_FULL_CIRCLE_DEGREES - fAngle;
        }
        if (!g_pVirtualMachine->StackPushFloat(fAngle))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommand == COMMAND_ANGLE_TO_VECTOR)
    {
        Vector vVector;
        float fAngle;

        if (!g_pVirtualMachine->StackPopFloat(&fAngle))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
        vVector.m_fX = (float)cos(fAngle * (float)SWVM_DEGREES_TO_RADIANS);
        vVector.m_fY = (float)sin(fAngle * (float)SWVM_DEGREES_TO_RADIANS);
        vVector.m_fZ = 0.0f;
        if (!g_pVirtualMachine->StackPushVector(vVector))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}
// PC 0x00545320  Xbox 0x0026A340
int CSWVirtualMachineCommands::ExecuteCommandVectorMagnitude(int nCommand,
                                                             int nArgs)
{
    float fMagnitude;
    Vector vVector;

    if (!g_pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    fMagnitude = magnitude(vVector);
    return g_pVirtualMachine->StackPushFloat(fMagnitude) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545390  Xbox 0x0026A3B0
int CSWVirtualMachineCommands::ExecuteCommandVectorNormalize(int nCommand,
                                                            int nArgs)
{
    Vector vVector;
    Vector vResult;

    if (!g_pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (equal(vVector, Vector()) == 0)
    {
        vResult = normalize(vVector);
    }
    return g_pVirtualMachine->StackPushVector(vResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545470  Xbox 0x0026A480
int CSWVirtualMachineCommands::ExecuteCommandVersusEffect(int nCommand, int nArgs)
{

    CGameEffect* pGameEffect;
    int nLawChaos;
    int nGoodEvil;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (nArgs > 1 && !g_pVirtualMachine->StackPopInteger(&nLawChaos))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (nArgs > 2 && !g_pVirtualMachine->StackPopInteger(&nGoodEvil))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }

    BOOL bValid = TRUE;
    if (nCommand == COMMAND_VERSUS_ALIGNMENT_EFFECT)
    {
        if (nLawChaos <= -1 || nLawChaos >= SCRIPT_ALIGNMENT_COUNT)
        {
            bValid = FALSE;
        }
    }
    else if (nCommand == COMMAND_VERSUS_RACIAL_TYPE_EFFECT)
    {
        if (nLawChaos < 0 || nLawChaos > CSWRace::CRACE_ALL_RACES)
        {
            bValid = FALSE;
        }
    }

    if (pGameEffect != NULL && bValid)
    {
        if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ATTACK_INCREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ATTACK_DECREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SANCTUARY)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(1, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_INVISIBILITY)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(1, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_CONCEALMENT)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                pGameEffect->SetInteger(3, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(1, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_INCREASE)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_DECREASE)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_IMMUNITY)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                pGameEffect->SetInteger(3, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(1, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_DECREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_INCREASE)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_DECREASE)
        {
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(4, nLawChaos);
                pGameEffect->SetInteger(5, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(4, nLawChaos);
                pGameEffect->SetInteger(5, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SKILL_INCREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
        else if (pGameEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SKILL_DECREASE)
        {
            switch (nCommand)
            {
            case COMMAND_VERSUS_ALIGNMENT_EFFECT:
                pGameEffect->SetInteger(3, nLawChaos);
                pGameEffect->SetInteger(4, nGoodEvil);
                break;
            case COMMAND_VERSUS_RACIAL_TYPE_EFFECT:
                pGameEffect->SetInteger(2, nLawChaos);
                break;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pGameEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pGameEffect;
    return 0;
}
// PC 0x00545800  Xbox 0x0026A810
int CSWVirtualMachineCommands::ExecuteCommandWait(int nCommand, int nArgs)
{
    float fSeconds;
    CGameObject* pObject;

    if (!g_pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(m_oidObject,
                                                        &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSObject() != NULL &&
            pObject->AsSWSObject()->m_bCommandable)
        {

            pObject->AsSWSObject()->AddAction(CSWSObject::ACTION_WAIT,
                CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_FLOAT,
                &fSeconds, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL);
        }
    }
    return 0;
}
// PC 0x005458D0  Xbox 0x0026A8E0
int CSWVirtualMachineCommands::ExecuteCommandGetIsLinkImmune(int nCommand,
                                                          int nArgs)
{
    BOOL bLinkImmune = FALSE;
    OBJECT_ID oidTarget;
    CGameEffect* pEffect;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT,
                                                  (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()
            ->GetGameObject(oidTarget, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        bLinkImmune = pStats->GetEffectLinkImmunity(pEffect);
    }
    if (!g_pVirtualMachine->StackPushInteger(bLinkImmune))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x005459A0  Xbox 0x0026A9B0
int CSWVirtualMachineCommands::ExecuteCommandGetPartyAIStyle(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWPartyTable* pSWPartyTable;
    int nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSWPartyTable = pServerExoApp->GetPartyTable();
    nResult = pSWPartyTable->m_nAIState;
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005459D0  Xbox 0x0026A9E0
int CSWVirtualMachineCommands::ExecuteCommandGetNPCAIStyle(int nCommand,
                                                           int nArgs)
{
    int nAIStyle = 0;
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidCreature, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        nAIStyle = pGameObject->AsSWSCreature()->m_pStats->m_nAIState;
    }
    return g_pVirtualMachine->StackPushInteger(nAIStyle)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545A70  Xbox 0x0026AA80
int CSWVirtualMachineCommands::ExecuteCommandSetPartyLeader(int nCommand,
                                                          int nArgs)
{

    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    int nResult = 0;
    CSWParty* pParty = pClientExoApp->GetSWParty();
    int nNPC;
    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nNPC == NPC_PLAYER)
    {
        int nMember = 0;
        if (pParty->m_nCharacters > 0)
        for (; nMember < pParty->m_nCharacters; nMember++)
        {
            EXOXBOXASSERT(nMember >= 0 && nMember < 3);
            OBJECT_ID oidCreature = pParty->m_aPartyMemberData[nMember].m_oidCreature;
            CSWCCreature* pCreature =
                g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                    oidCreature);
            if (pCreature != NULL && pCreature->GetServerCreature() != NULL)
            {
                CSWSCreature* pServerCreature = pCreature->GetServerCreature();
                if (pServerCreature->m_bInParty == TRUE &&
                    pServerCreature->m_bPlayerCharacter == TRUE &&
                    (pServerCreature->GetDead() == TRUE ||
                     pServerCreature->GetDeadTemp() == TRUE))
                {
                    CGameEffect* pEffect = new CGameEffect;
                    pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
                    pEffect->m_nSubType =
                        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pServerCreature->ApplyEffect(pEffect);
                    pServerCreature->m_bRaiseable = TRUE;
                }
            }
        }
        pParty->SetLeader(CSWParty::LEADER_PLAYER);
        nResult = 1;
    }
    else
    {
        OBJECT_ID oidNPC = pClientExoApp->ServerToClientObjectId(
            pServerExoApp->GetPartyTable()->GetNPCObject(nNPC, FALSE, TRUE));
        for (int nMember = 0; nMember < pParty->m_nCharacters; nMember++)
        {
            EXOXBOXASSERT(nMember >= 0 && nMember < 3);
            if (pParty->m_aPartyMemberData[nMember].m_oidCreature == oidNPC)
            {
                pParty->SetLeader(nMember);
                nResult = 1;
                break;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545C50  Xbox 0x0026ACA0
int CSWVirtualMachineCommands::ExecuteCommandSetPartyAIStyle(int nCommand,
                                                             int nArgs)
{
    int nAIStyle = 0;
    int nStyle;
    CSWPartyTable* pPartyTable;

    if (!g_pVirtualMachine->StackPopInteger(&nAIStyle))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nStyle = nAIStyle;
    pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    pPartyTable->m_nAIState = nStyle;
    return 0;
}
// PC 0x00545CA0  Xbox 0x0026ACF0
int CSWVirtualMachineCommands::ExecuteCommandSetNPCAIStyle(int nCommand,
                                                         int nArgs)
{
    int nAIStyle = 0;
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAIStyle))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            oidCreature, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject->AsSWSCreature() != NULL)
    {
        pGameObject->AsSWSCreature()->m_pStats->m_nAIState = nAIStyle;
    }
    return 0;
}
// PC 0x00545D40  Xbox 0x0026AD90
int CSWVirtualMachineCommands::ExecuteCommandClearAllEffects(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;

    if (m_nCommandContext == COMMAND_CONTEXT_SERVER)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if ((pServerExoApp->GetObjectArray())
                ->GetGameObject(m_oidObject, (struct CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS)
        {
            pObject->ClearAllEffects(FALSE);
        }
    }
    return 0;
}
// PC 0x00545D80  Xbox 0x0026ADD0
int CSWVirtualMachineCommands::ExecuteCommandGetStandardFaction(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidObject;
    int nFaction;
    CServerExoApp* pServerExoApp;
    CServerExoAppInternal* pServerExoAppInternal;

    nFaction = INVALID_STANDARD_FACTION;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoAppInternal = pServerExoApp->m_pcExoAppInternal;
    if (pServerExoAppInternal == NULL)
    {
        return g_pVirtualMachine->StackPushInteger(nFaction) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (pServerExoAppInternal->m_pFactionManager == NULL)
    {
        return g_pVirtualMachine->StackPushInteger(nFaction) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp->GetFactionOfObject(oidObject, &nFaction);
    if (nFaction < STANDARD_FACTION_HOSTILE_1 &&
        nFaction > STANDARD_FACTION_INSANE)
    {
        nFaction = INVALID_STANDARD_FACTION;
    }
    return g_pVirtualMachine->StackPushInteger(nFaction) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545E20  Xbox 0x0026AE60
int CSWVirtualMachineCommands::ExecuteCommandGivePlotXP(int nCommand, int nArgs)
{
    CExoString sPlotName("");
    int nPercentage;

    if (!g_pVirtualMachine->StackPopString(&sPlotName))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPercentage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->GivePlotXP(sPlotName, nPercentage);
    return 0;
}
// PC 0x00545F10  Xbox 0x0026AF50
int CSWVirtualMachineCommands::ExecuteCommandGetMinOneHP(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidObject;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        nResult = pGameObject->AsSWSObject()->m_bMin1HP;
    }
    else
    {
        nResult = oidObject;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00545F90  Xbox 0x0026AFD0
int CSWVirtualMachineCommands::ExecuteCommandSetMinOneHP(int nCommand,
                                                         int nArgs)
{
    OBJECT_ID oidObject;
    BOOL bMinOneHP;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pSWSObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bMinOneHP))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pSWSObject = pGameObject->AsSWSObject();
        pSWSObject->m_bMin1HP = bMinOneHP != FALSE;
    }
    return 0;
}
// PC 0x00546010  Xbox 0x0026B050
int CSWVirtualMachineCommands::ExecuteCommandSetFadeIn(int nCommand, int nArgs)
{

    float fDelay;
    float fLength;
    float fRed;
    float fGreen;
    float fBlue;

    if (!g_pVirtualMachine->StackPopFloat(&fDelay))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fLength))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fRed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fGreen))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fBlue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    Vector vColor(fRed, fGreen, fBlue);
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()
        ->StartGlobalFade(TRUE, fDelay, fLength, vColor);
    return 0;
}
// PC 0x005460D0  Xbox 0x0026B120
int CSWVirtualMachineCommands::ExecuteCommandSetFadeOut(int nCommand, int nArgs)
{

    float fDelay;
    float fLength;
    float fRed;
    float fGreen;
    float fBlue;

    if (!g_pVirtualMachine->StackPopFloat(&fDelay))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fLength))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fRed))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fGreen))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fBlue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    Vector vColor(fRed, fGreen, fBlue);
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()
        ->StartGlobalFade(FALSE, fDelay, fLength, vColor);
    return 0;
}
// PC 0x00546190  Xbox 0x0026B1F0
int CSWVirtualMachineCommands::ExecuteCommandGetAttacker(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature = m_oidObject;
    OBJECT_ID oidAttacker = CGameObjectArray::INVALIDOBJID;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (nArgs >= 1 && !g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        if (nCommand == COMMAND_GET_FIRST_ATTACKER)
        {
            if (pCreature->GetFirstAttacker() == OBJECT_INVALID)
            {
                oidAttacker = CGameObjectArray::INVALIDOBJID;
            }
        }
        else if (nCommand == COMMAND_GET_NEXT_ATTACKER)
        {
            if (pCreature->GetNextAttacker() == OBJECT_INVALID)
            {
                oidAttacker = CGameObjectArray::INVALIDOBJID;
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidAttacker) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546230  Xbox 0x0026B290
int CSWVirtualMachineCommands::ExecuteCommandSetFormation(int nCommand,
                                                          int nArgs)
{
    OBJECT_ID oidAnchor;
    OBJECT_ID oidCreature;
    int nFormationPattern;
    int nPosition;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidAnchor = OBJECT_INVALID;
    oidCreature = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidAnchor))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nFormationPattern))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosition))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetFormation(oidAnchor, nFormationPattern, nPosition);
    }
    return 0;
}
// PC 0x005462D0  Xbox 0x0026B330
int CSWVirtualMachineCommands::ExecuteCommandGetIsDebilitated(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidCreature;
    BOOL bResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    bResult = FALSE;
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        bResult = pCreature->IsDebilitated();
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546340  Xbox 0x0026B3A0
int CSWVirtualMachineCommands::ExecuteCommandChangeByFaction(int nCommand,
                                                            int nArgs)
{

    int nOldFaction;
    int nNewFaction;
    OBJECT_ID oidCreature;
    CGameObject* pGameObject;

    if (!g_pVirtualMachine->StackPopInteger(&nOldFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nNewFaction))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CFactionManager* pFactionManager =
        g_pAppManager->GetServerExoApp()->GetFactionManager();
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    if (m_nCommandContext != 0 &&
        pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
    {
        CSWSArea* pArea = NULL;
        if (pGameObject->AsSWSObject() != NULL)
        {
            pArea = pGameObject->AsSWSObject()->GetArea();
        }
        else if (pGameObject->AsSWSArea() != NULL)
        {
            pArea = pGameObject->AsSWSArea();
        }
        if (pArea != NULL && pFactionManager != NULL)
        {
            CSWSFaction* pFaction = pFactionManager->GetFaction(nNewFaction);
            if (pArea->GetFirstObjectInArea(oidCreature) == TRUE)
            {
                do
                {
                    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
                    CSWSCreature* pCreature =
                        pServerExoApp->GetCreatureByGameObjectID(oidCreature);
                    if (pCreature != NULL)
                    {

                        EXOLOG("ChangeFaction: faction %d, creature %s\n",
                               pCreature->GetStats()->m_nFactionId, pCreature->m_sTag.CStr());
                        if (pCreature->GetStats()->m_nFactionId == nOldFaction)
                        {
                            pFaction->AddMember(oidCreature);
                            if (nCommand == COMMAND_CHANGE_BY_FACTION_AND_PACIFY)
                            {
                                pCreature->SetCombatState(FALSE, CSWSCreature::COMBAT_STATE_NOTIFY);
                                pCreature->ClearAllActions(TRUE);
                                pCreature->PacifyCreature();
                            }
                            else
                            {
                                pCreature->ClearVisibleList();
                                pCreature->UpdateVisibleList(CSWSCreature::VISIBLE_LIST_UPDATE_ALL);
                            }
                        }
                    }
                } while (pArea->GetNextObjectInArea(oidCreature) == TRUE);
            }
        }
    }
    return 0;
}
// PC 0x005464D0  Xbox 0x0026B530
int CSWVirtualMachineCommands::ExecuteCommandGetSubScreenID(int nCommand,
                                                            int nArgs)
{
    CClientExoApp* pClientExoApp;
    CGuiInGame* pGuiInGame;
    int nResult;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    pGuiInGame = pClientExoApp->GetInGameGui();
    nResult = 0;
    if (pGuiInGame != NULL && pGuiInGame->m_pPartySelection != 0)
    {
        nResult = pGuiInGame->m_nLastGuiPanel + 1;
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546510  Xbox 0x0026B570
int CSWVirtualMachineCommands::ExecuteCommandCancelCombat(int nCommand,
                                                          int nArgs)
{
    OBJECT_ID oidCreature;
    int nResult;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidCreature = OBJECT_INVALID;
    nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nResult))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->CancelCombat(nResult);
    }
    return 0;
}
// PC 0x00546590  Xbox 0x0026B5F0
int CSWVirtualMachineCommands::ExecuteCommandPauseGame(int nCommand, int nArgs)
{
    int nPause;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nPause))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->SetPausedByCombat(nPause, 0, FALSE);
    return 0;
}
// PC 0x005465D0  Xbox 0x0026B630
int CSWVirtualMachineCommands::ExecuteCommandGetItemStackSize(int nCommand,
                                                              int nArgs)
{
    int nStackSize;
    OBJECT_ID oidItem;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    nStackSize = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        nStackSize = pItem->m_nStackSize;
    }
    return g_pVirtualMachine->StackPushInteger(nStackSize) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546630  Xbox 0x0026B690
int CSWVirtualMachineCommands::ExecuteCommandSetItemStackSize(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidItem;
    int nStackSize = 0;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStackSize))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
        if (nStackSize > pBaseItem->GetMaxStackSize())
        {
            nStackSize = pBaseItem->GetMaxStackSize();
        }
        if (nStackSize < 1)
        {
            nStackSize = 1;
        }

        int nOldStackSize = pItem->m_nStackSize;
        if (nStackSize != nOldStackSize)
        {
            pItem->m_nStackSize = nStackSize;
            OBJECT_ID oidPossessor = pItem->m_oidPossessor;
            CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPossessor);
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pItem->GetId());
            pMessageData->SetInteger(0, 1);
            if (nStackSize > nOldStackSize)
            {
                pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_RECEIVED, pMessageData);
                g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(GUI_STATUS_ITEM_RECEIVED, 0);
            }
            else
            {
                pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_LOST, pMessageData);
                g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(GUI_STATUS_ITEM_LOST, 0);
            }
        }
    }
    return 0;
}
// PC 0x005467B0  Xbox 0x0026B810
int CSWVirtualMachineCommands::ExecuteCommandShowGalaxyMapGui(int nCommand,
                                                              int nArgs)
{
    int nPlanet;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nPlanet))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->ShowGalaxyMapGui(nPlanet);
    return 0;
}
// PC 0x005467F0  Xbox 0x0026B850
int CSWVirtualMachineCommands::ExecuteCommandSetGalaxyMapPlanetAvailable(
    int nCommand, int nArgs)
{
    int nPlanet;
    int nAvailable;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nPlanet))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAvailable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetPlanetAvailable(nPlanet, nAvailable);
    return 0;
}
// PC 0x00546850  Xbox 0x0026B8B0
int CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapPlanetAvailable(
    int nCommand, int nArgs)
{
    unsigned long nPlanet;
    CServerExoApp* pServerExoApp;
    BOOL bResult;

    if (!g_pVirtualMachine->StackPopInteger((int*)&nPlanet))
    {
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bResult = pServerExoApp->GetPartyTable()->GetPlanetAvailable(nPlanet);
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005468B0  Xbox 0x0026B910
int CSWVirtualMachineCommands::ExecuteCommandSetGalaxyMapPlanetSelectable(
    int nCommand, int nArgs)
{
    int nPlanet;
    int nSelectable;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nPlanet))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSelectable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetPlanetSelectable(nPlanet, nSelectable);
    return 0;
}
// PC 0x00546910  Xbox 0x0026B970
int CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapPlanetSelectable(
    int nCommand, int nArgs)
{
    unsigned long nPlanet;
    CServerExoApp* pServerExoApp;
    BOOL bResult;

    if (!g_pVirtualMachine->StackPopInteger((int*)&nPlanet))
    {
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    bResult = pServerExoApp->GetPartyTable()->GetPlanetSelectable(nPlanet);
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546970  Xbox 0x0026B9D0
int CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapSelectedPlanet(
    int nCommand, int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWPartyTable* pSWPartyTable;
    int nResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSWPartyTable = pServerExoApp->GetPartyTable();
    nResult = pSWPartyTable->m_nSelectedPlanet;
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005469A0  Xbox 0x0026BA00
int CSWVirtualMachineCommands::ExecuteCommandSetItemNonEquippable(int nCommand,
                                                                  int nArgs)
{
    OBJECT_ID oidItem;
    BOOL bNonEquippable;
    CServerExoApp* pServerExoApp;
    CSWSItem* pItem;

    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bNonEquippable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pItem = pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bNonEquippable = bNonEquippable;
    }
    return 0;
}
// PC 0x00546A10  Xbox 0x0026BA70
int CSWVirtualMachineCommands::ExecuteCommandGetButtonMashCheck(int nCommand,
                                                                int nArgs)
{
    CServerExoApp* pServerExoApp;
    BOOL bResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    bResult = pServerExoApp->GetButtonMashCheck();
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546A40  Xbox 0x0026BAA0
int CSWVirtualMachineCommands::ExecuteCommandSetButtonMashCheck(int nCommand,
                                                                int nArgs)
{
    int nCheck;
    CServerExoApp* pServerExoApp;

    nCheck = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nCheck))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->SetButtonMashCheck(nCheck);
    return 0;
}
// PC 0x00546A80  Xbox 0x0026BAE0
int CSWVirtualMachineCommands::ExecuteCommandSetDialogPlaceableCamera(
    int nCommand, int nArgs)
{
    int nResult;
    int nCameraId;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nCameraId))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs >= 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nResult))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    nResult = -1;
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->SetShotFromScript(nCameraId, -1);
    return 0;
}
// PC 0x00546AF0  Xbox 0x0026BB50
int CSWVirtualMachineCommands::ExecuteCommandGetSoloMode(int nCommand,
                                                         int nArgs)
{
    CServerExoApp* pServerExoApp;
    CSWPartyTable* pSWPartyTable;
    BOOL bResult;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    pSWPartyTable = pServerExoApp->GetPartyTable();
    bResult = pSWPartyTable->m_bSoloMode;
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546B20  Xbox 0x0026BB80
int CSWVirtualMachineCommands::ExecuteCommandGetMaxStealthXP(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    int nResult;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    nResult = 0;
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            nResult = pArea->m_nStealthXPMax;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546B70  Xbox 0x0026BBD0
int CSWVirtualMachineCommands::ExecuteCommandSetMaxStealthXP(int nCommand,
                                                             int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    unsigned long nMaxStealthXP;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    if (!g_pVirtualMachine->StackPopInteger((int*)&nMaxStealthXP))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->SetMaxStealthXP(nMaxStealthXP);
        }
    }
    return 0;
}
// PC 0x00546BD0  Xbox 0x0026BC30
int CSWVirtualMachineCommands::ExecuteCommandGetCurrentStealthXP(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    int nResult;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    nResult = 0;
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            nResult = pArea->m_nStealthXPCurrent;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546C20  Xbox 0x0026BC80
int CSWVirtualMachineCommands::ExecuteCommandSetCurrentStealthXP(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    unsigned long nCurrentStealthXP;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    if (!g_pVirtualMachine->StackPopInteger((int*)&nCurrentStealthXP))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->SetCurrentStealthXP(nCurrentStealthXP);
        }
    }
    return 0;
}
// PC 0x00546C80  Xbox 0x0026BCE0
int CSWVirtualMachineCommands::ExecuteCommandAwardStealthXP(int nCommand,
                                                            int nArgs)
{
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;
    CSWSArea* pArea;

    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->AwardStealthXP(pCreature->GetId());
        }
    }
    return 0;
}
// PC 0x00546CE0  Xbox 0x0026BD40
int CSWVirtualMachineCommands::ExecuteCommandGetStealthXPEnabled(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    BOOL bResult;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    bResult = FALSE;
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            bResult = pArea->m_bStealthXPEnabled;
        }
    }
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546D30  Xbox 0x0026BD90
int CSWVirtualMachineCommands::ExecuteCommandSetStealthXPEnabled(int nCommand,
                                                                 int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    int nEnabled;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    if (!g_pVirtualMachine->StackPopInteger(&nEnabled))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->m_bStealthXPEnabled = nEnabled;
        }
    }
    return 0;
}
// PC 0x00546D90  Xbox 0x0026BDF0
int CSWVirtualMachineCommands::ExecuteCommandGetSubRace(int nCommand, int nArgs)
{
    OBJECT_ID oidCreature;
    unsigned long nSubRace;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL && pCreature->m_pStats != NULL)
    {
        nSubRace = pCreature->m_pStats->m_nSubraceIndex;
    }
    else
    {
        nSubRace = oidCreature;
    }
    return g_pVirtualMachine->StackPushInteger(nSubRace) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546E00  Xbox 0x0026BE60
int CSWVirtualMachineCommands::ExecuteCommandGetBlockingCreature(int nCommand,
                                                                 int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidResult = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        oidResult = pCreature->GetPathfindInformation()->m_oidBlockingCreature;
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546E70  Xbox 0x0026BED0
int CSWVirtualMachineCommands::ExecuteCommandGetFoundEnemyCreature(int nCommand,
                                                                   int nArgs)
{
    OBJECT_ID oidResult;
    OBJECT_ID oidTarget;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    oidResult = OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        oidResult = pCreature->GetPathfindInformation()->m_oidFoundEnemyCreature;
    }
    return g_pVirtualMachine->StackPushObject(oidResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546EE0  Xbox 0x0026BF40
int CSWVirtualMachineCommands::ExecuteCommandGetStealthXPDecrement(int nCommand,
                                                                   int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    int nResult;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    nResult = 0;
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            nResult = pArea->m_nStealthXPLoss;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00546F30  Xbox 0x0026BF90
int CSWVirtualMachineCommands::ExecuteCommandSetStealthXPDecrement(int nCommand,
                                                                   int nArgs)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidResult;
    CSWSCreature* pCreature;
    int nDecrement;
    CSWSArea* pArea;

    pServerExoApp = g_pAppManager->GetServerExoApp();
    oidResult = pServerExoApp->GetPlayerCreatureId();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidResult);
    if (!g_pVirtualMachine->StackPopInteger(&nDecrement))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            pArea->m_nStealthXPLoss = nDecrement;
        }
    }
    return 0;
}
// PC 0x00546F90  Xbox 0x0026BFF0
int CSWVirtualMachineCommands::ExecuteCommandDuplicateHeadAppearance(int nCommand,
                                                                     int nArgs)
{

    OBJECT_ID oidCreatureToChange;
    OBJECT_ID oidCreatureToMatch;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreatureToChange;
    CSWSCreature* pCreatureToMatch;
    int nHead;

    if (!g_pVirtualMachine->StackPopObject(&oidCreatureToChange))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreatureToMatch))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreatureToChange = pServerExoApp->GetCreatureByGameObjectID(oidCreatureToChange);
    pCreatureToMatch = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreatureToMatch);
    if (pCreatureToChange != NULL && pCreatureToMatch != NULL)
    {
        if (pCreatureToMatch->m_cAppearanceInfo.m_bUseBackupHead)
        {
            CExoString sColumn("BACKUPHEAD");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance = p2DArrays->m_pAppearance;
            pAppearance->GetINTEntry(
                pCreatureToMatch->m_cAppearanceInfo.m_nAppearance, sColumn, &nHead);
        }
        else
        {
            CExoString sColumn("NORMALHEAD");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pAppearance = p2DArrays->m_pAppearance;
            pAppearance->GetINTEntry(
                pCreatureToMatch->m_cAppearanceInfo.m_nAppearance, sColumn, &nHead);
        }
        pCreatureToChange->m_cAppearanceInfo.m_nAppearanceHead = (unsigned char)nHead;
    }
    return 0;
}
// PC 0x005470E0  Xbox 0x0026C140
int CSWVirtualMachineCommands::ExecuteCommandSetLockOrientationInDialog(
    int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    int nValue;
    CClientExoApp* pClientExoApp;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (oidObject != OBJECT_INVALID)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        nResult = pClientExoApp->ServerToClientObjectId(oidObject);
        pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->SetLockObjectOrientationInDialog(nResult,
                                                                        nValue);
    }
    return 0;
}
// PC 0x00547160  Xbox 0x0026C1C0
int CSWVirtualMachineCommands::ExecuteCommandSetLockHeadFollowInDialog(
    int nCommand, int nArgs)
{
    OBJECT_ID oidObject;
    int nValue;
    CClientExoApp* pClientExoApp;
    int nResult;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (oidObject != OBJECT_INVALID)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        nResult = pClientExoApp->ServerToClientObjectId(oidObject);
        pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->SetLockHeadFollowInDialog(nResult,
                                                                 nValue);
    }
    return 0;
}
// PC 0x005471E0  Xbox 0x0026C240
int CSWVirtualMachineCommands::ExecuteCommandEnableVideoEffect(int nCommand,
                                                               int nArgs)
{
    int nEffect;

    if (!g_pVirtualMachine->StackPopInteger(&nEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    g_pAppManager->GetClientExoApp()->EnableVideoEffect(nEffect);
    return 0;
}
// PC 0x00547220  Xbox 0x0026C280
int CSWVirtualMachineCommands::ExecuteCommandDisableVideoEffect(int nCommand,
                                                                int nArgs)
{
    g_pAppManager->GetClientExoApp()->DisableVideoEffect();
    return 0;
}
// PC 0x00547240  Xbox 0x0026C2A0
int CSWVirtualMachineCommands::ExecuteCommandRevealMap(int nCommand, int nArgs)
{
    Vector vPoint;
    int nRadius;
    CSWSModule* pModule;

    if (!g_pVirtualMachine->StackPopVector(&vPoint))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRadius))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL && pModule->m_pAreaMap != NULL)
    {
        if (nRadius != -1)
        {
            pModule->m_pAreaMap->SetWorldPointExplored(vPoint, nRadius);
        }
        else
        {
            pModule->m_pAreaMap->SetEntireMapExplored();
        }
    }
    return 0;
}
// PC 0x005472F0  Xbox 0x0026C350
int CSWVirtualMachineCommands::ExecuteCommandSetTutorialWindowsEnabled(
    int nCommand, int nArgs)
{
    int nEnabled;
    int nValue;
    CClientOptions* pOptions;

    if (!g_pVirtualMachine->StackPopInteger(&nEnabled))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nValue = nEnabled;
    pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    pOptions->m_bTutorialPopups = nValue;
    return 0;
}
// PC 0x00547340  Xbox 0x0026C3A0
int CSWVirtualMachineCommands::ExecuteCommandShowTutorialWindow(int nCommand,
                                                                int nArgs)
{
    int nTutorial;

    if (!g_pVirtualMachine->StackPopInteger(&nTutorial))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    switch (nTutorial)
    {
    case 0:
        nTutorial = 9;
        break;
    case 1:
        nTutorial = 40;
        break;
#ifndef _XBOX
    case 2: nTutorial = 42; break;
#endif
    default:
        return 0;
    }

    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(nTutorial, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
    return 0;
}
#ifndef _XBOX
int CSWVirtualMachineCommands::ExecuteCommandIsCreditSequenceInProgress(  // PC 0x005473B0  Xbox 0x0026C400
    int nCommand, int nArgs)
{
    BOOL bInProgress;

    bInProgress = g_pAppManager->GetClientExoApp()->GetCreditSequenceInProgress();
    return g_pVirtualMachine->StackPushInteger(bInProgress) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005473E0  Xbox 0x0026C430
int CSWVirtualMachineCommands::ExecuteCommandStartCreditSequence(
    int nCommand, int nArgs)
{
    BOOL bTransparentBackground;

    CExoString sMusic;

    if (!g_pVirtualMachine->StackPopInteger(&bTransparentBackground))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (nArgs > 1)
    {
        if (!g_pVirtualMachine->StackPopString(&sMusic))
        {
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        }
    }
    if (bTransparentBackground)
    {
        Vector vColor(-1.0f, -1.0f, -1.0f);
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->StartCreditSequence(vColor, sMusic);
    }
    else
    {
        Vector vColor(0.0f, 0.0f, 0.0f);
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->StartCreditSequence(vColor, sMusic);
    }
    return 0;
}
// Dead code: not in the PC executable
int CSWVirtualMachineCommands::ExecuteCommandSetDislike(int, int)
{
    return 0;
}
#endif
int CSWVirtualMachineCommands::ExecuteCommandGetDifficultyMultiplier(  // PC 0x005474F0  Xbox 0x0026C540
    int nCommand, int nArgs)
{
    float fMultiplier = 1.0f;
    int nDifficulty =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel;

    {
        CExoString sColumn("MULTIPLIER");
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pArrays->m_pDifficultyOptions);
        C2DA* pDifficultyOptions = pArrays->m_pDifficultyOptions;
        pDifficultyOptions->GetFLOATEntry(nDifficulty, sColumn, &fMultiplier);
    }
    return g_pVirtualMachine->StackPushFloat(fMultiplier)
               ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005475A0  Xbox 0x0026C600
int CSWVirtualMachineCommands::ExecuteCommandSetEffectIcon(int nCommand, int nArgs)
{
    void* pEffectStructure;
    int nIcon;

    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pEffectStructure))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = (CGameEffect*)pEffectStructure;
    if (!g_pVirtualMachine->StackPopInteger(&nIcon))
    {
        delete pEffect;
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CGameEffect* pIconEffect = new CGameEffect(pEffect);
    if (pIconEffect != NULL)
    {
        pIconEffect->m_nType = CSWSEffectListHandler::EFFECT_EFFECT_ICON;
        pIconEffect->m_bExposed = TRUE;
        pIconEffect->SetCreator(m_oidObject);
        pIconEffect->m_bExposed = TRUE;
        pIconEffect->SetInteger(0, nIcon);

        CGameEffect* pLinkedEffect = new CGameEffect(pEffect);
        if (pLinkedEffect != NULL)
        {
            pLinkedEffect->m_nType = CSWSEffectListHandler::EFFECT_LINK;
            pLinkedEffect->m_bExposed = TRUE;
            pLinkedEffect->SetCreator(m_oidObject);
            pLinkedEffect->SetLinked(pIconEffect, pEffect);
            pEffect = pLinkedEffect;
        }
        else
        {
            delete pIconEffect;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}
// PC 0x00547760  Xbox 0x0026C7C0
int CSWVirtualMachineCommands::ExecuteCommandFaceObjectAwayFromObject(
    int nCommand, int nArgs)
{

    OBJECT_ID oidFacer;
    OBJECT_ID oidObjectToFaceAwayFrom;
    CSWSObject* pFacer = NULL;
    CSWSObject* pObjectToFaceAwayFrom = NULL;

    if (!g_pVirtualMachine->StackPopObject(&oidFacer))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidObjectToFaceAwayFrom))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidFacer);
    if (pGameObject != NULL)
    {
        pFacer = pGameObject->AsSWSObject();
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObjectToFaceAwayFrom);
    if (pGameObject != NULL)
    {
        pObjectToFaceAwayFrom = pGameObject->AsSWSObject();
    }
    if (pFacer != NULL && pObjectToFaceAwayFrom != NULL &&
        pFacer->m_oidArea == pObjectToFaceAwayFrom->m_oidArea)
    {
        Vector vDirection;
        vDirection = pFacer->m_vPosition - pObjectToFaceAwayFrom->m_vPosition;
        if (vDirection * vDirection >
            SWVM_FACE_DIRECTION_EPSILON_SQUARED)
        {
            vDirection = normalize(vDirection);
            pFacer->SetOrientation(vDirection);
        }
    }
    return 0;
}
// PC 0x005478B0  Xbox 0x0026C930
int CSWVirtualMachineCommands::ExecuteCommandSetAreaFogColor(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidArea;
    Vector vRed;
    CServerExoApp* pServerExoApp;
    CSWSArea* pArea;
    CSWCArea* pSWCArea;

    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vRed.m_fX))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vRed.m_fY))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vRed.m_fZ))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pArea = pServerExoApp->GetAreaByGameObjectID(oidArea);
    if (pArea != NULL)
    {
        pArea->SetFogColor(vRed);
        pSWCArea = pArea->GetClientArea();
        if (pSWCArea != NULL)
        {
            pSWCArea->SetFogColor(vRed);
        }
    }
    return 0;
}
// PC 0x00547970  Xbox 0x0026C9F0
int CSWVirtualMachineCommands::ExecuteCommandChangeItemCost(int nCommand,
                                                          int nArgs)
{

    float fCostMultiplier = 1.0f;
    CExoString sItem;

    if (!g_pVirtualMachine->StackPopString(&sItem))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fCostMultiplier))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CResRef cResRef(sItem.CStr());
    CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
    if (pItem != NULL)
    {
        if (pItem->LoadFromTemplate(cResRef))
        {
            pItem->GetBaseItem()->SetCostMultiplier(fCostMultiplier);
        }
    }
    return 0;
}
// PC 0x00547AB0  Xbox 0x0026CB40
int CSWVirtualMachineCommands::ExecuteCommandGetIsLiveContentAvailable(
    int nCommand, int nArgs)
{

    BOOL bAvailable = FALSE;
    int nPackage;
    CExoString sAlias;

    if (!g_pVirtualMachine->StackPopInteger(&nPackage))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else
    {
#ifndef _XBOX
        if (nPackage == LIVE_CONTENT_PKG1) { bAvailable = TRUE; } else if (nPackage >= LIVE_CONTENT_PKG2 && nPackage <= LIVE_CONTENT_PKG6)
#else
        if (nPackage < LIVE_CONTENT_PKG1 || nPackage > LIVE_CONTENT_PKG6) bAvailable = FALSE; else
#endif
        {
            sAlias.Format("LIVE%d", nPackage);
            bAvailable = g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias)
                             .GetLength() != 0;
        }
        if (!g_pVirtualMachine->StackPushInteger(bAvailable))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            return 0;
        }
    }
}
// PC 0x00547BC0  Xbox 0x0026CC40
int CSWVirtualMachineCommands::ExecuteCommandResetDialogState(int nCommand,
                                                              int nArgs)
{

    g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
    return 0;
}
// PC 0x00547BE0  Xbox 0x0026CC60
int CSWVirtualMachineCommands::ExecuteCommandSetGoodEvilValue(int nCommand,
                                                              int nArgs)
{
    OBJECT_ID oidCreature;
    int nAlignment;
    CServerExoApp* pServerExoApp;
    CSWSCreature* pCreature;

    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAlignment))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_pStats->ModifyAlignment(
            nAlignment - pCreature->m_pStats->m_nAlignmentGoodEvil);
    }
    return 0;
}
// PC 0x00547C50  Xbox 0x0026CCD0
int CSWVirtualMachineCommands::ExecuteCommandGetIsPoisoned(int nCommand,
                                                       int nArgs)
{
    OBJECT_ID oidObject;
    int nResult;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    nResult = 0;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            nResult = pObject->AsSWSCreature()->m_nPoisonState;
        }
    }
    return g_pVirtualMachine->StackPushInteger(nResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00547CE0  Xbox 0x0026CD60
int CSWVirtualMachineCommands::ExecuteCommandSetSoloMode(int nCommand,
                                                         int nArgs)
{
    int nActivate;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nActivate))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetSoloMode(nActivate, TRUE);
    return 0;
}
// PC 0x00547D20  Xbox 0x0026CDA0
int CSWVirtualMachineCommands::ExecuteCommandCancelPostDialogCharacterSwitch(
    int nCommand, int nArgs)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_oidPostDialogCharacterSwitch = OBJECT_INVALID;
    return 0;
}
// PC 0x00547D40  Xbox 0x0026CDC0
int CSWVirtualMachineCommands::ExecuteCommandSetMaxHitPoints(int nCommand,
                                                             int nArgs)
{
    OBJECT_ID oidObject;
    int nMaxHP;
    CServerExoApp* pServerExoApp;
    CGameObject* pGameObject;
    CSWSObject* pObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMaxHP))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL)
    {
        pObject = pGameObject->AsSWSObject();
        if (pObject != NULL)
        {
            pObject->m_nMaxHitPoints = nMaxHP;
            pObject->SetCurrentHitPoints(nMaxHP);
        }
    }
    return 0;
}
// PC 0x00547DC0  Xbox 0x0026CE40
int CSWVirtualMachineCommands::ExecuteCommandNoClicksFor(int nCommand,
                                                         int nArgs)
{
    float fDuration;
    unsigned long nMilliseconds;
    CClientExoApp* pClientExoApp;

    fDuration = 0.0;
    if (!g_pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (fDuration > 0.0f)
    {
        nMilliseconds = (int)(fDuration * 1000.0f);
        pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->MarkNoClickEvent(nMilliseconds);
    }
    return 0;
}
// PC 0x00547E30  Xbox 0x0026CEA0
int CSWVirtualMachineCommands::ExecuteCommandHoldWorldFadeInForDialog(
    int nCommand, int nArgs)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_bHoldWorldFadeInForDialog = TRUE;
    return 0;
}
// PC 0x00547E50  Xbox 0x0026CEC0
int CSWVirtualMachineCommands::ExecuteCommandSuppressStatusSummaryEntry(
    int nCommand, int nArgs)
{
    int nNumEntries;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nNumEntries))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->GetInGameGui()->SuppressStatusSummary(nNumEntries);
    return 0;
}
// PC 0x00547E90  Xbox 0x0026CF00
int CSWVirtualMachineCommands::ExecuteCommandGetCheatCode(int nCommand,
                                                           int nArgs)
{
    int nCode;
#ifndef _XBOX
    int nCheatCode = 0;
#endif

    if (!g_pVirtualMachine->StackPopInteger(&nCode))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
#ifdef _XBOX
    return g_pVirtualMachine->StackPushInteger(g_pExoInput->GetCheatCombo(nCode)) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
#else
    if (nCode == 0)
    {
        nCheatCode = g_pAppManager->GetClientExoApp()->GetInGameGui()
                         ->m_bDanceDanceMalak;
    }
    return g_pVirtualMachine->StackPushInteger(nCheatCode) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
#endif
}
// PC 0x00547EF0  Xbox 0x0026CF50
int CSWVirtualMachineCommands::ExecuteCommandSetMusicVolume(int nCommand,
                                                             int nArgs)
{
    float fVolume;

    if (!g_pVirtualMachine->StackPopFloat(&fVolume))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    fVolume = min(max(0.0f, fVolume), 1.0f);
    g_pExoSound->SetMusicVolume(fVolume, TRUE);
    return 0;
}
// PC 0x00547F60  Xbox 0x0026CFB0
int CSWVirtualMachineCommands::ExecuteCommandCreateItemOnFloor(int nCommand,
                                                              int nArgs)
{

    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    OBJECT_ID oidItem = CGameObjectArray::INVALIDOBJID;
    CExoString sTemplate;
    CSWSItem* pItem = NULL;
    CScriptLocation* pLocation;
    BOOL bUseAppearAnimation = FALSE;

    if (!g_pVirtualMachine->StackPopString(&sTemplate))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bUseAppearAnimation))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (pModule != NULL)
    {
        CSWSArea* pArea = pModule->GetArea();
        if (pArea != NULL)
        {
            {
                CResRef cTemplate(sTemplate.CStr());
                pItem = new CSWSItem(OBJECT_INVALID);
                pItem->LoadFromTemplate(cTemplate);
            }
            pItem->SetPosition(pLocation->m_vPosition, TRUE, TRUE, FALSE);
            pItem->SetOrientation(pLocation->m_vOrientation);
            pItem->AddToArea(pArea, pLocation->m_vPosition.m_fX,
                             pLocation->m_vPosition.m_fY,
                             pLocation->m_vPosition.m_fZ);
            oidItem = pItem->GetId();
            if (pItem != NULL && pMessage != NULL)
            {
                pMessage->SendServerToPlayerItemScriptAdd(
                    CGameObjectArray::INVALIDOBJID, pArea, pItem,
                    Vector(pLocation->m_vPosition.m_fX,
                           pLocation->m_vPosition.m_fY,
                           pLocation->m_vPosition.m_fZ));
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidItem))
    {
        if (pLocation != NULL)
        {
            delete pLocation;
            pLocation = NULL;
        }
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    return 0;
}
// PC 0x00548180  Xbox 0x0026D200
int CSWVirtualMachineCommands::ExecuteCommandSetAvailableNPCID(int nCommand,
                                                               int nArgs)
{
    int nNPC;
    OBJECT_ID oidNPC;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidNPC))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pServerExoApp->GetPartyTable()->SetNPCObject(nNPC, oidNPC);
    return 0;
}
// PC 0x005481E0
int CSWVirtualMachineCommands::ExecuteCommandIsMoviePlaying(int nCommand,
                                                            int nArgs)
{
    BOOL bResult;
    CClientExoApp* pClientExoApp;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    bResult = pClientExoApp->IsMoviePlaying();
    return g_pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00548210
int CSWVirtualMachineCommands::ExecuteCommandQueueMovie(int nCommand, int nArgs)
{
    int nResult;
    CExoString sMovie;
    int nSkippable;
    CClientExoApp* pClientExoApp;

    nResult = 0;
    if (!g_pVirtualMachine->StackPopString(&sMovie))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSkippable))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pClientExoApp = g_pAppManager->GetClientExoApp();
#ifdef _XBOX
    pClientExoApp->AddMoveToModuleMovie(sMovie);
#else
    pClientExoApp->AddMovieToMovieQueue(sMovie, nSkippable);
#endif
    nResult = -1;
    return 0;
}
// PC 0x005482D0
int CSWVirtualMachineCommands::ExecuteCommandPlayMovieQueue(int nCommand,
                                                            int nArgs)
{
    int nAllowSeparateSkips;
    CClientExoApp* pClientExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nAllowSeparateSkips))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
#ifdef _XBOX
    int nMovieResult = 0;
    CExoString sMovie("XXX_PLAYMOVIEQUEUE");
#endif
    pClientExoApp = g_pAppManager->GetClientExoApp();
#ifdef _XBOX
    pClientExoApp->PlayMovie(sMovie, nMovieResult, FALSE, FALSE);
#else
    pClientExoApp->PlayMovieQueue(nAllowSeparateSkips);
#endif
    return 0;
}
// PC 0x00548310
int CSWVirtualMachineCommands::ExecuteCommandYavinHackCloseDoor(int nCommand,
                                                                int nArgs)
{
    OBJECT_ID oidDoor;
    CServerExoApp* pServerExoApp;
    CSWSDoor* pDoor;

    if (!g_pVirtualMachine->StackPopObject(&oidDoor))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    pDoor = pServerExoApp->GetDoorByGameObjectID(oidDoor);
    if (pDoor != NULL)
    {
        pDoor->SetOpenState(CSWSDoor::OPEN_STATE_CLOSED, FALSE);
    }
    return 0;
}
// PC 0x00549040  Xbox 0x0026E070
int CSWVirtualMachineCommands::ExecuteCommandGetCurrentAction(int nCommand,
                                                            int nArgs)
{

    int nAction = ACTION_INVALID;
    OBJECT_ID oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidTarget);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        CSWSObject* pObject = pGameObject->AsSWSObject();
        CExoLinkedList<CSWSObjectActionNode>* pActions = &pObject->m_lQueuedActions;
        if (pActions != NULL)
        {
            CSWSObjectActionNode* pAction = pActions->GetHead();
            CExoLinkedListNode* pPosition = pActions->GetHeadPos();
            if (pAction != NULL)
            {
                unsigned short nGroupId = pAction->m_nGroupActionId;
                while (pAction != NULL && pAction->m_nGroupActionId == nGroupId)
                {
                    if (pObject->GetAcceptableAction(pAction->m_nActionId))
                    {
                        nAction = pObject->GetAQActionIDByID(
                            (unsigned short)pAction->m_nActionId, FALSE);
                    }
                    pAction = pActions->GetNext(pPosition);
                }
            }
            else
            {
                nAction = ACTION_QUEUEEMPTY;
            }
        }
    }
    if (RenderPartyFollow != 0)
    {
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature =
            pServerExoApp->GetCreatureByGameObjectID(m_oidObject);
        if (pCreature != NULL && pCreature->m_bInParty &&
            pCreature->m_bCommandable == TRUE)
        {

            EXOLOG("%s: current action %d\n", pCreature->m_sTag.CStr(), nAction);
        }
    }
    return g_pVirtualMachine->StackPushInteger(nAction) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00549180  Xbox 0x0026E170
int CSWVirtualMachineCommands::ExecuteCommandGetEffect(int nCommand, int nArgs)
{

    OBJECT_ID oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pGameObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
    BOOL bAppliedEffect = TRUE;
    CSWSObject* pObject;
    if (pGameObject != NULL &&
        (pObject = pGameObject->AsSWSObject()) != NULL)
    {
        int nEffect;
        if (nCommand == COMMAND_GET_FIRST_EFFECT)
        {
            pObject->m_nEffectIterator = 0;
            nEffect = 0;
        }
        else
        {
            nEffect = pObject->m_nEffectIterator;
        }

        int nNumEffects = pObject->m_appliedEffects.num;
        for (; nEffect < nNumEffects; nEffect++)
        {
            CGameEffect* pEffect = pObject->m_appliedEffects[nEffect];
            if (pEffect->m_bExposed &&
                pEffect->m_nType != CSWSEffectListHandler::EFFECT_EFFECT_ICON)
            {
                if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                        DURATION_TYPE_PERMANENT ||
                    (pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                        DURATION_TYPE_TEMPORARY)
                {
                    break;
                }
            }
        }

        CGameEffect* pEffect;
        if (nEffect >= pObject->m_appliedEffects.num)
        {
            bAppliedEffect = FALSE;
            pObject->m_nEffectIterator = 0;
            pEffect = new CGameEffect;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
        }
        else
        {
            pEffect = pObject->m_appliedEffects[nEffect];
            pObject->m_nEffectIterator = nEffect + 1;
        }
        if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        if (!bAppliedEffect)
        {
            delete pEffect;
        }
    }
    else
    {
        CGameEffect* pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_INVALIDEFFECT;
        if (!g_pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
        {
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        delete pEffect;
    }
    return 0;
}
// PC 0x00549360  Xbox 0x0026E350
int CSWVirtualMachineCommands::ExecuteCommandGetInPersistentObject(int nCommand,
                                                                  int nArgs)
{

    OBJECT_ID oidPersistentObject = OBJECT_INVALID;
    OBJECT_ID oidResult = OBJECT_INVALID;
    int nObjectFilter;
    int nPersistentZone;
    int nIndex;
    CGameObject* pGameObject;
    float fMinX;
    float fMaxX;

    if (nArgs > 0 && !g_pVirtualMachine->StackPopObject(&oidPersistentObject))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (nArgs > 1 && !g_pVirtualMachine->StackPopInteger(&nObjectFilter))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (nArgs > 2 && !g_pVirtualMachine->StackPopInteger(&nPersistentZone))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->GetObjectArray()->GetGameObject(
            oidPersistentObject, &pGameObject) == CGameObjectArray::SUCCESS)
    {
        if (pGameObject->AsSWSEncounter() != NULL)
        {
            CSWSEncounter* pEncounter = pGameObject->AsSWSEncounter();
            CSWSArea* pArea = pGameObject->AsSWSEncounter()->GetArea();
            if (pArea != NULL)
            {
                if (nPersistentZone == PERSISTENT_ZONE_ACTIVE)
                {
                    fMinX = pEncounter->m_fMinX;
                    fMaxX = pEncounter->m_fMaxX;
                }
                if (nCommand == COMMAND_GET_FIRST_IN_PERSISTENT_OBJECT)
                {
                    if (!pArea->GetFirstObjectIndiceByX(&nIndex, fMinX))
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                else
                {
                    if (nPersistentZone == PERSISTENT_ZONE_ACTIVE)
                        nIndex = pEncounter->m_nActivateObjectArrayIndex + 1;
                    if (nIndex == pArea->m_aGameObjects.num)
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                bool bFound = false;
                Vector vPosition;
                CGameObject* pObject;
                while (nIndex < pArea->m_aGameObjects.num && !bFound)
                {
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    if (pServer->GetObjectArray()->GetGameObject(
                            pArea->m_aGameObjects[nIndex], &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
                    {
                        int nObjectType = pObject->m_nObjectType;
                        if (
                        (nObjectFilter == OBJECT_TYPE_CREATURE &&
                         nObjectType == SW_OBJECT_TYPE_CREATURE) ||
                        (nObjectFilter == OBJECT_TYPE_ITEM &&
                         nObjectType == SW_OBJECT_TYPE_ITEM) ||
                        (nObjectFilter == OBJECT_TYPE_TRIGGER &&
                         nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
                        (nObjectFilter == OBJECT_TYPE_DOOR &&
                         nObjectType == SW_OBJECT_TYPE_DOOR) ||
                        (nObjectFilter == OBJECT_TYPE_AREA_OF_EFFECT &&
                         nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||
                        (nObjectFilter == OBJECT_TYPE_WAYPOINT &&
                         nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
                        (nObjectFilter == OBJECT_TYPE_PLACEABLE &&
                         nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
                        (nObjectFilter == OBJECT_TYPE_STORE &&
                         nObjectType == SW_OBJECT_TYPE_STORE) ||
                        (nObjectFilter == OBJECT_TYPE_ENCOUNTER &&
                         nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
                        (nObjectFilter == OBJECT_TYPE_SOUND &&
                         nObjectType == SW_OBJECT_TYPE_SOUND) ||
                        nObjectFilter == OBJECT_TYPE_ALL
                        )
                        {
                            bFound = true;
                            vPosition = ((CSWSObject*)pObject)->m_vPosition;
                            if (vPosition.m_fX > fMaxX)
                                return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                            if (nPersistentZone == PERSISTENT_ZONE_ACTIVE)
                            {
                                if (pEncounter->GetInActivateArea(vPosition))
                                {
                                    oidResult = pArea->m_aGameObjects[nIndex];
                                    pEncounter->m_nActivateObjectArrayIndex = nIndex + 1;
                                }
                                else
                                    nIndex++;
                            }
                        }
                        else
                            nIndex++;
                    }
                    else
                        oidResult = OBJECT_INVALID;
                }
            }
        }
        else if (pGameObject->AsSWSAreaOfEffectObject() != NULL)
        {
            if (nPersistentZone != PERSISTENT_ZONE_ACTIVE)
                return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
            CSWSAreaOfEffectObject* pAreaOfEffect = pGameObject->AsSWSAreaOfEffectObject();
            CSWSAreaOfEffectObject* pAreaObject = pGameObject->AsSWSAreaOfEffectObject();
            CSWSArea* pArea = pAreaObject->GetArea();
            if (pArea != NULL)
            {
                fMinX = pAreaOfEffect->GetPosition().m_fX - pAreaOfEffect->GetRadius();
                fMaxX = pAreaOfEffect->GetPosition().m_fX + pAreaOfEffect->GetRadius();
                if (nCommand == COMMAND_GET_FIRST_IN_PERSISTENT_OBJECT)
                {
                    if (!pArea->GetFirstObjectIndiceByX(&nIndex, fMinX))
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                else
                {
                    nIndex = pAreaOfEffect->m_nObjectIterator;
                    if (nIndex == pArea->m_aGameObjects.num)
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                bool bFound = false;
                CGameObject* pObject;
                while (nIndex < pArea->m_aGameObjects.num && !bFound)
                {
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    if (pServer->GetObjectArray()->GetGameObject(
                            pArea->m_aGameObjects[nIndex], &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
                    {
                        int nObjectType = pObject->m_nObjectType;
                        if (
                        (nObjectFilter == OBJECT_TYPE_CREATURE &&
                         nObjectType == SW_OBJECT_TYPE_CREATURE) ||
                        (nObjectFilter == OBJECT_TYPE_ITEM &&
                         nObjectType == SW_OBJECT_TYPE_ITEM) ||
                        (nObjectFilter == OBJECT_TYPE_TRIGGER &&
                         nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
                        (nObjectFilter == OBJECT_TYPE_DOOR &&
                         nObjectType == SW_OBJECT_TYPE_DOOR) ||
                        (nObjectFilter == OBJECT_TYPE_AREA_OF_EFFECT &&
                         nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||
                        (nObjectFilter == OBJECT_TYPE_WAYPOINT &&
                         nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
                        (nObjectFilter == OBJECT_TYPE_PLACEABLE &&
                         nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
                        (nObjectFilter == OBJECT_TYPE_STORE &&
                         nObjectType == SW_OBJECT_TYPE_STORE) ||
                        (nObjectFilter == OBJECT_TYPE_ENCOUNTER &&
                         nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
                        (nObjectFilter == OBJECT_TYPE_SOUND &&
                         nObjectType == SW_OBJECT_TYPE_SOUND) ||
                        nObjectFilter == OBJECT_TYPE_ALL
                        )
                        {
                            Vector vPosition = ((CSWSObject*)pObject)->m_vPosition;
                            if (vPosition.m_fX > fMaxX)
                            {
                                pAreaOfEffect->m_nObjectIterator = 0;
                                return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                            }
                            if (pObject->AsSWSCreature() != NULL)
                                pObject->AsSWSCreature()->GetDeadTemp();
                            if (pAreaOfEffect->InAreaOfEffect(vPosition) &&
                                !pObject->AsSWSObject()->GetDead() &&
                                !pObject->AsSWSCreature()->GetDeadTemp())
                            {
                                oidResult = pArea->m_aGameObjects[nIndex];
                                pAreaOfEffect->m_nObjectIterator = nIndex + 1;
                                bFound = true;
                            }
                            else
                                nIndex++;
                        }
                        else
                            nIndex++;
                    }
                }
            }
        }
        else if (pGameObject->AsSWSTrigger() != NULL)
        {
            if (nPersistentZone != PERSISTENT_ZONE_ACTIVE)
                return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
            CSWSTrigger* pTrigger = pGameObject->AsSWSTrigger();
            CSWSArea* pArea = pTrigger->GetArea();
            if (pArea != NULL)
            {
                fMaxX = pTrigger->m_pvVertices[0].m_fX;
                fMinX = fMaxX;
                for (int i = 1; i < pTrigger->m_nVertices; i++)
                {
                    if (pTrigger->m_pvVertices[i].m_fX < fMinX)
                        fMinX = pTrigger->m_pvVertices[i].m_fX;
                    if (pTrigger->m_pvVertices[i].m_fX > fMaxX)
                        fMaxX = pTrigger->m_pvVertices[i].m_fX;
                }
                if (nCommand == COMMAND_GET_FIRST_IN_PERSISTENT_OBJECT)
                {
                    if (!pArea->GetFirstObjectIndiceByX(&nIndex, fMinX))
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                else
                {
                    nIndex = pTrigger->m_nObjectIterator;
                    if (nIndex == pArea->m_aGameObjects.num)
                        return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                }
                bool bFound = false;
                Vector vPosition;
                CGameObject* pObject;
                while (nIndex < pArea->m_aGameObjects.num && !bFound)
                {
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    if (pServer->GetObjectArray()->GetGameObject(
                            pArea->m_aGameObjects[nIndex], &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
                    {
                        int nObjectType = pObject->m_nObjectType;
                        if (
                        (nObjectFilter == OBJECT_TYPE_CREATURE &&
                         nObjectType == SW_OBJECT_TYPE_CREATURE) ||
                        (nObjectFilter == OBJECT_TYPE_ITEM &&
                         nObjectType == SW_OBJECT_TYPE_ITEM) ||
                        (nObjectFilter == OBJECT_TYPE_TRIGGER &&
                         nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
                        (nObjectFilter == OBJECT_TYPE_DOOR &&
                         nObjectType == SW_OBJECT_TYPE_DOOR) ||
                        (nObjectFilter == OBJECT_TYPE_AREA_OF_EFFECT &&
                         nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||
                        (nObjectFilter == OBJECT_TYPE_WAYPOINT &&
                         nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
                        (nObjectFilter == OBJECT_TYPE_PLACEABLE &&
                         nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
                        (nObjectFilter == OBJECT_TYPE_STORE &&
                         nObjectType == SW_OBJECT_TYPE_STORE) ||
                        (nObjectFilter == OBJECT_TYPE_ENCOUNTER &&
                         nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
                        (nObjectFilter == OBJECT_TYPE_SOUND &&
                         nObjectType == SW_OBJECT_TYPE_SOUND) ||
                        nObjectFilter == OBJECT_TYPE_ALL
                        )
                        {
                            vPosition = ((CSWSObject*)pObject)->m_vPosition;
                            if (vPosition.m_fX > fMaxX)
                            {
                                pTrigger->m_nObjectIterator = 0;
                                return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
                            }
                            if (pTrigger->InTrigger(vPosition) &&
                                !pObject->AsSWSObject()->GetDead() &&
                                !pObject->AsSWSCreature()->GetDeadTemp())
                            {
                                oidResult = pArea->m_aGameObjects[nIndex];
                                pTrigger->m_nObjectIterator = nIndex + 1;
                                bFound = true;
                            }
                            else
                                nIndex++;
                        }
                        else
                            nIndex++;
                    }
                }
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    return 0;
}
// PC 0x00549B50  Xbox 0x0026EB50
int CSWVirtualMachineCommands::ExecuteCommandGetItemInInventory(int nCommand,
                                                               int nArgs)
{
    if (NWVMACHINECOMMANDS_DEBUG)
    {
        EXOLOG("CSWVirtualMachineCommands::ExecuteCommandGetItemInInventory() player list head %p\n", g_pAppManager->GetServerExoApp()->GetPlayerList()->GetHeadPos());
    }

    unsigned short nItemIndex;
    OBJECT_ID oidItem = OBJECT_INVALID;
    CItemRepository* pMainRepository = NULL;
    OBJECT_ID oidObject;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        CItemRepository* pRepository = NULL;
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            pRepository = pCreature->GetItemRepository(TRUE);
            pMainRepository = pRepository;
            if (nCommand == COMMAND_GET_FIRST_ITEM_IN_INVENTORY)
            {
                nItemIndex = 0;
                pCreature->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                pCreature->SetInventoryContainerIndex(0);
                pCreature->SetInventoryIndex(1);
            }
            else
            {
                CSWSItem* pContainer = g_pAppManager->GetServerExoApp()->
                    GetItemByGameObjectID(pCreature->GetInventoryContainer());
                if (pContainer != NULL && pContainer->m_oidPossessor == pCreature->GetId())
                {
                    pRepository = pContainer->m_pItemRepository;
                    nItemIndex = pCreature->GetInventoryContainerIndex();
                    pCreature->SetInventoryContainerIndex(nItemIndex + 1);
                }
                else
                {
                    pCreature->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                    pCreature->SetInventoryContainerIndex(0);
                    nItemIndex = pCreature->GetInventoryIndex();
                    pCreature->SetInventoryIndex(nItemIndex + 1);
                }
            }
        }
        else if (pObject->AsSWSPlaceable() != NULL)
        {
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            pRepository = pPlaceable->m_pcItemRepository;
            pMainRepository = pRepository;
            if (nCommand == COMMAND_GET_FIRST_ITEM_IN_INVENTORY)
            {
                nItemIndex = 0;
                pPlaceable->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                pPlaceable->SetInventoryContainerIndex(0);
                pPlaceable->SetInventoryIndex(1);
            }
            else
            {
                CSWSItem* pContainer = g_pAppManager->GetServerExoApp()->
                    GetItemByGameObjectID(pPlaceable->GetInventoryContainer());
                if (pContainer != NULL && pContainer->m_oidPossessor == pPlaceable->GetId())
                {
                    pRepository = pContainer->m_pItemRepository;
                    nItemIndex = pPlaceable->GetInventoryContainerIndex();
                    pPlaceable->SetInventoryContainerIndex(nItemIndex + 1);
                }
                else
                {
                    pPlaceable->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                    pPlaceable->SetInventoryContainerIndex(0);
                    nItemIndex = pPlaceable->GetInventoryIndex();
                    pPlaceable->SetInventoryIndex(nItemIndex + 1);
                }
            }
        }
        else if (pObject->AsSWSItem() != NULL)
        {
            nItemIndex = 0;
            pRepository = pObject->AsSWSItem()->m_pItemRepository;
            if (nCommand != COMMAND_GET_FIRST_ITEM_IN_INVENTORY)
            {
                nItemIndex = pObject->AsSWSItem()->m_nInventoryIndex;
            }
            pObject->AsSWSItem()->m_nInventoryIndex = nItemIndex + 1;
        }
        else if (pObject->AsSWSStore() != NULL)
        {
            CSWSStore* pStore = pObject->AsSWSStore();
            unsigned short nStoreIndex;
            if (nCommand == COMMAND_GET_FIRST_ITEM_IN_INVENTORY)
                nStoreIndex = 0;
            else
                nStoreIndex = pStore->m_nInventoryIndex;
            pStore->m_nInventoryIndex = nStoreIndex + 1;
        }

        if (pRepository != NULL)
        {
            if ((unsigned int)pRepository->GetNumItems() <= nItemIndex &&
                pRepository != pMainRepository)
            {
                pRepository = pMainRepository;
                if (pObject->AsSWSCreature() != NULL)
                {
                    nItemIndex = pObject->AsSWSCreature()->GetInventoryIndex();
                    pObject->AsSWSCreature()->SetInventoryIndex(nItemIndex + 1);
                    pObject->AsSWSCreature()->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                    pObject->AsSWSCreature()->SetInventoryContainerIndex(0);
                }
                else if (pObject->AsSWSPlaceable() != NULL)
                {
                    nItemIndex = pObject->AsSWSPlaceable()->GetInventoryIndex();
                    pObject->AsSWSPlaceable()->SetInventoryIndex(nItemIndex + 1);
                    pObject->AsSWSPlaceable()->SetInventoryContainer(CGameObjectArray::INVALIDOBJID);
                    pObject->AsSWSPlaceable()->SetInventoryContainerIndex(0);
                }
            }
            if ((unsigned int)pRepository->GetNumItems() > nItemIndex)
            {
                CSWSItem* pItem = pRepository->ItemListGetItem(nItemIndex);
                if (pItem != NULL)
                {
                    CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->
                        GetBaseItem(pItem->GetBaseItemType());
                    if (pBaseItem != NULL && pBaseItem->m_bContainer)
                    {
                        if (pObject->AsSWSCreature() != NULL)
                        {
                            pObject->AsSWSCreature()->SetInventoryContainer(pItem->GetId());
                            pObject->AsSWSCreature()->SetInventoryContainerIndex(0);
                        }
                        else if (pObject->AsSWSPlaceable() != NULL)
                        {
                            pObject->AsSWSPlaceable()->SetInventoryContainer(pItem->GetId());
                            pObject->AsSWSPlaceable()->SetInventoryContainerIndex(0);
                        }
                    }
                    oidItem = pItem->GetId();
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(oidItem) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x00549F30  Xbox 0x0026EFF0
int CSWVirtualMachineCommands::ExecuteCommandGetJournalEntry(
    int nCommand, int nArgs)
{

    CExoString sPlotID;
    int nState = 0;
    if (!g_pVirtualMachine->StackPopString(&sPlotID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return 1;
    }
    CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
    while (pPosition != NULL)
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
        {
            CSWSCreature* pCreature =
                pPlayer->GetGameObject()->AsSWSCreature();
            if (pCreature != NULL)
            {
                nState = pCreature->GetJournal()->GetState(sPlotID);
                break;
            }
        }
        pPlayerList->GetNext(pPosition);
    }
    if (!g_pVirtualMachine->StackPushInteger(nState))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0054A090  Xbox 0x0026F150
int CSWVirtualMachineCommands::ExecuteCommandGetNearestMine(int nCommand, int nArgs)
{
    CExoArrayList<OBJECT_ID>* pTrapList = NULL;
    float fNearestDistanceSquared = SWVM_NEAREST_MINE_DISTANCE_SQUARED;
    OBJECT_ID oidObject;
    BOOL bDetected;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bDetected))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidObject);
    CSWSObject* pObject;
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        pObject = pGameObject->AsSWSObject();
        if (pObject->GetArea() != NULL)
        {
            pTrapList = &pGameObject->AsSWSObject()->GetArea()->m_pTrapList;
        }
    }

    OBJECT_ID oidNearest = OBJECT_INVALID;
    if (pTrapList != NULL)
    {
        for (int nTrap = 0; nTrap < pTrapList->num; nTrap++)
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            CGameObject* pTrap = pServerExoApp->GetGameObject((*pTrapList)[nTrap]);
            if (pTrap != NULL)
            {
                if (bDetected == TRUE)
                {
                    BOOL bKnown;
                    if (pTrap->AsSWSTrigger() != NULL)
                    {
                        CSWSTrigger* pMine = pTrap->AsSWSTrigger();
                        bKnown = pMine->m_poidCreatures.Contains(oidObject);
                    }
                    else if (pTrap->AsSWSDoor() != NULL)
                    {
                        CSWSDoor* pMine = pTrap->AsSWSDoor();
                        bKnown = pMine->m_poidCreatures.Contains(oidObject);
                    }
                    else if (pTrap->AsSWSPlaceable() != NULL)
                    {
                        CSWSPlaceable* pMine = pTrap->AsSWSPlaceable();
                        bKnown = pMine->m_poidCreatures.Contains(oidObject);
                    }
                    else
                    {
                        continue;
                    }
                    if (!bKnown)
                    {
                        continue;
                    }
                }
                Vector& vTrapPosition = pTrap->AsSWSObject()->m_vPosition;
                float fX = pObject->m_vPosition.m_fX - vTrapPosition.m_fX;
                float fY = pObject->m_vPosition.m_fY - vTrapPosition.m_fY;
                float fZ = pObject->m_vPosition.m_fZ - vTrapPosition.m_fZ;
                float fDistanceSquared = fX * fX + fZ * fZ;
                fDistanceSquared += fY * fY;
                if (fDistanceSquared < fNearestDistanceSquared)
                {
                    fNearestDistanceSquared = fDistanceSquared;
                    oidNearest = (*pTrapList)[nTrap];
                }
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(oidNearest))
    {
        return 0;
    }
    else
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return VM_COMMAND_ERROR_STACK_UNDERFLOW;
}
// PC 0x0054A260  Xbox 0x0026F340
int CSWVirtualMachineCommands::ExecuteCommandGetObjectInShape(int nCommand,
                                                           int nArgs)
{

    Vector vTarget;
    Vector vOrigin;
    float fSize;
    Vector vObject;
    Vector vProjection;
    Vector vDistance;
    int nShape;
    BOOL bLineOfSight;
    int nObjectFilter;
    CScriptLocation* pLocation;
    CGameObject* pGameObject;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();

    if (!g_pVirtualMachine->StackPopInteger(&nShape) ||
        !g_pVirtualMachine->StackPopFloat(&fSize) ||
        !g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION,
                                                  (void**)&pLocation) ||
        !g_pVirtualMachine->StackPopInteger(&bLineOfSight) ||
        !g_pVirtualMachine->StackPopInteger(&nObjectFilter) ||
        !g_pVirtualMachine->StackPopVector(&vOrigin))
    {
        if (pLocation != NULL)
            delete pLocation;
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CSWSCreature* pPlayer =
        g_pAppManager->GetServerExoApp()->GetPlayerCreature();
    CSWSArea* pArea =
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea();
    if (pPlayer == NULL || pArea == NULL)
    {
        if (pLocation != NULL)
        {
            delete pLocation;
            pLocation = NULL;
        }
        return g_pVirtualMachine->StackPushObject(
                   CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }

    vTarget = pLocation->m_vPosition;
    if (nShape == SHAPE_SPELLCONE || nShape == SHAPE_SPELLCYLINDER)
    {
        if (pObjectArray->GetGameObject(m_oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS)
            vOrigin = ((CSWSObject*)pGameObject)->m_vPosition;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }

    float fMinX;
    float fMaxX;
    switch (nShape)
    {
    case SHAPE_CONE:
    case SHAPE_SPELLCONE:
        fMinX = (vTarget.m_fX < vOrigin.m_fX ?
                 vTarget.m_fX : vOrigin.m_fX) - fSize;
        fMaxX = (vTarget.m_fX > vOrigin.m_fX ?
                 vTarget.m_fX : vOrigin.m_fX) + fSize;
        break;
    default:
        fMinX = vTarget.m_fX - fSize;
        fMaxX = vTarget.m_fX + fSize;
        break;
    }
    if (nShape == SHAPE_SPELLCYLINDER)
    {
        Vector vCorners[4];
        Vector vDirection;
        vDirection = normalize(vTarget - vOrigin);
        if (vDirection * vDirection <= SWVM_SHAPE_DIRECTION_EPSILON_SQUARED)
            vDirection = Vector(0.0f, 1.0f, 0.0f);
        vTarget = vOrigin + vDirection * fSize;
        float fX = vDirection.m_fX;
        vDirection.m_fX = -vDirection.m_fY;
        vDirection.m_fY = fX;
        vDistance = vDirection * SWVM_SHAPE_CYLINDER_RADIUS;
        vCorners[0] = vOrigin + vDistance;
        vCorners[1] = vOrigin - vDistance;
        vCorners[2] = vTarget + vDistance;
        vCorners[3] = vTarget - vDistance;
        fMinX = vCorners[0].m_fX;
        fMaxX = vCorners[0].m_fX;
        for (int i = 1; i < 4; i++)
        {
            if (vCorners[i].m_fX < fMinX)
                fMinX = vCorners[i].m_fX;
            if (vCorners[i].m_fX > fMaxX)
                fMaxX = vCorners[i].m_fX;
        }
    }

    int nIndex;
    if (nCommand == COMMAND_GET_FIRST_OBJECT_IN_SHAPE)
    {
        if (!pArea->GetFirstObjectIndiceByX(&nIndex, fMinX))
            return g_pVirtualMachine->StackPushObject(
                       CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else
    {
        nIndex = pArea->m_nObjectIterator + 1;
        if (nIndex == pArea->m_aGameObjects.num)
            return g_pVirtualMachine->StackPushObject(
                       CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    float fSizeSquared = fSize * fSize;
    for (; nIndex < pArea->m_aGameObjects.num; nIndex++)
    {
        int nResult = pObjectArray->GetGameObject(pArea->m_aGameObjects[nIndex],
                                                 &pGameObject);
        if (nResult == CGameObjectArray::SUCCESS &&
            pGameObject != NULL &&
            pGameObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            vObject = ((CSWSObject*)pGameObject)->m_vPosition;
        if (vObject.m_fX > fMaxX)
            return g_pVirtualMachine->StackPushObject(
                       CGameObjectArray::INVALIDOBJID) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
        if (((nObjectFilter & OBJECT_TYPE_CREATURE) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE) ||
            ((nObjectFilter & OBJECT_TYPE_ITEM) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_ITEM) ||
            ((nObjectFilter & OBJECT_TYPE_TRIGGER) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
            ((nObjectFilter & OBJECT_TYPE_DOOR) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_DOOR) ||
            ((nObjectFilter & OBJECT_TYPE_AREA_OF_EFFECT) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||
            ((nObjectFilter & OBJECT_TYPE_WAYPOINT) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
            ((nObjectFilter & OBJECT_TYPE_PLACEABLE) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
            ((nObjectFilter & OBJECT_TYPE_STORE) == OBJECT_TYPE_STORE &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_STORE) ||
            ((nObjectFilter & OBJECT_TYPE_ENCOUNTER) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
            ((nObjectFilter & OBJECT_TYPE_SOUND) &&
             pGameObject->m_nObjectType == SW_OBJECT_TYPE_SOUND) ||
            ((nObjectFilter & OBJECT_TYPE_ALL) == OBJECT_TYPE_ALL))
        {
            BOOL bInShape = FALSE;
            switch (nShape)
            {
            case SHAPE_SPELLCYLINDER:
            {
                float fX = vObject.m_fX - vOrigin.m_fX;
                float fY = vObject.m_fY - vOrigin.m_fY;
                float fZ = vObject.m_fZ - vOrigin.m_fZ;
                if (fZ * fZ + fY * fY + fX * fX <= fSizeSquared &&
                    normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) >= 0.0f)
                {
                    vProjection = lineproject(vOrigin, vTarget, vObject);
                    vDistance = vObject - vProjection;
                    if (vDistance * vDistance <= SWVM_SHAPE_CYLINDER_RADIUS_SQUARED)
                        bInShape = TRUE;
                }
                break;
            }
            case SHAPE_CONE:
            {
                vProjection = lineproject(vOrigin, vTarget, vObject);
                vDistance = vObject - vProjection;
                if (normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) > 0.0f)
                {
                    float fRatio = fSize / magnitude(vTarget - vOrigin);
                    float fRadius = magnitude(vProjection) * fRatio;
                    if (vDistance * vDistance <= fRadius * fRadius)
                        bInShape = TRUE;
                }
                break;
            }
            case SHAPE_CUBE:
                if (vTarget.m_fX + fSize >= vObject.m_fX &&
                    vTarget.m_fX - fSize <= vObject.m_fX &&
                    vTarget.m_fY + fSize >= vObject.m_fY &&
                    vTarget.m_fY - fSize <= vObject.m_fY &&
                    vTarget.m_fZ + fSize >= vObject.m_fZ &&
                    vTarget.m_fZ - fSize <= vObject.m_fZ)
                    bInShape = TRUE;
                break;
            case SHAPE_SPELLCONE:
            {
                Vector vDirection;
                vDirection = lineproject(vOrigin, vTarget, vObject) - vOrigin;
                if (normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) >=
                        SWVM_SHAPE_SPELLCONE_COSINE &&
                    vDirection * vDirection <= fSizeSquared)
                    bInShape = TRUE;
                break;
            }
            default:
            {
                Vector vDistance = vObject - vTarget;
                if (vDistance * vDistance <= fSizeSquared)
                    bInShape = TRUE;
                break;
            }
            }
            if (bInShape)
            {
                pArea->m_nObjectIterator = nIndex;
                return g_pVirtualMachine->StackPushObject(pGameObject->GetId()) ?
                       0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
            }
        }
    }
    return g_pVirtualMachine->StackPushObject(CGameObjectArray::INVALIDOBJID) ?
           0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x0054AE40  Xbox 0x00270110
int CSWVirtualMachineCommands::ExecuteCommandRemoveEffect(int nCommand,
                                                          int nArgs)
{

    OBJECT_ID oidObject;
    CGameEffect* pEffect = NULL;

    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT,
                                                   (void**)&pEffect))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServerExoApp->GetGameObject(oidObject);
    if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
    {
        CExoArrayList<CGameEffect*>* pEffects =
            &pGameObject->AsSWSObject()->m_appliedEffects;
        CGameEffect* pRemoveEffect = NULL;
        if (pEffects != NULL && pEffects->num > 0)
        {
            for (unsigned long nEffect = 0; nEffect < pEffects->num; nEffect++)
            {
                CGameEffect* pAppliedEffect = (*pEffects)[nEffect];
                if (pAppliedEffect->m_nID == pEffect->m_nID)
                {
                    pAppliedEffect->m_bExposed = FALSE;
                    pRemoveEffect = pAppliedEffect;
                }
            }
            if (pRemoveEffect != NULL)
            {
                pServerExoApp = g_pAppManager->GetServerExoApp();
                pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_oidObject, oidObject,
                    CServerAIMaster::EVENT_REMOVE_EFFECT, pRemoveEffect);
            }
        }
    }
    delete pEffect;
    return 0;
}
// PC 0x0054AF60  Xbox 0x00270230
int CSWVirtualMachineCommands::ExecuteCommandRemoveJournalQuestEntry(
    int nCommand, int nArgs)
{

    CExoString sPlotID;
    if (!g_pVirtualMachine->StackPopString(&sPlotID))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return 1;
    }
    CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
    while (pPosition != NULL)
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
        {
            CSWSCreature* pCreature =
                pPlayer->GetGameObject()->AsSWSCreature();
            if (pCreature != NULL)
            {
                pCreature->GetJournal()->Destroy(sPlotID);
            }
        }
        pPlayerList->GetNext(pPosition);
    }
    return 0;
}
// PC 0x0054B090  Xbox 0x00270360
int CSWVirtualMachineCommands::ExecuteCommandSetCustomToken(int nCommand, int nArgs)
{

    int nCustomTokenNumber;
    CExoString sTokenValue;
    if (!g_pVirtualMachine->StackPopInteger(&nCustomTokenNumber))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sTokenValue))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    if (nCustomTokenNumber > CTlkTable::CUSTOMTOKEN_RESERVED_END)
    {
        g_pTlkTable->SetCustomToken(nCustomTokenNumber, sTokenValue);
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->GetServerExoApp()->GetPlayerList();
        if (pMessage != NULL && pPlayerList != NULL)
        {
            CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL)
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                {
                    pMessage->SendServerToPlayerSetCustomToken(
                        pPlayer->GetPlayerId(), nCustomTokenNumber, sTokenValue);
                }
                pPlayerList->GetNext(pPosition);
            }
        }
    }
    return 0;
}
// PC 0x0054B1E0  Xbox 0x002704B0
int CSWVirtualMachineCommands::ExecuteCommandSetJournalQuestEntryPicture(
    int nCommand, int nArgs)
{

    CExoString szPlotID;
    CExoString sVariable;
    OBJECT_ID oObject;
    int nPictureIndex;
    BOOL bAllPartyMembers;
    BOOL bAllPlayers;
    CExoLinkedListNode* pPosition;

    if (!g_pVirtualMachine->StackPopString(&szPlotID))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (!g_pVirtualMachine->StackPopObject(&oObject))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (!g_pVirtualMachine->StackPopInteger(&nPictureIndex))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (!g_pVirtualMachine->StackPopInteger(&bAllPartyMembers))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (!g_pVirtualMachine->StackPopInteger(&bAllPlayers))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;

    sVariable.Format("NW_JOURNAL_PICTURE%s", szPlotID);
    if (!bAllPlayers)
    {
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oObject);
        if (pCreature != NULL)
        {
            CSWSScriptVarTable* pVariables = &pCreature->m_ScriptVars;
            if (pVariables != NULL)
                pVariables->SetInt(sVariable, nPictureIndex);
            if (bAllPartyMembers)
            {
                CSWSFaction* pFaction = pCreature->GetFaction();
                if (pFaction != NULL)
                {
                    OBJECT_ID* pMembers = pFaction->m_lstMembers.element;
                    int nMembers = pFaction->m_lstMembers.num;
                    if (pMembers != NULL)
                    {
                        for (int i = 0; i < nMembers; i++)
                        {
                            CSWSCreature* pMember = g_pAppManager->GetServerExoApp()
                                ->GetCreatureByGameObjectID(pMembers[i]);
                            if (pMember != NULL && pMember != pCreature)
                            {
                                CSWSScriptVarTable* pVariables = &pMember->m_ScriptVars;
                                if (pVariables != NULL)
                                    pVariables->SetInt(sVariable, nPictureIndex);
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->GetServerExoApp()->GetPlayerList();
        if (pPlayerList == NULL)
            return 1;
        pPosition = pPlayerList->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
            {
                CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
                if (pCreature != NULL)
                {
                    CSWSScriptVarTable* pVariables = &pCreature->m_ScriptVars;
                    if (pVariables != NULL)
                        pVariables->SetInt(sVariable, nPictureIndex);
                }
            }
            pPlayerList->GetNext(pPosition);
        }
    }
    return 0;
}
// PC 0x0054B460  Xbox 0x00270750
int CSWVirtualMachineCommands::ExecuteCommandSetMapPinEnabled(int nCommand,
                                                            int nArgs)
{

    OBJECT_ID oidMapPin;
    int nEnabled;
    if (!g_pVirtualMachine->StackPopObject(&oidMapPin))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nEnabled))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSWaypoint* pWaypoint = pServerExoApp->GetWaypointByGameObjectID(oidMapPin);
    if (pWaypoint != NULL && pWaypoint->m_bHasMapNote)
    {
        pWaypoint->m_bMapNoteEnabled = nEnabled;
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSMessage* pMessage = pServerExoApp->GetSWSMessage();
        pServerExoApp = g_pAppManager->GetServerExoApp();
        CExoLinkedList<CSWSClient>* pPlayerList = pServerExoApp->GetPlayerList();
        if (pPlayerList != NULL)
        {
            CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL)
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                    pMessage != NULL)
                {
                    pMessage->SendServerToPlayerMapPinEnabled(
                        pPlayer, oidMapPin, nEnabled);
                }
                pPlayerList->GetNext(pPosition);
            }
        }
    }
    return 0;
}
// PC 0x0054B550  Xbox 0x00270840
int CSWVirtualMachineCommands::ExecuteCommandGetNearestObject(int nCommand,
                                                            int nArgs)
{
    int nSecondCriteriaType = -1;
    int nSecondCriteriaValue = -1;
    int nThirdCriteriaType = -1;
    int nThirdCriteriaValue = -1;
    OBJECT_ID oidResult = OBJECT_INVALID;
    CExoString sTag;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CScriptLocation* pLocation = NULL;
    CExoString sLowerTag;
    int nFirstCriteriaType;
    int nFirstCriteriaValue;
    int nObjectFilter;
    OBJECT_ID oidTarget;
    int nNth;
    Vector vDifference;

    if (nCommand == COMMAND_GET_NEAREST_CREATURE ||
        nCommand == COMMAND_GET_NEAREST_CREATURE_TO_LOCATION)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nFirstCriteriaType) ||
            !g_pVirtualMachine->StackPopInteger(&nFirstCriteriaValue))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else if (nCommand == COMMAND_GET_NEAREST_OBJECT ||
             nCommand == COMMAND_GET_NEAREST_OBJECT_TO_LOCATION)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nObjectFilter))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else if (nCommand == COMMAND_GET_NEAREST_OBJECT_BY_TAG)
    {
        if (!g_pVirtualMachine->StackPopString(&sTag))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        sLowerTag = sTag.LowerCase();
    }

    if (nCommand == COMMAND_GET_NEAREST_CREATURE ||
        nCommand == COMMAND_GET_NEAREST_OBJECT ||
        nCommand == COMMAND_GET_NEAREST_OBJECT_BY_TAG)
    {
        if (!g_pVirtualMachine->StackPopObject(&oidTarget))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    else if (nCommand == COMMAND_GET_NEAREST_CREATURE_TO_LOCATION ||
             nCommand == COMMAND_GET_NEAREST_OBJECT_TO_LOCATION)
    {
        if (!g_pVirtualMachine->StackPopEngineStructure(
                STRUCTURE_LOCATION, (void**)&pLocation))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nNth))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    if (nArgs > 4 &&
        (nCommand == COMMAND_GET_NEAREST_CREATURE ||
         nCommand == COMMAND_GET_NEAREST_CREATURE_TO_LOCATION))
    {
        if (!g_pVirtualMachine->StackPopInteger(&nSecondCriteriaType) ||
            !g_pVirtualMachine->StackPopInteger(&nSecondCriteriaValue) ||
            !g_pVirtualMachine->StackPopInteger(&nThirdCriteriaType) ||
            !g_pVirtualMachine->StackPopInteger(&nThirdCriteriaValue))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }

    BOOL bSearchReady = FALSE;
    Vector vTarget;
    CGameObject* pTarget;
    CExoArrayList<OBJECT_ID>* pAreaObjects;
    int nTargetIndex;
    if (nCommand == COMMAND_GET_NEAREST_CREATURE ||
        nCommand == COMMAND_GET_NEAREST_OBJECT ||
        nCommand == COMMAND_GET_NEAREST_OBJECT_BY_TAG)
    {
        if (pObjectArray->GetGameObject(oidTarget, &pTarget) ==
                CGameObjectArray::SUCCESS &&
            pTarget->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
        {
            CSWSObject* pObject = (CSWSObject*)pTarget;
            vTarget = pObject->m_vPosition;
            CSWSArea* pArea = pObject->GetArea();
            pAreaObjects = &pArea->m_aGameObjects;
            if (pArea != NULL &&
                pArea->GetFirstObjectIndiceByX(&nTargetIndex, vTarget.m_fX))
            {
                for (; nTargetIndex < pAreaObjects->num; nTargetIndex++)
                {
                    if ((*pAreaObjects)[nTargetIndex] == oidTarget)
                        break;
                }
                if (nTargetIndex < pAreaObjects->num &&
                    (*pAreaObjects)[nTargetIndex] == oidTarget)
                    bSearchReady = TRUE;
            }
        }
    }
    else
    {
        vTarget = pLocation->m_vPosition;
        CSWSCreature* pPlayer =
            g_pAppManager->GetServerExoApp()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            CSWSArea* pArea = pPlayer->GetArea();
            if (pArea != NULL)
            {
                pAreaObjects = &pArea->m_aGameObjects;
                if (pArea->GetFirstObjectIndiceByX(&nTargetIndex, vTarget.m_fX))
                    bSearchReady = TRUE;
            }
        }
    }
    if (bSearchReady)
    {
        CExoArrayList<OBJECT_ID> lstObjects;
        CExoArrayList<float> lstDistances;
        int nOffset = 1;
        BOOL bDoneRight = FALSE;
        BOOL bDoneLeft = FALSE;
        while (!(bDoneRight && bDoneLeft))
        {
            if (nTargetIndex + nOffset < 0)
            {
                bDoneLeft = TRUE;
                nOffset = abs(nOffset);
                continue;
            }
            if (nTargetIndex + nOffset >= pAreaObjects->num)
            {
                bDoneRight = TRUE;
                nOffset = -abs(nOffset);
                continue;
            }
            OBJECT_ID oidObject = (*pAreaObjects)[nTargetIndex + nOffset];
            if (!lstObjects.Contains(oidObject))
            {
                CGameObject* pGameObject;
                if (pObjectArray->GetGameObject(oidObject, &pGameObject) ==
                    CGameObjectArray::SUCCESS)
                {
                    BOOL bMatch = FALSE;
                    switch (nCommand)
                    {
                    case COMMAND_GET_NEAREST_CREATURE:
                    case COMMAND_GET_NEAREST_CREATURE_TO_LOCATION:
                        if (pGameObject->AsSWSCreature() != NULL)
                        {
                            CSWSCreature* pCreature = pGameObject->AsSWSCreature();
                            if (pCreature != NULL)
                            {
                                int nType = nFirstCriteriaType;
                                int nValue = nFirstCriteriaValue;
                                for (int nCriteria = 0; nCriteria < 3; nCriteria++)
                                {
                                    if (nCriteria == 1)
                                    {
                                        nType = nSecondCriteriaType;
                                        nValue = nSecondCriteriaValue;
                                    }
                                    else if (nCriteria == 2)
                                    {
                                        nType = nThirdCriteriaType;
                                        nValue = nThirdCriteriaValue;
                                    }
                                    if (nType == -1 || nValue == -1)
                                        continue;
                                    switch (nType)
                                    {
                                    case CREATURE_TYPE_RACIAL_TYPE:

                                        if (nFirstCriteriaValue == g_pRules->m_nNumRaces)
                                            bMatch = TRUE;
                                        else if (nFirstCriteriaValue == g_pRules->m_nNumRaces + 1)
                                            bMatch = FALSE;
                                        else
                                            bMatch = pCreature->m_pStats->m_nRace == nValue;
                                        break;
                                    case CREATURE_TYPE_PLAYER_CHAR:
                                        bMatch = pCreature->m_pStats->GetIsPC() == nValue;
                                        break;
                                    case CREATURE_TYPE_CLASS:
                                        {
                                            CSWSCreatureStats* pStats = pCreature->m_pStats;
                                            int nClasses = pStats->GetNumClasses();
                                            bMatch = pStats->GetClass(0) == nValue ||
                                                (nClasses > 1 && pStats->GetClass(1) == nValue) ||
                                                (nClasses > 2 && pStats->GetClass(2) == nValue);
                                        }
                                        break;
                                    case CREATURE_TYPE_REPUTATION:
                                        if (nValue == REPUTATION_TYPE_FRIEND)
                                            bMatch = pCreature->AsSWSObject()->GetReputation(
                                                pTarget->GetId(), FALSE) >= CSWSObject::MIN_FRIENDLY_REPUTATION;
                                        else if (nValue == REPUTATION_TYPE_ENEMY)
                                            bMatch = pCreature->AsSWSObject()->GetReputation(
                                                pTarget->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION;
                                        else if (nValue == REPUTATION_TYPE_NEUTRAL)
                                        {
                                            int nReputation = pCreature->AsSWSObject()->GetReputation(
                                                pTarget->GetId(), FALSE);
                                            bMatch = nReputation > CSWSObject::MAX_HOSTILE_REPUTATION &&
                                                nReputation < CSWSObject::MIN_FRIENDLY_REPUTATION;
                                        }
                                        break;
                                    case CREATURE_TYPE_IS_ALIVE:
                                        break;
                                    case CREATURE_TYPE_HAS_SPELL_EFFECT:
                                        bMatch = pCreature->HasSpellEffectApplied(nValue);
                                        break;
                                    case CREATURE_TYPE_DOES_NOT_HAVE_SPELL_EFFECT:
                                        bMatch = !pCreature->HasSpellEffectApplied(nValue);
                                        break;
                                    case CREATURE_TYPE_PERCEPTION:
                                        if (pTarget->AsSWSCreature() != NULL)
                                        {
                                            unsigned char nSeen = PERCEPTION_REQUIREMENT_ANY;
                                            unsigned char nHeard = PERCEPTION_REQUIREMENT_ANY;
                                            switch (nValue)
                                            {
                                            case PERCEPTION_SEEN_AND_HEARD: nHeard = 1; nSeen = 1; break;
                                            case PERCEPTION_NOT_SEEN_AND_NOT_HEARD: nHeard = 0; nSeen = 0; break;
                                            case PERCEPTION_HEARD_AND_NOT_SEEN: nSeen = 0; nHeard = 1; break;
                                            case PERCEPTION_SEEN_AND_NOT_HEARD: nSeen = 1; nHeard = 0; break;
                                            case PERCEPTION_NOT_HEARD: nHeard = 0; break;
                                            case PERCEPTION_HEARD: nHeard = 1; break;
                                            case PERCEPTION_NOT_SEEN: nSeen = 0; break;
                                            case PERCEPTION_SEEN: nSeen = 1; break;
                                            }
                                            CSWVisibilityNode* pNode = pTarget->AsSWSCreature()->
                                                GetVisibleListElement(pCreature->GetId());
                                            BOOL bHeard = FALSE;
                                            BOOL bSeen = FALSE;
                                            if (pNode != NULL)
                                            {
                                                bSeen = pNode->m_bSeen;
                                                bHeard = pNode->m_bHeard;
                                            }
                                            bMatch = (nSeen == PERCEPTION_REQUIREMENT_ANY || bSeen == nSeen) &&
                                                (nHeard == PERCEPTION_REQUIREMENT_ANY || bHeard == nHeard);
                                        }
                                        break;
                                    default:
                                        bMatch = FALSE;
                                        break;
                                    }
                                    if (!bMatch)
                                        break;
                                }
                                if (pCreature->GetDead() == TRUE ||
                                    pCreature->GetIsPCDying() == TRUE ||
                                    pCreature->GetDeadTemp() == TRUE)
                                    bMatch = FALSE;
                            }
                        }
                        break;
                    case COMMAND_GET_NEAREST_OBJECT:
                    case COMMAND_GET_NEAREST_OBJECT_TO_LOCATION:
                        {
                            int nObjectType = pGameObject->m_nObjectType;
                            bMatch = ((nObjectFilter & OBJECT_TYPE_CREATURE) && nObjectType == SW_OBJECT_TYPE_CREATURE) ||
                                ((nObjectFilter & OBJECT_TYPE_ITEM) && nObjectType == SW_OBJECT_TYPE_ITEM) ||
                                ((nObjectFilter & OBJECT_TYPE_TRIGGER) && nObjectType == SW_OBJECT_TYPE_TRIGGER) ||
                                ((nObjectFilter & OBJECT_TYPE_DOOR) && nObjectType == SW_OBJECT_TYPE_DOOR) ||
                                ((nObjectFilter & OBJECT_TYPE_AREA_OF_EFFECT) && nObjectType == SW_OBJECT_TYPE_AREA_OF_EFFECT) ||
                                ((nObjectFilter & OBJECT_TYPE_WAYPOINT) && nObjectType == SW_OBJECT_TYPE_WAYPOINT) ||
                                ((nObjectFilter & OBJECT_TYPE_PLACEABLE) && nObjectType == SW_OBJECT_TYPE_PLACEABLE) ||
                                ((nObjectFilter & OBJECT_TYPE_STORE) == OBJECT_TYPE_STORE && nObjectType == SW_OBJECT_TYPE_STORE) ||
                                ((nObjectFilter & OBJECT_TYPE_ENCOUNTER) && nObjectType == SW_OBJECT_TYPE_ENCOUNTER) ||
                                ((nObjectFilter & OBJECT_TYPE_SOUND) && nObjectType == SW_OBJECT_TYPE_SOUND) ||
                                (nObjectFilter & OBJECT_TYPE_ALL) == OBJECT_TYPE_ALL;
                        }
                        break;
                    case COMMAND_GET_NEAREST_OBJECT_BY_TAG:
                        bMatch = ((CSWSObject*)pGameObject)->m_sTag == sLowerTag;
                        break;
                    }
                    if (bMatch)
                    {
                        vDifference = ((CSWSObject*)pGameObject)->m_vPosition - vTarget;
                        float fDistance = vDifference.m_fZ * vDifference.m_fZ +
                            vDifference.m_fX * vDifference.m_fX;
                        fDistance += vDifference.m_fY * vDifference.m_fY;
                        float fX = ((CSWSObject*)pGameObject)->m_vPosition.m_fX - vTarget.m_fX;
                        if (lstDistances.num >= nNth && fX * fX > lstDistances[nNth - 1])
                        {
                            if (nOffset > 0)
                            {
                                bDoneRight = TRUE;
                                nOffset = -abs(nOffset);
                            }
                            else
                            {
                                bDoneLeft = TRUE;
                                nOffset = abs(nOffset);
                            }
                        }
                        int nIndex;
                        for (nIndex = 0; nIndex < lstDistances.num &&
                             fDistance >= lstDistances[nIndex]; nIndex++)
                        {
                        }
                        lstDistances.Insert(fDistance, nIndex);
                        lstObjects.Insert(oidObject, nIndex);
                    }
                }
            }
            if (abs(nOffset) % 2 == (nOffset > 0) && !bDoneRight && !bDoneLeft)
                nOffset = -nOffset;
            else
                nOffset += nOffset / abs(nOffset);
        }
        if (nNth <= lstObjects.num)
            oidResult = lstObjects[nNth - 1];
        else
            oidResult = OBJECT_INVALID;
    }
    CSWSCreature* pResult = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidResult);

    if (pResult != NULL && nCommand != COMMAND_GET_NEAREST_OBJECT_BY_TAG &&
        !pResult->GetDead())
        pResult->GetDeadTemp();
    if (!g_pVirtualMachine->StackPushObject(oidResult))
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    if (pLocation != NULL)
        delete pLocation;
    return 0;
}
// PC 0x0054C0E0  Xbox 0x00271410
int CSWVirtualMachineCommands::ExecuteCommandGetMineInfo(int nCommand, int nArgs)
{

    OBJECT_ID oidCreature;
    OBJECT_ID oidTrap;
    if (!g_pVirtualMachine->StackPopObject(&oidTrap))
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    CGameObject* pGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTrap);

    if (nCommand == COMMAND_GET_TRAP_DISARMABLE)
    {
        BOOL bDisarmable = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                bDisarmable = pGameObject->AsSWSTrigger()->m_bTrapDisarmable;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bDisarmable = pGameObject->AsSWSPlaceable()->m_bTrapDisarmable;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bDisarmable = pGameObject->AsSWSDoor()->m_bTrapDisarmable;
        }
        if (!g_pVirtualMachine->StackPushInteger(bDisarmable))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_DETECTABLE)
    {
        BOOL bDetectable = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                bDetectable = pGameObject->AsSWSTrigger()->m_bTrapDetectable;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bDetectable = pGameObject->AsSWSPlaceable()->m_bTrapDetectable;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bDetectable = pGameObject->AsSWSDoor()->m_bTrapDetectable;
        }
        if (!g_pVirtualMachine->StackPushInteger(bDetectable))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_DETECTED_BY)
    {
        BOOL bDetected = FALSE;
        if (!g_pVirtualMachine->StackPopObject(&oidCreature))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                CSWSTrigger* pTrap = pGameObject->AsSWSTrigger();
                bDetected = pTrap->m_poidCreatures.Contains(oidCreature);
            }
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                CSWSPlaceable* pTrap = pGameObject->AsSWSPlaceable();
                bDetected = pTrap->m_poidCreatures.Contains(oidCreature);
            }
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                CSWSDoor* pTrap = pGameObject->AsSWSDoor();
                bDetected = pTrap->m_poidCreatures.Contains(oidCreature);
            }
        }
        if (!g_pVirtualMachine->StackPushInteger(bDetected))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_FLAGGED)
    {
        BOOL bFlagged = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                bFlagged = pGameObject->AsSWSTrigger()->m_bTrapFlagged;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bFlagged = (unsigned char)pGameObject->AsSWSPlaceable()->m_bTrapFlagged;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bFlagged = (unsigned char)pGameObject->AsSWSDoor()->m_bTrapFlagged;
        }
        if (!g_pVirtualMachine->StackPushInteger(bFlagged))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_BASE_TYPE)
    {
        int nTrapType = INVALID_TRAP_BASE_TYPE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                nTrapType = pGameObject->AsSWSTrigger()->m_nTrapType;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nTrapType = pGameObject->AsSWSPlaceable()->m_nTrapType;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nTrapType = pGameObject->AsSWSDoor()->m_nTrapType;
        }
        if (!g_pVirtualMachine->StackPushInteger(nTrapType))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_ONE_SHOT)
    {
        BOOL bOneShot = FALSE;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                bOneShot = pGameObject->AsSWSTrigger()->m_bTrapOneShot;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                bOneShot = pGameObject->AsSWSPlaceable()->m_bTrapOneShot;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                bOneShot = pGameObject->AsSWSDoor()->m_bTrapOneShot;
        }
        if (!g_pVirtualMachine->StackPushInteger(bOneShot))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_CREATOR)
    {
        OBJECT_ID oidCreator = OBJECT_INVALID;
        if (pGameObject != NULL && pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            oidCreator = pGameObject->AsSWSTrigger()->m_oidCreator;
        if (!g_pVirtualMachine->StackPushObject(oidCreator))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_KEY_TAG)
    {
        CExoString* psKeyName = NULL;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                psKeyName = &pGameObject->AsSWSTrigger()->m_sKeyName;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                psKeyName = &pGameObject->AsSWSPlaceable()->m_sKeyName;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                psKeyName = &pGameObject->AsSWSDoor()->m_sKeyName;
        }
        if (psKeyName == NULL)
        {
            if (!g_pVirtualMachine->StackPushString(""))
                return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
        else
        {
            if (!g_pVirtualMachine->StackPushString(*psKeyName))
                return VM_COMMAND_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommand == COMMAND_GET_TRAP_DISARM_DC)
    {
        int nDisarmDC = 0;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                nDisarmDC = pGameObject->AsSWSTrigger()->m_nTrapDisarmDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nDisarmDC = pGameObject->AsSWSPlaceable()->m_nDisarmDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nDisarmDC = pGameObject->AsSWSDoor()->m_nDisarmDC;
        }
        if (!g_pVirtualMachine->StackPushInteger(nDisarmDC))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_GET_TRAP_DETECT_DC)
    {
        int nDetectDC = 0;
        if (pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                nDetectDC = pGameObject->AsSWSTrigger()->m_nTrapDetectDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nDetectDC = pGameObject->AsSWSPlaceable()->m_nTrapDetectDC;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nDetectDC = pGameObject->AsSWSDoor()->m_nTrapDetectDC;
        }
        if (!g_pVirtualMachine->StackPushInteger(nDetectDC))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_SET_TRAP_DETECTED_BY)
    {
        BOOL bDetected = FALSE;
        OBJECT_ID oidDetector;
        if (!g_pVirtualMachine->StackPopObject(&oidDetector))
            return VM_COMMAND_ERROR_STACK_UNDERFLOW;
        if (g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidDetector) != NULL && pGameObject != NULL)
        {
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                CSWSTrigger* pTrap = pGameObject->AsSWSTrigger();
                pTrap->m_poidCreatures.AddUnique(oidDetector);
                bDetected = TRUE;
            }
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                CSWSPlaceable* pTrap = pGameObject->AsSWSPlaceable();
                pTrap->m_poidCreatures.AddUnique(oidDetector);
                bDetected = TRUE;
            }
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                CSWSDoor* pTrap = pGameObject->AsSWSDoor();
                pTrap->m_poidCreatures.AddUnique(oidDetector);
                bDetected = TRUE;
            }
        }
        if (!g_pVirtualMachine->StackPushInteger(bDetected))
            return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    else if (nCommand == COMMAND_SET_TRAP_DISABLED && pGameObject != NULL)
    {
        if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            if (pGameObject->AsSWSTrigger()->GetTrapFlag() == TRUE)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_oidObject, pGameObject->GetId(),
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 1, m_oidObject, pGameObject->GetId(),
                    CServerAIMaster::EVENT_DESTROY_OBJECT);
            }
        }
        else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            if (pGameObject->AsSWSPlaceable()->m_nTrapFlag == 1)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_oidObject, pGameObject->GetId(),
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
        else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            if (pGameObject->AsSWSDoor()->m_bTrapFlag == TRUE)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_oidObject, pGameObject->GetId(),
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }
    return 0;
}
// PC 0x0054C830  Xbox 0x00271C00
int CSWVirtualMachineCommands::ExecuteCommandGetMatchedString(int nCommand,
                                                             int nArgs)
{

    CExoString sMatchedString;
    int nIndex;
    CSWSObject* pObject;
    CServerExoApp* pServerExoApp;

    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    pServerExoApp = g_pAppManager->GetServerExoApp();
    if (pServerExoApp->GetObjectArray()->GetGameObject(
            m_oidObject, (CGameObject**)&pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        CExoArrayList<CExoString*> lstMatchedStrings = pObject->m_aExpressionStrings;
        if (nIndex >= 0 && nIndex < lstMatchedStrings.num)
        {
            sMatchedString = *lstMatchedStrings[nIndex];
        }
    }
    if (!g_pVirtualMachine->StackPushString(sMatchedString))
    {
        return VM_COMMAND_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0054C960  Xbox 0x00271D30
void CSWVirtualMachineCommands::InitializeCommands()
{
    m_pCommands = new CommandFunction[COMMAND_COUNT];
    for (int nCommand = 0; nCommand < COMMAND_COUNT; nCommand++)
    {
        m_pCommands[nCommand] = NULL;
    }

    m_pCommands[COMMAND_ABS] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACOS] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACTION_ATTACK] = &CSWVirtualMachineCommands::ExecuteCommandAttack;
    m_pCommands[COMMAND_ACTION_BARK_STRING] = &CSWVirtualMachineCommands::ExecuteCommandActionBarkString;
    m_pCommands[COMMAND_ACTION_CAST_FAKE_SPELL_AT_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandCastSpell;
    m_pCommands[COMMAND_ACTION_CAST_FAKE_SPELL_AT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandCastSpell;
    m_pCommands[COMMAND_ACTION_CAST_SPELL_AT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandCastSpell;
    m_pCommands[COMMAND_ACTION_CLOSE_DOOR] = &CSWVirtualMachineCommands::ExecuteCommandCloseDoor;
    m_pCommands[COMMAND_ACTION_DO_COMMAND] = &CSWVirtualMachineCommands::ExecuteCommandActionDoCommand;
    m_pCommands[COMMAND_ACTION_EQUIP_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandEquipItem;
    m_pCommands[COMMAND_ACTION_EQUIP_MOST_DAMAGING_MELEE] = &CSWVirtualMachineCommands::ExecuteCommandActionEquipMostDamagingMelee;
    m_pCommands[COMMAND_ACTION_EQUIP_MOST_DAMAGING_RANGED] = &CSWVirtualMachineCommands::ExecuteCommandActionEquipMostDamagingRanged;
    m_pCommands[COMMAND_ACTION_EQUIP_MOST_EFFECTIVE_ARMOR] = &CSWVirtualMachineCommands::ExecuteCommandActionEquipMostEffectiveArmor;
    m_pCommands[COMMAND_ACTION_FOLLOW_LEADER] = &CSWVirtualMachineCommands::ExecuteCommandActionFollowLeader;
    m_pCommands[COMMAND_ACTION_FORCE_FOLLOW_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionFollowObject;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandMoveToPoint;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandMoveToObject;
    m_pCommands[COMMAND_ACTION_GIVE_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_INTERACT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionInteractObject;
    m_pCommands[COMMAND_ACTION_JUMP_TO_POINT] = &CSWVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_ACTION_JUMP_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_ACTION_LOCK_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandMoveAwayFromObject;
    m_pCommands[COMMAND_ACTION_MOVE_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandMoveToObject;
    m_pCommands[COMMAND_ACTION_MOVE_TO_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandMoveToPoint;
    m_pCommands[COMMAND_ACTION_OPEN_DOOR] = &CSWVirtualMachineCommands::ExecuteCommandOpenDoor;
    m_pCommands[COMMAND_ACTION_PAUSE_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandActionPauseConversation;
    m_pCommands[COMMAND_ACTION_PICK_UP_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandPickUpItem;
    m_pCommands[COMMAND_ACTION_PLAY_ANIMATION] = &CSWVirtualMachineCommands::ExecuteCommandPlayAnimation;
    m_pCommands[COMMAND_ACTION_PUT_DOWN_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandPutDownItem;
    m_pCommands[COMMAND_ACTION_RANDOM_WALK] = &CSWVirtualMachineCommands::ExecuteCommandActionRandomWalk;
    m_pCommands[COMMAND_ACTION_RESUME_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandActionResumeConversation;
    m_pCommands[COMMAND_ACTION_SPEAK_STRING] = &CSWVirtualMachineCommands::ExecuteCommandSpeakString;
    m_pCommands[COMMAND_ACTION_SPEAK_STRING_BY_STR_REF] = &CSWVirtualMachineCommands::ExecuteCommandSpeakStrRef;
    m_pCommands[COMMAND_ACTION_START_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandActionStartConversation;
    m_pCommands[COMMAND_ACTION_SURRENDER_TO_ENEMIES] = &CSWVirtualMachineCommands::ExecuteCommandSurrenderToEnemies;
    m_pCommands[COMMAND_ACTION_TAKE_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_UNEQUIP_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandUnequipItem;
    m_pCommands[COMMAND_ACTION_UNLOCK_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_USE_FEAT] = &CSWVirtualMachineCommands::ExecuteCommandActionUseFeat;
    m_pCommands[COMMAND_ACTION_USE_SKILL] = &CSWVirtualMachineCommands::ExecuteCommandActionUseSkill;
    m_pCommands[COMMAND_ACTION_USE_TALENT_AT_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandActionUseTalent;
    m_pCommands[COMMAND_ACTION_USE_TALENT_ON_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionUseTalent;
    m_pCommands[COMMAND_ADD_AVAILABLE_NPC_BY_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandAddAvailableNPCByObject;
    m_pCommands[COMMAND_ADD_AVAILABLE_NPC_BY_TEMPLATE] = &CSWVirtualMachineCommands::ExecuteCommandAddAvailableNPCByTemplate;
    m_pCommands[COMMAND_ADD_JOURNAL_QUEST_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandAddJournalQuestEntry;
    m_pCommands[COMMAND_ADD_JOURNAL_WORLD_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandAddJournalWorldEntry;
    m_pCommands[COMMAND_ADD_JOURNAL_WORLD_ENTRY_STRREF] = &CSWVirtualMachineCommands::ExecuteCommandAddJournalWorldEntryStrref;
    m_pCommands[COMMAND_ADD_MULTI_CLASS] = &CSWVirtualMachineCommands::ExecuteCommandAddMultiClass;
    m_pCommands[COMMAND_ADD_PARTY_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandAddPartyMember;
    m_pCommands[COMMAND_ADD_TO_PARTY] = &CSWVirtualMachineCommands::ExecuteCommandAddToParty;
    m_pCommands[COMMAND_ADJUST_ALIGNMENT] = &CSWVirtualMachineCommands::ExecuteCommandAdjustAlignment;
    m_pCommands[COMMAND_ADJUST_REPUTATION] = &CSWVirtualMachineCommands::ExecuteCommandAdjustReputation;
    m_pCommands[COMMAND_AMBIENT_SOUND_CHANGE_DAY] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_AMBIENT_SOUND_CHANGE_NIGHT] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_AMBIENT_SOUND_PLAY] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_AMBIENT_SOUND_SET_DAY_VOLUME] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_AMBIENT_SOUND_SET_NIGHT_VOLUME] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_AMBIENT_SOUND_STOP] = &CSWVirtualMachineCommands::ExecuteCommandAmbientSound;
    m_pCommands[COMMAND_ANGLE_TO_VECTOR] = &CSWVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_APPLY_EFFECT_AT_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandApplyEffectAtPoint;
    m_pCommands[COMMAND_APPLY_EFFECT_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandApplyEffectOnObject;
    m_pCommands[COMMAND_ASIN] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ASSIGN_COMMAND] = &CSWVirtualMachineCommands::ExecuteCommandAssignCommand;
    m_pCommands[COMMAND_EFFECT_ASSURED_HIT] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_ASSURED_DEFLECTION] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_ATAN] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_AWARD_STEALTH_XP] = &CSWVirtualMachineCommands::ExecuteCommandAwardStealthXP;
    m_pCommands[COMMAND_BARK_STRING] = &CSWVirtualMachineCommands::ExecuteCommandBarkString;
    m_pCommands[COMMAND_BEGIN_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandBeginConversation;
    m_pCommands[COMMAND_CANCEL_COMBAT] = &CSWVirtualMachineCommands::ExecuteCommandCancelCombat;
    m_pCommands[COMMAND_CANCEL_POST_DIALOG_CHARACTER_SWITCH] = &CSWVirtualMachineCommands::ExecuteCommandCancelPostDialogCharacterSwitch;
    m_pCommands[COMMAND_ACTION_CAST_SPELL_AT_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandCastSpell;
    m_pCommands[COMMAND_CHANGE_FACTION] = &CSWVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CHANGE_FACTION_BY_FACTION] = &CSWVirtualMachineCommands::ExecuteCommandChangeByFaction;
    m_pCommands[COMMAND_CHANGE_ITEM_COST] = &CSWVirtualMachineCommands::ExecuteCommandChangeItemCost;
    m_pCommands[COMMAND_CHANGE_TO_STANDARD_FACTION] = &CSWVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CLEAR_ALL_ACTIONS] = &CSWVirtualMachineCommands::ExecuteCommandClearAllActions;
    m_pCommands[COMMAND_CLEAR_ALL_EFFECTS] = &CSWVirtualMachineCommands::ExecuteCommandClearAllEffects;
    m_pCommands[COMMAND_COS] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_CREATE_ITEM_ON_FLOOR] = &CSWVirtualMachineCommands::ExecuteCommandCreateItemOnFloor;
    m_pCommands[COMMAND_CREATE_ITEM_ON_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandCreateItemOnObject;
    m_pCommands[COMMAND_CREATE_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandCreateObject;
    m_pCommands[COMMAND_CUTSCENE_ATTACK] = &CSWVirtualMachineCommands::ExecuteCommandCutsceneAttack;
    m_pCommands[COMMAND_CUTSCENE_MOVE] = &CSWVirtualMachineCommands::ExecuteCommandCutsceneMove;
    m_pCommands[COMMAND_D10] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D100] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D12] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D2] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D20] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D3] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D4] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D6] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D8] = &CSWVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_DELAY_COMMAND] = &CSWVirtualMachineCommands::ExecuteCommandDelayCommand;
    m_pCommands[COMMAND_DELETE_JOURNAL_WORLD_ALL_ENTRIES] = &CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldAllEntries;
    m_pCommands[COMMAND_DELETE_JOURNAL_WORLD_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldEntry;
    m_pCommands[COMMAND_DELETE_JOURNAL_WORLD_ENTRY_STRREF] = &CSWVirtualMachineCommands::ExecuteCommandDeleteJournalWorldEntryStrref;
    m_pCommands[COMMAND_DESTROY_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandDestroyObject;
    m_pCommands[COMMAND_DISABLE_VIDEO_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandDisableVideoEffect;
    m_pCommands[COMMAND_DISPLAY_FEED_BACK_TEXT] = &CSWVirtualMachineCommands::ExecuteCommandDisplayFeedBackText;
    m_pCommands[COMMAND_DO_DOOR_ACTION] = &CSWVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_DO_PLACEABLE_OBJECT_ACTION] = &CSWVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_DO_SINGLE_PLAYER_AUTO_SAVE] = &CSWVirtualMachineCommands::ExecuteCommandDoSinglePlayerAutoSave;
    m_pCommands[COMMAND_DUPLICATE_HEAD_APPEARANCE] = &CSWVirtualMachineCommands::ExecuteCommandDuplicateHeadAppearance;
    m_pCommands[COMMAND_EFFECT_CUTSCENE_HORRIFIED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_CUTSCENE_PARALYZE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_CUTSCENE_STUNNED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_DROID_STUN] = &CSWVirtualMachineCommands::ExecuteCommandEffectDroidStun;
    m_pCommands[COMMAND_EFFECT_FORCE_JUMP] = &CSWVirtualMachineCommands::ExecuteCommandEffectForceJump;
    m_pCommands[COMMAND_EFFECT_FORCE_PUSHED] = &CSWVirtualMachineCommands::ExecuteCommandEffectForcePushed;
    m_pCommands[COMMAND_EFFECT_FORCE_PUSH_TARGETED] = &CSWVirtualMachineCommands::ExecuteCommandEffectForcePushTargeted;
    m_pCommands[COMMAND_EFFECT_WHIRL_WIND] = &CSWVirtualMachineCommands::ExecuteCommandEffectWhirlwind;
    m_pCommands[COMMAND_EFFECT_BLASTER_DEFLECTION_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectBlasterDeflectionIncrease;
    m_pCommands[COMMAND_EFFECT_BLASTER_DEFLECTION_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectBlasterDeflectionDecrease;
    m_pCommands[COMMAND_EFFECT_HORRIFIED] = &CSWVirtualMachineCommands::ExecuteCommandEffectHorrified;
    m_pCommands[COMMAND_EFFECT_DAMAGE_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageForcePoints;
    m_pCommands[COMMAND_EFFECT_HEAL_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectHealForcePoints;
    m_pCommands[COMMAND_EFFECT_TEMPORARY_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryForcePoints;
    m_pCommands[COMMAND_EFFECT_CHOKE] = &CSWVirtualMachineCommands::ExecuteCommandEffectChoke;
    m_pCommands[COMMAND_EFFECT_BODY_FUEL] = &CSWVirtualMachineCommands::ExecuteCommandEffectBodyFuel;
    m_pCommands[COMMAND_EFFECT_PSYCHIC_STATIC] = &CSWVirtualMachineCommands::ExecuteCommandEffectPsychicStatic;
    m_pCommands[COMMAND_EFFECT_LIGHTSABER_THROW] = &CSWVirtualMachineCommands::ExecuteCommandEffectLightsaberThrow;
    m_pCommands[COMMAND_EFFECT_ABILITY_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease;
    m_pCommands[COMMAND_EFFECT_ABILITY_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease;
    m_pCommands[COMMAND_EFFECT_AC_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectACDecrease;
    m_pCommands[COMMAND_EFFECT_AC_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectACIncrease;
    m_pCommands[COMMAND_EFFECT_AREA_OF_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandEffectAreaEffect;
    m_pCommands[COMMAND_EFFECT_ATTACK_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectAttackDecrease;
    m_pCommands[COMMAND_EFFECT_ATTACK_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectAttackIncrease;
    m_pCommands[COMMAND_EFFECT_BEAM] = &CSWVirtualMachineCommands::ExecuteCommandEffectBeam;
    m_pCommands[COMMAND_EFFECT_CONCEALMENT] = &CSWVirtualMachineCommands::ExecuteCommandEffectConcealment;
    m_pCommands[COMMAND_EFFECT_CONFUSED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_DAMAGE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageDecrease;
    m_pCommands[COMMAND_EFFECT_DAMAGE_IMMUNITY_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageImmunityDecrease;
    m_pCommands[COMMAND_EFFECT_DAMAGE_IMMUNITY_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageImmunityIncrease;
    m_pCommands[COMMAND_EFFECT_DAMAGE_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageIncrease;
    m_pCommands[COMMAND_EFFECT_DAMAGE_REDUCTION] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageReduction;
    m_pCommands[COMMAND_EFFECT_DAMAGE_RESISTANCE] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageResistance;
    m_pCommands[COMMAND_EFFECT_DAMAGE_SHIELD] = &CSWVirtualMachineCommands::ExecuteCommandEffectDamageShield;
    m_pCommands[COMMAND_EFFECT_DEATH] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_DISGUISE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_DISPEL_MAGIC_ALL] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_DISPEL_MAGIC_BEST] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_ENTANGLE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_FORCE_DRAIN] = &CSWVirtualMachineCommands::ExecuteCommandEffectForceDrain;
    m_pCommands[COMMAND_EFFECT_FORCE_FIZZLE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_FORCE_RESISTANCE_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectForceResistanceDecrease;
    m_pCommands[COMMAND_EFFECT_FORCE_RESISTANCE_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectForceResistanceIncrease;
    m_pCommands[COMMAND_EFFECT_FORCE_RESISTED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_FORCE_SHIELD] = &CSWVirtualMachineCommands::ExecuteCommandEffectForceShield;
    m_pCommands[COMMAND_EFFECT_FRIGHTENED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_HASTE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_HEAL] = &CSWVirtualMachineCommands::ExecuteCommandEffectHeal;
    m_pCommands[COMMAND_EFFECT_HIT_POINT_CHANGE_WHEN_DYING] = &CSWVirtualMachineCommands::ExecuteCommandEffectHitPointChangeWhenDying;
    m_pCommands[COMMAND_EFFECT_IMMUNITY] = &CSWVirtualMachineCommands::ExecuteCommandEffectImmunity;
    m_pCommands[COMMAND_EFFECT_INVISIBILITY] = &CSWVirtualMachineCommands::ExecuteCommandEffectInvisibility;
    m_pCommands[COMMAND_EFFECT_KNOCKDOWN] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_LINK_EFFECTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectLinkEffects;
    m_pCommands[COMMAND_EFFECT_MISS_CHANCE] = &CSWVirtualMachineCommands::ExecuteCommandEffectMissChance;
    m_pCommands[COMMAND_EFFECT_MODIFY_ATTACKS] = &CSWVirtualMachineCommands::ExecuteCommandEffectModifyAttacks;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease;
    m_pCommands[COMMAND_EFFECT_PARALYZE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_POISON] = &CSWVirtualMachineCommands::ExecuteCommandEffectPoison;
    m_pCommands[COMMAND_EFFECT_REGENERATE] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_RESURRECTION] = &CSWVirtualMachineCommands::ExecuteCommandEffectResurrection;
    m_pCommands[COMMAND_EFFECT_SAVING_THROW_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectSavingThrowDecrease;
    m_pCommands[COMMAND_EFFECT_SAVING_THROW_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectSavingThrowIncrease;
    m_pCommands[COMMAND_EFFECT_SEE_INVISIBLE] = &CSWVirtualMachineCommands::ExecuteCommandEffectSeeInvisible;
    m_pCommands[COMMAND_EFFECT_SKILL_DECREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectSkillDecrease;
    m_pCommands[COMMAND_EFFECT_SKILL_INCREASE] = &CSWVirtualMachineCommands::ExecuteCommandEffectSkillIncrease;
    m_pCommands[COMMAND_EFFECT_SLEEP] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_SPELL_IMMUNITY] = &CSWVirtualMachineCommands::ExecuteCommandEffectSpellImmunity;
    m_pCommands[COMMAND_EFFECT_SPELL_LEVEL_ABSORPTION] = &CSWVirtualMachineCommands::ExecuteCommandEffectSpellLevelAbsorption;
    m_pCommands[COMMAND_EFFECT_STUNNED] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_TEMPORARY_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryFP;
    m_pCommands[COMMAND_EFFECT_TEMPORARY_HITPOINTS] = &CSWVirtualMachineCommands::ExecuteCommandEffectTemporaryHP;
    m_pCommands[COMMAND_EFFECT_TIME_STOP] = &CSWVirtualMachineCommands::ExecuteCommandEffectComplex;
    m_pCommands[COMMAND_EFFECT_TRUE_SEEING] = &CSWVirtualMachineCommands::ExecuteCommandEffectTrueSeeing;
    m_pCommands[COMMAND_EFFECT_VISUAL_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandEffectVisualEffect;
    m_pCommands[COMMAND_ENABLE_VIDEO_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandEnableVideoEffect;
    m_pCommands[COMMAND_END_GAME] = &CSWVirtualMachineCommands::ExecuteCommandEndGame;
    m_pCommands[COMMAND_EVENT_ACTIVATE_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandEventActivateItem;
    m_pCommands[COMMAND_EVENT_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandEventConversation;
    m_pCommands[COMMAND_EVENT_SPELL_CAST_AT] = &CSWVirtualMachineCommands::ExecuteCommandEventSpellCastAt;
    m_pCommands[COMMAND_EVENT_USER_DEFINED] = &CSWVirtualMachineCommands::ExecuteCommandEventUserDefined;
    m_pCommands[COMMAND_EXECUTE_SCRIPT] = &CSWVirtualMachineCommands::ExecuteCommandExecuteScript;
    m_pCommands[COMMAND_EXPLORE_AREA_FOR_PLAYER] = &CSWVirtualMachineCommands::ExecuteCommandExploreAreaForPlayer;
    m_pCommands[COMMAND_EXPORT_ALL_CHARACTERS] = &CSWVirtualMachineCommands::ExecuteCommandExportAllCharacters;
    m_pCommands[COMMAND_EXTRAORDINARY_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandSetSubType;
    m_pCommands[COMMAND_FABS] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_FACE_OBJECT_AWAY_FROM_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandFaceObjectAwayFromObject;
    m_pCommands[COMMAND_FEET_TO_METERS] = &CSWVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_FIND_SUB_STRING] = &CSWVirtualMachineCommands::ExecuteCommandFindSubString;
    m_pCommands[COMMAND_FLOATING_TEXT_STRING_ON_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandFloatingText;
    m_pCommands[COMMAND_FLOATING_TEXT_STR_REF_ON_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandFloatingText;
    m_pCommands[COMMAND_FLOAT_TO_INT] = &CSWVirtualMachineCommands::ExecuteCommandFloatToInt;
    m_pCommands[COMMAND_FLOAT_TO_STRING] = &CSWVirtualMachineCommands::ExecuteCommandFloatToString;
    m_pCommands[COMMAND_FORTITUDE_SAVE] = &CSWVirtualMachineCommands::ExecuteCommandSavingThrow;
    m_pCommands[COMMAND_GET_ABILITY_MODIFIER] = &CSWVirtualMachineCommands::ExecuteCommandGetAbilityModifier;
    m_pCommands[COMMAND_GET_ABILITY_SCORE] = &CSWVirtualMachineCommands::ExecuteCommandGetAbilityScore;
    m_pCommands[COMMAND_GET_AC] = &CSWVirtualMachineCommands::ExecuteCommandGetAC;
    m_pCommands[COMMAND_GET_ALIGNMENT_GOOD_EVIL] = &CSWVirtualMachineCommands::ExecuteCommandGetAlignment;
    m_pCommands[COMMAND_GET_APPEARANCE_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetAppearanceType;
    m_pCommands[COMMAND_GET_AREA] = &CSWVirtualMachineCommands::ExecuteCommandGetArea;
    m_pCommands[COMMAND_GET_AREA_OF_EFFECT_CREATOR] = &CSWVirtualMachineCommands::ExecuteCommandGetAOEObjectCreator;
    m_pCommands[COMMAND_GET_AREA_UNESCAPABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetAreaUnescapable;
    m_pCommands[COMMAND_GET_ATTACK_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetAttackTarget;
    m_pCommands[COMMAND_GET_ATTEMPTED_ATTACK_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetAttemptedAttackTarget;
    m_pCommands[COMMAND_GET_ATTEMPTED_SPELL_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetAttemptedSpellTarget;
    m_pCommands[COMMAND_GET_ATTEMPTED_MOVEMENT_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetAttemptedMovementTarget;
    m_pCommands[COMMAND_GET_BLOCKING_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGetBlockingCreature;
    m_pCommands[COMMAND_GET_BASE_ITEM_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetBaseItemType;
    m_pCommands[COMMAND_GET_BLOCKING_DOOR] = &CSWVirtualMachineCommands::ExecuteCommandGetBlockingDoor;
    m_pCommands[COMMAND_GET_BUTTON_MASH_CHECK] = &CSWVirtualMachineCommands::ExecuteCommandGetButtonMashCheck;
    m_pCommands[COMMAND_GET_CASTER_LEVEL] = &CSWVirtualMachineCommands::ExecuteCommandGetCasterLevel;
    m_pCommands[COMMAND_GET_CATEGORY_FROM_TALENT] = &CSWVirtualMachineCommands::ExecuteCommandTalentAccess;
    m_pCommands[COMMAND_GET_CHALLENGE_RATING] = &CSWVirtualMachineCommands::ExecuteCommandGetChallengeRating;
    m_pCommands[COMMAND_GET_CHEAT_CODE] = &CSWVirtualMachineCommands::ExecuteCommandGetCheatCode;
    m_pCommands[COMMAND_GET_CLASS_BY_POSITION] = &CSWVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_CLICKING_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetEnteringObject;
    m_pCommands[COMMAND_GET_COMMANDABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetCommandable;
    m_pCommands[COMMAND_GET_CREATURE_HAS_TALENT] = &CSWVirtualMachineCommands::ExecuteCommandGetCreatureHasTalent;
    m_pCommands[COMMAND_GET_CREATURE_SIZE] = &CSWVirtualMachineCommands::ExecuteCommandGetCreatureSize;
    m_pCommands[COMMAND_GET_CREATURE_TALENT_BEST] = &CSWVirtualMachineCommands::ExecuteCommandGetCreatureTalent;
    m_pCommands[COMMAND_GET_CREATURE_TALENT_RANDOM] = &CSWVirtualMachineCommands::ExecuteCommandGetCreatureTalent;
    m_pCommands[COMMAND_GET_CURRENT_ACTION] = &CSWVirtualMachineCommands::ExecuteCommandGetCurrentAction;
    m_pCommands[COMMAND_GET_CURRENT_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandGetCurrentForcePoints;
    m_pCommands[COMMAND_GET_CURRENT_HIT_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandGetHitpoints;
    m_pCommands[COMMAND_GET_CURRENT_STEALTH_XP] = &CSWVirtualMachineCommands::ExecuteCommandGetCurrentStealthXP;
    m_pCommands[COMMAND_GET_DAMAGE_DEALT_BY_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetDamageDealtByType;
    m_pCommands[COMMAND_GET_DIFFICULTY_MODIFIER] = &CSWVirtualMachineCommands::ExecuteCommandGetDifficultyMultiplier;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetween;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN2_D] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetween2D;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN_LOCATIONS] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN_LOCATIONS2_D] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations2D;
    m_pCommands[COMMAND_GET_DISTANCE_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceToObject;
    m_pCommands[COMMAND_GET_DISTANCE_TO_OBJECT2_D] = &CSWVirtualMachineCommands::ExecuteCommandGetDistanceToObject2D;
    m_pCommands[COMMAND_GET_EFFECT_CREATOR] = &CSWVirtualMachineCommands::ExecuteCommandGetEffectCreator;
    m_pCommands[COMMAND_GET_EFFECT_DURATION_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetEffectDurationType;
    m_pCommands[COMMAND_GET_EFFECT_SPELL_ID] = &CSWVirtualMachineCommands::ExecuteCommandGetEffectSpellId;
    m_pCommands[COMMAND_GET_EFFECT_SUB_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetEffectSubType;
    m_pCommands[COMMAND_GET_EFFECT_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetEffectType;
    m_pCommands[COMMAND_GET_ENCOUNTER_ACTIVE] = &CSWVirtualMachineCommands::ExecuteCommandGetEncounterData;
    m_pCommands[COMMAND_GET_ENCOUNTER_DIFFICULTY] = &CSWVirtualMachineCommands::ExecuteCommandGetEncounterData;
    m_pCommands[COMMAND_GET_ENCOUNTER_SPAWNS_CURRENT] = &CSWVirtualMachineCommands::ExecuteCommandGetEncounterData;
    m_pCommands[COMMAND_GET_ENCOUNTER_SPAWNS_MAX] = &CSWVirtualMachineCommands::ExecuteCommandGetEncounterData;
    m_pCommands[COMMAND_GET_ENTERING_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetEnteringObject;
    m_pCommands[COMMAND_GET_EXITING_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetLeavingObject;
    m_pCommands[COMMAND_GET_FACING] = &CSWVirtualMachineCommands::ExecuteCommandGetFacing;
    m_pCommands[COMMAND_GET_FACING_FROM_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_FACTION_AVERAGE_GOOD_EVIL_ALIGNMENT] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageGoodEvilAlignment;
    m_pCommands[COMMAND_GET_FACTION_AVERAGE_LEVEL] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageLevel;
    m_pCommands[COMMAND_GET_FACTION_AVERAGE_REPUTATION] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageReputation;
    m_pCommands[COMMAND_GET_FACTION_AVERAGE_XP] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionAverageXP;
    m_pCommands[COMMAND_GET_FACTION_BEST_AC] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionBestAC;
    m_pCommands[COMMAND_GET_FACTION_EQUAL] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionEqual;
    m_pCommands[COMMAND_GET_FACTION_GOLD] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionGold;
    m_pCommands[COMMAND_GET_FACTION_LEADER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionLeader;
    m_pCommands[COMMAND_GET_FACTION_LEAST_DAMAGED_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionLeastDamagedMember;
    m_pCommands[COMMAND_GET_FACTION_MOST_DAMAGED_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionMostDamagedMember;
    m_pCommands[COMMAND_GET_FACTION_MOST_FREQUENT_CLASS] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionMostFrequentClass;
    m_pCommands[COMMAND_GET_FACTION_STRONGEST_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionStrongestMember;
    m_pCommands[COMMAND_GET_FACTION_WEAKEST_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionWeakestMember;
    m_pCommands[COMMAND_GET_FACTION_WORST_AC] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionWorstAC;
    m_pCommands[COMMAND_GET_FIRST_ATTACKER] = &CSWVirtualMachineCommands::ExecuteCommandGetAttacker;
    m_pCommands[COMMAND_GET_FIRST_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_FIRST_FACTION_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionMember;
    m_pCommands[COMMAND_GET_FIRST_IN_PERSISTENT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetInPersistentObject;
    m_pCommands[COMMAND_GET_FIRST_ITEM_IN_INVENTORY] = &CSWVirtualMachineCommands::ExecuteCommandGetItemInInventory;
    m_pCommands[COMMAND_GET_FIRST_OBJECT_IN_AREA] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectInArea;
    m_pCommands[COMMAND_GET_FIRST_OBJECT_IN_SHAPE] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_FIRST_PC] = &CSWVirtualMachineCommands::ExecuteCommandGetPC;
    m_pCommands[COMMAND_GET_FORTITUDE_SAVING_THROW] = &CSWVirtualMachineCommands::ExecuteCommandGetFortitudeSavingThrow;
    m_pCommands[COMMAND_GET_FOUND_ENEMY_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGetFoundEnemyCreature;
    m_pCommands[COMMAND_GET_GAME_DIFFICULTY] = &CSWVirtualMachineCommands::ExecuteCommandGetGameDifficulty;
    m_pCommands[COMMAND_GET_GENDER] = &CSWVirtualMachineCommands::ExecuteCommandGetStat;
    m_pCommands[COMMAND_GET_GLOBAL_BOOLEAN] = &CSWVirtualMachineCommands::ExecuteCommandGetGlobalNumber;
    m_pCommands[COMMAND_GET_GLOBAL_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandGetGlobalLocation;
    m_pCommands[COMMAND_GET_GLOBAL_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetGlobalNumber;
    m_pCommands[COMMAND_GET_GLOBAL_STRING] = &CSWVirtualMachineCommands::ExecuteCommandGetGlobalString;
    m_pCommands[COMMAND_GET_GOING_TO_BE_ATTACKED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetGoingToBeAttackedBy;
    m_pCommands[COMMAND_GET_GOLD] = &CSWVirtualMachineCommands::ExecuteCommandGetGold;
    m_pCommands[COMMAND_GET_GOLD_PIECE_VALUE] = &CSWVirtualMachineCommands::ExecuteCommandGetGoldPieceValue;
    m_pCommands[COMMAND_GET_GOOD_EVIL_VALUE] = &CSWVirtualMachineCommands::ExecuteCommandGetAlignment;
    m_pCommands[COMMAND_GET_HAS_FEAT] = &CSWVirtualMachineCommands::ExecuteCommandGetHasFeat;
    m_pCommands[COMMAND_GET_HAS_FEAT_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandGetHasFeatEffect;
    m_pCommands[COMMAND_GET_HAS_INVENTORY] = &CSWVirtualMachineCommands::ExecuteCommandGetHasInventory;
    m_pCommands[COMMAND_GET_HAS_SKILL] = &CSWVirtualMachineCommands::ExecuteCommandGetHasSkill;
    m_pCommands[COMMAND_GET_HAS_SPELL] = &CSWVirtualMachineCommands::ExecuteCommandGetHasSpell;
    m_pCommands[COMMAND_GET_HAS_SPELL_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandGetHasSpellEffect;
    m_pCommands[COMMAND_GET_HIT_DICE] = &CSWVirtualMachineCommands::ExecuteCommandGetHitDice;
    m_pCommands[COMMAND_GET_IDENTIFIED] = &CSWVirtualMachineCommands::ExecuteCommandGetIdentified;
    m_pCommands[COMMAND_GET_ID_FROM_TALENT] = &CSWVirtualMachineCommands::ExecuteCommandTalentAccess;
    m_pCommands[COMMAND_GET_INVENTORY_DISTURB_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandGetInventoryDisturbItem;
    m_pCommands[COMMAND_GET_INVENTORY_DISTURB_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetInventoryDisturbType;
    m_pCommands[COMMAND_GET_IS_CONVERSATION_ACTIVE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsConversationActive;
    m_pCommands[COMMAND_GET_CREATURE_MOVMENT_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetCreatureMovmentType;
    m_pCommands[COMMAND_GET_IS_DAWN] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDawn;
    m_pCommands[COMMAND_GET_IS_DAY] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDay;
    m_pCommands[COMMAND_GET_IS_DEBILITATED] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDebilitated;
    m_pCommands[COMMAND_GET_IS_DOOR_ACTION_POSSIBLE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_DUSK] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDusk;
    m_pCommands[COMMAND_GET_IS_ENCOUNTER_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsEncounterCreature;
    m_pCommands[COMMAND_GET_IS_ENEMY] = &CSWVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_FRIEND] = &CSWVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_IMMUNE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsImmune;
    m_pCommands[COMMAND_GET_IS_IN_COMBAT] = &CSWVirtualMachineCommands::ExecuteCommandGetIsInCombat;
    m_pCommands[COMMAND_GET_IS_IN_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandGetIsInConversation;
    m_pCommands[COMMAND_GET_IS_LINK_IMMUNE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsLinkImmune;
    m_pCommands[COMMAND_GET_IS_LISTENING] = &CSWVirtualMachineCommands::ExecuteCommandIsListening;
    m_pCommands[COMMAND_GET_IS_LIVE_CONTENT_AVAILABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsLiveContentAvailable;
    m_pCommands[COMMAND_GET_IS_NEUTRAL] = &CSWVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_NIGHT] = &CSWVirtualMachineCommands::ExecuteCommandGetIsNight;
    m_pCommands[COMMAND_GET_IS_OBJECT_VALID] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectValid;
    m_pCommands[COMMAND_GET_IS_OPEN] = &CSWVirtualMachineCommands::ExecuteCommandGetIsOpen;
    m_pCommands[COMMAND_GET_IS_PLACEABLE_OBJECT_ACTION_POSSIBLE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_POISONED] = &CSWVirtualMachineCommands::ExecuteCommandGetIsPoisoned;
    m_pCommands[COMMAND_GET_IS_PLAYABLE_RACIAL_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsRacialTypePlayable;
    m_pCommands[COMMAND_GET_IS_TALENT_VALID] = &CSWVirtualMachineCommands::ExecuteCommandGetIsTalentValid;
    m_pCommands[COMMAND_GET_IS_TRAPPED] = &CSWVirtualMachineCommands::ExecuteCommandGetIsMined;
    m_pCommands[COMMAND_GET_IS_WEAPON_EFFECTIVE] = &CSWVirtualMachineCommands::ExecuteCommandGetIsWeaponEffective;
    m_pCommands[COMMAND_GET_ITEM_ACTIVATED] = &CSWVirtualMachineCommands::ExecuteCommandItemActivated;
    m_pCommands[COMMAND_GET_ITEM_ACTIVATED_TARGET_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandItemActivated;
    m_pCommands[COMMAND_GET_ITEM_ACTIVATED_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandItemActivated;
    m_pCommands[COMMAND_GET_ITEM_ACTIVATOR] = &CSWVirtualMachineCommands::ExecuteCommandItemActivated;
    m_pCommands[COMMAND_GET_ITEM_AC_VALUE] = &CSWVirtualMachineCommands::ExecuteCommandGetItemACValue;
    m_pCommands[COMMAND_GET_ITEM_HAS_ITEM_PROPERTY] = &CSWVirtualMachineCommands::ExecuteCommandGetItemHasItemProperty;
    m_pCommands[COMMAND_GET_ITEM_IN_SLOT] = &CSWVirtualMachineCommands::ExecuteCommandGetItemInSlot;
    m_pCommands[COMMAND_GET_ITEM_POSSESSED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetItemPossessedBy;
    m_pCommands[COMMAND_GET_ITEM_POSSESSOR] = &CSWVirtualMachineCommands::ExecuteCommandGetItemPossessor;
    m_pCommands[COMMAND_GET_ITEM_STACK_SIZE] = &CSWVirtualMachineCommands::ExecuteCommandGetItemStackSize;
    m_pCommands[COMMAND_GET_JOURNAL_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandGetJournalEntry;
    m_pCommands[COMMAND_GET_JOURNAL_QUEST_EXPERIENCE] = &CSWVirtualMachineCommands::ExecuteCommandGetJournalQuestExperience;
    m_pCommands[COMMAND_GET_LAST_ASSOCIATE_COMMAND] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAssociateCommand;
    m_pCommands[COMMAND_GET_LAST_ATTACKER] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAttacker;
    m_pCommands[COMMAND_GET_LAST_ATTACK_MODE] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAttackMode;
    m_pCommands[COMMAND_GET_LAST_ATTACK_ACTION] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAttackAction;
    m_pCommands[COMMAND_GET_LAST_ATTACK_RESULT] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAttackResult;
    m_pCommands[COMMAND_GET_LAST_HOSTILE_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetLastHostileTarget;
    m_pCommands[COMMAND_GET_LAST_ATTACK_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetLastAttackType;
    m_pCommands[COMMAND_GET_LAST_CLOSED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetLastClosedBy;
    m_pCommands[COMMAND_GET_LAST_COMBAT_FEAT_USED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastCombatFeatUsed;
    m_pCommands[COMMAND_GET_LAST_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandGetLastConversation;
    m_pCommands[COMMAND_GET_LAST_DAMAGER] = &CSWVirtualMachineCommands::ExecuteCommandGetLastDamager;
    m_pCommands[COMMAND_GET_LAST_DISARMED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastDisarmed;
    m_pCommands[COMMAND_GET_LAST_DISTURBED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastDisturbed;
    m_pCommands[COMMAND_GET_LAST_FORCE_POWER_USED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastForcePowerUsed;
    m_pCommands[COMMAND_GET_LAST_HOSTILE_ACTOR] = &CSWVirtualMachineCommands::ExecuteCommandGetLastHostileActor;
    m_pCommands[COMMAND_GET_LAST_KILLER] = &CSWVirtualMachineCommands::ExecuteCommandGetLastKiller;
    m_pCommands[COMMAND_GET_LAST_LOCKED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastLocked;
    m_pCommands[COMMAND_GET_LAST_OPENED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetLastOpenedBy;
    m_pCommands[COMMAND_GET_LAST_PAZAAK_RESULT] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPazaakResult;
    m_pCommands[COMMAND_GET_LAST_PERCEIVED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPerceived;
    m_pCommands[COMMAND_GET_LAST_PERCEPTION_HEARD] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPerception;
    m_pCommands[COMMAND_GET_LAST_PERCEPTION_INAUDIBLE] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPerception;
    m_pCommands[COMMAND_GET_LAST_PERCEPTION_SEEN] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPerception;
    m_pCommands[COMMAND_GET_LAST_PERCEPTION_VANISHED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastPerception;
    m_pCommands[COMMAND_GET_LAST_PLAYER_DIED] = &CSWVirtualMachineCommands::ExecuteCommandModuleAccess;
    m_pCommands[COMMAND_GET_LAST_PLAYER_DYING] = &CSWVirtualMachineCommands::ExecuteCommandModuleAccess;
    m_pCommands[COMMAND_GET_LAST_RESPAWN_BUTTON_PRESSER] = &CSWVirtualMachineCommands::ExecuteCommandModuleAccess;
    m_pCommands[COMMAND_GET_LAST_ITEM_EQUIPPED] = &CSWVirtualMachineCommands::ExecuteCommandModuleAccess;
    m_pCommands[COMMAND_GET_LAST_SPEAKER] = &CSWVirtualMachineCommands::ExecuteCommandGetLastSpeaker;
    m_pCommands[COMMAND_GET_LAST_SPELL] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellCast;
    m_pCommands[COMMAND_GET_LAST_SPELL_CASTER] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellCast;
    m_pCommands[COMMAND_GET_LAST_SPELL_HARMFUL] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellCast;
    m_pCommands[COMMAND_GET_LAST_TRAP_DETECTED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastMineDetected;
    m_pCommands[COMMAND_GET_LAST_UNLOCKED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastUnlocked;
    m_pCommands[COMMAND_GET_LAST_USED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetLastUsedBy;
    m_pCommands[COMMAND_GET_LAST_WEAPON_USED] = &CSWVirtualMachineCommands::ExecuteCommandGetLastWeaponUsed;
    m_pCommands[COMMAND_GET_LEVEL_BY_CLASS] = &CSWVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_LEVEL_BY_POSITION] = &CSWVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_LOAD_FROM_SAVE_GAME] = &CSWVirtualMachineCommands::ExecuteCommandGetLoadFromSaveGame;
    m_pCommands[COMMAND_GET_LOCAL_BOOLEAN] = &CSWVirtualMachineCommands::ExecuteCommandGetLocalValue;
    m_pCommands[COMMAND_GET_LOCAL_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetLocalValue;
    m_pCommands[COMMAND_GET_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandGetLocation;
    m_pCommands[COMMAND_GET_LOCKED] = &CSWVirtualMachineCommands::ExecuteCommandGetLocked;
    m_pCommands[COMMAND_GET_LOCK_KEY_REQUIRED] = &CSWVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_KEY_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_LOCKABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_LOCK_DC] = &CSWVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_UNLOCK_DC] = &CSWVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LISTEN_PATTERN_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetMatchedStringsNum;
    m_pCommands[COMMAND_GET_MATCHED_SUBSTRING] = &CSWVirtualMachineCommands::ExecuteCommandGetMatchedString;
    m_pCommands[COMMAND_GET_MATCHED_SUBSTRINGS_COUNT] = &CSWVirtualMachineCommands::ExecuteCommandGetMatchedStringsCount;
    m_pCommands[COMMAND_GET_MAX_FORCE_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandGetMaxForcePoints;
    m_pCommands[COMMAND_GET_MAX_HIT_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandGetHitpoints;
    m_pCommands[COMMAND_GET_MAX_STEALTH_XP] = &CSWVirtualMachineCommands::ExecuteCommandGetMaxStealthXP;
    m_pCommands[COMMAND_GET_META_MAGIC_FEAT] = &CSWVirtualMachineCommands::ExecuteCommandGetMetaMagicFeat;
    m_pCommands[COMMAND_GET_MIN_ONE_HP] = &CSWVirtualMachineCommands::ExecuteCommandGetMinOneHP;
    m_pCommands[COMMAND_GET_MODULE] = &CSWVirtualMachineCommands::ExecuteCommandGetModule;
    m_pCommands[COMMAND_GET_MODULE_FILE_NAME] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleName;
    m_pCommands[COMMAND_GET_MODULE_ITEM_ACQUIRED] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleItemStuff;
    m_pCommands[COMMAND_GET_MODULE_ITEM_ACQUIRED_FROM] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleItemStuff;
    m_pCommands[COMMAND_GET_MODULE_ITEM_LOST] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleItemStuff;
    m_pCommands[COMMAND_GET_MODULE_ITEM_LOST_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleItemStuff;
    m_pCommands[COMMAND_GET_MODULE_NAME] = &CSWVirtualMachineCommands::ExecuteCommandGetModuleName;
    m_pCommands[COMMAND_GET_MOVEMENT_RATE] = &CSWVirtualMachineCommands::ExecuteCommandGetMovementRate;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_GET_DAY_TRACK] = &CSWVirtualMachineCommands::ExecuteCommandGetDayTrack;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_GET_NIGHT_TRACK] = &CSWVirtualMachineCommands::ExecuteCommandGetNightTrack;
    m_pCommands[COMMAND_GET_NAME] = &CSWVirtualMachineCommands::ExecuteCommandGetName;
    m_pCommands[COMMAND_GET_NEAREST_CREATURE_TO_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT_BY_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT_TO_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_TRAP_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetNearestMine;
    m_pCommands[COMMAND_GET_NEXT_ATTACKER] = &CSWVirtualMachineCommands::ExecuteCommandGetAttacker;
    m_pCommands[COMMAND_GET_NEXT_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_NEXT_FACTION_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetFactionMember;
    m_pCommands[COMMAND_GET_NEXT_IN_PERSISTENT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetInPersistentObject;
    m_pCommands[COMMAND_GET_NEXT_ITEM_IN_INVENTORY] = &CSWVirtualMachineCommands::ExecuteCommandGetItemInInventory;
    m_pCommands[COMMAND_GET_NEXT_OBJECT_IN_AREA] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectInArea;
    m_pCommands[COMMAND_GET_NPC_SELECTABILITY] = &CSWVirtualMachineCommands::ExecuteCommandIsAvailableNPC;
    m_pCommands[COMMAND_GET_NEXT_OBJECT_IN_SHAPE] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_NEXT_PC] = &CSWVirtualMachineCommands::ExecuteCommandGetPC;
    m_pCommands[COMMAND_GET_NPCAI_STYLE] = &CSWVirtualMachineCommands::ExecuteCommandGetNPCAIStyle;
    m_pCommands[COMMAND_GET_NPC_SELECTABILITY] = &CSWVirtualMachineCommands::ExecuteCommandIsAvailableNPC;
    m_pCommands[COMMAND_GET_NUM_STACKED_ITEMS] = &CSWVirtualMachineCommands::ExecuteCommandGetNumStackedItems;
    m_pCommands[COMMAND_GET_OBJECT_BY_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectByTag;
    m_pCommands[COMMAND_GET_OBJECT_HEARD] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectVisibility;
    m_pCommands[COMMAND_GET_OBJECT_SEEN] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectVisibility;
    m_pCommands[COMMAND_GET_OBJECT_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetObjectType;
    m_pCommands[COMMAND_GET_PARTY_AI_STYLE] = &CSWVirtualMachineCommands::ExecuteCommandGetPartyAIStyle;
    m_pCommands[COMMAND_GET_PARTY_MEMBER_BY_INDEX] = &CSWVirtualMachineCommands::ExecuteCommandGetPartyMemberByIndex;
    m_pCommands[COMMAND_GET_PARTY_MEMBER_COUNT] = &CSWVirtualMachineCommands::ExecuteCommandGetPartyMemberCount;
    m_pCommands[COMMAND_GET_PLANET_AVAILABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapPlanetAvailable;
    m_pCommands[COMMAND_GET_PLANET_SELECTABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapPlanetSelectable;
    m_pCommands[COMMAND_GET_RUN_SCRIPT_VAR] = &CSWVirtualMachineCommands::ExecuteCommandGetRunScriptVar;
    m_pCommands[COMMAND_GET_PC_LEVELLING_UP] = &CSWVirtualMachineCommands::ExecuteCommandGetPCLevellingUp;
    m_pCommands[COMMAND_GET_PC_SPEAKER] = &CSWVirtualMachineCommands::ExecuteCommandGetPCSpeaker;
    m_pCommands[COMMAND_GET_PLACEABLE_ILLUMINATION] = &CSWVirtualMachineCommands::ExecuteCommandGetPlaceableIllumination;
    m_pCommands[COMMAND_GET_PLOT_FLAG] = &CSWVirtualMachineCommands::ExecuteCommandGetPlotFlag;
    m_pCommands[COMMAND_GET_POSITION] = &CSWVirtualMachineCommands::ExecuteCommandGetPosition;
    m_pCommands[COMMAND_GET_POSITION_FROM_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_RACIAL_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetRacialType;
    m_pCommands[COMMAND_GET_REFLEX_ADJUSTED_DAMAGE] = &CSWVirtualMachineCommands::ExecuteCommandGetReflexAdjustedDamage;
    m_pCommands[COMMAND_GET_REFLEX_SAVING_THROW] = &CSWVirtualMachineCommands::ExecuteCommandGetReflexSavingThrow;
    m_pCommands[COMMAND_GET_REPUTATION] = &CSWVirtualMachineCommands::ExecuteCommandGetReputation;
    m_pCommands[COMMAND_GET_PLAYER_RESTRICT_MODE] = &CSWVirtualMachineCommands::ExecuteCommandGetRestrictMode;
    m_pCommands[COMMAND_GET_SELECTED_PLANET] = &CSWVirtualMachineCommands::ExecuteCommandGetGalaxyMapSelectedPlanet;
    m_pCommands[COMMAND_GET_SKILL_RANK] = &CSWVirtualMachineCommands::ExecuteCommandGetSkillRank;
    m_pCommands[COMMAND_GET_SOLO_MODE] = &CSWVirtualMachineCommands::ExecuteCommandGetSoloMode;
    m_pCommands[COMMAND_GET_SPELL_CAST_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellCasterItem;
    m_pCommands[COMMAND_GET_SPELL_ID] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellId;
    m_pCommands[COMMAND_GET_SPELL_SAVE_DC] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellSaveDC;
    m_pCommands[COMMAND_GET_SPELL_TARGET_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellTargetLoc;
    m_pCommands[COMMAND_GET_SPELL_TARGET_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellTargetObject;
    m_pCommands[COMMAND_GET_SPELL_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetSpellTarget;
    m_pCommands[COMMAND_GET_STANDARD_FACTION] = &CSWVirtualMachineCommands::ExecuteCommandGetStandardFaction;
    m_pCommands[COMMAND_GET_STARTING_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandModuleAccess;
    m_pCommands[COMMAND_GET_STEALTH_XP_DECREMENT] = &CSWVirtualMachineCommands::ExecuteCommandGetStealthXPDecrement;
    m_pCommands[COMMAND_GET_STEALTH_XP_ENABLED] = &CSWVirtualMachineCommands::ExecuteCommandGetStealthXPEnabled;
    m_pCommands[COMMAND_GET_STRING_BY_STR_REF] = &CSWVirtualMachineCommands::ExecuteCommandGetStrByStrRef;
    m_pCommands[COMMAND_GET_STRING_LEFT] = &CSWVirtualMachineCommands::ExecuteCommandGetStringLeft;
    m_pCommands[COMMAND_GET_STRING_LENGTH] = &CSWVirtualMachineCommands::ExecuteCommandGetStringLength;
    m_pCommands[COMMAND_GET_STRING_LOWER_CASE] = &CSWVirtualMachineCommands::ExecuteCommandGetStringLowerCase;
    m_pCommands[COMMAND_GET_STRING_RIGHT] = &CSWVirtualMachineCommands::ExecuteCommandGetStringRight;
    m_pCommands[COMMAND_GET_STRING_UPPER_CASE] = &CSWVirtualMachineCommands::ExecuteCommandGetStringUpperCase;
    m_pCommands[COMMAND_GET_STR_REF_SOUND_DURATION] = &CSWVirtualMachineCommands::ExecuteCommandGetStrRefSoundDuration;
    m_pCommands[COMMAND_GET_SUB_RACE] = &CSWVirtualMachineCommands::ExecuteCommandGetSubRace;
    m_pCommands[COMMAND_GET_SUB_STRING] = &CSWVirtualMachineCommands::ExecuteCommandGetSubString;
    m_pCommands[COMMAND_GET_SUB_SCREEN_ID] = &CSWVirtualMachineCommands::ExecuteCommandGetSubScreenID;
    m_pCommands[COMMAND_GET_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetTag;
    m_pCommands[COMMAND_GET_TIME_HOUR] = &CSWVirtualMachineCommands::ExecuteCommandGetTimeHour;
    m_pCommands[COMMAND_GET_TIME_MILLISECOND] = &CSWVirtualMachineCommands::ExecuteCommandGetTimeMillisecond;
    m_pCommands[COMMAND_GET_TIME_MINUTE] = &CSWVirtualMachineCommands::ExecuteCommandGetTimeMinute;
    m_pCommands[COMMAND_GET_TIME_SECOND] = &CSWVirtualMachineCommands::ExecuteCommandGetTimeSecond;
    m_pCommands[COMMAND_GET_TOTAL_DAMAGE_DEALT] = &CSWVirtualMachineCommands::ExecuteCommandGetTotalDamageDealt;
    m_pCommands[COMMAND_GET_TRANSITION_TARGET] = &CSWVirtualMachineCommands::ExecuteCommandGetWaypointByTrigger;
    m_pCommands[COMMAND_GET_TRAP_BASE_TYPE] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_CREATOR] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_DETECTABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_DETECT_DC] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_DETECTED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_DISARMABLE] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_DISARM_DC] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_FLAGGED] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_KEY_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TRAP_ONE_SHOT] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_GET_TYPE_FROM_TALENT] = &CSWVirtualMachineCommands::ExecuteCommandTalentAccess;
    m_pCommands[COMMAND_GET_USER_ACTIONS_PENDING] = &CSWVirtualMachineCommands::ExecuteCommandGetUserActionsPending;
    m_pCommands[COMMAND_GET_USER_DEFINED_EVENT_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandGetUserDefinedEventNumber;
    m_pCommands[COMMAND_GET_WAS_FORCE_POWER_SUCCESSFUL] = &CSWVirtualMachineCommands::ExecuteCommandGetWasForcePowerSuccessful;
    m_pCommands[COMMAND_GET_WAYPOINT_BY_TAG] = &CSWVirtualMachineCommands::ExecuteCommandGetWaypointByTag;
    m_pCommands[COMMAND_GET_WEAPON_RANGED] = &CSWVirtualMachineCommands::ExecuteCommandGetWeaponRanged;
    m_pCommands[COMMAND_GET_WILL_SAVING_THROW] = &CSWVirtualMachineCommands::ExecuteCommandGetWillSavingThrow;
    m_pCommands[COMMAND_GET_XP] = &CSWVirtualMachineCommands::ExecuteCommandGetXP;
    m_pCommands[COMMAND_GIVE_GOLD_TO_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGiveGoldToCreature;
    m_pCommands[COMMAND_GIVE_ITEM] = &CSWVirtualMachineCommands::ExecuteCommandGiveItem;
    m_pCommands[COMMAND_GIVE_PLOT_XP] = &CSWVirtualMachineCommands::ExecuteCommandGivePlotXP;
    m_pCommands[COMMAND_GIVE_XP_TO_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandGiveXPToCreature;
    m_pCommands[COMMAND_HOURS_TO_SECONDS] = &CSWVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_HOLD_WORLD_FADE_IN_FOR_DIALOG] = &CSWVirtualMachineCommands::ExecuteCommandHoldWorldFadeInForDialog;
    m_pCommands[COMMAND_INSERT_STRING] = &CSWVirtualMachineCommands::ExecuteCommandInsertString;
    m_pCommands[COMMAND_INT_TO_FLOAT] = &CSWVirtualMachineCommands::ExecuteCommandIntToFloat;
    m_pCommands[COMMAND_INT_TO_HEX_STRING] = &CSWVirtualMachineCommands::ExecuteCommandIntToHexString;
    m_pCommands[COMMAND_INT_TO_STRING] = &CSWVirtualMachineCommands::ExecuteCommandIntToString;
    m_pCommands[COMMAND_IS_AVAILABLE_NPC] = &CSWVirtualMachineCommands::ExecuteCommandIsAvailableNPC;
    m_pCommands[COMMAND_IS_CREDIT_SEQUENCE_IN_PROGRESS] = &CSWVirtualMachineCommands::ExecuteCommandIsCreditSequenceInProgress;
    m_pCommands[COMMAND_GET_IS_DEAD] = &CSWVirtualMachineCommands::ExecuteCommandIsAIState;
    m_pCommands[COMMAND_GET_IS_EFFECT_VALID] = &CSWVirtualMachineCommands::ExecuteCommandIsEffectValid;
    m_pCommands[COMMAND_IS_MOVIE_PLAYING] = &CSWVirtualMachineCommands::ExecuteCommandIsMoviePlaying;
    m_pCommands[COMMAND_IS_NPC_PARTY_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandIsNPCPartyMember;
    m_pCommands[COMMAND_IS_OBJECT_PARTY_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandIsObjectPartyMember;
    m_pCommands[COMMAND_GET_IS_PC] = &CSWVirtualMachineCommands::ExecuteCommandIsPC;
    m_pCommands[COMMAND_JUMP_TO_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_JUMP_TO_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandLocation;
    m_pCommands[COMMAND_LOG] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_MAGICAL_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandSetSubType;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_CHANGE_DAY] = &CSWVirtualMachineCommands::ExecuteCommandMusicBackground;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_CHANGE_NIGHT] = &CSWVirtualMachineCommands::ExecuteCommandMusicBackground;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_GET_BATTLE_TRACK] = &CSWVirtualMachineCommands::ExecuteCommandGetBattleTrack;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_PLAY] = &CSWVirtualMachineCommands::ExecuteCommandMusicBackground;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_SET_DELAY] = &CSWVirtualMachineCommands::ExecuteCommandMusicBackground;
    m_pCommands[COMMAND_MUSIC_BACKGROUND_STOP] = &CSWVirtualMachineCommands::ExecuteCommandMusicBackground;
    m_pCommands[COMMAND_MUSIC_BATTLE_CHANGE] = &CSWVirtualMachineCommands::ExecuteCommandMusicBattle;
    m_pCommands[COMMAND_MUSIC_BATTLE_PLAY] = &CSWVirtualMachineCommands::ExecuteCommandMusicBattle;
    m_pCommands[COMMAND_MUSIC_BATTLE_STOP] = &CSWVirtualMachineCommands::ExecuteCommandMusicBattle;
    m_pCommands[COMMAND_NO_CLICKS_FOR] = &CSWVirtualMachineCommands::ExecuteCommandNoClicksFor;
    m_pCommands[COMMAND_OBJECT_TO_STRING] = &CSWVirtualMachineCommands::ExecuteCommandObjectToString;
    m_pCommands[COMMAND_OPEN_STORE] = &CSWVirtualMachineCommands::ExecuteCommandOpenStore;
    m_pCommands[COMMAND_PAUSE_GAME] = &CSWVirtualMachineCommands::ExecuteCommandPauseGame;
    m_pCommands[COMMAND_PLAY_ANIMATION] = &CSWVirtualMachineCommands::ExecuteCommandPlayAnimation;
    m_pCommands[COMMAND_PLAY_MOVIE] = &CSWVirtualMachineCommands::ExecuteCommandPlayMovie;
    m_pCommands[COMMAND_PLAY_MOVIE_QUEUE] = &CSWVirtualMachineCommands::ExecuteCommandPlayMovieQueue;
    m_pCommands[COMMAND_PLAY_PAZAAK] = &CSWVirtualMachineCommands::ExecuteCommandPlayPazaak;
    m_pCommands[COMMAND_PLAY_ROOM_ANIMATION] = &CSWVirtualMachineCommands::ExecuteCommandPlayRoomAnimation;
    m_pCommands[COMMAND_PLAY_RUMBLE_PATTERN] = &CSWVirtualMachineCommands::ExecuteCommandPlayRumblePattern;
    m_pCommands[COMMAND_PLAY_SOUND] = &CSWVirtualMachineCommands::ExecuteCommandPlaySound;
    m_pCommands[COMMAND_PLAY_VISUAL_AREA_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandPlayVisualAreaEffect;
    m_pCommands[COMMAND_POP_UP_DEATH_GUI_PANEL] = &CSWVirtualMachineCommands::ExecuteCommandPopUpGUIPanel;
    m_pCommands[COMMAND_POP_UP_GUI_PANEL] = &CSWVirtualMachineCommands::ExecuteCommandPopUpGUIPanel;
    m_pCommands[COMMAND_POW] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_PRINT_FLOAT] = &CSWVirtualMachineCommands::ExecuteCommandPrintFloat;
    m_pCommands[COMMAND_PRINT_INTEGER] = &CSWVirtualMachineCommands::ExecuteCommandPrintInteger;
    m_pCommands[COMMAND_PRINT_LOG_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandPrintLogEntry;
    m_pCommands[COMMAND_PRINT_OBJECT] = &CSWVirtualMachineCommands::ExecuteCommandPrintObject;
    m_pCommands[COMMAND_CONTEXT_SERVER] = &CSWVirtualMachineCommands::ExecuteCommandPrintString;
    m_pCommands[COMMAND_PRINT_VECTOR] = &CSWVirtualMachineCommands::ExecuteCommandPrintVector;
    m_pCommands[COMMAND_QUEUE_MOVIE] = &CSWVirtualMachineCommands::ExecuteCommandQueueMovie;
    m_pCommands[COMMAND_RANDOM] = &CSWVirtualMachineCommands::ExecuteCommandRandom;
    m_pCommands[COMMAND_RANDOM_NAME] = &CSWVirtualMachineCommands::ExecuteCommandRandomName;
    m_pCommands[COMMAND_REFLEX_SAVE] = &CSWVirtualMachineCommands::ExecuteCommandSavingThrow;
    m_pCommands[COMMAND_REMOVE_AVAILABLE_NPC] = &CSWVirtualMachineCommands::ExecuteCommandRemoveAvailableNPC;
    m_pCommands[COMMAND_REMOVE_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandRemoveEffect;
    m_pCommands[COMMAND_REMOVE_FROM_PARTY] = &CSWVirtualMachineCommands::ExecuteCommandRemoveFromParty;
    m_pCommands[COMMAND_REMOVE_JOURNAL_QUEST_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandRemoveJournalQuestEntry;
    m_pCommands[COMMAND_REMOVE_PARTY_MEMBER] = &CSWVirtualMachineCommands::ExecuteCommandRemovePartyMember;
    m_pCommands[COMMAND_RESET_DIALOG_STATE] = &CSWVirtualMachineCommands::ExecuteCommandResetDialogState;
    m_pCommands[COMMAND_RESIST_SPELL] = &CSWVirtualMachineCommands::ExecuteCommandResistSpell;
    m_pCommands[COMMAND_REVEAL_MAP] = &CSWVirtualMachineCommands::ExecuteCommandRevealMap;
    m_pCommands[COMMAND_ROUNDS_TO_SECONDS] = &CSWVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_SAVE_NPC_STATE] = &CSWVirtualMachineCommands::ExecuteCommandSaveNPCState;
    m_pCommands[COMMAND_SEND_MESSAGE_TO_PC] = &CSWVirtualMachineCommands::ExecuteCommandSendMessageToPC;
    m_pCommands[COMMAND_SET_AREA_FOG_COLOR] = &CSWVirtualMachineCommands::ExecuteCommandSetAreaFogColor;
    m_pCommands[COMMAND_SET_AREA_TRANSITION_BMP] = &CSWVirtualMachineCommands::ExecuteCommandSetAreaTransitionBMP;
    m_pCommands[COMMAND_SET_AREA_UNESCAPABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetAreaUnescapable;
    m_pCommands[COMMAND_SET_ASSOCIATE_LISTEN_PATTERNS] = &CSWVirtualMachineCommands::ExecuteCommandSetAssociateListenPatterns;
    m_pCommands[COMMAND_SET_AVAILABLE_NPC_ID] = &CSWVirtualMachineCommands::ExecuteCommandSetAvailableNPCID;
    m_pCommands[COMMAND_SET_BUTTON_MASH_CHECK] = &CSWVirtualMachineCommands::ExecuteCommandSetButtonMashCheck;
    m_pCommands[COMMAND_SET_CAMERA_FACING] = &CSWVirtualMachineCommands::ExecuteCommandSetCameraLocation;
    m_pCommands[COMMAND_SET_CAMERA_MODE] = &CSWVirtualMachineCommands::ExecuteCommandSetCameraMode;
    m_pCommands[COMMAND_SET_COMMANDABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetCommandable;
    m_pCommands[COMMAND_SET_CURRENT_STEALTH_XP] = &CSWVirtualMachineCommands::ExecuteCommandSetCurrentStealthXP;
    m_pCommands[COMMAND_SET_CUSTOM_TOKEN] = &CSWVirtualMachineCommands::ExecuteCommandSetCustomToken;
    m_pCommands[COMMAND_SET_DIALOG_PLACEABLE_CAMERA] = &CSWVirtualMachineCommands::ExecuteCommandSetDialogPlaceableCamera;
    m_pCommands[COMMAND_SET_EFFECT_ICON] = &CSWVirtualMachineCommands::ExecuteCommandSetEffectIcon;
    m_pCommands[COMMAND_SET_ENCOUNTER_ACTIVE] = &CSWVirtualMachineCommands::ExecuteCommandSetEncounterData;
    m_pCommands[COMMAND_SET_ENCOUNTER_DIFFICULTY] = &CSWVirtualMachineCommands::ExecuteCommandSetEncounterData;
    m_pCommands[COMMAND_SET_ENCOUNTER_SPAWNS_CURRENT] = &CSWVirtualMachineCommands::ExecuteCommandSetEncounterData;
    m_pCommands[COMMAND_SET_ENCOUNTER_SPAWNS_MAX] = &CSWVirtualMachineCommands::ExecuteCommandSetEncounterData;
    m_pCommands[COMMAND_SET_FACING] = &CSWVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_FACING_POINT] = &CSWVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_GLOBAL_FADE_IN] = &CSWVirtualMachineCommands::ExecuteCommandSetFadeIn;
    m_pCommands[COMMAND_SET_GLOBAL_FADE_OUT] = &CSWVirtualMachineCommands::ExecuteCommandSetFadeOut;
    m_pCommands[COMMAND_SET_FORCE_POWER_UNSUCCESSFUL] = &CSWVirtualMachineCommands::ExecuteCommandSetForcePowerUnsuccessful;
    m_pCommands[COMMAND_SET_FORMATION] = &CSWVirtualMachineCommands::ExecuteCommandSetFormation;
    m_pCommands[COMMAND_SET_GLOBAL_BOOLEAN] = &CSWVirtualMachineCommands::ExecuteCommandSetGlobalNumber;
    m_pCommands[COMMAND_SET_GLOBAL_LOCATION] = &CSWVirtualMachineCommands::ExecuteCommandSetGlobalLocation;
    m_pCommands[COMMAND_SET_GLOBAL_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandSetGlobalNumber;
    m_pCommands[COMMAND_SET_GLOBAL_STRING] = &CSWVirtualMachineCommands::ExecuteCommandSetGlobalString;
    m_pCommands[COMMAND_SET_GOOD_EVIL_VALUE] = &CSWVirtualMachineCommands::ExecuteCommandSetGoodEvilValue;
    m_pCommands[COMMAND_SET_IDENTIFIED] = &CSWVirtualMachineCommands::ExecuteCommandSetIdentified;
    m_pCommands[COMMAND_SET_IS_DESTROYABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetIsDestroyable;
    m_pCommands[COMMAND_SET_ITEM_NON_EQUIPPABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetItemNonEquippable;
    m_pCommands[COMMAND_SET_ITEM_STACK_SIZE] = &CSWVirtualMachineCommands::ExecuteCommandSetItemStackSize;
    m_pCommands[COMMAND_SET_JOURNAL_QUEST_ENTRY_PICTURE] = &CSWVirtualMachineCommands::ExecuteCommandSetJournalQuestEntryPicture;
    m_pCommands[COMMAND_SET_LIGHTSABER_POWERED] = &CSWVirtualMachineCommands::ExecuteCommandSetLightsaberPowered;
    m_pCommands[COMMAND_SET_LISTENING] = &CSWVirtualMachineCommands::ExecuteCommandSetListening;
    m_pCommands[COMMAND_SET_LISTEN_PATTERN] = &CSWVirtualMachineCommands::ExecuteCommandSetListenString;
    m_pCommands[COMMAND_SET_LOCAL_BOOLEAN] = &CSWVirtualMachineCommands::ExecuteCommandSetLocalValue;
    m_pCommands[COMMAND_SET_LOCAL_NUMBER] = &CSWVirtualMachineCommands::ExecuteCommandSetLocalValue;
    m_pCommands[COMMAND_SET_LOCKED] = &CSWVirtualMachineCommands::ExecuteCommandSetLocked;
    m_pCommands[COMMAND_SET_LOCK_ORIENTATION_IN_DIALOG] = &CSWVirtualMachineCommands::ExecuteCommandSetLockOrientationInDialog;
    m_pCommands[COMMAND_SET_LOCK_HEAD_FOLLOW_IN_DIALOG] = &CSWVirtualMachineCommands::ExecuteCommandSetLockHeadFollowInDialog;
    m_pCommands[COMMAND_SET_NPC_SELECTABILITY] = &CSWVirtualMachineCommands::ExecuteCommandSetNPCSelectability;
    m_pCommands[COMMAND_SET_MAP_PIN_ENABLED] = &CSWVirtualMachineCommands::ExecuteCommandSetMapPinEnabled;
    m_pCommands[COMMAND_SET_MAX_HIT_POINTS] = &CSWVirtualMachineCommands::ExecuteCommandSetMaxHitPoints;
    m_pCommands[COMMAND_SET_MAX_STEALTH_XP] = &CSWVirtualMachineCommands::ExecuteCommandSetMaxStealthXP;
    m_pCommands[COMMAND_SET_TRAP_DETECTED_BY] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_SET_TRAP_DISABLED] = &CSWVirtualMachineCommands::ExecuteCommandGetMineInfo;
    m_pCommands[COMMAND_SET_MIN_ONE_HP] = &CSWVirtualMachineCommands::ExecuteCommandSetMinOneHP;
    m_pCommands[COMMAND_SET_MUSIC_VOLUME] = &CSWVirtualMachineCommands::ExecuteCommandSetMusicVolume;
    m_pCommands[COMMAND_SET_NPCAI_STYLE] = &CSWVirtualMachineCommands::ExecuteCommandSetNPCAIStyle;
    m_pCommands[COMMAND_SET_PARTY_AI_STYLE] = &CSWVirtualMachineCommands::ExecuteCommandSetPartyAIStyle;
    m_pCommands[COMMAND_SET_PARTY_LEADER] = &CSWVirtualMachineCommands::ExecuteCommandSetPartyLeader;
    m_pCommands[COMMAND_SET_PLACEABLE_ILLUMINATION] = &CSWVirtualMachineCommands::ExecuteCommandSetPlaceableIllumination;
    m_pCommands[COMMAND_SET_PLANET_AVAILABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetGalaxyMapPlanetAvailable;
    m_pCommands[COMMAND_SET_PLANET_SELECTABLE] = &CSWVirtualMachineCommands::ExecuteCommandSetGalaxyMapPlanetSelectable;
    m_pCommands[COMMAND_SET_PLOT_FLAG] = &CSWVirtualMachineCommands::ExecuteCommandSetPlotFlag;
    m_pCommands[COMMAND_SET_PLAYER_RESTRICT_MODE] = &CSWVirtualMachineCommands::ExecuteCommandSetRestrictMode;
    m_pCommands[COMMAND_SET_RETURN_STRREF] = &CSWVirtualMachineCommands::ExecuteCommandSetReturnStrref;
    m_pCommands[COMMAND_SET_SOLO_MODE] = &CSWVirtualMachineCommands::ExecuteCommandSetSoloMode;
    m_pCommands[COMMAND_SWMG_SET_SPEED_BLUR_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandSetSpeedBlurEffect;
    m_pCommands[COMMAND_SET_TIME] = &CSWVirtualMachineCommands::ExecuteCommandSetTime;
    m_pCommands[COMMAND_SET_TUTORIAL_WINDOWS_ENABLED] = &CSWVirtualMachineCommands::ExecuteCommandSetTutorialWindowsEnabled;
    m_pCommands[COMMAND_SET_XP] = &CSWVirtualMachineCommands::ExecuteCommandSetXP;
    m_pCommands[COMMAND_SHIP_BUILD] = &CSWVirtualMachineCommands::ExecuteCommandShipBuild;
    m_pCommands[COMMAND_SHOW_GALAXY_MAP_GUI] = &CSWVirtualMachineCommands::ExecuteCommandShowGalaxyMapGui;
    m_pCommands[COMMAND_SHOW_LEVEL_UP_GUI] = &CSWVirtualMachineCommands::ExecuteCommandShowLevelUpGUI;
    m_pCommands[COMMAND_SHOW_PARTY_SELECTION_GUI] = &CSWVirtualMachineCommands::ExecuteCommandShowPartySelection;
    m_pCommands[COMMAND_SHOW_TUTORIAL_WINDOW] = &CSWVirtualMachineCommands::ExecuteCommandShowTutorialWindow;
    m_pCommands[COMMAND_SHOW_UPGRADE_SCREEN] = &CSWVirtualMachineCommands::ExecuteCommandShowUpgradeScreen;
    m_pCommands[COMMAND_SIGNAL_EVENT] = &CSWVirtualMachineCommands::ExecuteCommandSignalEvent;
    m_pCommands[COMMAND_SIN] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_SOUND_OBJECT_GET_FIXED_VARIANCE] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetFixedVariance;
    m_pCommands[COMMAND_SOUND_OBJECT_GET_PITCH_VARIANCE] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetPitchVariation;
    m_pCommands[COMMAND_SOUND_OBJECT_GET_VOLUME] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectGetVolume;
    m_pCommands[COMMAND_SOUND_OBJECT_PLAY] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectPlay;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_FIXED_VARIANCE] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetFixedVariance;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_PITCH_VARIANCE] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetPitchVariation;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_POSITION] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetPosition;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_VOLUME] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectSetVolume;
    m_pCommands[COMMAND_SOUND_OBJECT_STOP] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectStop;
    m_pCommands[COMMAND_SOUND_OBJECT_FADE_AND_STOP] = &CSWVirtualMachineCommands::ExecuteCommandSoundObjectFadeAndStop;
    m_pCommands[COMMAND_SPAWN_AVAILABLE_NPC] = &CSWVirtualMachineCommands::ExecuteCommandSpawnAvailableNPC;
    m_pCommands[COMMAND_SPEAK_ONE_LINER_CONVERSATION] = &CSWVirtualMachineCommands::ExecuteCommandSpeakOneLinerConversation;
    m_pCommands[COMMAND_SPEAK_STRING] = &CSWVirtualMachineCommands::ExecuteCommandSpeakString;
    m_pCommands[COMMAND_SQRT] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_START_NEW_MODULE] = &CSWVirtualMachineCommands::ExecuteCommandStartNewModule;
    m_pCommands[COMMAND_SET_STEALTH_XP_DECREMENT] = &CSWVirtualMachineCommands::ExecuteCommandSetStealthXPDecrement;
    m_pCommands[COMMAND_SET_STEALTH_XP_ENABLED] = &CSWVirtualMachineCommands::ExecuteCommandSetStealthXPEnabled;
    m_pCommands[COMMAND_START_CREDIT_SEQUENCE] = &CSWVirtualMachineCommands::ExecuteCommandStartCreditSequence;
    m_pCommands[COMMAND_STOP_RUMBLE_PATTERN] = &CSWVirtualMachineCommands::ExecuteCommandStopRumblePattern;
    m_pCommands[COMMAND_STRING_TO_FLOAT] = &CSWVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_STRING_TO_INT] = &CSWVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_SUPERNATURAL_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandSetSubType;
    m_pCommands[COMMAND_SUPPRESS_STATUS_SUMMARY_ENTRY] = &CSWVirtualMachineCommands::ExecuteCommandSuppressStatusSummaryEntry;
    m_pCommands[COMMAND_CHANGE_BY_FACTION_AND_PACIFY] = &CSWVirtualMachineCommands::ExecuteCommandChangeByFaction;
    m_pCommands[COMMAND_SURRENDER_RETAIN_BUFFS] = &CSWVirtualMachineCommands::ExecuteCommandSurrenderToEnemies;
    m_pCommands[COMMAND_SURRENDER_TO_ENEMIES] = &CSWVirtualMachineCommands::ExecuteCommandSurrenderToEnemies;
    m_pCommands[COMMAND_SWITCH_PLAYER_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandSwitchPlayerCreature;
    m_pCommands[COMMAND_TAKE_GOLD_FROM_CREATURE] = &CSWVirtualMachineCommands::ExecuteCommandTakeGoldFromCreature;
    m_pCommands[COMMAND_TALENT_FEAT] = &CSWVirtualMachineCommands::ExecuteCommandTalent;
    m_pCommands[COMMAND_TALENT_SKILL] = &CSWVirtualMachineCommands::ExecuteCommandTalent;
    m_pCommands[COMMAND_TALENT_SPELL] = &CSWVirtualMachineCommands::ExecuteCommandTalent;
    m_pCommands[COMMAND_TAN] = &CSWVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_TEST_STRING_AGAINST_PATTERN] = &CSWVirtualMachineCommands::ExecuteCommandTestString;
    m_pCommands[COMMAND_TOUCH_ATTACK_MELEE] = &CSWVirtualMachineCommands::ExecuteCommandDoTouchAttack;
    m_pCommands[COMMAND_TOUCH_ATTACK_RANGED] = &CSWVirtualMachineCommands::ExecuteCommandDoTouchAttack;
    m_pCommands[COMMAND_TURNS_TO_SECONDS] = &CSWVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_VECTOR] = &CSWVirtualMachineCommands::ExecuteCommandVector;
    m_pCommands[COMMAND_VECTOR_MAGNITUDE] = &CSWVirtualMachineCommands::ExecuteCommandVectorMagnitude;
    m_pCommands[COMMAND_VECTOR_NORMALIZE] = &CSWVirtualMachineCommands::ExecuteCommandVectorNormalize;
    m_pCommands[COMMAND_VECTOR_TO_ANGLE] = &CSWVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_VERSUS_ALIGNMENT_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandVersusEffect;
    m_pCommands[COMMAND_VERSUS_RACIAL_TYPE_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandVersusEffect;
    m_pCommands[COMMAND_VERSUS_TRAP_EFFECT] = &CSWVirtualMachineCommands::ExecuteCommandVersusEffect;
    m_pCommands[COMMAND_ACTION_WAIT] = &CSWVirtualMachineCommands::ExecuteCommandWait;
    m_pCommands[COMMAND_WILL_SAVE] = &CSWVirtualMachineCommands::ExecuteCommandSavingThrow;
    m_pCommands[COMMAND_YARDS_TO_METERS] = &CSWVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_YAVIN_HACK_CLOSE_DOOR] = &CSWVirtualMachineCommands::ExecuteCommandYavinHackCloseDoor;

    InitializeSWMGCommands();
}

static inline void TraceBarkString()
{
}

#ifdef _XBOX
// PC 0x005473B0  Xbox 0x0026C400
int CSWVirtualMachineCommands::ExecuteCommandIsCreditSequenceInProgress(
    int nCommand, int nArgs)
{
    BOOL bInProgress;

    bInProgress = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bCreditSequenceInProgress;
    return g_pVirtualMachine->StackPushInteger(bInProgress) ? 0 : VM_COMMAND_ERROR_STACK_OVERFLOW;
}
// PC 0x005473E0  Xbox 0x0026C430
int CSWVirtualMachineCommands::ExecuteCommandStartCreditSequence(
    int nCommand, int nArgs)
{
    BOOL bTransparentBackground;

    CExoString sMusic;

    if (!g_pVirtualMachine->StackPopInteger(&bTransparentBackground))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sMusic))
    {
        return VM_COMMAND_ERROR_STACK_UNDERFLOW;
    }
    if (bTransparentBackground)
    {
        Vector vColor(-1.0f, -1.0f, -1.0f);
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->StartCreditSequence(vColor, sMusic);
    }
    else
    {
        Vector vColor(0.0f, 0.0f, 0.0f);
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        pClientExoApp->GetInGameGui()->StartCreditSequence(vColor, sMusic);
    }
    return 0;
}
#endif
#include <stdio.h>
#include "aurconsole.h"
// Dead code: not in the PC executable
// Xbox 0x00262100
void runscript(char* szArgs)
{
    CExoString sScript;
    char szScript[20];
    sscanf(szArgs, "%s %d", szScript, &g_nRunScriptVar);
    sScript = szScript;
    g_pVirtualMachine->RunScript(&sScript, 0, FALSE);
}

#ifdef _XBOX

ConsoleFunc ConVbDisableScriptLogging("bDisableScriptLogging", &bDisableScriptLogging);
ConsoleFunc ConFrunscript("runscript", runscript);
ConsoleFunc ConVbShipBuild("bShipBuild", &bShipBuild);
#endif
