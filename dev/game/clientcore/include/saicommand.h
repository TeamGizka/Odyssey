#ifndef SAICOMMAND_H
#define SAICOMMAND_H

#include "ECRecycler.h"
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

    void SaveToGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);
    static void SaveCurrentCommand(MutableGFFStructInstance& gff);
    static void LoadCurrentCommand(MutableGFFStructInstance& gff);
    static CSAICommand* Create(void* pFactory);
    static void Destroy(CSAICommand** ppCommand);
    static void ClearOwner(void** ppOwner);
    bool LoadFromGFF(int nVersion, int nFlags, MutableGFFStructInstance& gff);

    unsigned short m_nId;
    unsigned char  m_nCommandId;
    CDataArrays*   m_pParameters;
    BOOL           m_bCommandComplete;
    BOOL           m_bStatic;
    BOOL           m_bPlayerIssued;
};

class CCommandController
{
public:
    virtual ~CCommandController() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(CCObject* pObject, CSAICommand* pCommand) = 0;
    virtual int CompleteCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, int nReason) = 0;
};

class CSCommandHandler : public CCommandController
{
public:
    CSCommandHandler();
    virtual ~CSCommandHandler();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(CCObject* pObject, CSAICommand* pCommand);
    virtual int CompleteCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, int nReason);

    CSAICommand* NewCommand();

    ECBase::ECRecycler<CSAICommand> m_Commands;
    unsigned short                  m_nNextCommandId;
    unsigned char                   m_aHandlerState[114];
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
