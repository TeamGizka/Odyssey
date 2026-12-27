#ifndef _CTRIGGER_H_
#define _CTRIGGER_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cgameobject.h"
#include "cgameobject_ai.h"
#include "cgameobject_positional.h"
#include "crestrigger.h"
#include "crandomrewards.h"
#include "ctriggergeometry.h"

class CTrigger;
class CScriptEvent;
// The scripts of a trigger (nwscript SCRIPT_*).
#define SCRIPT_ONENTER                  1
#define SCRIPT_ONEXIT                   2
#define SCRIPT_ONUSERDEFINED            3
#define SCRIPT_ONDISARM                 6
#ifndef SCRIPT_ONCLICK
#define SCRIPT_ONCLICK                  7
#endif
#define SCRIPT_ONTRAPTRIGGERED          8
#define SCRIPT_ONSPAWN                  20
#define SCRIPT_ONDIALOGUE               13
#define SCRIPT_ONCOMBATEND              19
#define SCRIPT_ONSUBCOMBATSTART         28
#define SCRIPT_ONSUBCOMBATEND           29

// The scripts RunCombatAreaScript runs.
#define COMBATAREA_SCRIPT_ENTER         0
#define COMBATAREA_SCRIPT_EXIT          1
#define COMBATAREA_SCRIPT_SUBCOMBATSTART 2
#define COMBATAREA_SCRIPT_SUBCOMBATEND  3

// SetActive: activate the area, or activate it as a sub combat
#define COMBATAREA_ACTIVATE             1
#define COMBATAREA_ACTIVATE_SUBCOMBAT   2

///////////////////////////////////////////////////////////////////////////////
//  CCombatAreaInfo
//
//  The combat state of a combat area trigger (164 bytes): who takes part,
//  whether the fight runs, and the rewards when it ends.
///////////////////////////////////////////////////////////////////////////////

class CCombatAreaInfo
{
public:
    CCombatAreaInfo(CObjectId oidTrigger);

    void SetActive(int nActive);
    void ActivateSubCombatStart();
    void StopSubCombat();
    void ActivateSubCombatEnd();
    BOOL IsParticipant(const CObjectId& oidObject);
    void AddParticipant(const CObjectId& oidParticipant);
    BOOL IsHostileInCombatArea(BOOL bCheckTargets);
    void SetExitable(BOOL bExitable);
    BOOL IsPlayerInCombatArea();
    void RemoveParticipant(const CObjectId& oidParticipant);
    BOOL ShouldBeInCombat();
    void SetCombatOverride(BOOL bOverride);
    CObjectId GetParticipant(int nIndex);
    void RunCombatAreaScript(int nScript);
    BOOL HasScript(int nScript);
    void ActivateParticipantsCombat();
    void SetParticipantsCombatAI(BOOL bEnable);
    void CalculateCombatAreaRewards();
    void DeactivateParticipantsCombat();
    void ActivateSubCombatEndForTransformation();
    BOOL IsPlayerInCombatArea(const CObjectId& oidObject);
    void IterateOverParticipants();
    void OnEnter(const CObjectId& oidObject);
    void OnExit(const CObjectId& oidObject);
    void TimeStop(CObjectId&, float);

    BOOL m_bActive;                          // +0
    BOOL m_bSubCombatActive;                 // +4
    int GetSubCombatActive() { return m_bSubCombatActive; }
    BOOL m_bEnterable;                       // +8
    BOOL m_bExitable;                        // +12
    BOOL m_bInvulnerable;                    // +16
    BOOL m_bCutsceneMode;                    // +20
    CObjectId m_oidTrigger;                 // +24
    int m_nCombatOverride;                  // +28
    BOOL m_bStartActive;                     // +32
    void SetStartActive(BOOL bStartActive) { m_bStartActive = bStartActive; }
    BOOL m_bSubCombat;                       // +36
    int GetSubCombat() { return m_bSubCombat; }
    CExoArrayList<CObjectId> m_lParticipants; // +40
    CResRef m_cEnterScript;                 // +52
    CResRef m_cExitScript;                  // +68
    float m_fInitialCameraAngle;            // +84
    CRandomRewards m_cRandomRewards;        // +88
    int m_nCombatMusicState;                // +156
    int GetCombatMusicState() { return m_nCombatMusicState; }
    void SetCombatMusicState(int nCombatMusicState) { m_nCombatMusicState = nCombatMusicState; }
    BOOL m_bFlatCombat;                      // +160, from isflat_combat.2da
};

///////////////////////////////////////////////////////////////////////////////
//  CTrigger
//  A trigger of an area (448 bytes): an outline on the walkmesh that runs
//  scripts as objects cross it; a combat area, an area transition or a trap.
///////////////////////////////////////////////////////////////////////////////

class CTrigger : public CGameObject
{
public:
    CTrigger();
    virtual ~CTrigger();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CTrigger* AsCTrigger() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_AI* GetCGameObject_AI() { return &m_cAI; }
    virtual void CreateStaticCResObject();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData,
                              unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();
    virtual void Deactivate(BOOL bKeepActive);
    virtual void Hilite();
    virtual void Unhilite();
    virtual CResRef* GetScript(int nScript);

    void AddToRender();
    void OnEnterAreaTransition();
    void OnEnterTrap(BOOL bForce);
    void OnExitTrap(CObjectId oidExited) {}
    int GetMissionGroup(const CExoString& sFromArea, const CExoString& sToArea);
    BOOL IsExitable(const CObjectId& oidObject);
    BOOL IsEnterable(const CObjectId& oidObject);
    Vector GetHenchmanTriggerLocation(CObjectId oidHenchman);
    CRandomRewards* GetRandomRewards();
    void UpdateTriggerColor();
    CObjectId GetLastEntered() { return m_oidLastEntered; }
    // PC 0x0047A080
    CObjectId GetLastExited() { return m_oidLastExited; }
    CObjectId GetLastDisarmed() { return m_oidLastDisarmed; }
    // PC 0x0040EE10
    BOOL InTrigger(const Vector& vPosition)
    {
        if (!IsActive())
        {
            return FALSE;
        }
        return m_cGeometry.InTrigger(vPosition);
    }
    // PC 0x004B60B0
    BOOL CalculateNearestPoint(Vector vPoint, Vector* pvNearest) { return m_cGeometry.CalculateNearestPoint(vPoint, pvNearest); }
    BOOL IntersectTrigger(const Vector& vStart, const Vector& vEnd, Vector* pvIntersection, Vector* pvNormal)
    {
        if (!IsActive())
        {
            return FALSE;
        }
        return m_cGeometry.IntersectTrigger(vStart, vEnd, pvIntersection, pvNormal);
    }
    CExoString& GetLinkedToTag();
    CExoString& GetLinkedToArea();
    CExoLocString& GetAreaTransitionText();
    BOOL GetIsOneShot();
    BOOL GetIsTrap();
    BOOL GetIsAreaTransition();
    BOOL GetIsDetectable();
    BOOL GetIsDisarmable();
    BOOL GetIsHenchmanData();
    BOOL GetCanFireTrapOnObject(CObjectId oidCreatureEntered, BOOL bForceSet);
    void SetOrientation(const Vector&);
    void SetPosition(const Vector&);

    CGameObject_AI m_cAI;                   // +64
    CGameObject_Positional m_cPositional;   // +352
    CObjectId m_oidLastEntered;             // +392
    CObjectId m_oidLastExited;              // +396
    CObjectId m_oidLastDisarmed;            // +400
    BOOL m_bHilited;                         // +404
    CTriggerGeometry m_cGeometry;           // +408
    CCombatAreaInfo* m_pCombatAreaInfo;     // +440
    CCombatAreaInfo* GetCombatAreaInfo() const { return m_pCombatAreaInfo; }
    int m_nRandomEncounter;                 // +444
};

///////////////////////////////////////////////////////////////////////////////
//  CTriggerList
//  The triggers an object stands in, and the combat areas among them.
///////////////////////////////////////////////////////////////////////////////

class CTriggerList
{
public:
    CTriggerList(CObjectId oidOwner = CObjectId()) : m_oidOwner(oidOwner) {}

    BOOL IsParticipant(BOOL bActiveOnly);
    int HandleSubAreaStateChanges(CExoArrayList<CObjectId>* plSubAreas, CExoArrayList<CObjectId>* plPrevious);
    void AddToCombatAreas(BOOL bActiveOnly);
    CTrigger* GetCombatArea(int nIndex, BOOL bActiveOnly);
    void RemoveFromCombatAreas(BOOL bActiveOnly);
    void DoCombatAreaRewards(CGameObject* pObject, BOOL bActiveOnly);
    CObjectId GetTriggerAtIndex(int nIndex);
    CTrigger* GetFirstCombatArea(BOOL bActiveOnly);
    BOOL IsInCombatArea(BOOL bActiveOnly);
    BOOL IsInCombatAreaCutsceneMode(BOOL bCheckAll);
    int GetCombatAreaCount(BOOL bActiveOnly);
    int GetCombatActiveAreaCount(CObjectId oidExclude);
    void TimeStopAllCombatAreas(BOOL bStop);
    BOOL IsInCombatAreaSuspended();
    void SetOwner(const CObjectId& oidOwner) { m_oidOwner.m_nId = oidOwner.m_nId; }
    void SetTriggers(CExoArrayList<CObjectId> lTriggers) { m_lTriggers = lTriggers; }

    CExoArrayList<CObjectId> m_lTriggers;   // +0
    CObjectId m_oidOwner;                   // +12
};
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
inline CExoString& CTrigger::GetLinkedToTag() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetLinkedToTag() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_sLinkedToTag; }
inline CExoString& CTrigger::GetLinkedToArea() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetLinkedToArea() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_sLinkedToArea; }
inline CExoLocString& CTrigger::GetAreaTransitionText() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetAreaTransitionText() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_lsTransitionText; }
//
inline BOOL CTrigger::GetIsOneShot() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetOneShot() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bOneShot; }
//
inline CResRef* CTrigger::GetScript(int nScript) { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetScript() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_aScripts.m_apScripts[nScript]; }
//
//
//
//
//
inline BOOL CTrigger::GetIsTrap() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsTrap() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bTrap; }
//
inline BOOL CTrigger::GetIsAreaTransition() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsAreaTransition() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bAreaTransition; }
//
inline BOOL CTrigger::GetIsDetectable() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsDetectable() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bDetectable; }
//
inline BOOL CTrigger::GetIsDisarmable() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsDisarmable() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bDisarmable; }
//
inline BOOL CTrigger::GetIsHenchmanData()
{
    EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsHenchmanData() Static CResObject NULL");
    return ((CResTrigger*)m_pStaticCResObject)->m_bHenchmanData;
}

#endif
