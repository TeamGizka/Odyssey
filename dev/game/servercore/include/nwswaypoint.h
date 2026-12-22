#ifndef __NWSWAYPOINT_H__
#define __NWSWAYPOINT_H__

#include "nwsobject.h"

class CResGFF;
class CResRef;
class CResStruct;
class CSWSArea;

class CSWSWaypoint : public CSWSObject
{
public:
    CSWSWaypoint(unsigned long oidWaypoint);
    virtual ~CSWSWaypoint();

    virtual void AIUpdate();
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWSWaypoint* AsSWSWaypoint() { return this; }

    virtual void EventHandler(unsigned long nEventId, unsigned long oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    virtual CExoLocString* GetFirstName()  // PC 0x0056F440 GOG 0x0056F570 Xbox 0x00281090
    {
        return &m_lsLocalizedName;
    }

    int GetMapNoteEnabled() { return m_bMapNoteEnabled; }

    BOOL LoadWaypoint(CResGFF* pRes, CResStruct* pStruct);
    BOOL SaveWaypoint(CResGFF* pRes, CResStruct* pStruct);
    void RemoveFromArea();
    BOOL LoadFromTemplate(const CResRef& cResRef);
    void AddToArea(CSWSArea* pArea, float fX, float fY, float fZ,
                   BOOL bLoadingGame);

    BOOL m_bHasMapNote;
    BOOL m_bMapNoteEnabled;
    CExoLocString m_lsMapNote;
    CExoLocString m_lsLocalizedName;
};

#endif
