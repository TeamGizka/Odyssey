#ifndef _CSCRIPTEVENT_H_
#define _CSCRIPTEVENT_H_

#include "exobase.h"

class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CScriptEvent
//
//  An event sent to an object's scripts (52 bytes): the declaration the game
//  objects need.
///////////////////////////////////////////////////////////////////////////////

#define SCRIPTEVENT_TYPE_COMBAT         11
#define SCRIPTEVENT_COMBAT_CHI_EMPTY    1022
#define SCRIPTEVENT_COMBAT_BLOCK_BROKEN 1067

class CScriptEvent
{
public:
    CScriptEvent();
    ~CScriptEvent();

    BOOL operator==(const CScriptEvent& cEvent) const;
    void SetInteger(int nIndex, int nValue);
    void CopyScriptEvent(CScriptEvent* pEvent);
    BOOL SaveEvent(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadEvent(CResGFF* pRes, CResStruct* pStruct);

    unsigned short m_nType;                 // +0
    unsigned char m_pReserved2[50];         // +2, not named yet
};

#endif
