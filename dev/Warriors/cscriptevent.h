#ifndef _CSCRIPTEVENT_H_
#define _CSCRIPTEVENT_H_

#include "exobase.h"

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

    void SetInteger(int nIndex, int nValue);

    unsigned short m_nType;                 // +0
    unsigned char m_pReserved2[50];         // +2, not named yet
};

#endif
