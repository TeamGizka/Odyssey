#ifndef __NWSDOOR_H__
#define __NWSDOOR_H__

#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwsobject.h"

class CResGFF;
class CResStruct;
class CSWCollisionMesh;
class CSWSArea;
class CSWSTrigger;
class CWalkHitInfo;
class Quaternion;
class Vector;
class CSWDoorSurfaceMesh;

#define DOOR_ACTION_POINT_INITIAL_DISTANCE_SQUARED 1000.0f

class CSWSDoor : public CSWSObject
{
public:

    enum OpenState
    {
        OPEN_STATE_CLOSED = 0,
        OPEN_STATE_OPEN1 = 1,
        OPEN_STATE_OPEN2 = 2,
        OPEN_STATE_DESTROYED = 3
    };

    enum ScriptIndex
    {
        SCRIPT_ON_OPEN,
        SCRIPT_ON_CLOSED,
        SCRIPT_ON_DAMAGED,
        SCRIPT_ON_DEATH,
        SCRIPT_ON_DISARM,
        SCRIPT_ON_HEARTBEAT,
        SCRIPT_ON_LOCK,
        SCRIPT_ON_MELEE_ATTACKED,
        SCRIPT_ON_SPELL_CAST_AT,
        SCRIPT_ON_TRAP_TRIGGERED,
        SCRIPT_ON_UNLOCK,
        SCRIPT_ON_USER_DEFINED,
        SCRIPT_ON_CLICK,
        SCRIPT_ON_DIALOG,
        SCRIPT_ON_FAIL_TO_OPEN,
        NUM_SCRIPTS
    };

    enum DoorLinkType
    {
        DOOR_LINK_DOOR = 1,
        DOOR_LINK_WAYPOINT = 2
    };

    enum { TRAP_TYPE_NONE = -1, TRAP_RECOVER_ROLL_BASE = 20 };

    CSWSDoor(OBJECT_ID oidSelf);

    void SetLocked(BOOL bLocked) { m_bLocked = bLocked; }

    int GetFactionId() { return m_nFactionId; }
    unsigned char GetOpenLockDC();
    unsigned char GetDetectDC();
    unsigned char GetDisarmDC();

    void SetDetectDC(unsigned char nDC) { m_nTrapDetectDC = nDC; }
    void SetDisarmDC(unsigned char nDC) { m_nDisarmDC = nDC; }
    void SetFlagged(unsigned char bFlagged) { m_bTrapFlagged = bFlagged; }
    unsigned char GetFlagged() { return m_bTrapFlagged; }

    BOOL GetTrapped() { return m_bTrapFlag; }
    static const unsigned long STRREF_BLAST_FAILURE = 128533;
    static const unsigned long STRREF_BLAST_SUCCESS = 128534;
    static const unsigned long STRREF_BLAST_FEEDBACK = 128535;
    BOOL GetDisarmable() { return m_bTrapDisarmable; }
    CExoArrayList<OBJECT_ID>* GetCreatureList() { return &m_poidCreatures; }
    CExoLocString& GetTransitionDestination()
    {
        return m_locTransitionDestination;
    }
    virtual ~CSWSDoor();
    virtual CSWSDoor* AsSWSDoor()  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    {
        return this;
    }
    virtual void AIUpdate();
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    // PC 0x00580E10 GOG 0x00580E90 Xbox 0x002268C0
    virtual CResRef GetDialogResref()
    {
        return m_crDialogResRef;
    }

    void SetDialogResref(CResRef cResRef) { m_crDialogResRef = cResRef; }
    // PC 0x00580E40 GOG 0x00580EC0 Xbox 0x002268F0
    virtual CExoLocString& GetFirstName()
    {
        return m_locName;
    }
    virtual BOOL GetDead();
    virtual void DoDamage(int nDamage);

    CExoString m_asScripts[NUM_SCRIPTS];
    char m_nAppearanceType;
    unsigned char m_nGenericType;
    CResRef m_crDialogResRef;
    float m_fBearing;
    int m_nFactionId;
    unsigned char m_nFortSave;
    unsigned char m_nReflexSave;
    unsigned char m_nWillSave;
    unsigned char m_nOpenLockDC;
    unsigned char m_nCloseLockDC;
    unsigned char m_nSecretDoorDC;
    unsigned char m_nHardness;
    BOOL m_bLocked;
    BOOL m_bLockable;
    unsigned char m_nOpenLockDiff;
    char m_nOpenLockDiffMod;
    int m_nOwnerDemolitionsSkill;
    unsigned char m_bUseTweakColor;
    unsigned long m_nTweakColor;
    unsigned char m_nOpenState;
    char m_nTargetOpenState;
    CExoString m_sKeyName;
    BOOL m_bKeyRequired;

    CExoArrayList<OBJECT_ID> m_poidCreatures;
    BOOL m_bTrapFlag;

    unsigned char m_nDisarmDC;
    unsigned char m_nTrapDetectDC;

    BOOL m_bAutoRemoveKey;

    BOOL m_bTrapFlagged;
    unsigned char m_nTrapType;
    BOOL m_bTrapDisarmable;
    BOOL m_bTrapDetectable;
    BOOL m_bTrapOneShot;
    BOOL m_bVisibleModel;
    int m_nLastUpdateSeconds;
    int m_nLastUpdateMilliseconds;
    OBJECT_ID m_oidLastLockedBy;

    OBJECT_ID m_oidLastUnlockedBy;
    OBJECT_ID m_oidLastOpener;
    OBJECT_ID m_oidLastCloser;

    OBJECT_ID m_oidLastTriggeredBy;
    OBJECT_ID m_oidLastDisarmedBy;
    CSWDoorSurfaceMesh* m_apCollisionMesh[3];
    Vector m_vMoveToPosition;
    Vector m_vMoveToNormal;

    Vector m_avOutline[4];
    int m_nOutlineVertices;
    char m_nLinkedToFlags;
    CExoString m_sLinkedTo;
    CExoString m_sLinkedToModule;
    OBJECT_ID m_oidLinkedObject;
    CExoLocString m_locName;
    CExoLocString m_locDescription;
    short m_nLoadScreenId;
    Quaternion m_qOrientation;
    BOOL m_bStatic;

    BOOL m_bPreciseUse;
    CExoLocString m_locTransitionDestination;
    CSWSTrigger* m_pTrapTrigger;

    BOOL GetMeshOutline(Vector, Vector, Vector&, Vector&, Vector&, Vector&);
    BOOL SaveDoor(CResGFF*, CResStruct*);
    BOOL GetIsLinked();
    unsigned short GetLoadScreenID();
    BOOL NoNonWalkPolysInDoor(Vector const&, Vector const&, float const&,
                              float const&, float const&, CWalkHitInfo*);
    Vector GetActionPoint(int, unsigned char);
    Vector GetNearestActionPoint(const Vector& vPosition, BOOL bClosed = FALSE);
    CSWSObject* GetLinkedObject();
    void SetOpenState(unsigned char, BOOL);
    void MoveToNextOpenState();
    void SetOrientation(Quaternion);
    BOOL InDoor(Vector);
    BOOL GetMeshBoundingBox(Vector, Vector, Vector&, Vector&);
    BOOL OpenDoor(OBJECT_ID);
    void PostProcess();
    BOOL LoadDoor(CResGFF*, CResStruct*, BOOL);
    BOOL LoadFromTemplate(CResRef const&);
    void RemoveFromArea();
    void AddToArea(CSWSArea*, float, float, float, BOOL bRunScripts = TRUE);
    BOOL LoadDoorExternal(CResGFF*, CResStruct*, BOOL);
    CSWCDoor* GetClientDoor();
};

#endif
