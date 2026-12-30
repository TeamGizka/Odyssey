///////////////////////////////////////////////////////////////////////////////
//  cgameobject_ai.cpp
//
//  The thinking part of a game object: its action queue, its conversations
//  and the text it speaks over its head.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include "cconversation.h"
#include "cgameobject_ai.h"
#include "cgameobject.h"
#include "cgameobject_inventory.h"
#include "cgameobject_soundsource.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "artplaceable.h"
#include "scriptevent.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "aimaster.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "crules.h"
#include "canimationsystem.h"
#include "cgameoptions.h"
#include "../Aurora/aurcamera.h"
#include "worldtimer.h"
#include "resgff.h"
#include "../exosound/exosound.h"
#include "../script/script.h"

// the view angle of the camera as a conversation starts, degrees
#define CONVERSATION_VIEW_ANGLE 55.0f

#define ANIMATION_CONVERSATION_VO       342
#define SOUNDSET_ENTRY_CONVERSATION     6
#define VOCUE_RESULT_NOT_FOUND          300


// The queue lengths that are cut back
#define ACTION_QUEUE_WARNING_LIMIT      75
#define ACTION_QUEUE_CLEAR_LIMIT        500
#define ACTION_QUEUE_DELETE_LIMIT       1000

// The faction of an object no faction was given to
#define AI_FACTION_UNASSIGNED           50

// The script events the AI signals to its own object
#define SCRIPTEVENT_TYPE_PLAYERVISIBLE      1
#define SCRIPTEVENT_TYPE_PLAYERNOTVISIBLE   2
#define SCRIPTEVENT_TYPE_ACTIVATED          8

// A conversation delay that lasts until the voice over ends, and one that skips it
#define CONVERSATION_DELAY_UNTIL_VO     ((unsigned long)-1)
#define CONVERSATION_DELAY_SKIP_VO      ((unsigned long)-2)

// The script run on each heartbeat (nwscript SCRIPT_ONHEARTBEAT)
#define SCRIPT_ONHEARTBEAT              0

// The animations that end a walk and a played animation
#define ANIMATION_STOP_PLAYED           313

// A played animation this long or longer loops, and the flag of an animation a script plays
#define ANIMATION_DURATION_LOOPING      30.0
#define ANIMATION_FLAG_SCRIPTED         0x800
// The sound set entry a refused conversation plays, and the animation of the player who listens
#define SOUNDSET_HELLO                  6
#define ANIMATION_CONVERSATION_LISTEN   8
// The drive states of a player
#define PLAYER_DRIVE_NONE               0
#define PLAYER_DRIVE_DRIVING            1
#define PLAYER_DRIVE_STOPPED            2
// The fade of the voice over a conversation stops
#define ANIMATION_PROGRAMMERDEFAULTLISTEN 331
const int CGameObject_AI::ACTION_IN_PROGRESS = 1;
const int CGameObject_AI::ACTION_COMPLETE = 2;
const int CGameObject_AI::ACTION_FAILED = 3;
const int CGameObject_AI::AI_UPDATE_FREQUENCY = 6000;
const int CGameObject_AI::AI_UPDATE_STAGGER = 2000;
const int CGameObject_AI::AI_TIME_SLICE = 1000;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004D8F70
CAIActionNode::CAIActionNode()
{
    for (int i = 0; i < MAX_ACTION_PARAMETERS; i++)
    {
        m_anParamType[i] = 0;
        m_pParameter[i] = NULL;
    }
    m_nNumParams = 0;
}

// PC 0x004DA410
CAIActionNode::~CAIActionNode()
{
    for (int i = 0; i < m_nNumParams; i++)
    {
        if (m_pParameter[i] != NULL)
        {
            if (m_anParamType[i] == ACTION_PARAMETER_TYPE_STRING)
            {
                delete (CExoString*)m_pParameter[i];
                m_pParameter[i] = NULL;
            }
            else if (m_anParamType[i] == ACTION_PARAMETER_TYPE_SCRIPT && g_pAppBase->m_pVirtualMachine)
            {
                g_pAppBase->GetVirtualMachine()->DeleteScriptSituation(m_pParameter[i]);
                m_pParameter[i] = NULL;
            }
        }
    }
}

// PC 0x004D8FA0
CGameObject_AI::CGameObject_AI()
{
    m_nAILevel = -1;
    m_oidDelayedConversation = OBJECT_INVALID;
    m_pParent = NULL;
    m_nFaction = AI_FACTION_UNASSIGNED;
    m_nPriorActivation = 0;
    m_pCurrentActionNode = NULL;
    m_nStartActionCalendarDay = 0;
    m_nStartActionTimeOfDay = 0;
    m_bDelayedConversation = FALSE;
    m_oidLockOnTarget = CObjectId::INVALID_ID;
    m_pConversation = NULL;
    m_oidConversationOwner = CObjectId::INVALID_ID;
    m_oidOwnerForCamera = OBJECT_INVALID;
    m_bInConversation = FALSE;
    m_bConversationAutoFace = TRUE;
    m_nPlayerReplyAnimation = 0;
    m_nFloatingTextCalendarDay = 0;
    m_nFloatingTextTimeOfDay = 0;
    m_bAIActive = TRUE;
    m_bPlayerVisible = FALSE;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
    m_fTimeFactor = 1.0;
    m_pVOSoundBank = NULL;
}

// PC 0x004DD620
CGameObject_AI::~CGameObject_AI()
{
    if (m_pConversation)
    {
        delete m_pConversation;
        m_pConversation = NULL;
    }

    while (m_lActionQueue.GetHeadPos())
    {
        CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.RemoveHead();
        if (pNode)
        {
            delete pNode;
        }
    }
}

// PC 0x004DF1D0
BOOL CGameObject_AI::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    CResStruct cAIStruct;

    // Spread the heartbeats of the objects over the heartbeat interval
    unsigned long nIndex = m_pParent->m_oidSelf.GetIndex();
    unsigned long nStagger = 0;
    for (int i = 1; i < 9; i++)
    {
        nStagger += ((nIndex & 1) * AI_UPDATE_FREQUENCY) >> i;
        nIndex >>= 1;
    }
    m_nLastUpdateTimeOfDay += nStagger;
    m_nLastUpdateTimeOfDay += (23 * m_pParent->m_oidSelf.GetIndex()) >> 4;

    if (!pRes->GetStructFromStruct(&cAIStruct, pStruct, "AI"))
    {
        cAIStruct = *pStruct;
    }

    m_nPriorActivation = pRes->ReadFieldDWORD(&cAIStruct, "PriorActivation", bSuccess, 0);
    m_bDelayedConversation = pRes->ReadFieldDWORD(&cAIStruct, "DelayedConver", bSuccess, 0);
    m_nAILevel = pRes->ReadFieldINT(&cAIStruct, "AILevel", bSuccess, m_nAILevel);
    m_nFaction = pRes->ReadFieldINT(&cAIStruct, "Faction", bSuccess, STANDARD_FACTION_NEUTRAL);
    m_nStartActionCalendarDay = pRes->ReadFieldDWORD(&cAIStruct, "StartActionCD", bSuccess, 0);
    m_nStartActionTimeOfDay = pRes->ReadFieldDWORD(&cAIStruct, "StartActionTOD", bSuccess, 0);
    m_nLastUpdateCalendarDay = pRes->ReadFieldDWORD(&cAIStruct, "LastUpdateCD", bSuccess, m_nLastUpdateCalendarDay);
    m_nLastUpdateTimeOfDay = pRes->ReadFieldDWORD(&cAIStruct, "LastUpdateTOD", bSuccess, m_nLastUpdateTimeOfDay);
    m_oidLockOnTarget = pRes->ReadFieldDWORD(&cAIStruct, "LockOnTarget", bSuccess, CObjectId::INVALID_ID);
    if (m_oidLockOnTarget.m_nId == 0)
    {
        m_oidLockOnTarget = CObjectId::INVALID_ID;
    }
    m_bPlayerVisible = pRes->ReadFieldBYTE(&cAIStruct, "PlayerVisible", bSuccess, 0);

    LoadActionQueue(pRes, &cAIStruct);
    return TRUE;
}

// PC 0x004DD6C0
void CGameObject_AI::LoadActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cActionStruct;
    CResStruct cParameterStruct;
    CResStruct cScriptStruct;
    CResList cActionList;
    CResList cParameterList;
    void* pScript = NULL;
    BOOL bSuccess;

    if (!pRes->GetList(&cActionList, pStruct, "QueuedActions"))
    {
        return;
    }
    for (unsigned long nAction = 0; nAction < pRes->GetListCount(&cActionList); nAction++)
    {
        if (!pRes->GetListElement(&cActionStruct, &cActionList, nAction))
        {
            continue;
        }

        CAIActionNode cNode;
        cNode.m_nActionId = pRes->ReadFieldDWORD(&cActionStruct, "Id", bSuccess, 0);
        cNode.m_nGroupActionId = (unsigned short)pRes->ReadFieldDWORD(&cActionStruct, "GroupId", bSuccess, 0);
        cNode.m_nNumParams = pRes->ReadFieldWORD(&cActionStruct, "Num Parameters", bSuccess, 0);
        cNode.m_bInterruptable = pRes->ReadFieldBYTE(&cActionStruct, "Inturruptable", bSuccess, 0);
        if (cNode.m_nNumParams > 0)
        {
            pRes->GetList(&cParameterList, &cActionStruct, "ParameterList");
            for (unsigned int i = 0; i < cNode.m_nNumParams; i++)
            {
                pRes->GetListElement(&cParameterStruct, &cParameterList, i);
                cNode.m_anParamType[i] = pRes->ReadFieldDWORD(&cParameterStruct, "ParameterType", bSuccess, 0);
                switch (cNode.m_anParamType[i])
                {
                case ACTION_PARAMETER_TYPE_INT:
                    {
                        int* pInt = new int;
                        *pInt = pRes->ReadFieldINT(&cParameterStruct, "ParameterValue", bSuccess, 0);
                        cNode.m_pParameter[i] = pInt;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_FLOAT:
                    {
                        float* pfValue = new float;
                        *pfValue = pRes->ReadFieldFLOAT(&cParameterStruct, "ParameterValue", bSuccess, 0.0f);
                        cNode.m_pParameter[i] = pfValue;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_STRING:
                    {
                        CExoString* psValue = new CExoString;
                        *psValue = pRes->ReadFieldCExoString(&cParameterStruct, "ParameterValue", bSuccess, "");
                        cNode.m_pParameter[i] = psValue;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_DWORD:
                    {
                        CObjectId* pObject = new CObjectId;
                        pObject->m_nId = pRes->ReadFieldDWORD(&cParameterStruct, "ParameterValue", bSuccess, 0);
                        cNode.m_pParameter[i] = pObject;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    bSuccess = pRes->GetStructFromStruct(&cScriptStruct, &cParameterStruct, "ParameterValue");
                    g_pAppBase->GetVirtualMachine()->LoadScriptSituation_Internal((CVirtualMachineScript**)&pScript, pRes, &cScriptStruct);
                    cNode.m_pParameter[i] = pScript;
                    break;
                }
            }

            AddAction(cNode.m_nActionId, cNode.m_nGroupActionId,
                cNode.m_anParamType[0], cNode.m_pParameter[0], cNode.m_anParamType[1], cNode.m_pParameter[1],
                cNode.m_anParamType[2], cNode.m_pParameter[2], cNode.m_anParamType[3], cNode.m_pParameter[3],
                cNode.m_anParamType[4], cNode.m_pParameter[4], cNode.m_anParamType[5], cNode.m_pParameter[5],
                cNode.m_anParamType[6], cNode.m_pParameter[6], cNode.m_anParamType[7], cNode.m_pParameter[7],
                cNode.m_anParamType[8], cNode.m_pParameter[8]);

            // The queued action holds copies now; the script situation went to it whole
            for (unsigned int j = 0; j < cNode.m_nNumParams; j++)
            {
                switch (cNode.m_anParamType[j])
                {
                case ACTION_PARAMETER_TYPE_INT:
                    delete (int*)cNode.m_pParameter[j];
                    break;
                case ACTION_PARAMETER_TYPE_FLOAT:
                    delete (float*)cNode.m_pParameter[j];
                    break;
                case ACTION_PARAMETER_TYPE_DWORD:
                    delete (CObjectId*)cNode.m_pParameter[j];
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    cNode.m_pParameter[j] = NULL;
                    break;
                }
            }
        }
    }
}

// PC 0x004D90A0
void CGameObject_AI::SaveActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cActionStruct;
    CResStruct cParameterStruct;
    CResStruct cScriptStruct;

    CResList cActionList;
    CResList cParameterList;
    pRes->AddList(&cActionList, pStruct, "QueuedActions");
    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    while (pPos != NULL)
    {
        CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.GetAtPos(pPos);
        pRes->AddListElement(&cActionStruct, &cActionList, 0);
        unsigned long nActionType = pNode->m_nActionId;
        if (nActionType != 0)
        {
            pRes->WriteFieldDWORD(&cActionStruct, nActionType, "Id");
        }
        unsigned long nGroupId = pNode->m_nGroupActionId;
        if (nGroupId != 0)
        {
            pRes->WriteFieldDWORD(&cActionStruct, nGroupId, "GroupId");
        }
        unsigned short nNumParams = pNode->m_nNumParams;
        if (nNumParams != 0)
        {
            pRes->WriteFieldWORD(&cActionStruct, nNumParams, "Num Parameters");
        }
        unsigned char bInterruptable = (unsigned char)pNode->m_bInterruptable;
        if (bInterruptable)
        {
            pRes->WriteFieldBYTE(&cActionStruct, bInterruptable, "Inturruptable");
        }

        if (pNode->m_nNumParams > 0)
        {
            pRes->AddList(&cParameterList, &cActionStruct, "ParameterList");
            for (unsigned int i = 0; i < pNode->m_nNumParams; i++)
            {
                pRes->AddListElement(&cParameterStruct, &cParameterList, 0);
                if (pNode->m_anParamType[i] != 0)
                {
                    pRes->WriteFieldDWORD(&cParameterStruct, pNode->m_anParamType[i], "ParameterType");
                }
                switch (pNode->m_anParamType[i])
                {
                case ACTION_PARAMETER_TYPE_INT:
                    {
                        int nValue = (int)pNode->m_pParameter[i];
                        if (nValue != 0)
                        {
                            pRes->WriteFieldINT(&cParameterStruct, nValue, "ParameterValue");
                        }
                    }
                    break;
                case ACTION_PARAMETER_TYPE_FLOAT:
                    {
                        float fValue = *(float*)&pNode->m_pParameter[i];
                        if (fValue != 0.0f)
                        {
                            pRes->WriteFieldFLOAT(&cParameterStruct, fValue, "ParameterValue");
                        }
                    }
                    break;
                case ACTION_PARAMETER_TYPE_STRING:
                    {
                        CExoString sEmpty("");
                        CExoString* pString = (CExoString*)pNode->m_pParameter[i];
                        if (!(*pString == sEmpty))
                        {
                            pRes->WriteFieldCExoString(&cParameterStruct, *pString, "ParameterValue");
                        }
                    }
                    break;
                case ACTION_PARAMETER_TYPE_DWORD:
                    {
                        unsigned long nValue = (unsigned long)pNode->m_pParameter[i];
                        if (nValue != 0)
                        {
                            pRes->WriteFieldDWORD(&cParameterStruct, nValue, "ParameterValue");
                        }
                    }
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    pRes->AddStructToStruct(&cScriptStruct, &cParameterStruct, "ParameterValue", 0);
                    g_pAppBase->GetVirtualMachine()->SaveScriptSituation_Internal((CVirtualMachineScript*)pNode->m_pParameter[i], pRes, &cScriptStruct);
                    break;
                }
            }
        }
        m_lActionQueue.GetNext(pPos);
    }
}

// PC 0x004D9370
BOOL CGameObject_AI::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cAIStruct;

    pRes->AddStructToStruct(&cAIStruct, pStruct, "AI", 0);
    if (m_nPriorActivation)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_nPriorActivation, "PriorActivation");
    }
    if (m_bDelayedConversation)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_bDelayedConversation, "DelayedConver");
    }
    pRes->WriteFieldINT(&cAIStruct, m_nAILevel, "AILevel");
    if (m_nFaction != STANDARD_FACTION_NEUTRAL)
    {
        pRes->WriteFieldINT(&cAIStruct, m_nFaction, "Faction");
    }
    if (m_nStartActionCalendarDay)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_nStartActionCalendarDay, "StartActionCD");
    }
    if (m_nStartActionTimeOfDay)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_nStartActionTimeOfDay, "StartActionTOD");
    }
    pRes->WriteFieldDWORD(&cAIStruct, m_nLastUpdateCalendarDay, "LastUpdateCD");
    pRes->WriteFieldDWORD(&cAIStruct, m_nLastUpdateTimeOfDay, "LastUpdateTOD");
    if (m_oidLockOnTarget.m_nId != CObjectId::INVALID_ID)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_oidLockOnTarget.m_nId, "LockOnTarget");
    }
    unsigned char bPlayerVisible = (unsigned char)m_bPlayerVisible;
    if (bPlayerVisible)
    {
        pRes->WriteFieldBYTE(&cAIStruct, bPlayerVisible, "PlayerVisible");
    }

    SaveActionQueue(pRes, &cAIStruct);
    return TRUE;
}

// Dead code: not in the PC executable
unsigned short CGameObject_AI::GetNewGroupID()
{
    m_nCurrentGroupId = m_nNextGroupId++;
    if (m_nNextGroupId == 0xFFFF)
    {
        m_nNextGroupId = 0;
    }
    return m_nCurrentGroupId;
}

// PC 0x004DA480
void CGameObject_AI::AddAction(
    unsigned long nActionType, unsigned short nGroupId,
    unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
    void* pParameter2, unsigned long nParamType3, void* pParameter3,
    unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
    void* pParameter5, unsigned long nParamType6, void* pParameter6,
    unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
    void* pParameter8, unsigned long nParamType9, void* pParameter9,
    unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
    void* pParameter11, unsigned long nParamType12, void* pParameter12)
{
    if (m_bAIActive != TRUE)
    {
        return;
    }

    CAIActionNode* pNode = new CAIActionNode;
    unsigned short nNewGroupId;

    pNode->m_nActionId = nActionType;
    nNewGroupId = nGroupId;
    pNode->m_bInterruptable = TRUE;
    if (nGroupId == ACTION_GROUP_NEW)
    {
        nNewGroupId = m_nNextGroupId;
        m_nNextGroupId = nNewGroupId + 1;
        if (m_nNextGroupId == ACTION_GROUP_NEW)
        {
            m_nNextGroupId = 0;
        }
        m_nCurrentGroupId = nNewGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        nNewGroupId = m_nCurrentGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else
    {
        pNode->m_nGroupActionId = nNewGroupId;
    }

    if (nParamType1 != 0)
    {
        AddActionNodeParameter(pNode, 0, nParamType1, pParameter1);
        if (nParamType2 != 0)
        {
            AddActionNodeParameter(pNode, 1, nParamType2, pParameter2);
            if (nParamType3 != 0)
            {
                AddActionNodeParameter(pNode, 2, nParamType3, pParameter3);
                if (nParamType4 != 0)
                {
                    AddActionNodeParameter(pNode, 3, nParamType4, pParameter4);
                    if (nParamType5 != 0)
                    {
                        AddActionNodeParameter(pNode, 4, nParamType5, pParameter5);
                        if (nParamType6 != 0)
                        {
                            AddActionNodeParameter(pNode, 5, nParamType6, pParameter6);
                            if (nParamType7 != 0)
                            {
                                AddActionNodeParameter(pNode, 6, nParamType7, pParameter7);
                                if (nParamType8 != 0)
                                {
                                    AddActionNodeParameter(pNode, 7, nParamType8, pParameter8);
                                    if (nParamType9 != 0)
                                    {
                                        AddActionNodeParameter(pNode, 8, nParamType9, pParameter9);
                                        if (nParamType10 != 0)
                                        {
                                            AddActionNodeParameter(pNode, 9, nParamType10, pParameter10);
                                            if (nParamType11 != 0)
                                            {
                                                AddActionNodeParameter(pNode, 10, nParamType11, pParameter11);
                                                if (nParamType12 != 0)
                                                {
                                                    AddActionNodeParameter(pNode, 11, nParamType12, pParameter12);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_lActionQueue.AddTail(pNode);

    TestActionList();
}

// PC 0x004D94B0
void CGameObject_AI::AddActionNodeParameter(CAIActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pParameter)
{
    pNode->m_nNumParams = (unsigned short)(nIndex + 1);
    if (nIndex >= CAIActionNode::MAX_ACTION_PARAMETERS)
    {
        return;
    }

    pNode->m_anParamType[nIndex] = nType;
    if (nType == ACTION_PARAMETER_TYPE_INT)
    {
        pNode->m_pParameter[nIndex] = (void*)*(int*)pParameter;
    }
    if (nType == ACTION_PARAMETER_TYPE_FLOAT)
    {
        *(float*)&pNode->m_pParameter[nIndex] = *(float*)pParameter;
    }
    if (nType == ACTION_PARAMETER_TYPE_STRING)
    {
        CExoString* pString = new CExoString;
        pNode->m_pParameter[nIndex] = pString;
        *pString = *(CExoString*)pParameter;
    }
    if (nType == ACTION_PARAMETER_TYPE_DWORD)
    {
        pNode->m_pParameter[nIndex] = (void*)*(unsigned long*)pParameter;
    }
    if (nType == ACTION_PARAMETER_TYPE_SCRIPT)
    {
        pNode->m_pParameter[nIndex] = pParameter;
    }
}

// PC 0x004DA670
void CGameObject_AI::AddActionToFront(
    unsigned long nActionType, unsigned short nGroupId,
    unsigned long nParamType1, void* pParameter1, unsigned long nParamType2,
    void* pParameter2, unsigned long nParamType3, void* pParameter3,
    unsigned long nParamType4, void* pParameter4, unsigned long nParamType5,
    void* pParameter5, unsigned long nParamType6, void* pParameter6,
    unsigned long nParamType7, void* pParameter7, unsigned long nParamType8,
    void* pParameter8, unsigned long nParamType9, void* pParameter9,
    unsigned long nParamType10, void* pParameter10, unsigned long nParamType11,
    void* pParameter11, unsigned long nParamType12, void* pParameter12)
{
    if (m_bAIActive != TRUE)
    {
        return;
    }

    CAIActionNode* pNode = new CAIActionNode;
    unsigned short nNewGroupId;

    pNode->m_nActionId = nActionType;
    nNewGroupId = nGroupId;
    pNode->m_bInterruptable = TRUE;
    if (nGroupId == ACTION_GROUP_NEW)
    {
        nNewGroupId = m_nNextGroupId;
        m_nNextGroupId = nNewGroupId + 1;
        if (m_nNextGroupId == ACTION_GROUP_NEW)
        {
            m_nNextGroupId = 0;
        }
        m_nCurrentGroupId = nNewGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        nNewGroupId = m_nCurrentGroupId;
        pNode->m_nGroupActionId = nNewGroupId;
    }
    else
    {
        pNode->m_nGroupActionId = nNewGroupId;
    }

    if (nParamType1 != 0)
    {
        AddActionNodeParameter(pNode, 0, nParamType1, pParameter1);
        if (nParamType2 != 0)
        {
            AddActionNodeParameter(pNode, 1, nParamType2, pParameter2);
            if (nParamType3 != 0)
            {
                AddActionNodeParameter(pNode, 2, nParamType3, pParameter3);
                if (nParamType4 != 0)
                {
                    AddActionNodeParameter(pNode, 3, nParamType4, pParameter4);
                    if (nParamType5 != 0)
                    {
                        AddActionNodeParameter(pNode, 4, nParamType5, pParameter5);
                        if (nParamType6 != 0)
                        {
                            AddActionNodeParameter(pNode, 5, nParamType6, pParameter6);
                            if (nParamType7 != 0)
                            {
                                AddActionNodeParameter(pNode, 6, nParamType7, pParameter7);
                                if (nParamType8 != 0)
                                {
                                    AddActionNodeParameter(pNode, 7, nParamType8, pParameter8);
                                    if (nParamType9 != 0)
                                    {
                                        AddActionNodeParameter(pNode, 8, nParamType9, pParameter9);
                                        if (nParamType10 != 0)
                                        {
                                            AddActionNodeParameter(pNode, 9, nParamType10, pParameter10);
                                            if (nParamType11 != 0)
                                            {
                                                AddActionNodeParameter(pNode, 10, nParamType11, pParameter11);
                                                if (nParamType12 != 0)
                                                {
                                                    AddActionNodeParameter(pNode, 11, nParamType12, pParameter12);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    m_lActionQueue.AddHead(pNode);

    TestActionList();
}

void CGameObject_AI::TestActionList()
{
    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    if (m_lActionQueue.GetHead() != NULL)
    {
        while (m_lActionQueue.GetNext(pPos) != NULL)
        {
        }
    }
}

// PC 0x004D95A0
int CGameObject_AI::GetCurrentActionId()
{
    int nActionId = 0;
    if (m_lActionQueue.GetHeadPos() != NULL)
    {
        nActionId = ((CAIActionNode*)m_lActionQueue.GetHead())->m_nActionId;
    }
    return nActionId;
}

BOOL CGameObject_AI::TerminateAISliceAfterAction(unsigned long nAction)
{
    if (nAction == ACTION_JUMPTOPOINT || nAction == ACTION_JUMPTOOBJECT ||
        nAction == ACTION_MOVETOPOINT || nAction == ACTION_DRIVE)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x004DF450
void CGameObject_AI::RunActions(unsigned long nCalendarDay, unsigned long nTimeOfDay, unsigned __int64 nTimeAvailable)
{
    BOOL bDone = FALSE;
    int nResult = ACTION_FAILED;
    int nAction = 0;
    unsigned long nObjectType = m_pParent->m_oidSelf.GetObjectType();

    if (m_pParent->AsCCreature())
    {
        m_pParent->AsCCreature()->m_bMovedByAction = FALSE;
    }

    while (!bDone)
    {
        if (m_lActionQueue.GetHeadPos() != NULL)
        {
            CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.RemoveHead();
            if (m_nStartActionCalendarDay == 0 && m_nStartActionTimeOfDay == 0)
            {
                m_nStartActionCalendarDay = nCalendarDay;
                m_nStartActionTimeOfDay = nTimeOfDay;
            }
            m_pCurrentActionNode = pNode;
            nAction = pNode->m_nActionId;
            nResult = ACTION_FAILED;
            pNode->m_bInterruptable = FALSE;

            switch (nAction)
            {
            case ACTION_CASTSPELL:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionCastSpell(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionCastSpellObject");
                }
                break;
            case ACTION_SETFACING:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionSetFacing(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionSetFacing");
                }
                break;

            case ACTION_CHANGEFACINGPOINT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionChangeFacingPoint(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionChangeFacingPoint");
                }
                break;

            case ACTION_CHECKMOVEAWAYFROMLOCATION:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionCheckMoveAwayFromLocation(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionCheckMoveAwayFromLocation");
                }
                break;

            case ACTION_CHECKMOVEAWAYFROMOBJECT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionCheckMoveAwayFromObject(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionCheckMoveAwayFromObject");
                }
                break;

            case ACTION_CHECKMOVETOOBJECTRADIUS:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionCheckMoveToObjectRadius(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionCheckMoveToObjectRadius");
                }
                break;

            case ACTION_CLOSEDOOR:
                nResult = AIActionCloseDoor(pNode);
                break;

            case ACTION_DOCOMMAND:
                nResult = AIActionDoCommand(pNode);
                break;

            case ACTION_DRIVE:
                if (nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    pNode->m_bInterruptable = TRUE;
                    m_pParent->AsCPlayerCreature()->m_nDriveState = PLAYER_DRIVE_DRIVING;
                    if (GetLockOnTarget() != CObjectId::INVALID_ID)
                    {
                        SetLockOrientationToObject(CObjectId::INVALID_ID);
                    }
                    nResult = ACTION_IN_PROGRESS;
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only player creatures can run ActionDrive");
                }
                break;

            case ACTION_GIVEITEM:
                nResult = AIActionGiveItem(pNode);
                break;

            case ACTION_INTERACTOBJECT:
                nResult = AIActionInteractObject(pNode);
                break;

            case ACTION_JUMPTOOBJECT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionJumpToObject(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "Only creatures can run ActionJumpToObject");
                }
                break;

            case ACTION_JUMPTOPOINT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionJumpToPoint(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only creatures can run ActionJumpToPoint");
                }
                break;

            case ACTION_LOCK:
                nResult = AIActionLock(pNode);
                break;

            case ACTION_MOVETOPOINT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    pNode->m_bInterruptable = TRUE;
                    nResult = m_pParent->AsCCreature()->AIActionMoveToPoint(pNode);
                    m_pParent->AsCCreature()->m_bMovedByAction = TRUE;
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only creatures can run ActionMoveToPoint");
                }
                break;

            case ACTION_PUSHBACKTOPOINT:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    pNode->m_bInterruptable = TRUE;
                    nResult = m_pParent->AsCCreature()->AIActionPushbackToPoint(pNode);
                    m_pParent->AsCCreature()->m_bMovedByAction = TRUE;
                }
                break;

            case ACTION_OPENDOOR:
                nResult = AIActionOpenDoor(pNode);
                break;

            case ACTION_OPENLOCK:
                nResult = AIActionOpenLock(pNode);
                break;

            case ACTION_PAUSECONVERSATION:
                nResult = AIActionPauseConversation(pNode);
                break;

            case ACTION_PLAYANIMATION:
                pNode->m_bInterruptable = TRUE;
                nResult = AIActionPlayAnimation(pNode);
                break;

            case ACTION_PLAYERCOMBAT:
                nResult = ACTION_FAILED;
                break;

            case ACTION_PLAYSOUND:
                nResult = AIActionPlaySound(pNode);
                break;

            case ACTION_RANDOMWALK:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    pNode->m_bInterruptable = TRUE;
                    nResult = m_pParent->AsCCreature()->AIActionRandomWalk(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only creatures can run ActionRandomWalk");
                }
                break;

            case ACTION_RESUMECONVERSATION:
                nResult = AIActionResumeConversation(pNode);
                break;

            case ACTION_SPEAKSTRREF:
                nResult = AIActionSpeakStrRef(pNode);
                break;

            case ACTION_STARTCONVERSATION:
                nResult = AIActionStartConversation(pNode);
                break;

            case ACTION_TAKEITEM:
                nResult = AIActionTakeItem(pNode);
                break;

            case ACTION_WAIT:
                pNode->m_bInterruptable = TRUE;
                nResult = AIActionWait(pNode);
                break;

            case ACTION_FOLLOWCREATURE:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionFollowCreature(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only creatures can run ActionFollowCreature");
                }
                break;

            case ACTION_CHECKFOLLOWCREATURE:
                if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLAYERCREATURE)
                {
                    nResult = m_pParent->AsCCreature()->AIActionCheckFollowCreature(pNode);
                }
                else
                {
                    EXOWARNING(FALSE, "CGameObject_AI::RunActions: Only creatures can run ActionCheckFollowCreature");
                }
                break;

            default:
                EXOASSERTMSG(FALSE, "CGameObject_AI::RunActions: Unrecognised AI Action");
                break;
            }

            m_pCurrentActionNode = NULL;
            g_pAppBase->GetAIMaster()->m_nLastActionId = nAction;
            if (nResult == ACTION_IN_PROGRESS)
            {
                m_lActionQueue.AddHead(pNode);
            }
            else
            {
                if (GetLockOnTarget() != CObjectId::INVALID_ID)
                {
                    VM_DEBUG_PRINTF("ORIENTATION LOCK: RunActions unlock %x (was %x)\n", m_pParent->m_oidSelf.m_nId, GetLockOnTarget().m_nId);
                    SetLockOrientationToObject(CObjectId::INVALID_ID);
                }
                delete pNode;
                m_nStartActionCalendarDay = 0;
                m_nStartActionTimeOfDay = 0;
            }
        }
        if (nResult == ACTION_IN_PROGRESS ||
            g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nTimeAvailable > AI_TIME_SLICE ||
            TerminateAISliceAfterAction(nAction) == TRUE)
        {
            bDone = TRUE;
        }
        if (m_lActionQueue.GetHeadPos() == NULL)
        {
            if (m_pParent->AsCPlayerCreature() && m_pParent->AsCPlayerCreature()->m_nDriveState == PLAYER_DRIVE_STOPPED)
            {
                m_pParent->AsCPlayerCreature()->m_nDriveState = PLAYER_DRIVE_NONE;
            }
            break;
        }
    }

    if (m_lActionQueue.Count() > ACTION_QUEUE_WARNING_LIMIT)
    {
        if (m_lActionQueue.Count() > ACTION_QUEUE_CLEAR_LIMIT)
        {
            BOOL bClear = TRUE;
            while (m_lActionQueue.GetHeadPos() != NULL && bClear == TRUE)
            {
                CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.RemoveHead();
                if (ClearAction(pNode, TRUE) == TRUE)
                {
                    delete pNode;
                }
                else
                {
                    bClear = FALSE;
                    m_lActionQueue.AddHead(pNode);
                }
            }
            if (m_lActionQueue.Count() > ACTION_QUEUE_DELETE_LIMIT)
            {
                while (m_lActionQueue.GetHeadPos() != NULL)
                {
                    CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.RemoveHead();
                    delete pNode;
                }
            }
        }
    }
}

// PC 0x004DDB70
BOOL CGameObject_AI::CancelAction(unsigned short nGroupId)
{
    CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.GetHead();
    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    BOOL bCancelled = FALSE;
    while (pNode != NULL)
    {
        if (pNode->m_nGroupActionId == nGroupId)
        {
            CExoLinkedListNode* pRemovePos = pPos;
            pNode = (CAIActionNode*)m_lActionQueue.GetNext(pPos);
            CAIActionNode* pCancel = (CAIActionNode*)m_lActionQueue.GetAtPos(pRemovePos);
            if (ClearAction(pCancel, pCancel == m_lActionQueue.GetHead()) == TRUE)
            {
                CAIActionNode* pRemoved = (CAIActionNode*)m_lActionQueue.Remove(pRemovePos);
                if (pRemoved)
                {
                    delete pRemoved;
                }
                bCancelled = TRUE;
            }
        }
        else
        {
            pNode = (CAIActionNode*)m_lActionQueue.GetNext(pPos);
        }
    }
    return bCancelled;
}

// PC 0x004DA860
BOOL CGameObject_AI::ClearAction(CAIActionNode* pNode, BOOL bForceClear)
{
    if (!pNode->m_bInterruptable)
    {
        return FALSE;
    }
    switch (pNode->m_nActionId)
    {
    case ACTION_DRIVE:
        if (m_pParent->AsCPlayerCreature())
        {
            m_pParent->AsCPlayerCreature()->m_nDriveState = PLAYER_DRIVE_STOPPED;
        }
        break;
    case ACTION_MOVETOPOINT:
        if (m_pParent->AsCCreature())
        {
            g_pAppBase->GetCampaign()->m_pPathEngine->ResetCreatureCosts();
            g_pAppBase->m_pCampaign->m_pPathEngine->ClearPathInfo(&m_pParent->AsCCreature()->m_cPathInfo);
            m_pParent->AsCCreature()->SetAnimation(ANIMATION_PAUSE, 1.0f, 0, 0, NULL);
        }
        break;
    case ACTION_PLAYANIMATION:
        if (m_pParent->AsCCreature())
        {
            m_pParent->AsCCreature()->SetAnimation(ANIMATION_STOP_PLAYED, 1.0f, 0, 0, NULL);
        }
        break;
    case ACTION_SETFACING:
        if (m_pParent->AsCCreature())
        {
            CGameObject* pParent = m_pParent;
            CCreature* pCreature = pParent->AsCCreature();
            pParent->AsCCreature()->SetOrientation(pCreature->m_cPositional.m_vOrientation, TRUE, FALSE, 360.0f);
        }
        break;
    }
    if (GetLockOnTarget() != CObjectId::INVALID_ID)
    {
        VM_DEBUG_PRINTF("ORIENTATION LOCK: ClearAction unlock %x (was %x)\n", m_pParent->m_oidSelf.m_nId, GetLockOnTarget().m_nId);
        SetLockOrientationToObject(CObjectId::INVALID_ID);
    }
    if (bForceClear == TRUE)
    {
        m_nStartActionCalendarDay = 0;
        m_nStartActionTimeOfDay = 0;
    }
    return TRUE;
}

// PC 0x004DAA30
void CGameObject_AI::ClearAllActions()
{
    if (m_bAIActive == TRUE)
    {
        VM_DEBUG_PRINTF("ClearAllActions %s\n", GetParent()->m_sTag.CStr());
        CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
        while (pPos != NULL)
        {
            CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.GetAtPos(pPos);
            CExoLinkedListNode* pCurrent = pPos;
            m_lActionQueue.GetNext(pPos);
            if (ClearAction(pNode, pNode == m_lActionQueue.GetHead()) == TRUE)
            {
                CAIActionNode* pRemoved = (CAIActionNode*)m_lActionQueue.Remove(pCurrent);
                if (pRemoved)
                {
                    delete pRemoved;
                }
            }
        }
    }
}

// PC 0x004D95C0
void CGameObject_AI::SetLockOrientationToObject(unsigned long oidTarget)
{
    CGameObject* pTarget;
    if (oidTarget != CObjectId::INVALID_ID && oidTarget != m_pParent->m_oidSelf.m_nId &&
        (pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)) != NULL &&
        pTarget->IsActive() && m_pParent->AsCCreature() && pTarget->GetPositional())
    {
        if (!m_pParent->AsCCreature()->LookAt(oidTarget, 1000.0f, FALSE))
        {
            Vector vDirection = pTarget->GetPosition() - m_pParent->GetPosition();
            vDirection.m_fZ = 0.0f;
            vDirection = normalize(vDirection);
            m_pParent->AsCCreature()->SetOrientation(vDirection, FALSE, FALSE, 15.0f);
        }
        m_oidLockOnTarget = oidTarget;
    }
    else
    {
        m_oidLockOnTarget = CObjectId::INVALID_ID;
    }
}

// PC 0x004DFC20
BOOL CGameObject_AI::AIUpdate()
{
    CWorldTimer* pWorldTimer = g_pAppBase->GetWorldTimer();
    CExoString sScript;
    unsigned __int64 nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nElapsedDays;
    unsigned long nElapsed;
    pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pWorldTimer->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay, &nElapsedDays, &nElapsed);
    double fTimeFactor = m_fTimeFactor;
    m_nAIUpdateDifference = (unsigned long)(fTimeFactor * nElapsed);
    UpdateFloatingTextDuration();
    // Tell a creature when the player comes into and goes out of its sight
    if (!GetParent()->GetDead() && GetParent()->AsCCreature() && !GetParent()->AsCPlayerCreature())
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (!GetParent()->GetArea() || GetParent()->GetArea() != pPlayer->GetArea())
        {
            if (GetParent()->AsCCreature()->m_cAI.m_bPlayerVisible)
            {
                GetParent()->AsCCreature()->m_cAI.m_bPlayerVisible = FALSE;
                CScriptEvent* pScriptEvent = new CScriptEvent();
                pScriptEvent->m_nType = SCRIPTEVENT_TYPE_PLAYERNOTVISIBLE;
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, OBJECT_INVALID, GetParent()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
            }
        }
        else if (GetParent()->GetArea()->ClearLineOfSight(GetParent()->GetPosition(), pPlayer->GetPosition(), NULL) &&
                 !GetParent()->AsCCreature()->m_cAI.m_bPlayerVisible)
        {
            GetParent()->AsCCreature()->m_cAI.m_bPlayerVisible = TRUE;
            CScriptEvent* pScriptEvent = new CScriptEvent();
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_PLAYERVISIBLE;
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, OBJECT_INVALID, GetParent()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        }
    }

    GetParent()->AIUpdate();

    if (!GetParent()->m_oidSelf.GetDeleted())
    {
        if (nElapsed >= AI_UPDATE_FREQUENCY)
        {
            if (!GetParent()->GetDead())
            {
                sScript = GetHeartbeatScriptName();
                if (!sScript.IsEmpty())
                {
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetParent()->m_oidSelf.GetId(), TRUE);
                }
            }
            pWorldTimer->AddWorldTimes(0, AI_UPDATE_FREQUENCY * (nElapsed / AI_UPDATE_FREQUENCY), m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay, &m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
        }
        RunActions(nCalendarDay, nTimeOfDay, nStartTime);
    }
    return FALSE;
}

// PC 0x004DAAE0
unsigned long CGameObject_AI::AIActionCloseDoor(CAIActionNode* pNode)
{
    if (GetParent()->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }

    VM_DEBUG_PRINTF("Close Object\n");
    unsigned long oidDoor = (unsigned long)pNode->m_pParameter[0];
    Vector vPosition;
    float fRange;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidDoor);
    if (pObject == NULL || pObject->AsCDoor() == NULL)
    {
        return ACTION_FAILED;
    }

    if (GetParent()->AsCCreature())
    {
        CArea* pArea = pObject->GetArea();
        GetParent()->AsCCreature()->GetUseRange(oidDoor, vPosition, fRange);
        if (GetParent()->GetArea() != pObject->GetArea() || !GetParent()->AsCCreature()->GetIsInUseRange(oidDoor, 0.0f, FALSE, FALSE))
        {
            AddActionToFront(ACTION_CLOSEDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor);
            GetParent()->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, OBJECT_INVALID, 0, fRange, 0, -1, -1);
            return ACTION_COMPLETE;
        }
    }

    SetLockOrientationToObject(oidDoor);
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetParent()->m_oidSelf, oidDoor, CAIMaster::EVENT_CLOSE_OBJECT, CAIVariantData());
    float fDelay = 0.5f;
    int nSemaphores = 0x7FFFFFFF;
    AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
    return ACTION_COMPLETE;
}

// PC 0x004D96F0
unsigned long CGameObject_AI::AIActionDoCommand(CAIActionNode* pNode)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
    if (m_pParent->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }

    pVirtualMachine->RunScriptSituation((CVirtualMachineScript*)pNode->m_pParameter[0], m_pParent->m_oidSelf.m_nId, TRUE);
    pNode->m_pParameter[0] = NULL;
    return ACTION_COMPLETE;
}

// PC 0x004DAE40
unsigned long CGameObject_AI::AIActionGiveItem(CAIActionNode* pNode)
{
    CExoString sItem;
    if (pNode->m_nNumParams < 2)
    {
        VM_DEBUG_PRINTF("Give Item failed\n");
        return ACTION_FAILED;
    }

    sItem = *(CExoString*)pNode->m_pParameter[0];
    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[1];

    if (!m_pParent->AsCCreature() || m_pParent->AsCCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE, FALSE))
    {
        CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pTarget == NULL)
        {
            return ACTION_FAILED;
        }
        unsigned short nItemId = CGameObject_Inventory::GetItemId(sItem);
        m_pParent->GetCGameObject_Inventory()->RemoveItem(nItemId, 1);
        pTarget->GetCGameObject_Inventory()->AddItem(nItemId, 1, FALSE);
    }
    else if (!m_pParent->AsCPlayerCreature() || (m_pParent->AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        BOOL bRun = FALSE;
        Vector vPosition;
        float fRange;
        BOOL bUseRange = TRUE;
        BOOL bFacePoint = TRUE;
        m_pParent->AsCCreature()->GetUseRange(oidTarget, vPosition, fRange);
        if (magnitude(m_pParent->GetPosition() - vPosition) > 5.0f)
        {
            bRun = TRUE;
        }
        AddActionToFront(ACTION_GIVEITEM, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_STRING, &sItem, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        AddActionToFront(ACTION_CHANGEFACINGPOINT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_INT, &bFacePoint);
        AddActionToFront(ACTION_CHECKMOVETOOBJECTRADIUS, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bUseRange);
        m_pParent->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, bRun, fRange, 0, -1, -1);
    }
    return ACTION_COMPLETE;
}

// PC 0x004DDC30
unsigned long CGameObject_AI::AIActionInteractObject(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }

    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL || pObject->AsCArtPlaceable() == NULL || pObject->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }

    if (pObject->GetArea() && m_pParent->AsCCreature())
    {
        CCreature* pCreature = m_pParent->AsCCreature();
        StopConversation();
        Vector vTarget = pObject->GetPosition();
        if (!pCreature->GetIsInUseRange(oidObject, 0.0f, FALSE, FALSE))
        {
            if (!m_pParent->AsCPlayerCreature() || (m_pParent->AsCPlayerCreature() && g_pAppBase->m_pCampaign->m_nHexGridSize > 0))
            {
                Vector vPosition;
                float fRange;
                BOOL bUseRange = TRUE;
                pCreature->GetUseRange(oidObject, vPosition, fRange);
                BOOL bRun = TRUE;
                BOOL bFacePoint = TRUE;
                AddActionToFront(ACTION_INTERACTOBJECT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject);
                AddActionToFront(ACTION_CHANGEFACINGPOINT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vTarget.m_fZ, ACTION_PARAMETER_TYPE_INT, &bFacePoint);
                AddActionToFront(ACTION_CHECKMOVETOOBJECTRADIUS, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bUseRange);
                pCreature->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidObject, bRun, fRange, 0, -1, -1);
            }
            return ACTION_COMPLETE;
        }
    }

    if (pObject->AsCArtPlaceable()->m_bLocked)
    {
        pObject->AsCArtPlaceable()->EvaluateLock(m_pParent->m_oidSelf);
    }
    SetLockOrientationToObject(oidObject);
    CScriptEvent* pScriptEvent = new CScriptEvent;
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_USED;
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), oidObject, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    return ACTION_COMPLETE;
}

// PC 0x004DB360
unsigned long CGameObject_AI::AIActionLock(CAIActionNode* pNode)
{
    CGameObject* pParent = m_pParent;
    if (pParent && pParent->GetDead() == TRUE && pNode)
    {
        return ACTION_FAILED;
    }

    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    BOOL bPlayAnimation = (int)pNode->m_pParameter[1];
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        return ACTION_FAILED;
    }

    if (pParent->AsCCreature())
    {
        Vector vPosition;
        float fRange;
        CCreature* pCreature = pParent->AsCCreature();
        if (!pCreature->GetIsInUseRange(oidObject, 0.0f, FALSE, FALSE))
        {
            pCreature->GetUseRange(oidObject, vPosition, fRange);
            AddActionToFront(ACTION_LOCK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
            if (pObject->m_oidSelf.GetObjectType() == OBJECT_TYPE_PLACEABLE)
            {
                BOOL bReverse = FALSE;
                BOOL bFaceObject = TRUE;
                AddActionToFront(ACTION_SETFACING, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bReverse, ACTION_PARAMETER_TYPE_INT, &bFaceObject);
            }
            else
            {
                BOOL bFacePoint = TRUE;
                AddActionToFront(ACTION_CHANGEFACINGPOINT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_INT, &bFacePoint);
            }
            pCreature->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidObject, TRUE, fRange, 0, -1, -1);
            return ACTION_COMPLETE;
        }

        if (bPlayAnimation == TRUE)
        {
            bPlayAnimation = FALSE;
            BOOL bStart = TRUE;
            int nAnimation = 0;
            float fSpeed = 1.0f;
            float fDuration = 1.0f;
            AddActionToFront(ACTION_LOCK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
            AddActionToFront(ACTION_PLAYANIMATION, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDuration, ACTION_PARAMETER_TYPE_INT, &bStart);
            return ACTION_COMPLETE;
        }
    }

    if (pObject->AsCArtPlaceable())
    {
        if (pObject->AsCArtPlaceable()->EvaluateLock(m_pParent->m_oidSelf) == TRUE)
        {
            return ACTION_COMPLETE;
        }
    }

    if (pParent->AsCCreature())
    {
        if (!pParent->AsCCreature() || pParent->AsCCreature()->GetIsInUseRange(oidObject, 0.0f, FALSE, FALSE) != TRUE)
        {
            return ACTION_COMPLETE;
        }
    }

    if (!pObject->AsCArtPlaceable())
    {
        return ACTION_COMPLETE;
    }

    if (pObject->AsCArtPlaceable()->m_bLocked)
    {
        return ACTION_FAILED;
    }
    if (pObject->AsCArtPlaceable()->m_nKeyItemId)
    {
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_FAILTOOPEN;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), oidObject, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        return ACTION_FAILED;
    }
    if (pObject->m_oidSelf == m_pParent->m_oidSelf)
    {
        pObject->AsCArtPlaceable()->m_bLocked = TRUE;
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_LOCKED;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), pObject->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
    return ACTION_COMPLETE;
}

// PC 0x004DBAE0
unsigned long CGameObject_AI::AIActionOpenDoor(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }

    VM_DEBUG_PRINTF("Open Object\n");
    unsigned long oidDoor = (unsigned long)pNode->m_pParameter[0];
    BOOL bPlayAnimation = (int)pNode->m_pParameter[1];
    Vector vPosition;
    float fRange;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidDoor);
    if (pObject == NULL || pObject->AsCArtPlaceable() == NULL)
    {
        return ACTION_FAILED;
    }

    if (m_pParent->AsCCreature())
    {
        CArea* pArea = pObject->GetArea();
        m_pParent->AsCCreature()->GetUseRange(oidDoor, vPosition, fRange);
        if (GetParent()->GetArea() != pObject->GetArea() || !m_pParent->AsCCreature()->GetIsInUseRange(oidDoor, 0.0f, FALSE, FALSE))
        {
            AddActionToFront(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
            m_pParent->AsCCreature()->AddMoveToPointActionToFront(ACTION_GROUP_LAST, vPosition, OBJECT_INVALID, 0, fRange, 0, -1, -1);
            return ACTION_COMPLETE;
        }

        if (pObject->AsCArtPlaceable()->m_bLocked)
        {
            pObject->AsCArtPlaceable()->EvaluateLock(m_pParent->m_oidSelf);
        }
        SetLockOrientationToObject(oidDoor);

        if (bPlayAnimation)
        {
            BOOL bStart = TRUE;
            int nAnimation = 0;
            float fSpeed = 1.0f;
            float fDuration = 1.0f;
            bPlayAnimation = FALSE;
            AddActionToFront(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
            AddActionToFront(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDuration, ACTION_PARAMETER_TYPE_INT, &bStart);
            return ACTION_COMPLETE;
        }
    }

    CArtPlaceable* pDoor = pObject->AsCArtPlaceable();
    if (m_pParent->AsCCreature() && pDoor->m_bTrapped)
    {
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_TRAPTRIGGERED;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), oidDoor, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        return ACTION_FAILED;
    }

    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetParent()->m_oidSelf, oidDoor, CAIMaster::EVENT_OPEN_OBJECT, CAIVariantData());
    float fDelay = 0.5f;
    int nSemaphores = 0x7FFFFFFF;
    AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &fDelay, ACTION_PARAMETER_TYPE_INT, &nSemaphores);
    return ACTION_COMPLETE;
}

// PC 0x004DC0C0
unsigned long CGameObject_AI::AIActionOpenLock(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }
    unsigned long oidObject = (unsigned long)pNode->m_pParameter[0];
    BOOL bPlayAnimation = (int)pNode->m_pParameter[1];
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        return ACTION_FAILED;
    }
    if (m_pParent->AsCCreature())
    {
        Vector vPosition;
        float fRange;
        if (!m_pParent->AsCCreature()->GetIsInUseRange(oidObject, 0.0f, FALSE, FALSE))
        {
            m_pParent->AsCCreature()->GetUseRange(oidObject, vPosition, fRange);
            AddActionToFront(ACTION_OPENLOCK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
            if (pObject->m_oidSelf.GetObjectType() == OBJECT_TYPE_PLACEABLE)
            {
                BOOL bReverse = FALSE;
                BOOL bFaceObject = TRUE;
                AddActionToFront(ACTION_SETFACING, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bReverse, ACTION_PARAMETER_TYPE_INT, &bFaceObject);
            }
            else
            {
                BOOL bFacePoint = TRUE;
                AddActionToFront(ACTION_CHANGEFACINGPOINT, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_INT, &bFacePoint);
            }
            m_pParent->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidObject, TRUE, fRange, 0, -1, -1);
            return ACTION_COMPLETE;
        }
    }
    if (m_pParent->AsCCreature() && bPlayAnimation)
    {
        bPlayAnimation = FALSE;
        SetLockOrientationToObject(oidObject);
        int nAnimation = 0;
        BOOL bStart = TRUE;
        float fSpeed = 1.0f;
        float fDuration = 1.0f;
        AddActionToFront(ACTION_OPENLOCK, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_DWORD, &oidObject, ACTION_PARAMETER_TYPE_INT, &bPlayAnimation);
        AddActionToFront(ACTION_PLAYANIMATION, pNode->m_nGroupActionId, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDuration, ACTION_PARAMETER_TYPE_INT, &bStart);
        return ACTION_COMPLETE;
    }
    if (pObject->AsCArtPlaceable())
    {
        if (pObject->AsCArtPlaceable()->EvaluateLock(m_pParent->m_oidSelf) == TRUE)
        {
            return ACTION_COMPLETE;
        }
    }
    if (m_pParent->AsCCreature())
    {
        if (!m_pParent->AsCCreature()->GetIsInUseRange(oidObject, 0.0f, FALSE, FALSE))
        {
            return ACTION_COMPLETE;
        }
    }
    if (!pObject->AsCArtPlaceable())
    {
        return ACTION_COMPLETE;
    }
    if (!pObject->AsCArtPlaceable()->m_bLocked)
    {
        if (m_pParent->AsCCreature())
        {
            // A creature gets no feedback about the lock
        }
        return ACTION_FAILED;
    }
    if (pObject->AsCArtPlaceable()->m_nKeyItemId)
    {
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_FAILTOOPEN;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), oidObject, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        if (m_pParent->AsCCreature())
        {
            // A creature gets no feedback about the lock
        }
        return ACTION_FAILED;
    }
    CGameObject* pParent = m_pParent;
    if (pObject->m_oidSelf == pParent->m_oidSelf)
    {
        CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
        pPlaceable->m_bLocked = FALSE;
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_UNLOCKED;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_pParent->GetId(), pObject->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
    return ACTION_COMPLETE;
}

// PC 0x004D9750
unsigned long CGameObject_AI::AIActionPauseConversation(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return ACTION_FAILED;
    }

    int nPauses = (int)pNode->m_pParameter[0];
    if (m_oidConversationOwner == m_pParent->m_oidSelf.m_nId)
    {
        m_bInConversation = nPauses <= 0 ? FALSE : nPauses;
        return ACTION_COMPLETE;
    }

    CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidConversationOwner);
    if (pOwner)
    {
        pOwner->SetConversationResumeCount(nPauses);
    }
    return ACTION_COMPLETE;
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

// PC 0x004DC880
unsigned long CGameObject_AI::AIActionPlayAnimation(CAIActionNode* pNode)
{
    float fBlendTime = 0.0f;
    int nFlags = 0;
    if (m_pParent->GetDead() == TRUE)
    {
        return ACTION_FAILED;
    }
    int nAnimation = (int)pNode->m_pParameter[0];
    float fSpeed;
    memcpy(&fSpeed, &pNode->m_pParameter[1], sizeof(float));
    float fDuration;
    memcpy(&fDuration, &pNode->m_pParameter[2], sizeof(float));
    BOOL bStart = (int)pNode->m_pParameter[3];
    if (pNode->m_nNumParams > 4)
    {
        memcpy(&fBlendTime, &pNode->m_pParameter[4], sizeof(float));
        if (pNode->m_nNumParams > 5)
        {
            nFlags = (int)pNode->m_pParameter[5];
        }
    }
    BOOL bStopAtEnd = TRUE;
    if (fDuration < 0.0f)
    {
        bStopAtEnd = FALSE;
        fDuration = -fDuration;
    }
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    if (bStart == TRUE)
    {
        m_nAnimationStartCalendarDay = nCalendarDay;
        m_nAnimationStartTimeOfDay = nTimeOfDay;
        pNode->m_pParameter[3] = (void*)FALSE;
        bStart = TRUE;
    }
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nAnimationStartCalendarDay, m_nAnimationStartTimeOfDay, &nElapsedDays, &nElapsedTime);
    // A looping animation played again replaces the queued ones of the same kind
    BOOL bDone = FALSE;
    if (fDuration >= ANIMATION_DURATION_LOOPING)
    {
        while (m_lActionQueue.m_pHead != NULL && !bDone)
        {
            bDone = TRUE;
            CAIActionNode* pQueued = (CAIActionNode*)m_lActionQueue.RemoveHead();
            if (pQueued != NULL && pQueued->m_nActionId == ACTION_PLAYANIMATION)
            {
                int nQueuedAnimation = (int)pQueued->m_pParameter[0];
                float fQueuedSpeed;
                memcpy(&fQueuedSpeed, &pQueued->m_pParameter[1], sizeof(float));
                if (nQueuedAnimation == nAnimation && fQueuedSpeed == fSpeed && fDuration >= ANIMATION_DURATION_LOOPING)
                {
                    delete pQueued;
                    bDone = FALSE;
                    continue;
                }
            }
            m_lActionQueue.AddHead(pQueued);
        }
    }
    unsigned long nLength;
    if (fDuration > 0.0f && g_pRules->m_cAnimations.GetLooping(nAnimation, NULL))
    {
        nLength = (int)(fDuration * 1000.0f);
    }
    else
    {
        CAnimationSystem* pAnimationSystem = g_pAppBase->m_pAnimationSystem;
        CAnimation cAnimation(nAnimation, m_pParent->m_oidSelf, ANIMATION_MODE_CONVERSATION);
        float fLength = pAnimationSystem->CalculateAnimationLength(cAnimation);
        if (fLength >= 0.0f)
        {
            nLength = (int)(1000.0f * fLength);
        }
        else
        {
            nLength = 1;
        }
    }
    if (nElapsedTime < nLength)
    {
        if (bStart == TRUE)
        {
            if (m_pParent->AsCCreature())
            {
                m_pParent->AsCCreature()->SetAnimationSpeed(fSpeed, 0.0f);
                m_pParent->AsCCreature()->SetAnimation(nAnimation, fSpeed, nFlags | ANIMATION_FLAG_SCRIPTED, fBlendTime, NULL);
                return ACTION_IN_PROGRESS;
            }
            EXOWARNING(FALSE, "Setting animation for gameobjects not implemented");
        }
        return ACTION_IN_PROGRESS;
    }
    if (m_pParent->AsCCreature())
    {
        if (bStopAtEnd)
        {
            m_pParent->AsCCreature()->SetAnimationSpeed(1.0f, 0.0f);
            m_pParent->AsCCreature()->SetPauseAnimation(FALSE);
        }
        else
        {
            m_pParent->AsCCreature()->SetBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
        }
    }
    return ACTION_COMPLETE;
}

// Dead code: not in the PC executable
unsigned long CGameObject_AI::AIActionPlayerCombat(CAIActionNode* pNode)
{
    return ACTION_FAILED;
}

// PC 0x004D97E0
unsigned long CGameObject_AI::AIActionPlaySound(CAIActionNode* pNode)
{
    CExoString sSound;
    if (pNode->m_pParameter[0] == NULL)
    {
        return ACTION_FAILED;
    }
    sSound = *(CExoString*)pNode->m_pParameter[0];
    if (pNode->GetNumParams() == 1)
    {
        g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
    }
    else if (pNode->GetNumParams() == 2 && pNode->m_pParameter[1] != NULL)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject((unsigned long)pNode->m_pParameter[1]);
        if (pObject->GetSoundSource())
        {
            pObject->SoundSource_PlayOneShotCue(sSound, (unsigned long)-1);
        }
    }
    else if (pNode->GetNumParams() == 4 && pNode->m_pParameter[1] != NULL && pNode->m_pParameter[2] != NULL && pNode->m_pParameter[3] != NULL)
    {
        Vector vPosition;
        memcpy(&vPosition.m_fX, &pNode->m_pParameter[1], sizeof(float));
        memcpy(&vPosition.m_fY, &pNode->m_pParameter[2], sizeof(float));
        memcpy(&vPosition.m_fZ, &pNode->m_pParameter[3], sizeof(float));
        g_pExoSound->Play3DOneShotCue(sSound, vPosition, (unsigned long)-1);
    }
    else
    {
        return ACTION_FAILED;
    }
    return ACTION_COMPLETE;
}

// PC 0x004D9910
unsigned long CGameObject_AI::AIActionResumeConversation(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return ACTION_FAILED;
    }
    int nResumes = (int)pNode->m_pParameter[0];
    if (m_oidConversationOwner == m_pParent->m_oidSelf.m_nId)
    {
        if (nResumes > 0)
        {
            m_bInConversation -= min((unsigned long)m_bInConversation, (unsigned long)nResumes);
        }
    }
    else
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidConversationOwner);
        if (pOwner)
        {
            pOwner->AI_ResumeConversation(nResumes);
        }
    }
    return ACTION_COMPLETE;
}

// PC 0x004DE150
unsigned long CGameObject_AI::AIActionSpeakStrRef(CAIActionNode* pNode)
{
    CExoLocString lsText;
    lsText.SetStringRef((unsigned long)pNode->m_pParameter[0]);
    lsText.m_nTlkFlags = 0;

    CGameObject* pPlayer = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId());
    if (pPlayer)
    {
        float fDuration;
        DisplayFloatingText(lsText, pPlayer->m_oidSelf.GetId(), pPlayer->GetGender(), "", FALSE, fDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
    }
    return ACTION_COMPLETE;
}

// PC 0x004DE260
unsigned long CGameObject_AI::AIActionStartConversation(CAIActionNode* pNode)
{
    CExoString sDialog;
    if (GetParent()->GetDead() || !GetParent()->IsActive())
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return ACTION_FAILED;
    }

    unsigned long oidTarget = (unsigned long)pNode->m_pParameter[0];
    sDialog = *(CExoString*)pNode->m_pParameter[1];
    int nUseRange = (int)pNode->m_pParameter[2];
    int nDelay = (int)pNode->m_pParameter[3];
    BOOL bNoLineOfSight = (int)pNode->m_pParameter[4];
    BOOL bPrivate = (int)pNode->m_pParameter[5];
    BOOL bZoom = (int)pNode->m_pParameter[6];
    int nFlags = (int)pNode->m_pParameter[7];
    if (bZoom)
    {
        g_pAppBase->GetCampaign()->GetCamera()->SetViewAngle(CONVERSATION_VIEW_ANGLE);
    }
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetStatus(STATUS_EVASION))
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAnimBase()->SetAnimation(ANIMATION_PAUSE, 100000.0f, ANIMATION_PLAY_RESTART, 0.0f);
    }

    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidTarget));
    if (!pTarget || !pTarget->GetCGameObject_AI())
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return ACTION_FAILED;
    }
    if (pTarget->GetDead() || !pTarget->IsActive())
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return ACTION_FAILED;
    }

    GetParent()->StopConversation();
    if (GetParent()->AsCCreature())
    {
        float fUseRange = max(nUseRange, 1.0f);
        if (!GetParent()->AsCCreature()->GetIsInUseRange(oidTarget, fUseRange, FALSE, bNoLineOfSight))
        {
            Vector vPosition;
            GetParent()->AsCCreature()->GetUseRange(oidTarget, vPosition, fUseRange);
            fUseRange += 1.0f;
            if (GetParent()->AsCPlayerCreature())
            {
                if (g_pAppBase->GetCampaign()->GetHexGridSize() <= 0)
                {
                    if (nUseRange > fUseRange)
                    {
                        AddActionToFront(ACTION_STARTCONVERSATION, pNode->m_nGroupActionId,
                                         ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_STRING, &sDialog,
                                         ACTION_PARAMETER_TYPE_INT, &nUseRange, ACTION_PARAMETER_TYPE_INT, &nDelay,
                                         ACTION_PARAMETER_TYPE_INT, &bNoLineOfSight, ACTION_PARAMETER_TYPE_INT, &bPrivate,
                                         ACTION_PARAMETER_TYPE_INT, &bZoom, ACTION_PARAMETER_TYPE_INT, &nFlags);
                        GetParent()->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, TRUE, fUseRange, 0.0f, -1, -1);
                    }
                }
                else
                {
                    if (fUseRange < nUseRange)
                    {
                        fUseRange = nUseRange;
                    }
                    AddActionToFront(ACTION_STARTCONVERSATION, pNode->m_nGroupActionId,
                                     ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_STRING, &sDialog,
                                     ACTION_PARAMETER_TYPE_INT, &nUseRange, ACTION_PARAMETER_TYPE_INT, &nDelay,
                                     ACTION_PARAMETER_TYPE_INT, &bNoLineOfSight, ACTION_PARAMETER_TYPE_INT, &bPrivate,
                                     ACTION_PARAMETER_TYPE_INT, &bZoom, ACTION_PARAMETER_TYPE_INT, &nFlags);
                    GetParent()->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, TRUE, fUseRange, 0.0f, -1, -1);
                }
            }
            else
            {
                if (fUseRange < nUseRange)
                {
                    fUseRange = nUseRange;
                }
                AddActionToFront(ACTION_STARTCONVERSATION, pNode->m_nGroupActionId,
                                 ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_STRING, &sDialog,
                                 ACTION_PARAMETER_TYPE_INT, &nUseRange, ACTION_PARAMETER_TYPE_INT, &nDelay,
                                 ACTION_PARAMETER_TYPE_INT, &bNoLineOfSight, ACTION_PARAMETER_TYPE_INT, &bPrivate,
                                 ACTION_PARAMETER_TYPE_INT, &bZoom, ACTION_PARAMETER_TYPE_INT, &nFlags);
                GetParent()->AsCCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId, vPosition, oidTarget, TRUE, fUseRange, 0.0f, -1, -1);
            }
            return ACTION_COMPLETE;
        }
    }

    if (pTarget->GetConversationOwner() != OBJECT_INVALID)
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(pTarget->GetConversationOwner()));
        if (pOwner && pOwner->GetConversationOwner() == pTarget->GetConversationOwner() &&
            (pOwner->HasConversationPlayer() || !pOwner->GetConversationInterruptable() || !pTarget->GetConversationInterruptable()))
        {
            GetParent()->AsCPlayerCreature();
            return ACTION_FAILED;
        }
        pTarget->StopConversation();
    }
    if (m_bDelayedConversation || pTarget->GetHasDelayedConversation())
    {
        return ACTION_FAILED;
    }

    m_bDelayedConversation = TRUE;
    pTarget->SetHasDelayedConversation(TRUE);
    CScriptEvent* pEvent = new CScriptEvent;
    pEvent->m_nType = SCRIPTEVENT_TYPE_CONVERSATION;
    if (GetParent()->AsCPlayerCreature())
    {
        if (sDialog.IsEmpty())
        {
            sDialog = pTarget->GetCGameObject_AI()->GetConversationResref().GetResRefStr();
        }
        pTarget->GetCGameObject_AI()->AcquireVOSoundBank(sDialog);
        pEvent->SetInteger(0, FALSE);
    }
    else if (pTarget->AsCPlayerCreature())
    {
        if (sDialog.IsEmpty())
        {
            sDialog = GetConversationResref().GetResRefStr();
        }
        AcquireVOSoundBank(sDialog);
        pEvent->SetInteger(0, TRUE);
    }
    else
    {
        if (sDialog.IsEmpty())
        {
            sDialog = GetConversationResref().GetResRefStr();
        }
        AcquireVOSoundBank(sDialog);
        pEvent->SetInteger(0, TRUE);
    }
    pEvent->SetString(0, sDialog);
    pEvent->SetInteger(1, bPrivate);
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, nDelay, GetParent()->GetId(), oidTarget, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    return ACTION_COMPLETE;
}

// PC 0x004D99A0
unsigned long CGameObject_AI::AIActionTakeItem(CAIActionNode* pNode)
{
    CExoString sItem;
    if (pNode->m_nNumParams < 2)
    {
        VM_DEBUG_PRINTF("Take Item failed\n");
        return ACTION_FAILED;
    }
    sItem = *(CExoString*)pNode->m_pParameter[0];
    CGameObject* pFrom = g_pAppBase->GetCampaign()->GetGameObject((unsigned long)pNode->m_pParameter[1]);
    if (pFrom == NULL)
    {
        return ACTION_FAILED;
    }
    unsigned short nItemId = CGameObject_Inventory::GetItemId(sItem);
    pFrom->GetCGameObject_Inventory()->RemoveItem(nItemId, 1);
    m_pParent->GetCGameObject_Inventory()->AddItem(nItemId, 1, FALSE);
    return ACTION_COMPLETE;
}

// PC 0x004D9AB0
unsigned long CGameObject_AI::AIActionWait(CAIActionNode* pNode)
{
    if (m_pParent->GetDead())
    {
        return ACTION_FAILED;
    }
    float fWaitDuration;
    memcpy(&fWaitDuration, &pNode->m_pParameter[0], sizeof(float));
    unsigned long nWait = (unsigned long)(fWaitDuration * 1000.0f);
    int nSemaphores = (int)pNode->m_pParameter[1];
    if (nSemaphores > 0)
    {
        m_nPlayerReplyAnimation = nSemaphores;
        pNode->m_pParameter[1] = NULL;
    }
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nStartActionCalendarDay, m_nStartActionTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (m_nPlayerReplyAnimation > 0 && nElapsedTime < nWait)
    {
        return ACTION_IN_PROGRESS;
    }
    m_nPlayerReplyAnimation = 0;
    return ACTION_COMPLETE;
}

// PC 0x004D9BA0
void CGameObject_AI::ActivateAI()
{
    CAIMaster* pAIMaster = g_pAppBase->GetAIMaster();
    pAIMaster->AddObject(GetParent(), GetAILevel());
    CScriptEvent* pScriptEvent = new CScriptEvent();
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ACTIVATED;
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, OBJECT_INVALID, GetParent()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
}

// PC 0x004D9C50
CExoString CGameObject_AI::GetHeartbeatScriptName()
{
    CResRef* pScript = m_pParent->GetScript(SCRIPT_ONHEARTBEAT);
    if (pScript)
    {
        return CExoString(pScript->GetResRefStr());
    }
    return CExoString();
}

// PC 0x004D9CA0
CResRef CGameObject_AI::GetConversationResref()
{
    CResRef cConversation("");
    CGameObject* pParent = m_pParent;
    if (pParent->AsCCreature())
    {
        cConversation = pParent->AsCCreature()->GetConversation();
    }
    else if (pParent->AsCArtPlaceable())
    {
        cConversation = pParent->AsCArtPlaceable()->GetConversation();
    }
    return cConversation;
}

// PC 0x004DEBA0
void CGameObject_AI::DeactivateAI()
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) &&
        ((CPanelFloatingText*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker == m_pParent->m_oidSelf.m_nId)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
    }

    StopConversation();
    g_pAppBase->GetAIMaster()->RemoveObject(m_pParent);
}

// PC 0x004D9D80
void CGameObject_AI::SetConversationDelay(float fDelay, unsigned long oidSpeaker)
{
    m_nConversationState = oidSpeaker;
    if (fDelay == FLT_MAX)
    {
        m_nConversationEntry = CONVERSATION_DELAY_UNTIL_VO;
        m_nConversationReply = CONVERSATION_DELAY_UNTIL_VO;
    }
    else if (fDelay == -FLT_MAX)
    {
        m_nConversationEntry = CONVERSATION_DELAY_SKIP_VO;
        m_nConversationReply = CONVERSATION_DELAY_SKIP_VO;
    }
    else
    {
        unsigned long nDelayDays = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(fDelay);
        unsigned long nDelayTime = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(fDelay);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        g_pAppBase->GetWorldTimer()->AddWorldTimes(nCalendarDay, nTimeOfDay, nDelayDays, nDelayTime + 1, (unsigned long*)&m_nConversationEntry, (unsigned long*)&m_nConversationReply);
    }
}

// PC 0x004D9E50
BOOL CGameObject_AI::GetConversationDelay()
{
    CObjectId oidSpeaker = CObjectId((unsigned long)m_nConversationState);
    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
    if (g_pAppBase->GetCampaign()->m_pAnimatedCamera || (pSpeaker && pSpeaker->GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED)))
    {
        return FALSE;
    }

    if ((unsigned long)m_nConversationEntry != CONVERSATION_DELAY_UNTIL_VO || (unsigned long)m_nConversationReply != CONVERSATION_DELAY_UNTIL_VO)
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        return g_pAppBase->GetWorldTimer()->CompareWorldTimes(nCalendarDay, nTimeOfDay, m_nConversationEntry, m_nConversationReply) < 0;
    }

    if (pSpeaker == NULL || pSpeaker->GetCGameObject_AI() == NULL)
    {
        return FALSE;
    }

    BOOL bPlaying = pSpeaker->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    if (!bPlaying)
    {
        g_pAppBase->GetCampaign()->StopLastConversationVO(ANIMATION_PROGRAMMERDEFAULTLISTEN);
    }
    return bPlaying;
}

// PC 0x004D9F50
BOOL CGameObject_AI::GetConversationAlienVOSkip()
{
    CGameObject* pSpeaker;
    if ((unsigned long)m_nConversationEntry == CONVERSATION_DELAY_SKIP_VO && (unsigned long)m_nConversationReply == CONVERSATION_DELAY_SKIP_VO &&
        (pSpeaker = g_pAppBase->GetCampaign()->GetGameObject((unsigned long)m_nConversationState)) != NULL &&
        pSpeaker->GetCGameObject_AI())
    {
        return !pSpeaker->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    }
    return FALSE;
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

// PC 0x004DCC20
BOOL CGameObject_AI::StartConversation(unsigned long oidTarget, const CResRef& cDialog, BOOL bPlayHello, BOOL bWideScreen)
{
    CResRef cResRef;
    if (m_pConversation)
    {
        return FALSE;
    }

    m_nConversationEntry = 0;
    m_nConversationReply = 0;
    m_nConversationState = -1;
    m_bConversationPaused = FALSE;
    m_bInConversation = FALSE;

    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pTarget == NULL)
    {
        return FALSE;
    }
    if (!pTarget->AsCPlayerCreature())
    {
        bPlayHello = FALSE;
    }

    if (cDialog == "")
    {
        EXOWARNING(FALSE, "CGameObject_AI::StartConversation() - No conversation resref specified");
        cResRef = GetConversationResref();
    }
    else
    {
        cResRef = cDialog;
    }
    if (cResRef == "")
    {
        if (bPlayHello)
        {
            GetParent()->SoundSource_PlaySoundSet(SOUNDSET_HELLO);
        }
        return FALSE;
    }

    CResGFF* pGFF = new CResGFF(RESTYPE_DLG, "DLG ", cResRef);
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        return FALSE;
    }

    m_pConversation = new CConversation;
    m_pConversation->m_cResRef = cResRef;
    if (!m_pConversation->LoadConversation(pGFF, TRUE))
    {
        delete m_pConversation;
        m_pConversation = NULL;
        delete pGFF;
        return FALSE;
    }
    delete pGFF;

    if (pTarget->AsCPlayerCreature())
    {
        m_pConversation->SetPlayer(oidTarget, pTarget->GetGender());
        g_pAppBase->GetCampaign()->StartCutscene(GetParent()->m_oidSelf, bWideScreen, FALSE, -1.0f, -1.0f, FALSE);
    }
    else
    {
        m_pConversation->SetPlayer(OBJECT_INVALID, 0);
    }
    m_pConversation->m_oidLastObject = oidTarget;
    m_pConversation->m_nCurrentPlayerGender = pTarget->GetGender();
    m_pConversation->m_bAutoFace = m_bConversationAutoFace;
    m_bConversationAutoFace = TRUE;
    m_pConversation->SetOwnerForCamera(m_oidOwnerForCamera);
    m_oidOwnerForCamera = OBJECT_INVALID;
    pTarget->SetConversationOwner(GetParent()->m_oidSelf.m_nId);
    SetConversationOwner(GetParent()->m_oidSelf.m_nId);
    if (pTarget->AsCPlayerCreature())
    {
        pTarget->AsCCreature()->SetAnimation(ANIMATION_CONVERSATION_LISTEN, 1.0f, 0, 0.0f, NULL);
    }
    m_pConversation->m_oidConversationOwner = GetParent()->m_oidSelf.m_nId;

    BOOL bResult = SendConversationEntry(m_pConversation->GetStartEntry(GetParent()), bPlayHello);
    if (!bResult && bPlayHello)
    {
        GetParent()->SoundSource_PlaySoundSet(SOUNDSET_HELLO);
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_FOCUS_MODE, FALSE, (unsigned int)-1, 2.0f);
    if (m_oidOwnerForCamera != CObjectId::INVALID_OID.m_nId)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetHenchmanLocationOnConversation(m_oidOwnerForCamera);
    }
    else
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetHenchmanLocationOnConversation(GetParent()->m_oidSelf);
    }
    return bResult;
}

// PC 0x004DEC10
BOOL CGameObject_AI::RunConversationOneLiner(const CExoString& sConversation, unsigned long oidListener, BOOL bVisible)
{
    CConversation cConversation;
    CExoLocString lsText;
    CExoString sVoiceOver;
    CExoString sScriptEntry;
    CExoString sScript;
    unsigned char nGender = 0;
    CResGFF* pGFF = new CResGFF(RESTYPE_DLG, "DLG ", sConversation);
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        return FALSE;
    }
    if (!cConversation.LoadConversation(pGFF, FALSE))
    {
        delete pGFF;
        return FALSE;
    }
    BOOL bHasPlayer = m_pConversation ? m_pConversation->HasPlayer() : FALSE;
    if (bHasPlayer)
    {
        delete pGFF;
        return FALSE;
    }
    delete pGFF;

    CConversation* pPrevious = m_pConversation;
    m_pConversation = &cConversation;
    cConversation.m_oidConversationOwner = m_pParent->m_oidSelf.m_nId;
    unsigned long oidSpeaker;
    CConversationAnimation* pAnimations;
    unsigned long nAnimations;
    if (cConversation.GetStartEntryOneLiner(m_pParent, oidSpeaker, lsText, sVoiceOver, sScriptEntry, sScript, &pAnimations, nAnimations))
    {
        CGameObject* pListener = g_pAppBase->GetCampaign()->GetGameObject(oidListener);
        if (pListener)
        {
            nGender = pListener->GetGender();
        }
        CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
        if (pSpeaker)
        {
            pSpeaker->SetConversationOwner(GetParent()->GetId().GetId());
            if (!lsText.IsEmpty())
            {
                g_pAppBase->GetCampaign()->AddConversationString(pSpeaker->GetFullName(), lsText, sConversation);
            }
            for (unsigned long i = 0; i < nAnimations; i++)
            {
                CGameObject* pObject = cConversation.GetObject(GetParent(), pAnimations[i].m_nIndex, FALSE);
                if (pObject && pObject->AsCCreature() && pObject->IsActive())
                {
                    if (pAnimations[i].m_nEmotion != CONVERSATION_EMOTION_NONE && pAnimations[i].m_nEmotion != pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetEmotionalState())
                    {
                        if (pAnimations[i].m_nAnimation == CONVERSATION_EMOTION_NONE)
                        {
                            pObject->AsCCreature()->SetEmotion((ECreatureEmotions)pAnimations[i].m_nEmotion, TRUE, 0.0f);
                        }
                        else
                        {
                            pObject->AsCCreature()->SetEmotion((ECreatureEmotions)pAnimations[i].m_nEmotion, FALSE, 0.0f);
                        }
                    }
                    else if (pAnimations[i].m_nEmotion == CONVERSATION_EMOTION_NONE)
                    {
                        if (pAnimations[i].m_nAnimation == CONVERSATION_EMOTION_NONE)
                        {
                            pObject->AsCCreature()->SetEmotion(CREATURE_EMOTION_NONE, TRUE, 0.0f);
                        }
                        else
                        {
                            pObject->AsCCreature()->SetEmotion(CREATURE_EMOTION_NONE, FALSE, 0.0f);
                        }
                    }
                }
            }
            float fDuration;
            pSpeaker->DisplayFloatingText(lsText, oidListener, nGender, sVoiceOver, FALSE, fDuration, TRUE, !pSpeaker->AsCPlayerCreature(), TRUE, bVisible, TRUE);
            cConversation.RunScript(GetParent(), sScriptEntry);
            cConversation.RunScript(GetParent(), sScript);
            if (pSpeaker->GetCGameObject_AI())
            {
                pSpeaker->GetCGameObject_AI()->m_oidConversationOwner = OBJECT_INVALID;
            }
            g_pExoSound->UnacquireVOSoundBank(&m_pVOSoundBank);
        }
        m_pConversation = pPrevious;
        return TRUE;
    }
    m_pConversation = pPrevious;
    return FALSE;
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

// PC 0x004D9FC0
BOOL CGameObject_AI::SendConversationEntry(unsigned long nEntry, BOOL bOneLiner)
{
    if (m_pConversation == NULL)
    {
        return FALSE;
    }

    if (m_bInConversation > 0 || GetConversationDelay())
    {
        EXOWARNING(!m_bConversationPaused, "Another conversation received while waiting to handle first conversation");
        m_bConversationPaused = TRUE;
        m_nConversationFlags = nEntry;
    }
    else if (!m_pConversation->SendConversationEntry(GetParent(), nEntry, bOneLiner) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(GetParent());
        m_nConversationEntry = 0;
        m_nConversationReply = 0;
        m_nConversationState = -1;
        m_bConversationPaused = FALSE;
        delete m_pConversation;
        m_pConversation = NULL;
    }
    return TRUE;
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

// PC 0x004DA090
BOOL CGameObject_AI::SendConversationReplies()
{
    if (m_pConversation == NULL)
    {
        return FALSE;
    }

    if (m_bInConversation > 0 || GetConversationDelay())
    {
        EXOWARNING(!m_bConversationPaused, "Another conversation response received while waiting to handle first conversation response");
        m_bConversationPaused = TRUE;
        m_nConversationFlags = -1;
    }
    else if (!m_pConversation->SendConversationReplies(GetParent()) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(GetParent());
        m_nConversationEntry = 0;
        m_nConversationReply = 0;
        m_nConversationState = -1;
        m_bConversationPaused = FALSE;
        delete m_pConversation;
        m_pConversation = NULL;
    }
    return TRUE;
}

// PC 0x004DA150
BOOL CGameObject_AI::ReplyConversation(BOOL bPlayer, unsigned long nReply, BOOL bEscape, unsigned long nEntry)
{
    if (m_pConversation == NULL)
    {
        return FALSE;
    }

    if (!m_pConversation->HandleReply(bPlayer, GetParent(), nReply, bEscape, nEntry) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(GetParent());
        m_nConversationEntry = 0;
        m_nConversationReply = 0;
        m_nConversationState = -1;
        m_bConversationPaused = FALSE;
        delete m_pConversation;
        m_pConversation = NULL;
    }
    return TRUE;
}

// PC 0x004DF120
BOOL CGameObject_AI::UpdateConversation()
{
    if (m_oidConversationOwner == OBJECT_INVALID)
    {
        return FALSE;
    }

    if (m_oidConversationOwner != GetParent()->m_oidSelf.m_nId)
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidConversationOwner);
        if (pOwner == NULL)
        {
            StopConversation();
            return FALSE;
        }
        if (pOwner->GetArea() != GetParent()->GetArea())
        {
            StopConversation();
            return FALSE;
        }
        return TRUE;
    }

    if (m_bInConversation > 0 || GetConversationDelay() || !m_bConversationPaused)
    {
        return TRUE;
    }

    m_bConversationPaused = FALSE;
    if (m_nConversationFlags != -1)
    {
        return SendConversationEntry(m_nConversationFlags, FALSE);
    }
    return SendConversationReplies();
}

// PC 0x004DCFB0
BOOL CGameObject_AI::StopConversation()
{
    if (m_pParent->AsCCreature())
    {
        CGameObject* pParent = m_pParent;
        if (pParent->GetCGameObject_AI())
        {
            pParent->GetCGameObject_AI()->SetLockOrientationToObject(OBJECT_INVALID);
        }
    }

    if (m_oidConversationOwner == OBJECT_INVALID)
    {
        return FALSE;
    }
    if (m_oidConversationOwner != m_pParent->m_oidSelf.m_nId)
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidConversationOwner);
        if (pOwner)
        {
            pOwner->AI_RemoveObjectFromConversation(m_pParent->m_oidSelf.m_nId);
            SetConversationOwner(OBJECT_INVALID);
        }
        return TRUE;
    }
    if (m_pConversation == NULL)
    {
        return FALSE;
    }
    m_pConversation->RunEndConversationScript(m_pParent);
    m_nConversationEntry = 0;
    m_nConversationReply = 0;
    m_nConversationState = -1;
    m_bConversationPaused = FALSE;
    m_bInConversation = FALSE;
    delete m_pConversation;
    m_pConversation = NULL;
    return TRUE;
}

// PC 0x004DA1D0
void CGameObject_AI::SetConversationOwner(unsigned long oidOwner)
{
    m_oidConversationOwner = oidOwner;
}

// PC 0x004DD080
BOOL CGameObject_AI::RemoveObjectFromConversation(unsigned long oidObject)
{
    if (m_pConversation && m_pParent->m_oidSelf.m_nId != oidObject)
    {
        if ((!m_pConversation->HasPlayer() && m_pConversation->GetCurrentPlayer() == oidObject) ||
            (m_pConversation->HasPlayer() && !m_pConversation->RemovePlayer(oidObject)))
        {
            return StopConversation();
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x004DD0E0
void CGameObject_AI::DisplayFloatingText(CExoLocString sText, unsigned long oidListener, unsigned char nGender, const CExoString& sSound, BOOL bQueue, float& fDuration, BOOL bShowPanel, BOOL bBark, BOOL bSkippable, BOOL bVisible, BOOL bAutoSkip)
{
    CExoString sVoice;
    fDuration = 0.0f;
    if (!sText.IsEmpty() && bShowPanel)
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_FLOATING_TEXT, 0);
        }
        sText.SetTlkFlags(1);
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT)->SetVisible(bVisible);
        ((CPanelFloatingText*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))->SetText(GetParent()->GetId().GetId(), sText, oidListener, nGender, bBark);
    }
    else if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
    {
        unsigned long oidSpeaker = ((CPanelFloatingText*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker;
        if (oidSpeaker == GetParent()->GetId().GetId())
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
        }
    }
    if (!sText.IsEmpty())
    {
        g_pAppBase->GetCampaign()->StopLastConversationVO(ANIMATION_CONVERSATION_VO);
    }
    sVoice = sText.GetSound(nGender);
    if (sVoice.GetLength() == 0)
    {
        if (!bShowPanel && bSkippable && !sText.IsEmpty())
        {
            fDuration = -FLT_MAX;
        }
        else
        {
            fDuration = CConversation::CalculateTextDuration(sText, oidListener, nGender, 3);
        }
        SetFloatingTextDuration(fDuration);
        if (bQueue)
        {
            GetParent()->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_CONVERSATION);
        }
        return;
    }
    if (GetParent()->AsCCreature() && GetParent()->AsCCreature()->IsActive() && !bShowPanel)
    {
        if (sSound.IsEmpty())
        {
            m_cVoiceCue.SetLip(GetParent()->AsCCreature()->GetId().GetId(), sVoice, FALSE);
        }
        else
        {
            m_cVoiceCue.SetLip(GetParent()->AsCCreature()->GetId().GetId(), sSound, TRUE);
        }
    }
    CObjectId oidOwner(m_oidConversationOwner);
    CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pOwner && pOwner->GetCGameObject_AI())
    {
        int nResult;
        if (bShowPanel && bBark && GetParent()->GetCGameObject_SoundSource())
        {
            BOOL bPlaying = FALSE;
            nResult = GetParent()->GetCGameObject_SoundSource()->PlayVOCue(pOwner->GetVOSoundBank(), &m_cVoiceCue, sVoice, &bPlaying);
            if (!m_cVoiceCue.IsPlaying() && !bPlaying)
            {
                nResult = g_pExoSound->PlayVOCue(pOwner->GetVOSoundBank(), &m_cVoiceCue, sVoice);
            }
        }
        else
        {
            nResult = g_pExoSound->PlayVOCue(pOwner->GetVOSoundBank(), &m_cVoiceCue, sVoice);
        }
        if (m_cVoiceCue.IsPlaying())
        {
            g_pAppBase->GetCampaign()->m_oidLastConversationSpeaker = GetParent()->GetId().GetId();
        }
        if (nResult != VOCUE_RESULT_NOT_FOUND && m_cVoiceCue.IsPlaying())
        {
            fDuration = FLT_MAX;
        }
        else if (!bShowPanel && bSkippable && !sText.IsEmpty())
        {
            fDuration = -FLT_MAX;
        }
        else
        {
            fDuration = CConversation::CalculateTextDuration(sText, oidListener, nGender, 3);
        }
        if (!sSound.IsEmpty() && fDuration == FLT_MAX && bSkippable && bAutoSkip)
        {
            fDuration = -FLT_MAX;
        }
        if (g_pAppBase->GetCampaign()->m_pAnimatedCamera)
        {
            fDuration = 0.0f;
        }
        if (sSound.IsEmpty() && fDuration == FLT_MAX)
        {
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))
            {
                BOOL bShow = bVisible && g_pAppBase->GetGameOptions()->m_nSubtitles < 2;
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT)->SetVisible(bShow);
            }
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
            {
                int nSubtitles = g_pAppBase->GetGameOptions()->m_nSubtitles;
                CPanelConversationReply* pReply = (CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY);
                pReply->m_lbReplies.SetVisible(nSubtitles < 3);
            }
        }
    }
    else
    {
        fDuration = CConversation::CalculateTextDuration(sText, oidListener, nGender, 3);
    }
    SetFloatingTextDuration(fDuration);
}

// PC 0x004DA1E0
void CGameObject_AI::SetFloatingTextDuration(float fDuration)
{
    if (fDuration == FLT_MAX)
    {
        m_nFloatingTextCalendarDay = (unsigned long)-1;
        m_nFloatingTextTimeOfDay = (unsigned long)-1;
    }
    else if (fDuration == -FLT_MAX)
    {
        m_nFloatingTextCalendarDay = (unsigned long)-2;
        m_nFloatingTextTimeOfDay = (unsigned long)-2;
    }
    else
    {
        unsigned long nDurationDays = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(fDuration);
        unsigned long nDurationTime = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(fDuration);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        g_pAppBase->GetWorldTimer()->AddWorldTimes(nCalendarDay, nTimeOfDay, nDurationDays, nDurationTime, &m_nFloatingTextCalendarDay, &m_nFloatingTextTimeOfDay);
    }
}

// PC 0x004DA2B0
void CGameObject_AI::UpdateFloatingTextDuration()
{
    if (m_nFloatingTextCalendarDay == (unsigned long)-1 && m_nFloatingTextTimeOfDay == (unsigned long)-1 && !m_cVoiceCue.m_bPlaying)
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) &&
            ((CPanelFloatingText*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker == m_pParent->m_oidSelf.m_nId)
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
        }
    }
    else
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        if (g_pAppBase->GetWorldTimer()->CompareWorldTimes(nCalendarDay, nTimeOfDay, m_nFloatingTextCalendarDay, m_nFloatingTextTimeOfDay) >= 0)
        {
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) &&
                ((CPanelFloatingText*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker == m_pParent->m_oidSelf.m_nId)
            {
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
            }
        }
    }
}

// PC 0x004DA370
void CGameObject_AI::SetPlayerReplyEmotion(unsigned long nEmotion)
{
    if (m_pConversation)
    {
        m_pConversation->SetPlayerReplyEmotion(nEmotion);
    }
}

// PC 0x004DA380
void CGameObject_AI::SetPlayerReplyAnimation(unsigned long nAnimation)
{
    if (m_pConversation)
    {
        m_pConversation->SetPlayerReplyAnimation(nAnimation);
    }
}

// PC 0x004DA390
void CGameObject_AI::UpdateObjectState(int nOldFaction, int nNewFaction)
{
    if (nOldFaction == nNewFaction)
    {
        return;
    }
    if (m_pParent && m_pParent->AsCCreature() && m_pParent->AsCCreature()->m_nCombatState)
    {
        if (nOldFaction != STANDARD_FACTION_NEUTRAL && nOldFaction >= 0 && nOldFaction <= STANDARD_FACTION_LAST)
        {
            if (nNewFaction == STANDARD_FACTION_NEUTRAL || nNewFaction < 0 || nNewFaction > STANDARD_FACTION_LAST)
            {
                m_pParent->AsCCreature()->ActivateNeutralBehavior();
            }
        }
        else
        {
            m_pParent->AsCCreature()->DeactivateNeutralBehavior();
        }
    }
}
