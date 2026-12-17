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
    CAIVariantData(const CAIVariantData& cData) { m_nDataType = cData.m_nDataType; m_pData = cData.m_pData; }
    ~CAIVariantData();

    void SetNull();
    void Free();

    int GetDataType() const { return m_nDataType; }
    BOOL IsNull() const { return m_nDataType == AIVARIANT_TYPE_NULL; }

    CScriptEvent* GetAsCScriptEvent();
    CResRef* GetAsCResRef();
    CGameEffect* GetAsCGameEffect();
    CForcedAction* GetAsCForcedAction();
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
        m_nCurrent = 0;
    }

    int m_nCurrent;
};

///////////////////////////////////////////////////////////////////////////////
//  CAIMaster
///////////////////////////////////////////////////////////////////////////////

#define AIMASTER_NUM_LISTS 5

#define EVENT_DESTROY_OBJECT 3

class CAIMaster
{
public:
    static const unsigned long EVENT_SIGNAL_EVENT;

    CAIMaster();
    ~CAIMaster();

    void SetOnClickDeadTime(unsigned long nTime);
    void ClearDelayedConversation(CAIEventNode* pNode, CScriptEvent* pEvent);
    void OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame);
    void OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect);
    void OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect);
    BOOL RemoveObject(CGameObject* pObject);
    BOOL SaveEventQueue(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadEventQueue(CResGFF* pRes, CResStruct* pStruct);
    BOOL AddObject(CGameObject* pObject, int nAILevel);
    void SetAILevel(CGameObject* pObject, int nAILevel);
    void AddEventAbsoluteTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData);
    void AddEventDeltaTime(unsigned long nDaysFromNow, unsigned long nTimeFromNow, const CObjectId& oidCaller, const CObjectId& oidObject, unsigned long nEventId, CAIVariantData cData);
    BOOL GetPendingEvent(unsigned long* pCalendarDay, unsigned long* pTimeOfDay, CObjectId* pCaller, CObjectId* pObject, unsigned long* pEventId, CAIVariantData* pData);
    BOOL EventPending(unsigned long nCalendarDay, unsigned long nTimeOfDay);
    void ClearTimedEvents(const CObjectId& oidObject);
    void NoSeriously_ClearALLEvents();
    void ClearAllEvents(const CObjectId& oidObject);
    void ClearEventQueue();
    void UpdateState();

    CAIList m_aAILists[AIMASTER_NUM_LISTS];     // +0
    CExoLinkedList m_lEvents;                   // +80
    CEffectListHandler* m_pEffectHandler;       // +92
    int m_nReserved96;                          // +96, not named yet
    unsigned long m_nOnClickDeadTime;           // +100
    int m_nUpdateState;                         // +104
};

#endif
