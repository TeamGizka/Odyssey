#ifndef __NWSTRIGGER_H__
#define __NWSTRIGGER_H__

class CResGFF;
class CResList;
class CResRef;
class CResStruct;
class CSWSArea;
class CSWCTrigger;

#include "nwsobject.h"

class CSWSTrigger : public CSWSObject
{
public:

    enum
    {
        TRIGGER_TYPE_AREA_TRANSITION = 1
    };

    enum { CURSOR_MINE = 10 };

    enum
    {
        TRIGGER_LINK_WAYPOINT = 2
    };

    enum
    {
        SCRIPT_HEARTBEAT = 0,

        SCRIPT_ONENTER = 1,
        SCRIPT_ONEXIT = 2,
        SCRIPT_USERDEFINE = 3,
        SCRIPT_ONTRAPTRIGGERED = 4,
        SCRIPT_ONDISARM = 5,
        SCRIPT_ONCLICK = 6
    };

    static const unsigned long HEARTBEAT_INTERVAL = 6000;

    static const unsigned long TRANSITION_FADE_DELAY = 500;

    enum
    {
        TRAP_ANIMATION_ACTIVE = 10143,
        TRAP_ANIMATION_INACTIVE = 10144
    };
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWSTrigger* AsSWSTrigger()
    {
        return this;
    }
    virtual CExoLocString& GetFirstName()  // PC 0x00587F40 GOG 0x00587FC0 Xbox 0x0021EC90
    {
        return m_lsLocalizedName;
    }
    virtual ~CSWSTrigger();
    virtual void AIUpdate();
    virtual void EventHandler(unsigned long, OBJECT_ID, void*, unsigned long,
                              unsigned long);

    int GetNumVertices() { return m_nVertices; }
    Vector* GetVertices() { return m_pvVertices; }

    int GetFactionId() { return m_nFaction; }
    void SetFactionId(int nFaction) { m_nFaction = nFaction; }
    unsigned char GetCursor() { return m_nCursor; }
    unsigned char GetTrapType() { return m_nTrapType; }
    float GetHighlightHeight() { return m_fHighlightHeight; }
    CExoLocString& GetTransitionDestination()
    {
        return m_lsTransitionDestination;
    }

    BOOL GetTrapFlag() { return m_bTrap; }
    int GetDetectDC();
    int GetDisarmDC();
    OBJECT_ID GetCreator() { return m_oidCreator; }
    void SetFlagged(BOOL bFlagged) { m_bTrapFlagged = bFlagged; }
    BOOL GetFlagged() { return m_bTrapFlagged; }
    CExoArrayList<OBJECT_ID>* GetCreatureList() { return &m_poidCreatures; }

    CExoString* GetScriptName(int nScript);
    Vector GetFacingPosition();
    OBJECT_ID GetTargetArea();
    BOOL CalculateNearestPoint(Vector const&, Vector*);
    void ComputeBoundingBox(float*, float*, float*, float*);
    BOOL LineSegmentIntersectTrigger(Vector const&, Vector const&);
    BOOL InTrigger(Vector const&);
    void LoadTriggerGeometry(CResGFF*, CResList&);
    void CreateNewGeometry(float, Vector const&, CSWSArea*);
    BOOL GetCanFireMineOnObject(OBJECT_ID, BOOL);
    CSWCTrigger* GetClientTrigger();
    void OnEnterMine(BOOL);
    void SetCreator(OBJECT_ID);
    BOOL GetClosestPointWithinTrigger(Vector const&, Vector*);
    BOOL LoadTrigger(CResGFF*, CResStruct*);
    BOOL SaveTrigger(CResGFF*, CResStruct*);
    CSWSTrigger(OBJECT_ID);
    BOOL LoadFromTemplate(CResRef const&);
    void RemoveFromArea();
    void AddToArea(CSWSArea*, float, float, float, BOOL bRunScripts = TRUE);

    CExoLocString m_lsLocalizedName;
    CExoString m_sLinkedTo;
    CExoString m_sLinkedToModule;
    unsigned char m_nLinkedToFlags;
    CExoString m_asScripts[7];
    CExoString m_sKeyName;
    int m_nVertices;
    Vector* m_pvVertices;

    int m_nGeometryInitialValue1;
    int m_nGeometryInitialValue2;
    int m_nPolygonPointCount;
    unsigned long* m_pPolygonPointOrder;
    OBJECT_ID m_oidLastEntered;
    OBJECT_ID m_oidLastLeft;
    OBJECT_ID m_oidLastDisarmedBy;
    CExoArrayList<OBJECT_ID> m_poidCreatures;
    int m_nTriggerType;
    int m_nFaction;
    BOOL m_bTrap;
    BOOL m_bTrapDetectable;
    BOOL m_bTrapDisarmable;
    BOOL m_bTrapFlagged;
    BOOL m_bAutoRemoveKey;
    BOOL m_bTrapOneShot;
    unsigned char m_nTrapType;
    int m_nTrapDetectDC;
    int m_nTrapDisarmDC;
    int m_nOwnerDemolitionsSkill;
    float m_fHighlightHeight;
    OBJECT_ID m_oidCreator;
    float m_fBoundingMinX;
    float m_fBoundingMaxX;
    float m_fBoundingMinY;
    float m_fBoundingMaxY;

    unsigned char m_nCursor;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned short m_nLoadScreenId;

    unsigned short m_nObjectIterator;
    CExoLocString m_lsTransitionDestination;
    BOOL m_bSetByPlayerParty;

    static float m_fTrapRadiusRange;

public:

    OBJECT_ID GetLastEntered()
    {
        return m_oidLastEntered;
    }
    void SetLastEntered(OBJECT_ID nLastEntered)
    {
        m_oidLastEntered = nLastEntered;
    }
    OBJECT_ID GetLastLeft()
    {
        return m_oidLastLeft;
    }
    void SetLastLeft(OBJECT_ID nLastLeft)
    {
        m_oidLastLeft = nLastLeft;
    }
    void SetLinkedTo(const CExoString& sLinkedTo)
    {
        m_sLinkedTo = sLinkedTo;
    }
    CExoString GetLinkedTo()
    {
        return m_sLinkedTo;
    }
    void SetKeyName(const CExoString& sKeyName)
    {
        m_sKeyName = sKeyName;
    }
    CExoString* GetKeyName()
    {
        return &m_sKeyName;
    }
    void SetAutoRemoveKey(int nAutoRemoveKey)
    {
        m_bAutoRemoveKey = nAutoRemoveKey;
    }
    BOOL GetAutoRemoveKey()
    {
        return m_bAutoRemoveKey;
    }
    int GetCustomScriptEventId()
    {
        return m_nCustomScriptEventId;
    }
    void SetCustomScriptEventId(int nCustomScriptEventId)
    {
        m_nCustomScriptEventId = nCustomScriptEventId;
    }
};

#endif
