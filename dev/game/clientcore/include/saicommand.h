#ifndef SAICOMMAND_H
#define SAICOMMAND_H

#include "ECRecycler.h"
#include "../Shared/BaseClasses/ECLinkedList.h"
#include "sscriptevent.h"

enum
{
    COMMAND_TYPE_INVALID = 0,
    COMMAND_TYPE_ATTACK = 1,
    COMMAND_TYPE_FORCE_FOLLOW_OBJECT = 4,
    COMMAND_TYPE_DO_FUNCTION = 6,
    COMMAND_TYPE_GIVE_ITEM = 7,
    COMMAND_TYPE_TAKE_ITEM = 8,
    COMMAND_TYPE_JUMP_TO_OBJECT = 9,
    COMMAND_TYPE_JUMP_TO_LOCATION = 10,
    COMMAND_TYPE_SPEAK_STRING = 11,
    COMMAND_TYPE_SPEAK_STRREF = 12,
    COMMAND_TYPE_WAIT = 13,
    COMMAND_TYPE_PLAY_ANIMATION = 14,
    COMMAND_TYPE_PLAY_SOUND = 15,
    COMMAND_TYPE_START_CONVERSATION = 18,
    COMMAND_TYPE_EXAMINE = 19,
    COMMAND_TYPE_MOVE_TO_LOCATION = 20,
    COMMAND_TYPE_MOVE_TO_OBJECT = 21,
    COMMAND_TYPE_RECOVER = 22,
    COMMAND_TYPE_USE_ABILITY = 25,
    COMMAND_TYPE_DROP_ITEM = 27,
    COMMAND_TYPE_PICKUP_ITEM = 28,
    COMMAND_TYPE_EQUIP_ITEM = 29,
    COMMAND_TYPE_UNEQUIP_ITEM = 30,
    COMMAND_TYPE_USE_OBJECT = 31,
    COMMAND_TYPE_EFFECT = 32,
    COMMAND_TYPE_DRIVE = 33,
    COMMAND_TYPE_DO_EVENT = 36,
    COMMAND_TYPE_INTERACT = 37,
    COMMAND_TYPE_DEATHBLOW = 38,
    COMMAND_TYPE_SHEATHING = 39,
    COMMAND_TYPE_SWITCH_WEAPON_SETS = 40,
    COMMAND_TYPE_TURN = 41,
    COMMAND_TYPE_FLY = 42
};

enum
{
    COMMAND_FAILED_TIMEOUT = -10,
    COMMAND_FAILED_PATH_ACTION_REQUIRED = -9,
    COMMAND_FAILED_DISABLED = -8,
    COMMAND_FAILED_TARGET_DESTROYED = -7,
    COMMAND_FAILED_NO_LINE_OF_SIGHT = -6,
    COMMAND_FAILED_NO_SPACE_IN_MELEE_RING = -5,
    COMMAND_FAILED_INVALID_PATH = -4,
    COMMAND_FAILED_INVALID_DATA = -3,
    COMMAND_FAILED_COMMAND_CLEARED = -2,
    COMMAND_FAILED = -1,
    COMMAND_IN_PROGRESS = 0,
    COMMAND_SUCCESSFUL = 1
};

enum
{
    ADD_BEHAVIOR_DEFAULT = -1,
    ADD_BEHAVIOR_QUEUE = 0,
    ADD_BEHAVIOR_CLEAR = 1,
    ADD_BEHAVIOR_CLEAR_WITH_CORE = 2,
    ADD_BEHAVIOR_CLEAR_NEW_TARGET = 3
};

class MutableGFFStructInstance;
class CCObject;

class CSAICommand
{
public:
    CSAICommand();
    CSAICommand(const CSAICommand& cCommand);
    ~CSAICommand();
    CSAICommand& operator=(const CSAICommand& cCommand);

    void SetId(unsigned short nId);
    void SetCommandId(unsigned char nCommandId);

    CDataArrays* GetParameters() const
    {
        return m_pParameters;
    }


    void SaveToGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);
    static void SaveCurrentCommand(MutableGFFStructInstance& gff);
    static void LoadCurrentCommand(MutableGFFStructInstance& gff);
    static CSAICommand* Create(void* pFactory);
    static void Destroy(CSAICommand** ppCommand);
    bool LoadFromGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);

    unsigned short m_nId;
    unsigned char  m_nCommandId;
    CDataArrays*   m_pParameters;
    BOOL           m_bCommandComplete;
    BOOL           m_bStatic;
    BOOL           m_bPlayerIssued;
};

class CSAISubAction
{
public:
    CSAISubAction();
    ~CSAISubAction();

    float GetProgress() const;

    void SetDelay(int nDelay);

    int          m_nSubActionId;
    bool         m_bCore;
    int          m_nUnused1;
    int          m_nElapsedTime;
    int          m_nUnused2;
    int          m_nDuration;
    int          m_nDelay;
    CDataArrays* m_pParameters;
};

class CSAISubActionQueue
{
public:
    CSAISubActionQueue();
    ~CSAISubActionQueue();

    void RemoveSubAction(CSAISubAction* pSubAction);
    void ClearSubActions();

    CSAISubAction* GetHeadSubAction()
    {
        return m_lstSubActions.GetHead();
    }

    CSAICommand*                         m_pCurrentCommand;
    bool                                 m_bClearRequested;
    CSAISubAction*                       m_pCurrentSubAction;
    ECBase::ECLinkedList<CSAISubAction*> m_lstSubActions;
};

class CCommandController
{
public:
    virtual ~CCommandController() {}
    virtual void InitializeCommands() = 0;
    virtual BOOL ExecuteCommand(CCObject* pObject, CSAICommand* pCommand) = 0;
    virtual BOOL ClearCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, BOOL bImmediate) = 0;
};

class CSCommandHandler : public CCommandController
{
public:
    typedef BOOL (CSCommandHandler::*CommandFunction)(CSAICommand* pCommand, CCObject* pObject);

    CSCommandHandler();
    virtual ~CSCommandHandler();
    virtual void InitializeCommands();
    virtual BOOL ExecuteCommand(CCObject* pObject, CSAICommand* pCommand);
    virtual BOOL ClearCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, BOOL bImmediate);

    CSAICommand* NewCommand();
    BOOL ExecuteEquipItemCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteExamineCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteTurnCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteDropItemCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecutePickupItemCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteForceFollowObjectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteObjectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteDoFunctionCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteDoEventCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteJumpToObjectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteJumpToPointCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteSpeakStringCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteSpeakStrRefCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteWaitCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteSheathingCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecutePlaySoundCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteEffectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ExecuteFlyCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearGenericCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearAttackCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearMoveToPointCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearMoveToMultiplePointsCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearMoveToObjectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearTurnCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearEquipItemCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearPlayAnimationCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearEffectCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearInteractCommand(CSAICommand* pCommand, CCObject* pObject);
    BOOL ClearFlyCommand(CSAICommand* pCommand, CCObject* pObject);

    ECBase::ECRecycler<CSAICommand> m_Commands;
    unsigned short                  m_nNextCommandId;
    BOOL                            m_bClearImmediate;
    int                             m_nClearResult;
    CommandFunction*                m_pExecuteCommand;
    CommandFunction*                m_pClearCommand;
    ECBase::ECDynArray<int>         m_aCommandQueue;
    unsigned char                   m_aCommandTable[80];
};

struct ThreatEntry
{
    ThreatEntry()
        : m_oidEnemy(INVALID_OBJECT_ID), m_fThreat(0.0f), m_fProximityThreat(0.0f)
    {
    }

    unsigned int m_oidEnemy;
    float        m_fThreat;
    float        m_fProximityThreat;
};

struct ThreatEntryGreater
{
    bool operator()(const ThreatEntry& a_First, const ThreatEntry& a_Second) const
    {
        float fFirst = a_First.m_fProximityThreat + a_First.m_fThreat;
        float fSecond = a_Second.m_fProximityThreat + a_Second.m_fThreat;
        return fFirst > fSecond;
    }
};

class ThreatTable : public ECBase::ECDynArray<ThreatEntry>
{
public:
    static const unsigned int MAX_ENEMIES = 5;

    unsigned int GetEnemy(unsigned int nIndex);
    float GetThreatValue(unsigned int nIndex);
    int FindEnemy(unsigned int oidEnemy);
    float GetThreatValueByObjectID(unsigned int oidEnemy);
    void ClearEnemy(unsigned int oidEnemy);
    void UpdateThreat(unsigned int oidEnemy, float fThreatChange);
};

#endif // SAICOMMAND_H
