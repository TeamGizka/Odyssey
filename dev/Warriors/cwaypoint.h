#ifndef _CWAYPOINT_H_
#define _CWAYPOINT_H_

#include "cgameobject.h"
#include "cgameobject_positional.h"

///////////////////////////////////////////////////////////////////////////////
//  CWaypoint
//
//  A waypoint of an area, with its map note (136 bytes).
///////////////////////////////////////////////////////////////////////////////

class CWaypoint : public CGameObject
{
public:
    CWaypoint();

    virtual void Clean();
    virtual void Init();
    virtual CWaypoint* AsCWaypoint() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual void CreateStaticCResObject();

    CExoLocString GetMapNote() { return m_lsMapNote; }
    CExoString GetMapNoteString();
    CResRef GetMapNoteIcon();
    BOOL GetMapNoteEnabled() { return m_bMapNoteEnabled; }
    BOOL GetMapNoteDisplay() { return m_bMapNoteDisplay; }
    void SetMapNoteDisplay(BOOL bDisplay) { m_bMapNoteDisplay = bDisplay; }

    CExoLocString m_lsMapNote;              // +64
    BOOL m_bMapNoteEnabled;                 // +84
    BOOL m_bMapNoteDisplay;                 // +88
    int m_nMapNoteType;                     // +92, a row of mappins.2da
    CGameObject_Positional m_cPositional;   // +96
};

#endif
