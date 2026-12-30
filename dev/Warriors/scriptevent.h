#ifndef _SCRIPTEVENT_H_
#define _SCRIPTEVENT_H_

#include "exobase.h"

class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CScriptEvent
//
//  An event sent to an object's scripts (52 bytes): the declaration the game
//  objects need.
///////////////////////////////////////////////////////////////////////////////

#define SCRIPTEVENT_TYPE_HEARTBEAT      0
#define SCRIPTEVENT_TYPE_SPELLCASTAT    3
#define SCRIPTEVENT_TYPE_DAMAGED        4
#define SCRIPTEVENT_TYPE_COMBATEND     6
#define SCRIPTEVENT_TYPE_CONVERSATION   7
#define SCRIPTEVENT_TYPE_SPAWN          8
#define SCRIPTEVENT_TYPE_DESTROY        10
#define SCRIPTEVENT_TYPE_COMBAT         11
#define SCRIPTEVENT_TYPE_USERDEFINED    11
#define SCRIPTEVENT_TYPE_ENTER          12
#define SCRIPTEVENT_TYPE_EXIT           13
#define SCRIPTEVENT_TYPE_ACTIVATE       18
#define SCRIPTEVENT_TYPE_POWERUP        19
#define SCRIPTEVENT_TYPE_OPENSTORE     22
#define SCRIPTEVENT_TYPE_CLOSESTORE    23
#define SCRIPTEVENT_TYPE_DISARM        24
#define SCRIPTEVENT_TYPE_USED          25
#define SCRIPTEVENT_TYPE_TRAPTRIGGERED 26
#define SCRIPTEVENT_TYPE_LOCKED        28
#define SCRIPTEVENT_TYPE_UNLOCKED      29
#define SCRIPTEVENT_TYPE_CLICKED       30
#define SCRIPTEVENT_TYPE_FAILTOOPEN    34
#define SCRIPTEVENT_TYPE_STATECHANGE   40
#define SCRIPTEVENT_TYPE_SUBCOMBATSTART 41
#define SCRIPTEVENT_TYPE_STOPSUBCOMBAT 42
#define SCRIPTEVENT_TYPE_SUBCOMBATEND  43
#define SCRIPTEVENT_TYPE_ONELINER      44
#define SCRIPTEVENT_TYPE_SUBCOMBATENDSCRIPT 45
#define SCRIPTEVENT_COMBAT_CHI_EMPTY    1022
#define SCRIPTEVENT_COMBAT_BLOCK_BROKEN 1067

class CScriptEvent
{
public:
    CScriptEvent();
    ~CScriptEvent();

    int GetInteger(int nIndex);
    unsigned long GetObjectID(int nIndex);
    CExoString GetString(int nIndex);
    BOOL operator==(const CScriptEvent& cEvent) const;
    BOOL operator!=(const CScriptEvent& cEvent) const;
    void SetInteger(int nIndex, int nValue);
    void SetObjectID(int nIndex, unsigned long oidValue);
    void SetString(int nIndex, const CExoString& sValue);
    void CopyScriptEvent(CScriptEvent* pEvent);
    BOOL SaveEvent(CResGFF* pRes, CResStruct* pTopStruct);
    BOOL LoadEvent(CResGFF* pRes, CResStruct* pStruct);
    float GetFloat(int nIndex);
    void SetFloat(int nIndex, float fValue);
    unsigned short GetType() { return m_nType; }

    unsigned short m_nType;                 // +0
    CExoArrayList<int> m_nParamInteger;     // +4
    CExoArrayList<float> m_fParamFloat;     // +16
    CExoArrayList<CExoString> m_sParamString;   // +28
    CExoArrayList<unsigned long> m_oidParamObjectID;    // +40
};

#endif
