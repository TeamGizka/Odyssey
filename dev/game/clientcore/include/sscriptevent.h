#ifndef SSCRIPTEVENT_H
#define SSCRIPTEVENT_H

#include "../Shared/BaseClasses/ECArray.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"
#include "../Shared/Script/scriptvm.h"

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
    EVENT_TYPE_SUMMON_CREATURE = 24,
    EVENT_TYPE_DISCONNECT_PLAYER = 27,
    EVENT_TYPE_RUN_SITUATION_DELAYED = 28,
    EVENT_TYPE_SET_CURRENT_EVENT = 29,
    EVENT_TYPE_PARTYMEMBER_ADDED = 66,
    EVENT_TYPE_PARTYMEMBER_DROPPED = 67,
    EVENT_TYPE_PARTYPICKER_CLOSED = 71,
    EVENT_TYPE_INVENTORY_FULL = 85,
    EVENT_TYPE_ON_SELECT = 89,
    EVENT_TYPE_PARTY_MONEY_CHANGED = 99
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
        m_nAttackResult = 0;
        m_nTargetId = 0xFFFFFFFF;
        m_nHand = -1;
    }

    int          m_nAttackResult;
    unsigned int m_nTargetId;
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

class CDataArrays
{
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual int IsEqual(const CDataArrays* pOther) const;
    virtual int IsNotEqual(const CDataArrays* pOther) const;

    void SetInteger(unsigned int nIndex, int nValue);
    void SetFloat(unsigned int nIndex, float fValue);
    void SetBool(unsigned int nIndex, int bValue);
    void SetObjectID(unsigned int nIndex, unsigned int oidObject);
    void SetString(unsigned int nIndex, const ECBase::ECString& sValue);
    float GetFloat(int nIndex) const;
    unsigned int GetObjectID(int nIndex) const;
    int GetInteger(int nIndex) const;

    ECBase::ECDynArray<int>*              m_pParamInteger;
    ECBase::ECDynArray<float>*            m_pParamFloat;
    ECBase::ECDynArray<int>*              m_pParamBool;
    ECBase::ECDynArray<unsigned int>*     m_pParamObjectID;
    ECBase::ECDynArray<ECBase::ECString>* m_pParamString;
    void*                                 m_pParamVector;
    void*                                 m_pParamQuaternion;
};

class CScriptLocation
{
public:
    CScriptLocation();
    ~CScriptLocation();

    int LoadLocation(CResGFF* pRes, CResStruct* pStruct);
    int SaveLocation(CResGFF* pRes, CResStruct* pStruct);

    Vector3       m_vPosition;
    Vector3       m_vOrientation;
    unsigned long m_oidArea;
};

class CScriptEvent : public CDataArrays
{
public:
    CScriptEvent();
    virtual ~CScriptEvent();

    static void InitializeStatics();
    int IsEqual(const CScriptEvent* pOther) const;
    static void OnEventProcessed(CScriptEvent* pEvent);

    int              m_nEventType;
    unsigned int     m_nCaller;
    unsigned int     m_nTarget;
    ECBase::ECString m_sScript;
    ECBase::ECDynArray<ECBase::ECString>* m_pParamResource;
    ECBase::ECDynArray<void*>*            m_pParamDataPointer;

    static bool s_bStaticsInitialized;
};

#endif // SSCRIPTEVENT_H
