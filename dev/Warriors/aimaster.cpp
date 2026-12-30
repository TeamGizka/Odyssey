///////////////////////////////////////////////////////////////////////////////
//  aimaster.cpp
//
//  The AI master: the AI lists of the game objects, the event queue and the
//  time slices of the AI updates.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "resgff.h"
#include "aimaster.h"
#include "cgameobject.h"
#include "cgameobject_ai.h"
#include "cgameeffect.h"
#include "scriptevent.h"
#include "cforcedaction.h"
#include "CCreature.h"
#include "ceffectlisthandler.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "worldtimer.h"
#include "../script/script.h"

const unsigned __int64 CAIMaster::AI_UPDATE_TIME_HI_RES = 10000;
const unsigned long CAIMaster::EVENT_TIMED_EVENT = 0;
const unsigned long CAIMaster::EVENT_SIGNAL_EVENT = 1;
const unsigned long CAIMaster::EVENT_FORCED_ACTION = 2;
const unsigned long CAIMaster::EVENT_DESTROY_OBJECT = 3;
const unsigned long CAIMaster::EVENT_REMOVE_EFFECT = 4;
const unsigned long CAIMaster::EVENT_SPAWN_BODY_BAG = 5;
const unsigned long CAIMaster::EVENT_CLOSE_OBJECT = 6;
const unsigned long CAIMaster::EVENT_OPEN_OBJECT = 7;

// The script event that a click on a dead creature sends, and how long the
// next one is ignored (in milliseconds)
#define SCRIPTEVENT_TYPE_CLICKED_DEAD       30
#define SCRIPTEVENT_TYPE_CONVERSATION_END   44
#define ONCLICKDEAD_DELAY                   500

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004017C0
BOOL CAIList::RemoveObject(const CObjectId& oidObject)
{
    if (Contains(oidObject))
    {
        int nIndex = IndexOf(oidObject);
        if (nIndex != -1)
        {
            DelIndex(nIndex);
        }
    }
    return TRUE;
}

// PC 0x00401A60
BOOL CAIList::AddObject(const CObjectId& oidObject)
{
    AddUnique(oidObject);
    return TRUE;
}

// PC 0x00401840
CGameObject* CAIList::GetNextObject()
{
    if (num == 0)
    {
        return NULL;
    }

    m_nPosition++;
    if (m_nPosition >= num)
    {
        m_nPosition = 0;
    }

    CObjectId oidObject = (*this)[m_nPosition];
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject && pObject->GetIsObjectValid() == TRUE)
    {
        return pObject;
    }
    return NULL;
}

// PC 0x00401AA0
CAIMaster::CAIMaster()
{
    m_pEffectHandler = new CEffectListHandler;
    m_pEffectHandler->InitializeEffects();
    m_nOnClickDeadCalendarDay = 0;
    m_nOnClickDeadTimeOfDay = 0;
    m_nLastActionId = -1;
}

// PC 0x004018D0
CAIMaster::~CAIMaster()
{
    if (m_pEffectHandler)
    {
        delete m_pEffectHandler;
        m_pEffectHandler = NULL;
    }
}

// PC 0x00401130
void CAIMaster::SetOnClickDeadTime(unsigned long nTime)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetWorldTimer()->AddWorldTimes(0, nTime, nCalendarDay, nTimeOfDay, &m_nOnClickDeadCalendarDay, &m_nOnClickDeadTimeOfDay);
}

// PC 0x004026A0
void CAIMaster::UpdateState()
{
    unsigned long nCurrentCalendarDay;
    unsigned long nCurrentTimeOfDay;
    unsigned __int64 nRemaining = AI_UPDATE_TIME_HI_RES;
    int nLevel = AIMASTER_NUM_LISTS - 1;

    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCurrentCalendarDay, &nCurrentTimeOfDay);

    while (nLevel >= 0)
    {
        CGameObject* pFirst = NULL;
        unsigned __int64 nSlice;
        if (nLevel > 0)
        {
            nSlice = 60 * nRemaining / 100;
        }
        else
        {
            nSlice = nRemaining;
        }

        unsigned __int64 nStart = GetHighResolutionTimer();
        unsigned __int64 nNow = nStart;
        BOOL bFirst = TRUE;
        BOOL bDone = FALSE;

        do
        {
            while (EventPending(nCurrentCalendarDay, nCurrentTimeOfDay))
            {
                unsigned long nCalendarDay;
                unsigned long nTimeOfDay;
                CObjectId oidObject;
                CObjectId oidCaller;
                unsigned long nEventId;
                CAIVariantData cData;

                if (GetPendingEvent(&nCalendarDay, &nTimeOfDay, &oidCaller, &oidObject, &nEventId, &cData) == TRUE)
                {
                    CGameObject* pTarget;
                    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pTarget) == CObjectStorage::RC_SUCCESS)
                    {
                        CGameObject* pObject = pTarget;
                        if (pObject->GetIsObjectValid())
                        {
                            CScriptEvent* pEvent = cData.GetAsCScriptEvent();
                            if (nEventId == EVENT_SIGNAL_EVENT && pEvent && pEvent->m_nType == SCRIPTEVENT_TYPE_CLICKED_DEAD)
                            {
                                if (g_pAppBase->GetWorldTimer()->CompareWorldTimes(nCurrentCalendarDay, nCurrentTimeOfDay, m_nOnClickDeadCalendarDay, m_nOnClickDeadTimeOfDay) >= 0)
                                {
                                    SetOnClickDeadTime(ONCLICKDEAD_DELAY);
                                    pObject->EventHandler(nEventId, oidCaller, cData, nCalendarDay, nTimeOfDay);
                                    cData.SetNull();
                                }
                            }
                            else
                            {
                                pObject->EventHandler(nEventId, oidCaller, cData, nCalendarDay, nTimeOfDay);
                                cData.SetNull();
                            }
                        }
                    }
                    cData.Free();
                }
            }

            if (nNow - nStart <= nSlice)
            {
                CGameObject* pObject = m_aAILists[nLevel].GetNextObject();
                if (bFirst == TRUE)
                {
                    pFirst = pObject;
                }

                GetHighResolutionTimer();
                if (pObject && (pObject != pFirst || bFirst == TRUE))
                {
                    if (pObject->GetCGameObject_AI())
                    {
                        pObject->GetCGameObject_AI()->AIUpdate();
                    }
                    if (pObject->GetCGameObject_AI())
                    {
                        pObject->GetCGameObject_AI()->UpdateConversation();
                    }
                }
                else
                {
                    bDone = TRUE;
                }

                bFirst = FALSE;
                nNow = GetHighResolutionTimer();
            }
        }
        while (!EventPending(nCurrentCalendarDay, nCurrentTimeOfDay) && !bDone && nNow - nStart <= nSlice);

        if (nNow - nStart < nSlice)
        {
            nRemaining -= nNow - nStart;
        }
        else
        {
            nRemaining -= nSlice;
        }

        nLevel--;
    }
}

// Not in the PC executable: nothing outside this file calls it
BOOL CAIMaster::EventPending(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    if (m_lEvents.GetHeadPos() == NULL)
    {
        return FALSE;
    }

    CAIEventNode* pNode = (CAIEventNode*)m_lEvents.GetHead();
    if (g_pAppBase->GetWorldTimer()->CompareWorldTimes(pNode->m_nCalendarDay, pNode->m_nTimeOfDay, nCalendarDay, nTimeOfDay) == -1)
    {
        return TRUE;
    }

    return FALSE;
}

// Dead code: not in the PC executable
void CAIMaster::ClearEventQueue()
{
    while (m_lEvents.m_pHead != NULL)
    {
        CAIEventNode* pNode = (CAIEventNode*)m_lEvents.RemoveHead();
        ClearDelayedConversation(pNode, pNode->m_cData.GetAsCScriptEvent());
        delete pNode;
    }
}

// PC 0x00401190
void CAIMaster::ClearDelayedConversation(CAIEventNode* pNode, CScriptEvent* pEvent)
{
    if (pNode->m_nEventId == EVENT_SIGNAL_EVENT && pEvent && pEvent->GetType() == SCRIPTEVENT_TYPE_CONVERSATION)
    {
        CGameObject* pCaller = g_pAppBase->GetCampaign()->GetGameObject(pNode->m_oidCaller);
        if (pCaller)
        {
            pCaller->SetHasDelayedConversation(FALSE);
        }

        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(pNode->m_oidObject);
        if (pObject)
        {
            pObject->SetHasDelayedConversation(FALSE);
        }
    }

    if (pNode->m_nEventId == EVENT_SIGNAL_EVENT && pEvent && pEvent->GetType() == SCRIPTEVENT_TYPE_CONVERSATION_END)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(pNode->m_oidObject);
        if (pObject)
        {
            pObject->SetHasDelayedConversation(FALSE);
        }
    }
}

// PC 0x00401B30
BOOL CAIMaster::AddObject(CGameObject* pObject, int nAILevel)
{
    if (nAILevel > AI_LEVEL_VERY_HIGH || nAILevel < 0 || pObject == NULL)
    {
        return FALSE;
    }

    if (pObject->GetAILevel() != -1)
    {
        RemoveObject(pObject);
    }

    BOOL bAdded = m_aAILists[nAILevel].AddObject(pObject->GetId());
    if (bAdded == TRUE)
    {
        pObject->SetAILevel(nAILevel);
    }
    return bAdded;
}

// PC 0x00401940
BOOL CAIMaster::RemoveObject(CGameObject* pObject)
{
    int nAILevel = pObject->GetAILevel();
    if (nAILevel <= AI_LEVEL_VERY_HIGH && nAILevel >= 0)
    {
        return m_aAILists[nAILevel].RemoveObject(pObject->GetId());
    }
    return FALSE;
}

// PC 0x00401BA0
BOOL CAIMaster::SetAILevel(CGameObject* pObject, int nAILevel)
{
    if (pObject->GetAILevel() == nAILevel)
    {
        return TRUE;
    }

    if (nAILevel <= AI_LEVEL_VERY_HIGH && nAILevel >= 0)
    {
        return AddObject(pObject, nAILevel);
    }
    return FALSE;
}

// PC 0x00402B20
BOOL CAIMaster::AddEventDeltaTime(unsigned long nDaysFromNow, unsigned long nTimeFromNow, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nEventCalendarDay;
    unsigned long nEventTimeOfDay;

    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    if (g_pAppBase->GetWorldTimer()->AddWorldTimes(nCalendarDay, nTimeOfDay, nDaysFromNow, nTimeFromNow, &nEventCalendarDay, &nEventTimeOfDay) == 0)
    {
        return AddEventAbsoluteTime(nEventCalendarDay, nEventTimeOfDay, oidCaller, oidObject, nEventId, cData);
    }

    cData.Free();
    return FALSE;
}

// PC 0x004021A0
BOOL CAIMaster::AddEventAbsoluteTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData)
{
    CAIEventNode* pNode = new CAIEventNode;
    pNode->m_nCalendarDay = nCalendarDay;
    pNode->m_nTimeOfDay = nTimeOfDay;
    pNode->m_oidCaller = oidCaller;
    pNode->m_oidObject = oidObject;
    pNode->m_nEventId = nEventId;
    pNode->SetVarData(cData);

    BOOL bInserted = FALSE;
    CExoLinkedListNode* pPos = m_lEvents.GetHeadPos();
    while (pPos != NULL && !bInserted)
    {
        CAIEventNode* pOther = (CAIEventNode*)m_lEvents.GetAtPos(pPos);
        if (g_pAppBase->GetWorldTimer()->CompareWorldTimes(pOther->m_nCalendarDay, pOther->m_nTimeOfDay, nCalendarDay, nTimeOfDay) == 1)
        {
            m_lEvents.AddBefore(pNode, pPos);
            bInserted = TRUE;
        }
        else
        {
            m_lEvents.GetNext(pPos);
        }
    }

    if (!bInserted)
    {
        m_lEvents.AddTail(pNode);
    }
    return TRUE;
}

// PC 0x004022E0
BOOL CAIMaster::GetPendingEvent(unsigned long* pCalendarDay, unsigned long* pTimeOfDay, CObjectId* pCaller, CObjectId* pObject, unsigned long* pEventId, CAIVariantData* pData)
{
    if (m_lEvents.m_pHead == NULL)
    {
        return FALSE;
    }
    CAIEventNode* pNode = (CAIEventNode*)m_lEvents.RemoveHead();
    *pCalendarDay = pNode->m_nCalendarDay;
    *pTimeOfDay = pNode->m_nTimeOfDay;
    *pCaller = pNode->m_oidCaller;
    *pObject = pNode->m_oidObject;
    *pEventId = pNode->m_nEventId;
    *pData = pNode->ReleaseVarData();
    delete pNode;
    return TRUE;
}

CScriptEvent* CAIVariantData::GetAsCScriptEvent()
{
    if (m_nDataType == AIVARIANT_TYPE_SCRIPTEVENT)
    {
        return (CScriptEvent*)m_pData;
    }
    else
    {
        return NULL;
    }
}

// PC 0x004023C0
void CAIMaster::ClearTimedEvents(const CObjectId& oidObject)
{
    CExoLinkedListNode* pPos = m_lEvents.GetHeadPos();
    while (pPos != NULL)
    {
        CAIEventNode* pNode = (CAIEventNode*)m_lEvents.GetAtPos(pPos);
        CExoLinkedListNode* pCurrent = pPos;
        m_lEvents.GetNext(pPos);
        if (pNode->m_oidObject == oidObject && pNode->m_nEventId == EVENT_TIMED_EVENT)
        {
            m_lEvents.Remove(pCurrent);
            delete pNode;
        }
    }
}

// PC 0x00402430
void CAIMaster::NoSeriously_ClearALLEvents()
{
    CExoLinkedListNode* pPos = m_lEvents.GetHeadPos();
    while (pPos != NULL)
    {
        CAIEventNode* pNode = (CAIEventNode*)m_lEvents.GetAtPos(pPos);
        CScriptEvent* pEvent = pNode->GetVarData().GetAsCScriptEvent();
        ClearDelayedConversation(pNode, pEvent);
        m_lEvents.Remove(pPos);
        delete pNode;
        pPos = m_lEvents.GetHeadPos();
    }
}

// PC 0x00402500
void CAIMaster::ClearAllEvents(const CObjectId& oidObject)
{
    CExoLinkedListNode* pPos = m_lEvents.GetHeadPos();
    while (pPos != NULL)
    {
        CAIEventNode* pNode = (CAIEventNode*)m_lEvents.GetAtPos(pPos);
        CExoLinkedListNode* pCurrent = pPos;
        m_lEvents.GetNext(pPos);
        if (pNode->m_oidObject == oidObject)
        {
            CScriptEvent* pEvent = pNode->GetVarData().GetAsCScriptEvent();
            m_lEvents.Remove(pCurrent);
            delete pNode;
        }
    }
}

// PC 0x00401980
BOOL CAIMaster::SaveEventQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cEvent;
    CResList cEventList;

    pRes->AddList(&cEventList, pStruct, "EventQueue");
    if (m_lEvents.Count() > 0)
    {
        CExoLinkedListNode* pPos = m_lEvents.GetHeadPos();
        while (pPos != NULL)
        {
            CAIEventNode* pNode = (CAIEventNode*)m_lEvents.GetAtPos(pPos);
            pRes->AddListElement(&cEvent, &cEventList, 0);
            pNode->SaveNode(pRes, &cEvent);
            m_lEvents.GetNext(pPos);
        }
    }
    return TRUE;
}

// PC 0x004025D0
BOOL CAIMaster::LoadEventQueue(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cEvent;
    CResList cEventList;
    if (pRes->GetList(&cEventList, pStruct, "EventQueue"))
    {
        for (unsigned int i = 0; i < pRes->GetListCount(&cEventList); i++)
        {
            CAIEventNode* pNode = new CAIEventNode;
            pRes->GetListElement(&cEvent, &cEventList, i);
            pNode->LoadNode(pRes, &cEvent);
            m_lEvents.AddTail(pNode);
        }
    }
    return TRUE;
}

// PC 0x00401C00
void CAIVariantData::Free()
{
    switch (m_nDataType)
    {
    case AIVARIANT_TYPE_SCRIPTEVENT:
        EXOASSERTMSG(m_pData != NULL, "Invalid state in a CAIVariantData; pointer is NULL, but type is not.");
        delete (CScriptEvent*)m_pData;
        break;
    case AIVARIANT_TYPE_RESREF:
        EXOASSERTMSG(m_pData != NULL, "Invalid state in a CAIVariantData; pointer is NULL, but type is not.");
        delete (CResRef*)m_pData;
        break;
    case AIVARIANT_TYPE_GAMEEFFECT:
        EXOASSERTMSG(m_pData != NULL, "Invalid state in a CAIVariantData; pointer is NULL, but type is not.");
        delete (CGameEffect*)m_pData;
        break;
    case AIVARIANT_TYPE_FORCEDACTION:
        EXOASSERTMSG(m_pData != NULL, "Invalid state in a CAIVariantData; pointer is NULL, but type is not.");
        delete (CForcedAction*)m_pData;
        break;
    case AIVARIANT_TYPE_VIRTUALMACHINESCRIPT:
        EXOASSERTMSG(m_pData != NULL, "Invalid state in a CAIVariantData; pointer is NULL, but type is not.");
        delete (CVirtualMachineScript*)m_pData;
        break;
    case AIVARIANT_TYPE_NULL:
        EXOASSERTMSG(m_pData == NULL, "Invalid state in a CAIVariantData; type is NULL, but pointer is not.");
        break;

    default:
        EXOASSERTMSG(FALSE, "Trying to free an invalid event node.");
        break;
    }
    SetNull();
}

// PC 0x00401260
BOOL CAIMaster::OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame)
{
    return m_pEffectHandler->OnEffectApplied(pObject, pEffect, bLoadingGame);
}

// PC 0x00401270
BOOL CAIMaster::OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect)
{
    return m_pEffectHandler->OnEffectRemoved(pObject, pEffect);
}

// PC 0x00401280
BOOL CAIMaster::OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect)
{
    return m_pEffectHandler->OnEffectPulsed(pObject, pEffect);
}

// PC 0x00401290
CAIVariantData::CAIVariantData()
{
    m_nDataType = AIVARIANT_TYPE_NULL;
    m_pData = NULL;
}

// PC 0x004012A0
CAIVariantData::~CAIVariantData()
{
    m_nDataType = AIVARIANT_TYPE_FREED;
    m_pData = AIVARIANT_FREED_POINTER;
}

// PC 0x004012B0
void CAIVariantData::SetNull()
{
    m_nDataType = AIVARIANT_TYPE_NULL;
    m_pData = NULL;
}

// Not in the PC executable: every call is expanded inline
CAIVariantData& CAIVariantData::operator=(CScriptEvent* pScriptEvent)
{
    m_nDataType = AIVARIANT_TYPE_SCRIPTEVENT;
    m_pData = pScriptEvent;
    return *this;
}

// PC 0x004012C0
CAIVariantData::CAIVariantData(CScriptEvent* pScriptEvent)
{
    m_nDataType = AIVARIANT_TYPE_SCRIPTEVENT;
    m_pData = pScriptEvent;
}

// PC 0x00401DC0
CScriptEvent* CAIVariantData::ReleaseAsCScriptEvent()
{
    if (m_nDataType == AIVARIANT_TYPE_SCRIPTEVENT)
    {
        CScriptEvent* pScriptEvent = (CScriptEvent*)m_pData;
        SetNull();
        return pScriptEvent;
    }
    Free();
    return NULL;
}

// Not in the PC executable: every call is expanded inline
CAIVariantData& CAIVariantData::operator=(CResRef* pResRef)
{
    m_nDataType = AIVARIANT_TYPE_RESREF;
    m_pData = pResRef;
    return *this;
}

// PC 0x004012E0
CAIVariantData::CAIVariantData(CResRef* pResRef)
{
    m_nDataType = AIVARIANT_TYPE_RESREF;
    m_pData = pResRef;
}

// PC 0x00401DE0
CResRef* CAIVariantData::ReleaseAsCResRef()
{
    if (m_nDataType == AIVARIANT_TYPE_RESREF)
    {
        CResRef* pResRef = (CResRef*)m_pData;
        SetNull();
        return pResRef;
    }
    Free();
    return NULL;
}

CGameEffect* CAIVariantData::ReleaseAsCGameEffect()
{
    if (m_nDataType == AIVARIANT_TYPE_GAMEEFFECT)
    {
        CGameEffect* pData = (CGameEffect*)m_pData;
        m_nDataType = AIVARIANT_TYPE_NULL;
        m_pData = NULL;
        return pData;
    }
    else
    {
        Free();
        return NULL;
    }
}

// Not in the PC executable: every call is expanded inline
CAIVariantData& CAIVariantData::operator=(CForcedAction* pForcedAction)
{
    m_nDataType = AIVARIANT_TYPE_FORCEDACTION;
    m_pData = pForcedAction;
    return *this;
}

// PC 0x00401300
CAIVariantData::CAIVariantData(CForcedAction* pForcedAction)
{
    m_nDataType = AIVARIANT_TYPE_FORCEDACTION;
    m_pData = pForcedAction;
}

// PC 0x00401E00
CForcedAction* CAIVariantData::ReleaseAsCForcedAction()
{
    if (m_nDataType == AIVARIANT_TYPE_FORCEDACTION)
    {
        CForcedAction* pForcedAction = (CForcedAction*)m_pData;
        SetNull();
        return pForcedAction;
    }
    Free();
    return NULL;
}

// Not in the PC executable: every call is expanded inline
CAIVariantData& CAIVariantData::operator=(CVirtualMachineScript* pScript)
{
    m_nDataType = AIVARIANT_TYPE_VIRTUALMACHINESCRIPT;
    m_pData = pScript;
    return *this;
}

// PC 0x00401320
CAIVariantData::CAIVariantData(CVirtualMachineScript* pScript)
{
    m_nDataType = AIVARIANT_TYPE_VIRTUALMACHINESCRIPT;
    m_pData = pScript;
}

// PC 0x00401340
CVirtualMachineScript* CAIVariantData::GetAsCVirtualMachineScript()
{
    if (m_nDataType == AIVARIANT_TYPE_VIRTUALMACHINESCRIPT)
    {
        return (CVirtualMachineScript*)m_pData;
    }
    else
    {
        return NULL;
    }
}

CVirtualMachineScript* CAIVariantData::ReleaseAsCVirtualMachineScript()
{
    if (m_nDataType == AIVARIANT_TYPE_VIRTUALMACHINESCRIPT)
    {
        CVirtualMachineScript* pData = (CVirtualMachineScript*)m_pData;
        m_nDataType = AIVARIANT_TYPE_NULL;
        m_pData = NULL;
        return pData;
    }
    else
    {
        Free();
        return NULL;
    }
}

// Not in the PC executable: every call is expanded inline
CAIVariantData& CAIVariantData::operator=(CGameEffect* pGameEffect)
{
    m_nDataType = AIVARIANT_TYPE_GAMEEFFECT;
    m_pData = pGameEffect;
    return *this;
}

// Dead code: not in the PC executable
CAIVariantData::CAIVariantData(CGameEffect* pGameEffect)
{
    m_nDataType = AIVARIANT_TYPE_GAMEEFFECT;
    m_pData = pGameEffect;
}

// PC 0x00401E20
CAIEventNode::~CAIEventNode()
{
    m_cData.Free();
}

CAIEventNode::CAIEventNode(const CAIEventNode& cNode)
{
    EXOASSERTMSG(cNode.m_cData.m_nDataType == AIVARIANT_TYPE_NULL || cNode.m_cData.m_nDataType == AIVARIANT_TYPE_FREED, "Trying to copy one event node to another, when eventdata is non-null.  This has not been implemented.  Tell mpeters.");
    memcpy(this, &cNode, sizeof(CAIEventNode));
}

CAIEventNode& CAIEventNode::operator=(const CAIEventNode& cNode)
{
    m_cData.Free();
    EXOASSERTMSG(cNode.m_cData.m_nDataType == AIVARIANT_TYPE_NULL || cNode.m_cData.m_nDataType == AIVARIANT_TYPE_FREED, "Trying to copy one event node to another, when eventdata is non-null.  This has not been implemented.  Tell mpeters.");
    memcpy(this, &cNode, sizeof(CAIEventNode));
    return *this;
}

// PC 0x00401350
CAIVariantData CAIEventNode::ReleaseVarData()
{
    CAIVariantData cData(m_cData);
    m_cData.SetNull();
    return cData;
}

// PC 0x00401380
CAIVariantData CAIEventNode::GetVarData()
{
    return m_cData;
}

void CAIEventNode::SetVarData(CAIVariantData& cData)
{
    m_cData.Free();
    m_cData = cData;
}


// PC 0x004013A0
BOOL CAIEventNode::SaveNode(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cEventData;

    pRes->WriteFieldDWORD(pStruct, m_nCalendarDay, "Day", 0);
    pRes->WriteFieldDWORD(pStruct, m_nTimeOfDay, "Time", 0);
    pRes->WriteFieldDWORD(pStruct, m_oidObject.GetId(), "ObjectId", 0);
    pRes->WriteFieldDWORD(pStruct, m_oidCaller.GetId(), "CallerId", 0);
    pRes->WriteFieldDWORD(pStruct, m_nEventId, "EventId", 0);

    if (m_cData.GetDataType() == AIVARIANT_TYPE_NULL || m_cData.GetDataType() == AIVARIANT_TYPE_FREED)
    {
        return TRUE;
    }

    switch (m_nEventId)
    {
    case CAIMaster::EVENT_REMOVE_EFFECT:
        {
            CGameEffect* pEffect = m_cData.GetAsCGameEffect();
            if (pEffect)
            {
                pRes->AddStructToStruct(&cEventData, pStruct, "EventData", 0);
                pEffect->SaveGameEffect(pRes, &cEventData);
            }
        }
        return TRUE;
    case CAIMaster::EVENT_SIGNAL_EVENT:
        {
            CScriptEvent* pEvent = m_cData.GetAsCScriptEvent();
            if (pEvent)
            {
                pRes->AddStructToStruct(&cEventData, pStruct, "EventData", 0);
                pEvent->SaveEvent(pRes, &cEventData);
            }
        }
        return TRUE;
    case CAIMaster::EVENT_FORCED_ACTION:
        {
            CForcedAction* pForcedAction = m_cData.GetAsCForcedAction();
            if (pForcedAction)
            {
                pRes->AddStructToStruct(&cEventData, pStruct, "EventData", 0);
                pForcedAction->SaveForcedAction(pRes, &cEventData);
            }
        }
        return TRUE;
    case CAIMaster::EVENT_SPAWN_BODY_BAG:
        {
            CResRef* pModel = m_cData.GetAsCResRef();
            if (pModel)
            {
                pRes->AddStructToStruct(&cEventData, pStruct, "EventData", 0);
                pRes->WriteFieldCResRef(&cEventData, *pModel, "Model");
            }
        }
        return TRUE;
    case CAIMaster::EVENT_TIMED_EVENT:
        {
            CVirtualMachineScript* pScript = m_cData.GetAsCVirtualMachineScript();
            if (pScript)
            {
                pRes->AddStructToStruct(&cEventData, pStruct, "EventData", 0);
                g_pAppBase->GetVirtualMachine()->SaveScriptSituation_Internal(pScript, pRes, &cEventData);
            }
        }
        return TRUE;
    case CAIMaster::EVENT_DESTROY_OBJECT:
    case CAIMaster::EVENT_CLOSE_OBJECT:
    case CAIMaster::EVENT_OPEN_OBJECT:
        return TRUE;
    default:
        EXOWARNING(FALSE, "Unknown CAIEventNode EventId");
        return TRUE;
    }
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

// PC 0x00401E70
BOOL CAIEventNode::LoadNode(CResGFF* pRes, CResStruct* pStruct)
{
    m_cData.Free();
    CResStruct cEventData;
    BOOL bSuccess;
    m_nCalendarDay = pRes->ReadFieldDWORD(pStruct, "Day", bSuccess, 0);
    m_nTimeOfDay = pRes->ReadFieldDWORD(pStruct, "Time", bSuccess, 0);
    m_oidObject = pRes->ReadFieldDWORD(pStruct, "ObjectId", bSuccess, 0);
    m_oidCaller = pRes->ReadFieldDWORD(pStruct, "CallerId", bSuccess, 0);
    m_nEventId = pRes->ReadFieldDWORD(pStruct, "EventId", bSuccess, 0);

    switch (m_nEventId)
    {
    case CAIMaster::EVENT_REMOVE_EFFECT:
        {
            pRes->GetStructFromStruct(&cEventData, pStruct, "EventData");
            m_cData = new CGameEffect(TRUE);
            m_cData.GetAsCGameEffect()->LoadGameEffect(pRes, &cEventData);
        }
        break;
    case CAIMaster::EVENT_SIGNAL_EVENT:
        {
            pRes->GetStructFromStruct(&cEventData, pStruct, "EventData");
            m_cData = new CScriptEvent;
            m_cData.GetAsCScriptEvent()->LoadEvent(pRes, &cEventData);
        }
        break;
    case CAIMaster::EVENT_FORCED_ACTION:
        {
            pRes->GetStructFromStruct(&cEventData, pStruct, "EventData");
            m_cData = new CForcedAction;
            m_cData.GetAsCForcedAction()->LoadForcedAction(pRes, &cEventData);
        }
        break;
    case CAIMaster::EVENT_SPAWN_BODY_BAG:
        {
            pRes->GetStructFromStruct(&cEventData, pStruct, "EventData");
            m_cData = new CResRef(pRes->ReadFieldCResRef(&cEventData, "Model", bSuccess, ""));
        }
        break;
    case CAIMaster::EVENT_TIMED_EVENT:
        CVirtualMachineScript* pScript;
        pRes->GetStructFromStruct(&cEventData, pStruct, "EventData");
        g_pAppBase->GetVirtualMachine()->LoadScriptSituation_Internal(&pScript, pRes, &cEventData);
        m_cData = pScript;
        break;
    case CAIMaster::EVENT_DESTROY_OBJECT:
    case CAIMaster::EVENT_CLOSE_OBJECT:
    case CAIMaster::EVENT_OPEN_OBJECT:
        return TRUE;
    default:
        EXOWARNING(FALSE, "Unknown CAIEventNode EventId");
        break;
    }
    return TRUE;
}
