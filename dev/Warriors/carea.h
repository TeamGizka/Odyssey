#ifndef _CAREA_H_
#define _CAREA_H_

#include "cgameobject.h"
#include "cgameobject_ai.h"
#include "cgameobject_visualeffects.h"
#include "cguidrawable.h"
#include "croom.h"
#include "cresarea.h"
#include "pathfind.h"

class CAurScene;
class CAurRoom;
class CIniParser;
class CAreaAmbients;
class CGroundPile;
class CPathInfo;
class CWalkHitInfo;
class CRoomSurfaceMeshHitInfo;
class C2DA;
class CEngineAnimation;

// The shapes of GetFirstObjectInShape (nwscript SHAPE_*)
#define SHAPE_SPELLCYLINDER             0
#define SHAPE_CONE                      1
#define SHAPE_CUBE                      2
#define SHAPE_SPELLCONE                 3
#define SHAPE_SPHERE                    4

#define SHAPE_CYLINDER_RADIUS           1.5f
#define SHAPE_DIRECTION_EPSILON_SQUARED 1.0e-8f
#define SHAPE_SPELLCONE_COSINE          0.866f

// The scripts of an area (the index into its script array)
#define SCRIPT_AREA_ON_HEARTBEAT        0
#define SCRIPT_AREA_ON_USER_DEFINED     3
#define SCRIPT_AREA_ON_CREATE           23

// The fog of war: one bit per cell, a row of 32 cells per unsigned long
#define FOG_OF_WAR_CELLS_PER_LONG       32
#define FOG_OF_WAR_REVEAL_RADIUS        8.0f
#define FOG_OF_WAR_MAP_WIDTH            512.0f
#define FOG_OF_WAR_MAP_HEIGHT           256.0f

///////////////////////////////////////////////////////////////////////////////
//  CVisibilityGraph
//
//  The rooms visible and walkable from the room the area was saved in.
///////////////////////////////////////////////////////////////////////////////

class CVisibilityGraph
{
public:
    CExoArrayList<CAurRoom*> m_lVisibleRooms;   // +0
    CExoArrayList<CAurRoom*> m_lWalkableRooms;  // +12
    int m_nRoom;                                // +24
};

///////////////////////////////////////////////////////////////////////////////
//  CArea
//
//  An area of the campaign (600 bytes): its rooms, objects, hex grid and
//  fog of war.
///////////////////////////////////////////////////////////////////////////////

class CArea : public CGameObject, public IRoomSettingsReader
{
public:
    CArea();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CArea* AsCArea() { return this; }
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_AI* GetCGameObject_AI();
    virtual CGameObject_VisualEffects* GetCGameObject_VisualEffects() { return &m_cVisualEffects; }
    virtual void CreateStaticCResObject();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual CResRef* GetScript(int nScript);

    // PC 0x004ADF30
    virtual CAurScene* RSRGetScene() { return m_pScene; }
    // PC 0x004ADF40
    virtual CAurCamera* RSRGetCamera();
    // PC 0x004ADF60
    virtual CPlayerCreature* RSRGetPlayerCreature();
    // PC 0x004ADF70
    virtual BOOL RSRAllowFadingSettings() { return m_pCurrentRoom != NULL; }

    void DeactivateArea();
    void DeallocFogOfWar();
    void DeactivateObjects(unsigned long nObjectType, BOOL bKeepActive);
    void ActivateArea(CAurScene* pScene, const CExoString& sWaypoint);
    static void LoadGlobalPerformanceSettings(const CExoString& sAreaTag);
    void LoadRooms(const CResRef& cLayout);
    BOOL LoadHexGrid();
    void ActivateAreaObjects(CAurScene* pScene, const CExoString& sWaypoint);
    void ActivateObjects(unsigned long nObjectType, BOOL bActivate);
    void InitFogOfWar();
    void ShowAllGroundPiles(BOOL bShow);
    void UnloadRooms();
    static void DotArtLoadScene(CIniParser& cParser);
    static void DotArtLoadRoom(CIniParser& cParser, CRoom& cRoom);
    BOOL ClearLineOfSight(const Vector& vStart, const Vector& vEnd, Vector* pvHit);
    int GetRoomIndex(const Vector& vPosition);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct, const CExoString& sAreaTag);
    BOOL LoadObjectList(CResGFF* pRes, CResStruct* pStruct, char* szList, unsigned long nObjectType);
    void LoadFogOfWar(CResStruct* pStruct, CResGFF* pRes);
    void PreLoadVOBanks();
    BOOL SaveObjectList(CResGFF* pRes, CResStruct* pStruct, char* szList, unsigned long nObjectType);
    void SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes);
    BOOL ShouldCutsceneUpdateRooms();
    void OnEnterNewRoom(CRoom* pPreviousRoom, CRoom* pRoom, BOOL bFade);
    void CalculateRoom();
    CObjectId GetNearest(const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth);
    int GetAllInRange(const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, BOOL bSelectable);
    CObjectId GetNearestSelectable(const Vector& vPosition, float fRange, int& nCount, float fAngle, CObjectId oidExclude, BOOL bHostile);
    CGameObject* GetFirstObject(unsigned long nObjectFilter, unsigned long& nIterator);
    CGameObject* GetNextObject(unsigned long nObjectFilter, unsigned long& nIterator);
    void OnCreate();
    BOOL ClearCreaturesFromPath(CGameObject* pMover, Vector& vStart, Vector& vEnd, float fWidth);
    void EnableHalfShadowsAllCreatures();
    void AllocFogOfWar();
    BOOL GetFOWCellByCellIndex(int nX, int nY);
    BOOL GetFOWCellWorldSpace(Vector& vPosition);
    void ClearFOWCellWorldSpace(Vector& vPosition);
    void AddFogOfWarDirtyRect(int nLeft, int nTop, int nRight, int nBottom);
    void SetFOWCellWorldSpace(Vector& vPosition);
    void GetFogOfWarDirtyRect(int& nLeft, int& nTop, int& nRight, int& nBottom);
    void ClearFogOfWarDirtyRect();
//
//
//
//
//
//
    void SetAllFOWExplored();
    void StopAllRoomAnimations();
    void StartAllRoomAnimations();
    void ChangeSoundEnvironment(int nEnvironment);
    void OverrideMainAreaMusic(unsigned short nState);
    BOOL SaveVisibilityGraph();
    BOOL RestoreVisibilityGraph();
    BOOL PreloadRoom(CResRef& cRoom);
    BOOL UnloadRoom(CResRef& cRoom);
    CExoArrayList<CGroundPile*>& GetGroundPiles() { return m_lGroundPiles; }
    BOOL HandleHenchmenRims(int nBaseCamp, int nState, CAurRoom* pAuroraRoom);

    BOOL NoCreaturesOnLine(const Vector& vStart, const Vector& vEnd, CPathInfo* pPathInfo, CObjectId oidIgnore, BOOL bIgnorePlayer, BOOL bIgnoreHenchmen, CObjectId* pBlocker, BOOL bTestOnly, CWalkHitInfo* pHitInfo);
    CRoom* GetRoom(const Vector& vPosition, CRoomSurfaceMeshHitInfo* pHitInfo, CRoom* pHint);
    BOOL NoTriggersOnLine(const Vector& vStart, const Vector& vEnd, CObjectId oidIgnore, CWalkHitInfo* pHitInfo);
    BOOL NoPlaceablesOnLine(Vector& vStart, Vector& vEnd, float fWidth, CWalkHitInfo* pHitInfo, BOOL bTestOnly, CObjectId oidIgnore);
    float ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable);
    BOOL TestSafeLocationPoint(Vector vPosition, CPathInfo* pPathInfo, CRoom* pRoom, CWalkHitInfo* pHitInfo, BOOL bWalkable, BOOL bDrivable, BOOL bCreatures);
    BOOL ComputeSafeLocation(Vector vPosition, float fRadius, CPathInfo* pPathInfo, BOOL bTestCreatures, Vector* pvSafe, CWalkHitInfo* pHitInfo, BOOL bWalkable, BOOL bDrivable, BOOL bCreatures);
    BOOL InSubAreas(Vector vPosition, CExoArrayList<CObjectId>* plSubAreas, BOOL bAll);
    BOOL IntersectSubAreas(Vector vStart, Vector vEnd, CExoArrayList<CObjectId>* plSubAreas, BOOL bAll);
    BOOL TestDirectLine(const Vector& vStart, const Vector& vEnd, const float& fWidth, float fHeight, CWalkHitInfo* pHitInfo, CObjectId oidIgnore, BOOL bTestOnly);
    Vector ComputeAwayVector(Vector vStart, Vector vAwayFrom, float fRange, float fPersonalSpace, unsigned long oidMover);
    BOOL ComputeSafeLocationInDirection(Vector vPosition, Vector vDirection, float fRadius, CPathInfo* pPathInfo, BOOL bTestCreatures, Vector* pvSafe, CWalkHitInfo* pHitInfo, BOOL bWalkable, BOOL bDrivable, BOOL bCreatures);
    BOOL ResolveSubAreaTransitions(const Vector& vPosition, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);
    BOOL ResolveSubAreaTransitionsIntersect(const Vector& vFrom, const Vector& vTo, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);

    // PC 0x00479FA0
    void SetFogColour(Vector vColour) { m_vFogColour = vColour; }
    void ApplyGridPatch(CGridPatch* pPatch) { m_cGrid.ApplyGridPatch(pPatch); }
    CGrid* GetGrid() { return &m_cGrid; }
    CAurScene* GetScene() { return m_pScene; }
    void AddGroundPile(CGroundPile* pGroundPile) { m_lGroundPiles.Add(pGroundPile); }
    void RemoveGroundPile(CGroundPile* pGroundPile) { m_lGroundPiles.Remove(pGroundPile); }
    // PC 0x0040EEB0
    CRoom* GetRoom(int nRoom)
    {
        if (nRoom >= 0 && nRoom < m_nRooms)
        {
            return &m_pRooms[nRoom];
        }
        return NULL;
    }
    CResRef* GetLayout();
    CResRef* GetOnCreateScript();
    CResRef* GetMapImage();
    int GetMapImageHeight();
    int GetMapImageWidth();
    CSoundEnvironment* GetSoundEnvironment(int nEnvironment);
    int GetNumberEnvironments();
    CSoundEnvironmentTrigger* GetSoundEnvironmentTriggers(unsigned int nTrigger);
    int GetNumberEnvironmentTriggerss();
    void ActivateAllGroundPiles(int);
    int ApplyFireAndForgetVisualEffect(unsigned short nEffect, Vector vPosition);
    BOOL AttachHenchmen(int);
    void ClearFOWCell(int, int);
    int EnableFullShadows(CObjectId oidObject);
    void EnableFullShadowsAllCreatures();
    int EnableHalfShadows(CObjectId oidObject);
    int GetAllInArc(const Vector&, const Vector&, unsigned long, float, float, int, CObjectId**);
    int GetSurfaceMaterial(Vector& vPosition);
    static CRoom* LoadRooms(CLYT* pLayout);
    void PCCueDeleted(void*);
    BOOL PositionDrivable(Vector&);
    BOOL PositionWalkable(Vector& vPosition);
    BOOL RemoveHenchmen(int);
    int ResolveSubAreaTransitions(const Vector&, const Vector&, CExoArrayList<CObjectId>*, CExoArrayList<CObjectId>*, int);
    void SetAllFOWCell();
    void SetFOWCell(int, int);
    void SetFogOfWarDirtyRectToAll();
    void ToggleMiniMap(int);

    CGameObject_VisualEffects m_cVisualEffects;     // +68
    CGameObject_AI m_cAI;                           // +88
    float m_fFogOfWarScaleX;                // +376, map pixels per world unit
    float m_fFogOfWarScaleY;                // +380
    float m_fWorldWidth;                    // +384
    float m_fWorldHeight;                   // +388
    float m_fWorldLeft;                     // +392
    float m_fWorldBottom;                   // +396
    unsigned long** m_ppFogOfWar;           // +400, a row of bits per cell row
    int m_nFogOfWarWidth;                   // +404
    int m_nFogOfWarHeight;                  // +408
    int m_nFogOfWarDirtyLeft;               // +412
    int m_nFogOfWarDirtyTop;                // +416
    int m_nFogOfWarDirtyRight;              // +420
    int m_nFogOfWarDirtyBottom;             // +424
    CVisibilityGraph* m_pVisibilityGraph;   // +428
    CExoLocString m_lsName;                 // +432
    CRoom* m_pRooms;                        // +452
    CAurScene* m_pScene;                    // +456
    BOOL m_bArtSettingsLoaded;               // +460, the layout's .art file gave the room settings
    Vector m_vFogColour;                    // +464
    CGrid m_cGrid;                          // +476
    int m_nRooms;                           // +524
    int m_nReserved528;                     // +528, not named yet
    int m_nReserved532;                     // +532, not named yet
    BOOL m_bOceanOverride;                   // +536
    Vector m_vLastPosition;                 // +540, the listener position of the last update
    CRoom* m_pCurrentRoom;                  // +552, the room of the listener
    CExoArrayList<CGroundPile*> m_lGroundPiles; // +556
    CExoArrayList<CEngineAnimation*> m_lEngineAnimations; // +568
    CAreaAmbients* m_pAreaAmbients;         // +580
    C2DA* m_pRewardsTable;                  // +584
    C2DA* GetRewardsTable() { return m_pRewardsTable; }
    C2DA* m_pTreasureTable;                 // +588
    BOOL m_bMusicOverride;                   // +592
    unsigned short m_nMusicOverride;        // +596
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
extern BOOL g_bArtistOverride;
extern CResRef g_cOverrideLayout;
// PC 0x00423B60
inline CResRef* CArea::GetLayout()
{
    if (g_bArtistOverride)
    {
        return &g_cOverrideLayout;
    }
    EXOASSERTMSG(m_pStaticCResObject, "CArea::GetLayout() Static CResObject NULL");
    return &((CResArea*)m_pStaticCResObject)->m_cLayout;
}
//
//
inline CResRef* CArea::GetOnCreateScript() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetOnCreateScript() Static CResObject NULL"); return ((CResArea*)m_pStaticCResObject)->m_cScripts.m_apScripts[SCRIPT_AREA_ON_CREATE]; }
inline CResRef* CArea::GetMapImage() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetMapImage() Static CResObject NULL"); return &((CResArea*)m_pStaticCResObject)->m_cAreaMap; }
inline int CArea::GetMapImageHeight() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetMapImageHeight() Static INT NULL"); return ((CResArea*)m_pStaticCResObject)->m_nAreaMapHeight; }
inline int CArea::GetMapImageWidth() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetMapImageWidth() Static INT NULL"); return ((CResArea*)m_pStaticCResObject)->m_nAreaMapWidth; }
inline CResRef* CArea::GetScript(int nScript) { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetScript() Static CResObject NULL"); return ((CResArea*)m_pStaticCResObject)->m_cScripts.m_apScripts[nScript]; }
inline CSoundEnvironment* CArea::GetSoundEnvironment(int nEnvironment) { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetSoundEnvironment() Static CResObject NULL"); CResArea* pRes = (CResArea*)m_pStaticCResObject; if (nEnvironment >= 0 && nEnvironment < pRes->m_nSoundEnvironments) { return &pRes->m_pSoundEnvironments[nEnvironment]; } return NULL; }
inline int CArea::GetNumberEnvironments() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetNumberEnvironments() Static CResObject NULL"); return ((CResArea*)m_pStaticCResObject)->m_nSoundEnvironments; }
inline CSoundEnvironmentTrigger* CArea::GetSoundEnvironmentTriggers(unsigned int nTrigger) { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetSoundEnvironmentTriggers() Static CResObject NULL"); if (nTrigger >= ((CResArea*)m_pStaticCResObject)->m_nEnvironmentTriggers) { return NULL; } return &((CResArea*)m_pStaticCResObject)->m_pEnvironmentTriggers[nTrigger]; } // PC 0x00668CF0
inline int CArea::GetNumberEnvironmentTriggerss() { EXOASSERTMSG(m_pStaticCResObject, "CArea::GetNumberEnvironmentTriggerss() Static CResObject NULL"); return ((CResArea*)m_pStaticCResObject)->m_nEnvironmentTriggers; }

#endif
