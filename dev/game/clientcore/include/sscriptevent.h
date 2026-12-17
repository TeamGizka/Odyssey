#ifndef SSCRIPTEVENT_H
#define SSCRIPTEVENT_H

#include "../Shared/BaseClasses/ECArray.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"

enum
{
    EVENT_TYPE_RUN_SITUATION = 1,
    EVENT_TYPE_REMOVE_FROM_AREA = 2,
    EVENT_TYPE_PLAY_ANIMATION = 3,
    EVENT_TYPE_ANIMATION = 4,
    EVENT_TYPE_APPLY_EFFECT = 5,
    EVENT_TYPE_TIMER = 8,
    EVENT_TYPE_DAMAGED = 9,
    EVENT_TYPE_SCRIPT = 10,
    EVENT_TYPE_DESTROY = 11,
    EVENT_TYPE_REMOVE_EFFECT = 14,
    EVENT_TYPE_HEARTBEAT = 19,
    EVENT_TYPE_LISTENER = 21,
    EVENT_TYPE_RUN_SITUATION_DELAYED = 28,
    EVENT_TYPE_SET_CURRENT_EVENT = 29,
    EVENT_TYPE_PARTYMEMBER_ADDED = 66,
    EVENT_TYPE_PARTYMEMBER_DROPPED = 67,
    EVENT_TYPE_PARTYPICKER_CLOSED = 71,
    EVENT_TYPE_INVENTORY_FULL = 85,
    EVENT_TYPE_ON_SELECT = 89,
    EVENT_TYPE_QUICKBAR_CHANGED = 99
};

class MutableGFFStructInstance;
class CResGFF;
struct CResStruct;

class CSAICommand
{
public:
    void SaveToGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);
    static void SaveCurrentCommand(MutableGFFStructInstance& gff);
    static void LoadCurrentCommand(MutableGFFStructInstance& gff);
    static CSAICommand* Create(void* pFactory);
    static void Destroy(CSAICommand** ppCommand);
    static void ClearOwner(void** ppOwner);
    bool LoadFromGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);
};

struct ScriptEventInfo
{
    int m_nRow;
    int m_nColumn;
    int m_nTable;
    int m_nFlags;
};

class ScriptEventTable
{
public:
    static ScriptEventInfo GetEventInfo(int nEventType);
    static void GetDisabled(ScriptEventInfo info, int& nDisabled);
};

class CVariableTable
{
public:
    static bool HasVariables(MutableGFFStructInstance& gff);
    static void SaveVariables(MutableGFFStructInstance& gff);
    static void LoadVariables(MutableGFFStructInstance& gff, int nVersion, int nFlags);
    static void ReadVariables(CResGFF* pGFF, CResStruct* pStruct, bool bClear);
};

struct AttackImpactData
{
    AttackImpactData()
    {
        m_nTarget = 0;
        m_nImpactId = -1;
        m_nHand = -1;
    }

    unsigned int m_nTarget;
    int          m_nImpactId;
    int          m_nHand;
};

class CommandEventData
{
public:
    CommandEventData();

    void Reset()
    {
        m_nCommandType = 0;
        m_nTarget = -1;
        m_nTargetObject = 0x80000000;
        m_bValid = 1;
        m_vPosition = Vector3(0.0f, 0.0f, 0.0f);
        m_sTarget = L"";
        m_nTargetId = -1;
        m_nFlags = 0;
    }

    int              m_nCommandType;
    int              m_nTarget;
    unsigned int     m_nTargetObject;
    int              m_bValid;
    Vector3          m_vPosition;
    ECBase::ECString m_sTarget;
    int              m_nTargetId;
    int              m_nFlags;
};

class ScriptEventArray
{
public:
    ScriptEventArray();
    ~ScriptEventArray();

    AttackImpactData* GetAttackImpact(unsigned int nIndex);
    CommandEventData* GetCommandData();

    ECBase::ECArray<AttackImpactData*> m_aEvents;
    CommandEventData*                  m_pCommandData;
};

class CScriptEvent
{
public:
    CScriptEvent();
    virtual ~CScriptEvent();

    void SetInteger(int nIndex, int nValue);
    void SetObject(int nIndex, unsigned int nObjectId);
    unsigned int GetObject(int nIndex) const;
    int GetInteger(int nIndex) const;
    static void OnEventProcessed(CScriptEvent* pEvent);

    unsigned char    m_aEventHeader[28];
    int              m_nEventType;
    unsigned int     m_nCaller;
    unsigned int     m_nTarget;
    ECBase::ECString m_sScript;
    int              m_bHasScript;
    unsigned char    m_aEventData[12];
};

class CVirtualMachine
{
public:
    int RunScript(int nScript, unsigned int nObject, int nType, int nEvent);
    int RunScript(const ECBase::ECString& sScript, unsigned int nObject, int nType, int nEvent);
    int RunScriptSituation(void* pSituation, unsigned int nObject, int nType);
};

extern CVirtualMachine* g_pVirtualMachine;

#endif // SSCRIPTEVENT_H
