#ifndef _AIMASTER_H_
#define _AIMASTER_H_

#include "exobase.h"
#include "cobjectid.h"

class CGameObject;
class CGameEffect;
class CScriptEvent;
class CResRef;
class CForcedAction;
class CVirtualMachineScript;
class CEffectListHandler;
class CResGFF;
class CResStruct;

#define AIVARIANT_TYPE_SCRIPTEVENT          0
#define AIVARIANT_TYPE_RESREF               1
#define AIVARIANT_TYPE_GAMEEFFECT           2
#define AIVARIANT_TYPE_FORCEDACTION         3
#define AIVARIANT_TYPE_VIRTUALMACHINESCRIPT 4
#define AIVARIANT_TYPE_NULL                 5
#define AIVARIANT_TYPE_FREED                6

// What a destroyed CAIVariantData points to, so that a use after free shows
#define AIVARIANT_FREED_POINTER             ((void*)0xABACADAB)

///////////////////////////////////////////////////////////////////////////////
//  CAIVariantData
//
//  The data of an AI event: one pointer and the type of what it points to.
///////////////////////////////////////////////////////////////////////////////

class CAIVariantData
{
public:
    CAIVariantData();
    CAIVariantData(CScriptEvent* pScriptEvent);
    CAIVariantData(CResRef* pResRef);
    CAIVariantData(CGameEffect* pGameEffect);
    CAIVariantData(CForcedAction* pForcedAction);
    CAIVariantData(CVirtualMachineScript* pScript);
    ~CAIVariantData();

    CAIVariantData& operator=(CScriptEvent* pScriptEvent);
    CAIVariantData& operator=(CResRef* pResRef);
    CAIVariantData& operator=(CForcedAction* pForcedAction);
    CAIVariantData& operator=(CVirtualMachineScript* pScript);
    CAIVariantData& operator=(CGameEffect* pGameEffect);

    void SetNull();
    void Free();

    int GetDataType() const { return m_nDataType; }
    BOOL IsNull() const { return m_nDataType == AIVARIANT_TYPE_NULL; }

    CScriptEvent* GetAsCScriptEvent()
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
    CResRef* GetAsCResRef()
    {
        if (m_nDataType == AIVARIANT_TYPE_RESREF)
        {
            return (CResRef*)m_pData;
        }
        else
        {
            return NULL;
        }
    }
    CGameEffect* GetAsCGameEffect()
    {
        if (m_nDataType == AIVARIANT_TYPE_GAMEEFFECT)
        {
            return (CGameEffect*)m_pData;
        }
        else
        {
            return NULL;
        }
    }
    CForcedAction* GetAsCForcedAction()
    {
        if (m_nDataType == AIVARIANT_TYPE_FORCEDACTION)
        {
            return (CForcedAction*)m_pData;
        }
        else
        {
            return NULL;
        }
    }
    CVirtualMachineScript* GetAsCVirtualMachineScript();

    CScriptEvent* ReleaseAsCScriptEvent();
    CResRef* ReleaseAsCResRef();
    CGameEffect* ReleaseAsCGameEffect();
    CForcedAction* ReleaseAsCForcedAction();
    CVirtualMachineScript* ReleaseAsCVirtualMachineScript();

    int m_nDataType;
    void* m_pData;
};

///////////////////////////////////////////////////////////////////////////////
//  CAIEventNode
///////////////////////////////////////////////////////////////////////////////

class CAIEventNode
{
public:
    CAIEventNode() {}
    CAIEventNode(const CAIEventNode& cNode);
    ~CAIEventNode();

    CAIEventNode& operator=(const CAIEventNode& cNode);

    BOOL SaveNode(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadNode(CResGFF* pRes, CResStruct* pStruct);
    CAIVariantData ReleaseVarData();
    CAIVariantData GetVarData();
    void SetVarData(CAIVariantData& cData);

    unsigned long m_nCalendarDay;
    unsigned long m_nTimeOfDay;
    CObjectId m_oidCaller;
    CObjectId m_oidObject;
    unsigned long m_nEventId;
    CAIVariantData m_cData;
};

///////////////////////////////////////////////////////////////////////////////
//  CAIList
///////////////////////////////////////////////////////////////////////////////

class CAIList : public CExoArrayList<CObjectId>
{
public:
    CAIList()
    {
        m_nPosition = 0;
    }

    BOOL RemoveObject(const CObjectId& oidObject);
    BOOL AddObject(const CObjectId& oidObject);
    CGameObject* GetNextObject();

    int m_nPosition;
};

///////////////////////////////////////////////////////////////////////////////
//  CAIMaster
///////////////////////////////////////////////////////////////////////////////

#define AIMASTER_NUM_LISTS 5

class CAIMaster
{
public:
    static const unsigned __int64 AI_UPDATE_TIME_HI_RES;
    static const unsigned long EVENT_TIMED_EVENT;
    static const unsigned long EVENT_SIGNAL_EVENT;
    static const unsigned long EVENT_FORCED_ACTION;
    static const unsigned long EVENT_REMOVE_EFFECT;
    static const unsigned long EVENT_SPAWN_BODY_BAG;
    static const unsigned long EVENT_CLOSE_OBJECT;
    static const unsigned long EVENT_OPEN_OBJECT;
    static const unsigned long EVENT_DESTROY_OBJECT;

    CAIMaster();
    ~CAIMaster();

    void SetOnClickDeadTime(unsigned long nTime);
    void ClearDelayedConversation(CAIEventNode* pNode, CScriptEvent* pEvent);
    BOOL OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, BOOL bLoadingGame);
    BOOL OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect);
    BOOL OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect);
    BOOL RemoveObject(CGameObject* pObject);
    BOOL SaveEventQueue(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadEventQueue(CResGFF* pRes, CResStruct* pStruct);
    BOOL AddObject(CGameObject* pObject, int nAILevel);
    BOOL SetAILevel(CGameObject* pObject, int nAILevel);
    BOOL AddEventAbsoluteTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData);
    BOOL AddEventDeltaTime(unsigned long nDaysFromNow, unsigned long nTimeFromNow, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData);
    BOOL GetPendingEvent(unsigned long* pCalendarDay, unsigned long* pTimeOfDay, CObjectId* pCaller, CObjectId* pObject, unsigned long* pEventId, CAIVariantData* pData);
    BOOL EventPending(unsigned long nCalendarDay, unsigned long nTimeOfDay);
    void ClearTimedEvents(const CObjectId& oidObject);
    void NoSeriously_ClearALLEvents();
    void ClearAllEvents(const CObjectId& oidObject);
    void ClearEventQueue();
    // INFERRED: the image names the timer ahead of every function of aimaster.cpp that reads it
    // DEBT: no build has the name of this member, its calls are expanded everywhere
    unsigned __int64 GetHighResolutionTimer() { return g_pExoBase->GetExoTimers()->GetHighResolutionTimer(); }
    void UpdateState();

    CAIList m_aAILists[AIMASTER_NUM_LISTS];     // +0
    CExoLinkedList m_lEvents;                   // +80
    CEffectListHandler* m_pEffectHandler;       // +92
    int m_nLastActionId;                        // +96
    unsigned long m_nOnClickDeadCalendarDay;    // +100
    unsigned long m_nOnClickDeadTimeOfDay;      // +104
};

#endif
