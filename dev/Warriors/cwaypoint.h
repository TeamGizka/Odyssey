#ifndef _CWAYPOINT_H_
#define _CWAYPOINT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CWaypoint
//
//  A waypoint of an area, with its map note (136 bytes): the declaration the
//  script commands need.
///////////////////////////////////////////////////////////////////////////////

class CWaypoint : public CGameObject
{
public:
    CWaypoint();

    virtual void CreateStaticCResObject();

    void SetMapNoteDisplay(BOOL bDisplay) { m_bMapNoteDisplay = bDisplay; }

    CExoString m_sReserved64;               // +64, not named yet
    unsigned char m_pReserved76[8];         // +76, not named yet
    BOOL m_bMapNoteEnabled;                 // +84
    BOOL m_bMapNoteDisplay;                 // +88
    int m_nMapNoteType;                     // +92
    CGameObject_Positional m_cPositional;   // +96
};

#endif
