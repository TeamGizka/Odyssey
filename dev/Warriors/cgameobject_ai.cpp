///////////////////////////////////////////////////////////////////////////////
//  cgameobject_ai.cpp
//
//  The thinking part of a game object: its action queue, its conversations
//  and the text it speaks over its head.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include "cgameobject_ai.h"
#include "cgameobject.h"
#include "cgameobject_inventory.h"
#include "cgameobject_soundsource.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cartplaceable.h"
#include "cconversation.h"
#include "cscriptevent.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "aimaster.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "worldtimer.h"
#include "resgff.h"
#include "../exosound/exosound.h"
#include "../script/script.h"

// The time between two heartbeats of an object, in milliseconds
#define AI_HEARTBEAT_INTERVAL           6000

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

// The drive state of a player who stopped driving
#define PLAYER_DRIVE_STOPPED            2

// The fade of the voice over a conversation stops
#define CONVERSATION_VO_FADE_TIME       331

// A neutral faction: the neutral standard one, or none of the standard ones
static inline BOOL IsNeutralFaction(int nFaction)
{
    return nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST;
}

// PC 0x004DA410
CAIActionNode::~CAIActionNode()
{
    for (int i = 0; i < m_nNumParams; i++)
    {
        if (m_apParam[i] != NULL)
        {
            if (m_anParamType[i] == ACTION_PARAMETER_TYPE_STRING)
            {
                delete (CExoString*)m_apParam[i];
                m_apParam[i] = NULL;
            }
            else if (m_anParamType[i] == ACTION_PARAMETER_TYPE_SCRIPT && g_pAppBase->m_pVirtualMachine)
            {
                g_pAppBase->m_pVirtualMachine->DeleteScriptSituation(m_apParam[i]);
                m_apParam[i] = NULL;
            }
        }
    }
}

// PC 0x004D8FA0
CGameObject_AI::CGameObject_AI()
{
    m_pParent = NULL;
    m_nAILevel = -1;
    m_nFaction = AI_FACTION_UNASSIGNED;
    m_nPriorActivation = 0;
    m_bTerminateAISlice = FALSE;
    m_nStartActionCalendarDay = 0;
    m_nStartActionTimeOfDay = 0;
    m_bLockOrientation = FALSE;
    m_oidDelayedConversation = CObjectId::INVALID_ID;
    m_oidLockOnTarget = CObjectId::INVALID_ID;
    m_pConversation = NULL;
    m_oidConversationOwner = CObjectId::INVALID_ID;
    m_bInConversation = FALSE;
    m_bConversationAutoFace = TRUE;
    m_oidOwnerForCamera = CObjectId::INVALID_ID;
    m_nPlayerReplyAnimation = 0;
    m_nFloatingTextCalendarDay = 0;
    m_nFloatingTextTimeOfDay = 0;
    m_bAIActive = TRUE;
    m_bPlayerVisible = FALSE;
    g_pAppBase->m_pWorldTimer->GetWorldTime(&m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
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
    int bSuccess = TRUE;
    CResStruct cAIStruct;

    // Spread the heartbeats of the objects over the heartbeat interval
    unsigned long nIndex = m_pParent->m_oidSelf.GetIndex();
    unsigned long nStagger = 0;
    for (int i = 1; i < 9; i++)
    {
        nStagger += ((nIndex & 1) * AI_HEARTBEAT_INTERVAL) >> i;
        nIndex >>= 1;
    }
    m_nLastUpdateTimeOfDay += nStagger;
    m_nLastUpdateTimeOfDay += (23 * m_pParent->m_oidSelf.GetIndex()) >> 4;

    if (!pRes->GetStructFromStruct(&cAIStruct, pStruct, "AI"))
    {
        cAIStruct = *pStruct;
    }

    m_nPriorActivation = pRes->ReadFieldDWORD(&cAIStruct, "PriorActivation", bSuccess, 0);
    m_bLockOrientation = pRes->ReadFieldDWORD(&cAIStruct, "DelayedConver", bSuccess, 0);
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
BOOL CGameObject_AI::LoadActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cAction;
    CResStruct cParameter;
    CResStruct cScript;
    CResList lActions;
    CResList lParameters;
    void* pScript = NULL;
    int bSuccess;

    if (pRes->GetList(&lActions, pStruct, "QueuedActions"))
    {
        for (unsigned int nAction = 0; nAction < pRes->GetListCount(&lActions); nAction++)
        {
            if (!pRes->GetListElement(&cAction, &lActions, nAction))
            {
                continue;
            }

            CAIActionNode cNode;
            cNode.m_nActionType = pRes->ReadFieldDWORD(&cAction, "Id", bSuccess, 0);
            cNode.m_nGroupId = (unsigned short)pRes->ReadFieldDWORD(&cAction, "GroupId", bSuccess, 0);
            cNode.m_nNumParams = pRes->ReadFieldWORD(&cAction, "Num Parameters", bSuccess, 0);
            cNode.m_bInterruptable = pRes->ReadFieldBYTE(&cAction, "Inturruptable", bSuccess, 0);
            if (cNode.m_nNumParams == 0)
            {
                continue;
            }

            pRes->GetList(&lParameters, &cAction, "ParameterList");
            for (unsigned int i = 0; i < cNode.m_nNumParams; i++)
            {
                pRes->GetListElement(&cParameter, &lParameters, i);
                cNode.m_anParamType[i] = pRes->ReadFieldDWORD(&cParameter, "ParameterType", bSuccess, 0);
                switch (cNode.m_anParamType[i])
                {
                case ACTION_PARAMETER_TYPE_INT:
                    {
                        int* pInt = new int;
                        *pInt = pRes->ReadFieldINT(&cParameter, "ParameterValue", bSuccess, 0);
                        cNode.m_apParam[i] = pInt;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_FLOAT:
                    {
                        float* pFloat = new float;
                        *pFloat = pRes->ReadFieldFLOAT(&cParameter, "ParameterValue", bSuccess, 0.0f);
                        cNode.m_apParam[i] = pFloat;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_DWORD:
                    {
                        CObjectId* pObject = new CObjectId;
                        pObject->m_nId = pRes->ReadFieldDWORD(&cParameter, "ParameterValue", bSuccess, 0);
                        cNode.m_apParam[i] = pObject;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_STRING:
                    {
                        CExoString* pString = new CExoString;
                        *pString = pRes->ReadFieldCExoString(&cParameter, "ParameterValue", bSuccess, CExoString(""));
                        cNode.m_apParam[i] = pString;
                    }
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    bSuccess = pRes->GetStructFromStruct(&cScript, &cParameter, "ParameterValue");
                    g_pAppBase->m_pVirtualMachine->LoadScriptSituation_Internal((CVirtualMachineScript**)&pScript, pRes, &cScript);
                    cNode.m_apParam[i] = pScript;
                    break;
                }
            }

            AddAction(cNode.m_nActionType, cNode.m_nGroupId,
                cNode.m_anParamType[0], cNode.m_apParam[0], cNode.m_anParamType[1], cNode.m_apParam[1],
                cNode.m_anParamType[2], cNode.m_apParam[2], cNode.m_anParamType[3], cNode.m_apParam[3],
                cNode.m_anParamType[4], cNode.m_apParam[4], cNode.m_anParamType[5], cNode.m_apParam[5],
                cNode.m_anParamType[6], cNode.m_apParam[6], cNode.m_anParamType[7], cNode.m_apParam[7],
                cNode.m_anParamType[8], cNode.m_apParam[8]);

            // The queued action holds copies now; the script situation went to it whole
            for (unsigned int j = 0; j < cNode.m_nNumParams; j++)
            {
                switch (cNode.m_anParamType[j])
                {
                case ACTION_PARAMETER_TYPE_INT:
                case ACTION_PARAMETER_TYPE_FLOAT:
                case ACTION_PARAMETER_TYPE_DWORD:
                    delete cNode.m_apParam[j];
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    cNode.m_apParam[j] = NULL;
                    break;
                }
            }
        }
    }
    return TRUE;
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

    pNode->m_nActionType = nActionType;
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
        pNode->m_nGroupId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        pNode->m_nGroupId = m_nCurrentGroupId;
    }
    else
    {
        pNode->m_nGroupId = nNewGroupId;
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

// PC 0x004D90A0
BOOL CGameObject_AI::SaveActionQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cAction;
    CResStruct cParameter;
    CResStruct cScript;
    CResList lActions;
    CResList lParameters;

    pRes->AddList(&lActions, pStruct, "QueuedActions");
    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    while (pPos != NULL)
    {
        CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.GetAtPos(pPos);
        pRes->AddListElement(&cAction, &lActions, 0);
        if (pNode->m_nActionType != 0)
        {
            pRes->WriteFieldDWORD(&cAction, pNode->m_nActionType, "Id");
        }
        if (pNode->m_nGroupId != 0)
        {
            pRes->WriteFieldDWORD(&cAction, pNode->m_nGroupId, "GroupId");
        }
        if (pNode->m_nNumParams != 0)
        {
            pRes->WriteFieldWORD(&cAction, pNode->m_nNumParams, "Num Parameters");
        }
        unsigned char bInterruptable = (unsigned char)pNode->m_bInterruptable;
        if (bInterruptable)
        {
            pRes->WriteFieldBYTE(&cAction, bInterruptable, "Inturruptable");
        }

        if (pNode->m_nNumParams != 0)
        {
            pRes->AddList(&lParameters, &cAction, "ParameterList");
            for (unsigned int i = 0; i < pNode->m_nNumParams; i++)
            {
                pRes->AddListElement(&cParameter, &lParameters, 0);
                if (pNode->m_anParamType[i] != 0)
                {
                    pRes->WriteFieldDWORD(&cParameter, pNode->m_anParamType[i], "ParameterType");
                }
                switch (pNode->m_anParamType[i])
                {
                case ACTION_PARAMETER_TYPE_INT:
                    if ((int)pNode->m_apParam[i] != 0)
                    {
                        pRes->WriteFieldINT(&cParameter, (int)pNode->m_apParam[i], "ParameterValue");
                    }
                    break;
                case ACTION_PARAMETER_TYPE_FLOAT:
                    if (*(float*)&pNode->m_apParam[i] != 0.0f)
                    {
                        pRes->WriteFieldFLOAT(&cParameter, *(float*)&pNode->m_apParam[i], "ParameterValue");
                    }
                    break;
                case ACTION_PARAMETER_TYPE_DWORD:
                    if ((unsigned long)pNode->m_apParam[i] != 0)
                    {
                        pRes->WriteFieldDWORD(&cParameter, (unsigned long)pNode->m_apParam[i], "ParameterValue");
                    }
                    break;
                case ACTION_PARAMETER_TYPE_STRING:
                    if (!(*(CExoString*)pNode->m_apParam[i] == CExoString("")))
                    {
                        pRes->WriteFieldCExoString(&cParameter, *(CExoString*)pNode->m_apParam[i], "ParameterValue");
                    }
                    break;
                case ACTION_PARAMETER_TYPE_SCRIPT:
                    pRes->AddStructToStruct(&cScript, &cParameter, "ParameterValue", 0);
                    g_pAppBase->m_pVirtualMachine->SaveScriptSituation_Internal((CVirtualMachineScript*)pNode->m_apParam[i], pRes, &cScript);
                    break;
                }
            }
        }
        m_lActionQueue.GetNext(pPos);
    }
    return TRUE;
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
    if (m_bLockOrientation)
    {
        pRes->WriteFieldDWORD(&cAIStruct, m_bLockOrientation, "DelayedConver");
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

// PC 0x004D94B0
void CGameObject_AI::AddActionNodeParameter(CAIActionNode* pNode, unsigned long nParameter, unsigned long nParamType, void* pParameter)
{
    pNode->m_nNumParams = (unsigned short)(nParameter + 1);
    if (nParameter >= CAIActionNode::MAX_ACTION_PARAMETERS)
    {
        return;
    }

    pNode->m_anParamType[nParameter] = nParamType;
    if (nParamType == ACTION_PARAMETER_TYPE_INT)
    {
        pNode->m_apParam[nParameter] = (void*)*(int*)pParameter;
    }
    if (nParamType == ACTION_PARAMETER_TYPE_FLOAT)
    {
        *(float*)&pNode->m_apParam[nParameter] = *(float*)pParameter;
    }
    if (nParamType == ACTION_PARAMETER_TYPE_STRING)
    {
        CExoString* pString = new CExoString;
        pNode->m_apParam[nParameter] = pString;
        *pString = *(CExoString*)pParameter;
    }
    if (nParamType == ACTION_PARAMETER_TYPE_DWORD)
    {
        pNode->m_apParam[nParameter] = (void*)*(unsigned long*)pParameter;
    }
    if (nParamType == ACTION_PARAMETER_TYPE_SCRIPT)
    {
        pNode->m_apParam[nParameter] = pParameter;
    }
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

    pNode->m_nActionType = nActionType;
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
        pNode->m_nGroupId = nNewGroupId;
    }
    else if (nGroupId == ACTION_GROUP_LAST)
    {
        pNode->m_nGroupId = m_nCurrentGroupId;
    }
    else
    {
        pNode->m_nGroupId = nNewGroupId;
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

// PC 0x004D95A0
int CGameObject_AI::GetCurrentActionId()
{
    int nActionId = 0;
    if (m_lActionQueue.GetHeadPos() != NULL)
    {
        nActionId = ((CAIActionNode*)m_lActionQueue.GetHead())->m_nActionType;
    }
    return nActionId;
}

// TODO 0x004DF450 CGameObject_AI::RunActions

// TODO 0x004DAAE0 CGameObject_AI::AIActionCloseDoor

// PC 0x004D96F0
unsigned long CGameObject_AI::AIActionDoCommand(CAIActionNode* pNode)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
    if (m_pParent->GetDead() == TRUE)
    {
        return CGameObject::ACTION_FAILED;
    }

    pVirtualMachine->RunScriptSituation((CVirtualMachineScript*)pNode->m_apParam[0], m_pParent->m_oidSelf.m_nId, 1);
    pNode->m_apParam[0] = NULL;
    return CGameObject::ACTION_COMPLETE;
}

// PC 0x004D95C0
void CGameObject_AI::SetLockOrientationToObject(unsigned long oidTarget)
{
    CGameObject* pTarget;
    if (oidTarget != CObjectId::INVALID_ID && oidTarget != m_pParent->m_oidSelf.m_nId &&
        (pTarget = g_pAppBase->m_pCampaign->GetGameObject(oidTarget)) != NULL &&
        pTarget->IsActive() && m_pParent->AsCCreature() && pTarget->GetPositional())
    {
        if (!m_pParent->AsCCreature()->LookAt(oidTarget, 1000.0f, FALSE))
        {
            Vector vDirection = pTarget->GetCGameObject_Positional()->GetPosition() - m_pParent->GetCGameObject_Positional()->GetPosition();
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

// TODO 0x004DAE40 CGameObject_AI::AIActionGiveItem

// TODO 0x004DDC30 CGameObject_AI::AIActionInteractObject

// TODO 0x004DB360 CGameObject_AI::AIActionLock

// TODO 0x004DBAE0 CGameObject_AI::AIActionOpenDoor

// TODO 0x004DC0C0 CGameObject_AI::AIActionOpenLock

// PC 0x004D9750
unsigned long CGameObject_AI::AIActionPauseConversation(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return CGameObject::ACTION_FAILED;
    }

    int nPauses = (int)pNode->m_apParam[0];
    if (m_oidConversationOwner.m_nId == m_pParent->m_oidSelf.m_nId)
    {
        m_bInConversation = nPauses <= 0 ? 0 : nPauses;
        return CGameObject::ACTION_COMPLETE;
    }

    CGameObject* pOwner = g_pAppBase->m_pCampaign->GetGameObject(m_oidConversationOwner);
    if (pOwner)
    {
        pOwner->SetConversationResumeCount(nPauses);
    }
    return CGameObject::ACTION_COMPLETE;
}

// TODO 0x004DC880 CGameObject_AI::AIActionPlayAnimation

// PC 0x004D97E0
unsigned long CGameObject_AI::AIActionPlaySound(CAIActionNode* pNode)
{
    CExoString sSound;
    if (pNode->m_apParam[0] != NULL)
    {
        sSound = *(CExoString*)pNode->m_apParam[0];
        if (pNode->m_nNumParams == 1)
        {
            g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
            return CGameObject::ACTION_COMPLETE;
        }
        if (pNode->m_nNumParams == 2 && pNode->m_apParam[1] != NULL)
        {
            CGameObject* pObject = g_pAppBase->m_pCampaign->GetGameObject((unsigned long)pNode->m_apParam[1]);
            if (pObject->GetSoundSource())
            {
                pObject->SoundSource_PlayOneShotCue(sSound, (unsigned long)-1);
            }
            return CGameObject::ACTION_COMPLETE;
        }
        if (pNode->m_nNumParams == 4 && pNode->m_apParam[1] != NULL && pNode->m_apParam[2] != NULL && pNode->m_apParam[3] != NULL)
        {
            Vector vPosition(*(float*)&pNode->m_apParam[1], *(float*)&pNode->m_apParam[2], *(float*)&pNode->m_apParam[3]);
            g_pExoSound->Play3DOneShotCue(sSound, vPosition, (unsigned long)-1);
            return CGameObject::ACTION_COMPLETE;
        }
    }
    return CGameObject::ACTION_FAILED;
}

// PC 0x004D9910
unsigned long CGameObject_AI::AIActionResumeConversation(CAIActionNode* pNode)
{
    if (m_pParent->GetDead() == TRUE)
    {
        SetLockOrientationToObject(CObjectId::INVALID_ID);
        return CGameObject::ACTION_FAILED;
    }

    int nResumes = (int)pNode->m_apParam[0];
    if (m_oidConversationOwner.m_nId != m_pParent->m_oidSelf.m_nId)
    {
        CGameObject* pOwner = g_pAppBase->m_pCampaign->GetGameObject(m_oidConversationOwner);
        if (pOwner)
        {
            pOwner->AI_ResumeConversation(nResumes);
        }
    }
    else if (nResumes > 0)
    {
        m_bInConversation -= nResumes > m_bInConversation ? m_bInConversation : nResumes;
        return CGameObject::ACTION_COMPLETE;
    }
    return CGameObject::ACTION_COMPLETE;
}

// PC 0x004DE150
unsigned long CGameObject_AI::AIActionSpeakStrRef(CAIActionNode* pNode)
{
    CExoLocString lsText;
    lsText.m_dwStringRef = (unsigned long)pNode->m_apParam[0];
    lsText.m_sString = "";
    lsText.m_nTlkFlags = 0;

    CGameObject* pPlayer = g_pAppBase->m_pCampaign->GetGameObject(g_pAppBase->m_pCampaign->GetPlayerCreature()->m_oidSelf);
    if (pPlayer)
    {
        float fDuration;
        DisplayFloatingText(lsText, pPlayer->m_oidSelf.m_nId, pPlayer->GetGender(), CExoString(""), FALSE, fDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
    }
    return CGameObject::ACTION_COMPLETE;
}

// TODO 0x004DE260 CGameObject_AI::AIActionStartConversation

// PC 0x004D99A0
unsigned long CGameObject_AI::AIActionTakeItem(CAIActionNode* pNode)
{
    CExoString sItem;
    if (pNode->m_nNumParams < 2)
    {
        VM_DEBUG_PRINTF("Take Item failed\n");
        return CGameObject::ACTION_FAILED;
    }

    sItem = *(CExoString*)pNode->m_apParam[0];
    CGameObject* pFrom = g_pAppBase->m_pCampaign->GetGameObject((unsigned long)pNode->m_apParam[1]);
    if (pFrom == NULL)
    {
        return CGameObject::ACTION_FAILED;
    }

    unsigned short nItemId = CGameObject_Inventory::GetItemId(sItem);
    pFrom->GetCGameObject_Inventory()->RemoveItem(nItemId, 1);
    m_pParent->GetCGameObject_Inventory()->AddItem(nItemId, 1, FALSE);
    return CGameObject::ACTION_COMPLETE;
}

// PC 0x004D9AB0
unsigned long CGameObject_AI::AIActionWait(CAIActionNode* pNode)
{
    if (m_pParent->GetDead())
    {
        return CGameObject::ACTION_FAILED;
    }

    int nSemaphores = (int)pNode->m_apParam[1];
    unsigned long nWait = (unsigned long)(*(float*)&pNode->m_apParam[0] * 1000.0f);
    if (nSemaphores > 0)
    {
        m_nPlayerReplyAnimation = nSemaphores;
        pNode->m_apParam[1] = NULL;
    }

    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;
    g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->m_pWorldTimer->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nStartActionCalendarDay, m_nStartActionTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (m_nPlayerReplyAnimation > 0 && nElapsedTime < nWait)
    {
        return CGameObject::ACTION_IN_PROGRESS;
    }

    m_nPlayerReplyAnimation = 0;
    return CGameObject::ACTION_COMPLETE;
}

// PC 0x004DA860
BOOL CGameObject_AI::ClearAction(CAIActionNode* pNode, int bForceClear)
{
    if (!pNode->m_bInterruptable)
    {
        return FALSE;
    }

    switch (pNode->m_nActionType)
    {
    case ACTION_MOVETOPOINT:
        if (m_pParent->AsCCreature())
        {
            g_pAppBase->m_pCampaign->m_pPathEngine->ResetCreatureCosts();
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
            m_pParent->AsCCreature()->SetOrientation(m_pParent->AsCCreature()->m_cPositional.m_vOrientation, TRUE, FALSE, 360.0f);
        }
        break;
    case ACTION_DRIVE:
        if (m_pParent->AsCPlayerCreature())
        {
            m_pParent->AsCPlayerCreature()->m_nDriveState = PLAYER_DRIVE_STOPPED;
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

// PC 0x004DDB70
BOOL CGameObject_AI::CancelAction(unsigned short nGroupId)
{
    CAIActionNode* pNode = (CAIActionNode*)m_lActionQueue.GetHead();
    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    BOOL bCancelled = FALSE;

    while (pNode != NULL)
    {
        if (pNode->m_nGroupId == nGroupId)
        {
            CExoLinkedListNode* pCurrent = pPos;
            pNode = (CAIActionNode*)m_lActionQueue.GetNext(pPos);
            CAIActionNode* pCancel = (CAIActionNode*)m_lActionQueue.GetAtPos(pCurrent);
            if (ClearAction(pCancel, pCancel == m_lActionQueue.GetHead()) == TRUE)
            {
                CAIActionNode* pRemoved = (CAIActionNode*)m_lActionQueue.Remove(pCurrent);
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

// PC 0x004DAA30
void CGameObject_AI::ClearAllActions()
{
    if (m_bAIActive == TRUE)
    {
        VM_DEBUG_PRINTF("ClearAllActions %s\n", m_pParent->m_sTag.CStr());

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

// PC 0x004DFC20
BOOL CGameObject_AI::AIUpdate()
{
    CAIMaster* pAIMaster = g_pAppBase->m_pAIMaster;
    CExoString sScript;

    unsigned __int64 nStartTime = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nElapsedDays;
    unsigned long nElapsed;
    g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->m_pWorldTimer->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay, &nElapsedDays, &nElapsed);
    m_fAIUpdateTime = (unsigned long)(__int64)((double)nElapsed * m_fTimeFactor);

    UpdateFloatingTextDuration();

    // Tell a creature when the player comes into and goes out of its sight
    if (!m_pParent->GetDead() && m_pParent->AsCCreature() && !m_pParent->AsCPlayerCreature())
    {
        CPlayerCreature* pPlayer = g_pAppBase->m_pCampaign->GetPlayerCreature();
        if (m_pParent->GetArea() && m_pParent->GetArea() == pPlayer->GetArea())
        {
            if (m_pParent->GetArea()->ClearLineOfSight(m_pParent->GetCGameObject_Positional()->GetPosition(), pPlayer->GetCGameObject_Positional()->GetPosition(), NULL) &&
                !m_pParent->AsCCreature()->m_cAI.m_bPlayerVisible)
            {
                m_pParent->AsCCreature()->m_cAI.m_bPlayerVisible = TRUE;
                CScriptEvent* pScriptEvent = new CScriptEvent();
                pScriptEvent->m_nType = SCRIPTEVENT_TYPE_PLAYERVISIBLE;
                pAIMaster->AddEventDeltaTime(0, 0, CObjectId(), m_pParent->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, CAIVariantData(pScriptEvent));
            }
        }
        else if (m_pParent->AsCCreature()->m_cAI.m_bPlayerVisible)
        {
            m_pParent->AsCCreature()->m_cAI.m_bPlayerVisible = FALSE;
            CScriptEvent* pScriptEvent = new CScriptEvent();
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_PLAYERNOTVISIBLE;
            pAIMaster->AddEventDeltaTime(0, 0, CObjectId(), m_pParent->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, CAIVariantData(pScriptEvent));
        }
    }

    m_pParent->AIUpdate();

    if (!m_pParent->m_oidSelf.GetDeleted())
    {
        if (nElapsed >= AI_HEARTBEAT_INTERVAL)
        {
            if (!m_pParent->GetDead())
            {
                sScript = GetHeartbeatScriptName();
                if (sScript.CStr() && sScript.CStr()[0])
                {
                    g_pAppBase->m_pVirtualMachine->RunScript(&sScript, m_pParent->m_oidSelf.m_nId, 1);
                }
            }
            g_pAppBase->m_pWorldTimer->AddWorldTimes(0, AI_HEARTBEAT_INTERVAL * (nElapsed / AI_HEARTBEAT_INTERVAL), m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay, &m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
        }
        RunActions(nCalendarDay, nTimeOfDay, nStartTime);
    }
    return FALSE;
}

// PC 0x004DA2B0
void CGameObject_AI::UpdateFloatingTextDuration()
{
    if (m_nFloatingTextCalendarDay == (unsigned long)-1 && m_nFloatingTextTimeOfDay == (unsigned long)-1 && !m_cVoiceCue.m_bPlaying)
    {
    }
    else
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        if (g_pAppBase->m_pWorldTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, m_nFloatingTextCalendarDay, m_nFloatingTextTimeOfDay) < 0)
        {
            return;
        }
    }

    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT) &&
        ((CPanelFloatingText*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker == m_pParent->m_oidSelf.m_nId)
    {
        g_pAppBase->m_pGuiManager->DeletePanel(PANEL_FLOATING_TEXT);
    }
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

    if (m_oidConversationOwner.m_nId != OBJECT_INVALID)
    {
        if (m_oidConversationOwner.m_nId == m_pParent->m_oidSelf.m_nId)
        {
            if (m_pConversation)
            {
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
        }
        else
        {
            CGameObject* pOwner = g_pAppBase->m_pCampaign->GetGameObject(m_oidConversationOwner);
            if (pOwner)
            {
                pOwner->AI_RemoveObjectFromConversation(m_pParent->m_oidSelf.m_nId);
                m_oidConversationOwner = OBJECT_INVALID;
                return TRUE;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO 0x004DD0E0 CGameObject_AI::DisplayFloatingText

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

// PC 0x004D9BA0
void CGameObject_AI::ActivateAI()
{
    g_pAppBase->m_pAIMaster->AddObject(m_pParent, m_nAILevel);

    CScriptEvent* pScriptEvent = new CScriptEvent();
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ACTIVATED;
    g_pAppBase->m_pAIMaster->AddEventDeltaTime(0, 0, CObjectId(), m_pParent->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, CAIVariantData(pScriptEvent));
}

// PC 0x004DEBA0
void CGameObject_AI::DeactivateAI()
{
    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT) &&
        ((CPanelFloatingText*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))->m_oidSpeaker == m_pParent->m_oidSelf.m_nId)
    {
        g_pAppBase->m_pGuiManager->DeletePanel(PANEL_FLOATING_TEXT);
    }

    StopConversation();
    g_pAppBase->m_pAIMaster->RemoveObject(m_pParent);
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
        unsigned long nDelayDays = g_pAppBase->m_pWorldTimer->GetCalendarDayFromSeconds(fDelay);
        unsigned long nDelayTime = g_pAppBase->m_pWorldTimer->GetTimeOfDayFromSeconds(fDelay);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        g_pAppBase->m_pWorldTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nDelayDays, nDelayTime + 1, (unsigned long*)&m_nConversationEntry, (unsigned long*)&m_nConversationReply);
    }
}

// PC 0x004D9E50
BOOL CGameObject_AI::GetConversationDelay()
{
    CGameObject* pSpeaker = g_pAppBase->m_pCampaign->GetGameObject((unsigned long)m_nConversationState);
    if (g_pAppBase->m_pCampaign->m_bSkipConversationDelay || (pSpeaker && pSpeaker->GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED)))
    {
        return FALSE;
    }

    if ((unsigned long)m_nConversationEntry != CONVERSATION_DELAY_UNTIL_VO || (unsigned long)m_nConversationReply != CONVERSATION_DELAY_UNTIL_VO)
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        return g_pAppBase->m_pWorldTimer->CompareWorldTimes(nCalendarDay, nTimeOfDay, m_nConversationEntry, m_nConversationReply) < 0;
    }

    if (pSpeaker == NULL || pSpeaker->GetCGameObject_AI() == NULL)
    {
        return FALSE;
    }

    BOOL bPlaying = pSpeaker->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    if (!bPlaying)
    {
        g_pAppBase->m_pCampaign->StopLastConversationVO(CONVERSATION_VO_FADE_TIME);
    }
    return bPlaying;
}

// PC 0x004D9F50
BOOL CGameObject_AI::GetConversationAlienVOSkip()
{
    CGameObject* pSpeaker;
    if ((unsigned long)m_nConversationEntry == CONVERSATION_DELAY_SKIP_VO && (unsigned long)m_nConversationReply == CONVERSATION_DELAY_SKIP_VO &&
        (pSpeaker = g_pAppBase->m_pCampaign->GetGameObject((unsigned long)m_nConversationState)) != NULL &&
        pSpeaker->GetCGameObject_AI())
    {
        return !pSpeaker->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    }
    return FALSE;
}

// TODO 0x004DCC20 CGameObject_AI::StartConversation

// PC 0x004DA1D0
void CGameObject_AI::SetConversationOwner(unsigned long oidOwner)
{
    m_oidConversationOwner = oidOwner;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
BOOL CGameObject_AI::SendConversationEntry(unsigned long nEntry, int bOneLiner)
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
    else if (!m_pConversation->SendConversationEntry(m_pParent, nEntry, bOneLiner) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(m_pParent);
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
    else if (!m_pConversation->SendConversationReplies(m_pParent) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(m_pParent);
        m_nConversationEntry = 0;
        m_nConversationReply = 0;
        m_nConversationState = -1;
        m_bConversationPaused = FALSE;
        delete m_pConversation;
        m_pConversation = NULL;
    }
    return TRUE;
}

// TODO 0x004DEC10 CGameObject_AI::RunConversationOneLiner

// PC 0x004DA150
BOOL CGameObject_AI::ReplyConversation(int nReply, unsigned long oidSpeaker, int bForce, unsigned long nFlags)
{
    if (m_pConversation == NULL)
    {
        return FALSE;
    }

    if (!m_pConversation->HandleReply(nReply, m_pParent, oidSpeaker, bForce, nFlags) && m_pConversation)
    {
        m_pConversation->RunEndConversationScript(m_pParent);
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
    if (m_oidConversationOwner.m_nId == OBJECT_INVALID)
    {
        return FALSE;
    }

    if (m_oidConversationOwner.m_nId != m_pParent->m_oidSelf.m_nId)
    {
        CGameObject* pOwner = g_pAppBase->m_pCampaign->GetGameObject(m_oidConversationOwner.m_nId);
        if (pOwner && m_pParent->GetArea() == pOwner->GetArea())
        {
            return TRUE;
        }
        StopConversation();
        return FALSE;
    }

    if (m_bInConversation > 0 || GetConversationDelay() || !m_bConversationPaused)
    {
        return TRUE;
    }

    m_bConversationPaused = FALSE;
    if (m_nConversationFlags == -1)
    {
        return SendConversationReplies();
    }
    return SendConversationEntry(m_nConversationFlags, FALSE);
}

// PC 0x004DD080
BOOL CGameObject_AI::RemoveObjectFromConversation(unsigned long oidObject)
{
    if (m_pConversation == NULL || m_pParent->m_oidSelf.m_nId == oidObject)
    {
        return FALSE;
    }

    if (m_pConversation->m_oidPlayer == OBJECT_INVALID)
    {
        if (oidObject != OBJECT_INVALID)
        {
            return TRUE;
        }
    }
    else if (m_pConversation->RemovePlayer(oidObject))
    {
        return TRUE;
    }
    return StopConversation();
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
        unsigned long nDurationDays = g_pAppBase->m_pWorldTimer->GetCalendarDayFromSeconds(fDuration);
        unsigned long nDurationTime = g_pAppBase->m_pWorldTimer->GetTimeOfDayFromSeconds(fDuration);
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        g_pAppBase->m_pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        g_pAppBase->m_pWorldTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nDurationDays, nDurationTime, &m_nFloatingTextCalendarDay, &m_nFloatingTextTimeOfDay);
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
        if (IsNeutralFaction(nOldFaction))
        {
            m_pParent->AsCCreature()->DeactivateNeutralBehavior();
        }
        else if (IsNeutralFaction(nNewFaction))
        {
            m_pParent->AsCCreature()->ActivateNeutralBehavior();
        }
    }
}
